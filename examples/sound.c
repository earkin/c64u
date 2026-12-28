// A music player for the SID sound chip, using its three voices for melody, bass and drums.
// The tunes are in three groups: classics, kids' songs and folk songs. It plays all the tunes in a
// group one after the other, and then starts again.
//
//   F1 F3 F5 F7   choose a tune in this group, or move a joystick in port 2 left or right
//   G             go to the next group, or move the joystick up or down
//   1 2 3         turn a voice off or on
//   SPACE         go back to BASIC
//
// They are in the tunes folder: classics in tune1.h to tune4.h, kids' songs in kids1.h to kids4.h
// and folk songs in folk1.h to folk4.h. tune.h explains how to write one. To add your own, include
// it below and put it in one of the lists.
//
// The sound comes from the C64U itself. The viewer on the PC only shows the picture.
//
// Build it and run it on the C64U:  make run P=sound

#include <c64/cia.h>
#include <c64/joystick.h>
#include <c64/keyboard.h>
#include <c64/sid.h>
#include <c64/vic.h>
#include <conio.h>

#include "tunes/tune.h"
#include "tunes/tune1.h"
#include "tunes/tune2.h"
#include "tunes/tune3.h"
#include "tunes/tune4.h"
#include "tunes/kids1.h"
#include "tunes/kids2.h"
#include "tunes/kids3.h"
#include "tunes/kids4.h"
#include "tunes/folk1.h"
#include "tunes/folk2.h"
#include "tunes/folk3.h"
#include "tunes/folk4.h"

const struct Tune * const Classics[]  = { &Tune1, &Tune2, &Tune3, &Tune4 };
const struct Tune * const KidsSongs[] = { &Kids1, &Kids2, &Kids3, &Kids4 };
const struct Tune * const FolkSongs[] = { &Folk1, &Folk2, &Folk3, &Folk4 };

struct Group
{
    const char * name;
    const struct Tune * const * tunes;
    char count;
};

#define COUNT(list) (sizeof(list) / sizeof(list[0]))

const struct Group Groups[] = {
    { "CLASSICS",    Classics,  COUNT(Classics)  },
    { "KIDS' SONGS", KidsSongs, COUNT(KidsSongs) },
    { "FOLK SONGS",  FolkSongs, COUNT(FolkSongs) }
};

// The first 4 tunes in a group have a key. The joystick can reach any others.
#define TUNE_KEYS 4
const char TuneKeys[TUNE_KEYS] = { KSCAN_F1, KSCAN_F3, KSCAN_F5, KSCAN_F7 };
const char VoiceKeys[VOICES] = { KSCAN_1, KSCAN_2, KSCAN_3 };

#define TITLE   6       // screen row of the title, with the group above it and the composer below
#define METER   26      // length of the moving bars on the screen
#define PAUSE   50      // frames of silence between two tunes

char * const Screen = (char *)0x0400;
char * const Color  = (char *)0xd800;

// How each voice sounds: its wave, and how its volume changes during a note.
struct Instrument
{
    char wave;
    char attdec;    // time to reach full volume, then time to fall to the sustain volume
    char susrel;    // sustain volume (0x00 to 0xf0), and time to fade out at the end
};

const struct Instrument Instruments[VOICES] = {
    { SID_CTRL_RECT,  SID_ATK_2 | SID_DKY_750, 0x60 | SID_DKY_114 },
    { SID_CTRL_SAW,   SID_ATK_2 | SID_DKY_300, 0x00 | SID_DKY_114 },
    { SID_CTRL_NOISE, SID_ATK_2 | SID_DKY_114, 0x00 | SID_DKY_48  }
};

// For notes that are held or fade away, see tune.h
#define HOLD    0xa0            // the volume of a held note (0x00 to 0xf0)
#define FADE    SID_DKY_2400    // how long a note takes to fade away: 2.4 seconds

const char * const Names[VOICES] = { "1 MELODY", "2 BASS", "3 DRUMS" };
const char Colors[VOICES] = { VCOL_YELLOW, VCOL_LT_BLUE, VCOL_LT_RED };

// SID frequency numbers for octave 6, from C to B, on a PAL machine. One octave down is half.
const unsigned Octave6[12] = {
    17820, 18880, 20003, 21192, 22452, 23787, 25202, 26700, 28288, 29970, 31752, 33640
};
const char Semitones[7] = { 9, 11, 0, 2, 4, 5, 7 };     // place of A B C D E F G in that list

char group;                     // which group is playing
char number;                    // and which tune in it
const struct Tune * tune;
char place;                     // where we are in its order of bars
char step;                      // and in the bar
char speed;                     // frames for each step
char wait;                      // frames until the next step
unsigned width;                 // shape of the melody's wave
int change;                     // and how much it changes in every frame

const char * notes[VOICES];     // the next step of each voice
bool on[VOICES];
char meter[VOICES];

char * voice_row(char * area, char v)
{
    return area + 40 * (10 + 4 * v);
}

// Upper case letters, digits and punctuation only. Fills the rest of the width with spaces.
void draw_text(char * at, const char * text, char width)
{
    char i = 0;
    for (; i < width && text[i]; i++)
        at[i] = text[i] & 0x3f;
    for (; i < width; i++)
        at[i] = ' ';
}

void draw_name(char v)
{
    char * color = voice_row(Color, v) + 1;
    for (char i = 0; i < 12; i++)
        color[i] = on[v] ? Colors[v] : VCOL_DARK_GREY;
}

void draw_screen(void)
{
    clrscr();
    for (int i = 0; i < 1000; i++)
        Color[i] = VCOL_LT_GREY;
    draw_text(Screen + 1,   "F1 F3 F5 F7  TUNE (JOYSTICK < >)", 38);
    draw_text(Screen + 41,  "G            GROUP (JOYSTICK UP/DOWN)", 38);
    draw_text(Screen + 81,  "1 2 3        VOICE OFF OR ON", 38);
    draw_text(Screen + 121, "SPACE        BACK TO BASIC", 38);
    for (char i = 0; i < 40; i++)
        Color[40 * TITLE + i] = VCOL_WHITE;
    for (char v = 0; v < VOICES; v++)
    {
        draw_text(voice_row(Screen, v) + 1, Names[v], 8);
        draw_name(v);
        for (char i = 0; i < METER; i++)
            voice_row(Color, v)[13 + i] = Colors[v];
    }
}

// The bar jumps to full length when a note starts, then shrinks.
void move_meter(char v)
{
    char * row = voice_row(Screen, v) + 13;
    for (char i = 0; i < METER; i++)
        row[i] = i < meter[v] ? 0xa0 : ' ';
    if (meter[v])
        meter[v] -= meter[v] / 8 + 1;
}

void silence(void)
{
    for (char i = 0; i < 25; i++)
        ((volatile char *)0xd400)[i] = 0;
}

unsigned frequency(const char * note)
{
    char n = Semitones[note[0] - 'A'];
    if (note[1] == '#')
        n++;
    return Octave6[n] >> ('6' - note[2]);
}

bool is_note(const char * text)
{
    return text[0] >= 'A' && text[0] <= 'G';
}

// End the old note just before a new one. With its volume times at 0 the voice goes quiet at
// once, and the SID then starts the new note on time. Otherwise it can start late.
void end_note(char v)
{
    if (!is_note(notes[v]))
        return;
    sid.voices[v].ctrl = Instruments[v].wave;
    sid.voices[v].attdec = 0;
    sid.voices[v].susrel = 0;
}

// Let the note fall to silence from the volume it has now.
void fade(char v)
{
    sid.voices[v].attdec = FADE;
    sid.voices[v].susrel = Instruments[v].susrel & 0x0f;
}

void start_note(char v)
{
    const char * text = notes[v];
    sid.voices[v].freq = frequency(text);
    sid.voices[v].attdec = Instruments[v].attdec;
    sid.voices[v].susrel = Instruments[v].susrel;
    if (text[3] == '=')
        sid.voices[v].susrel = HOLD | (Instruments[v].susrel & 0x0f);
    else if (text[3] == '>')
        fade(v);
    sid.voices[v].ctrl = Instruments[v].wave | SID_CTRL_GATE;
    meter[v] = METER;
    draw_text(voice_row(Screen, v) + 41, text, 3);
}

void start_step(char v)
{
    if (!on[v])
        return;
    if (is_note(notes[v]))
        start_note(v);
    else if (notes[v][0] == '-')
        sid.voices[v].ctrl = Instruments[v].wave;       // let go of the note
    else if (notes[v][3] == '>')
        fade(v);
}

// Start a tune in this group from the beginning.
void load_tune(char n)
{
    number = n;
    tune = Groups[group].tunes[n];
    place = 0;
    step = 0;
    speed = tune->slowest;
    wait = 2;
    width = 0x400;
    change = 32;
    draw_text(Screen + 40 * (TITLE - 1) + 1, Groups[group].name, 38);
    draw_text(Screen + 40 * TITLE + 1, tune->title, 38);
    draw_text(Screen + 40 * (TITLE + 1) + 1, tune->composer, 38);
    for (char v = 0; v < VOICES; v++)
    {
        sid.voices[v].ctrl = Instruments[v].wave;
        meter[v] = 0;
        draw_text(voice_row(Screen, v) + 41, "", 3);
    }
}

void load_group(char g)
{
    group = g;
    load_tune(0);
}

// The number after or before i in a list. The first comes after the last.
char next(char i, char count)
{
    return i + 1 < count ? i + 1 : 0;
}

char previous(char i, char count)
{
    return i > 0 ? i - 1 : count - 1;
}

const struct Bar * current_bar(void)
{
    return tune->bars + tune->order[place];
}

void next_step(void)
{
    step++;
    const char * end = current_bar()->voice[0] + 4 * step - 1;
    if (end[0] && end[1])
        return;         // the text goes on, so there are more steps in this bar

    step = 0;
    place++;
    if (place == tune->length && speed >= tune->fastest + 2)
    {
        place = 0;      // play it again, faster
        speed -= 2;
    }
}

// Call this once in every frame.
void play_tune(void)
{
    if (wait == 2 && place == tune->length)
    {
        load_tune(next(number, Groups[group].count));       // this one is over
        wait = PAUSE;
    }
    else if (wait == 2)
    {
        for (char v = 0; v < VOICES; v++)
        {
            notes[v] = current_bar()->voice[v] + 4 * step;
            end_note(v);
        }
    }
    else if (wait == 0)
    {
        for (char v = 0; v < VOICES; v++)
            start_step(v);
        wait = speed;
        next_step();
    }
    wait--;
}

void switch_voice(char v)
{
    on[v] = !on[v];
    if (!on[v])
        sid.voices[v].ctrl = Instruments[v].wave;
    draw_name(v);
}

int main(void)
{
    vic.color_border = VCOL_BLACK;
    vic.color_back = VCOL_BLACK;
    for (char v = 0; v < VOICES; v++)
        on[v] = true;
    draw_screen();
    silence();
    sid.fmodevol = 15;      // full volume, no filter
    load_group(0);

    int stick_x = 0;        // -1 is left, 1 is right
    int stick_y = 0;        // -1 is up, 1 is down

    for (;;)
    {
        vic_waitFrame();
        play_tune();

        // Slowly change the shape of the melody's wave, which makes it sound fuller.
        width += change;
        if (width <= 0x400 || width >= 0xc00)
            change = -change;
        sid.voices[0].pwm = width;

        keyb_poll();
        if (keyb_key)       // a key was just pressed
        {
            char key = keyb_key & 0x3f;     // without the bits for SHIFT and "pressed"
            if (key == KSCAN_SPACE)
                break;
            for (char t = 0; t < TUNE_KEYS && t < Groups[group].count; t++)
                if (key == TuneKeys[t])
                    load_tune(t);
            if (key == KSCAN_G)
                load_group(next(group, COUNT(Groups)));
            for (char v = 0; v < VOICES; v++)
                if (key == VoiceKeys[v])
                    switch_voice(v);
        }

        cia1.pra = 0xff;    // the keyboard and joystick 2 share this port
        joy_poll(0);        // 0 is port 2
        if (joyx[0] != stick_x)
        {
            stick_x = joyx[0];
            if (stick_x > 0)
                load_tune(next(number, Groups[group].count));
            else if (stick_x < 0)
                load_tune(previous(number, Groups[group].count));
        }
        if (joyy[0] != stick_y)
        {
            stick_y = joyy[0];
            if (stick_y > 0)
                load_group(next(group, COUNT(Groups)));
            else if (stick_y < 0)
                load_group(previous(group, COUNT(Groups)));
        }

        for (char v = 0; v < VOICES; v++)
            move_meter(v);
    }

    silence();
    vic.color_border = VCOL_LT_BLUE;
    vic.color_back = VCOL_BLUE;
    clrscr();
    while (getchx()) ;      // forget the keys that were pressed
    return 0;
}
