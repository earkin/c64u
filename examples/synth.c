// A synthesizer for the SID sound chip. It plays "Three Voices, One Band", an original tune in the
// style of C64 game music, with tricks that make three voices sound like many more: chords played
// as very fast notes, drums and bass that share a voice, slides, vibrato and a moving filter.
//
//   1 2 3    turn a voice off or on
//   SPACE    go back to BASIC
//
// The music is in synth/song.h. For a simpler start, see sound.c.
//
// The sound comes from the C64U itself. The viewer on the PC only shows the picture.
//
// Build it and run it on the C64U:  make run P=synth

#include <c64/keyboard.h>
#include <c64/sid.h>
#include <c64/vic.h>
#include <conio.h>

#define VOICES  3
#define STEPS   16      // steps in a bar
#define SPEED   6       // frames in a step: 125 beats a minute on a PAL machine
#define METER   26      // length of the moving bars on the screen

// For notes that are held or fade away, see synth/song.h
#define HOLD    0xc0            // the lowest volume of a held note (0x00 to 0xf0)
#define FADE    SID_DKY_2400    // how long a note takes to fade away: 2.4 seconds

char * const Screen = (char *)0x0400;
char * const Color  = (char *)0xd800;

// How a note sounds
struct Sound
{
    char wave;
    char attdec, susrel;    // how the volume changes: attack and decay, sustain and release
    unsigned width;         // shape of a pulse wave at the start, 0x800 is a square
    char sweep;             // and how much it changes in every frame
    char vibrato;           // frames before the note starts to waver
};

enum SoundNames { LEAD, BRIGHT, SOFT, PLUCK, STAB, PAD, BASS };

const struct Sound Sounds[] = {
    { SID_CTRL_RECT, SID_ATK_8  | SID_DKY_750, 0x80 | SID_DKY_168, 0x600, 24, 24 },     // LEAD
    { SID_CTRL_RECT, SID_ATK_2  | SID_DKY_750, 0xa0 | SID_DKY_168, 0x280, 12, 24 },     // BRIGHT
    { SID_CTRL_TRI,  SID_ATK_38 | SID_DKY_300, 0xf0 | SID_DKY_240, 0x800,  0, 24 },     // SOFT
    { SID_CTRL_RECT, SID_ATK_2  | SID_DKY_300, 0x40 | SID_DKY_114, 0x300,  8, 24 },     // PLUCK
    { SID_CTRL_RECT, SID_ATK_2  | SID_DKY_240, 0x20 | SID_DKY_114, 0x800, 40,  0 },     // STAB
    { SID_CTRL_RECT, SID_ATK_56 | SID_DKY_750, 0x50 | SID_DKY_240, 0x400, 30,  0 },     // PAD
    { SID_CTRL_SAW,  SID_ATK_2  | SID_DKY_750, 0x60 | SID_DKY_48,  0x800, 16, 99 }      // BASS
};

#include "synth/song.h"

// A drum is a very short sound with a new wave and pitch in every frame. The last one goes on.
#define DRUM_FRAMES 8

struct Drum
{
    char attdec;
    char wave[DRUM_FRAMES];
    char pitch[DRUM_FRAMES];    // the high byte of the frequency number
};

const struct Drum Kick = {      // a click, then a tone that falls quickly
    SID_ATK_2 | SID_DKY_300,
    { 0x81, 0x41, 0x41, 0x41, 0x11, 0x11, 0x11, 0x10 },
    { 0x30, 0x14, 0x0e, 0x0a, 0x07, 0x05, 0x03, 0x02 }
};
const struct Drum Snare = {     // a short tone, then noise
    SID_ATK_2 | SID_DKY_240,
    { 0x41, 0x41, 0x81, 0x81, 0x81, 0x81, 0x81, 0x80 },
    { 0x1c, 0x12, 0x60, 0x50, 0x48, 0x40, 0x38, 0x30 }
};
const struct Drum Hat = {       // only a little high noise
    SID_ATK_2 | SID_DKY_48,
    { 0x81, 0x81, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80 },
    { 0xf0, 0xd0, 0xd0, 0xd0, 0xd0, 0xd0, 0xd0, 0xd0 }
};

// The letter of each kind of chord, and its three notes in semitones above the first
#define CHORDS      5
#define NO_CHORD    0xff
const char ChordLetters[CHORDS] = { 'm', 'M', '7', 's', 'o' };
const char ChordNotes[CHORDS][3] = {
    { 0, 3, 7 }, { 0, 4, 7 }, { 0, 4, 10 }, { 0, 5, 7 }, { 0, 3, 6 }
};

// SID frequency numbers for octave 6, from C to B, on a PAL machine. One octave down is half.
const unsigned Octave6[12] = {
    17820, 18880, 20003, 21192, 22452, 23787, 25202, 26700, 28288, 29970, 31752, 33640
};
const char Semitones[7] = { 9, 11, 0, 2, 4, 5, 7 };     // place of A B C D E F G in that list
unsigned pitches[84];           // the frequency numbers of all notes from C-0 to B-6

const signed char Waver[8] = { 0, 1, 2, 1, 0, -1, -2, -1 };     // the movement of the vibrato

struct Player
{
    const struct Sound * sound;
    const struct Drum * drum;
    bool drumming;              // true when it plays a drum, false for a note
    char note;                  // its place in pitches
    char chord;                 // its place in ChordNotes, or NO_CHORD
    char turn;                  // which of the three chord notes is next
    char time;                  // frames since the note started
    unsigned pitch;             // frequency number now, on its way to the note during a slide
    unsigned width;
    int sweep;
    bool playing;               // false when the note has been stopped
    bool on;                    // false when the voice is turned off with a key
    char meter;
};

struct Player voices[VOICES];
const char * texts[VOICES];     // the next step of each voice

char section, bar, step;        // where we are in the song
char wait;                      // frames until the next step
char cutoff;                    // the filter lets through what is below this

const char * const Names[VOICES] = { "1 LEAD", "2 CHORDS", "3 BASS/DRUM" };
const char Colors[VOICES] = { VCOL_YELLOW, VCOL_LT_GREEN, VCOL_LT_RED };
const char VoiceKeys[VOICES] = { KSCAN_1, KSCAN_2, KSCAN_3 };

char * voice_row(char * area, char v)
{
    return area + 40 * (9 + 4 * v);
}

// Fills the rest of the width with spaces.
void draw_text(char * at, const char * text, char width)
{
    char i = 0;
    for (; i < width && text[i]; i++)
        at[i] = text[i] >= 'a' ? text[i] & 0x1f : text[i];
    for (; i < width; i++)
        at[i] = ' ';
}

void draw_name(char v)
{
    char * color = voice_row(Color, v) + 1;
    for (char i = 0; i < 12; i++)
        color[i] = voices[v].on ? Colors[v] : VCOL_DARK_GREY;
}

void draw_screen(void)
{
    clrscr();
    for (int i = 0; i < 1000; i++)
        Color[i] = VCOL_LT_GREY;
    draw_text(Screen + 1,   "1 2 3    VOICE OFF OR ON", 38);
    draw_text(Screen + 41,  "SPACE    BACK TO BASIC", 38);
    draw_text(Screen + 161, "THREE VOICES, ONE BAND", 38);
    for (char i = 0; i < 40; i++)
        Color[200 + i] = VCOL_WHITE;
    for (char v = 0; v < VOICES; v++)
    {
        draw_text(voice_row(Screen, v) + 1, Names[v], 12);
        draw_name(v);
        for (char i = 0; i < METER; i++)
            voice_row(Color, v)[13 + i] = Colors[v];
    }
}

// The bar jumps to full length when a note starts, then shrinks.
void move_meter(char v)
{
    char * row = voice_row(Screen, v) + 13;
    char length = voices[v].meter;
    for (char i = 0; i < METER; i++)
        row[i] = i < length ? 0xa0 : ' ';
    if (length)
        voices[v].meter = length - (length / 8 + 1);
}

void silence(void)
{
    for (char i = 0; i < 25; i++)
        ((volatile char *)0xd400)[i] = 0;
}

// Is this step a new note, chord or drum? A slide is not, because the old note goes on.
bool starts_new(const char * text)
{
    return text[0] >= 'A' && text[0] <= 'Z';
}

void read_step(char v)
{
    texts[v] = Bars[Song[section].first + bar].voice[v] + 4 * step;
    if (!starts_new(texts[v]))
        return;

    // Stop the old note just before the new one. Without volume times it goes quiet at once, and
    // the SID then starts the new note on time.
    voices[v].playing = false;
    sid.voices[v].attdec = 0;
    sid.voices[v].susrel = 0;
}

// Let the note fall to silence from the volume it has now.
void fade(char v)
{
    sid.voices[v].attdec = FADE;
    sid.voices[v].susrel = voices[v].sound->susrel & 0x0f;
}

void start_drum(char v, const struct Drum * drum)
{
    voices[v].drum = drum;
    voices[v].drumming = true;
    sid.voices[v].attdec = drum->attdec;
    sid.voices[v].susrel = 0;
}

void start_note(char v, const char * text)
{
    struct Player * p = voices + v;
    char n = 12 * (text[2] - '0') + Semitones[(text[0] & 0x1f) - 1] + Song[section].higher;
    p->chord = NO_CHORD;
    if (text[1] == '#')
        n++;
    else if (text[1] != '-')
    {
        for (char i = 0; i < CHORDS; i++)
            if (text[1] == ChordLetters[i])
                p->chord = i;
    }
    p->note = n;
    if (!starts_new(text))
    {
        if (text[3] == '>')
            fade(v);
        return;         // play_note slides to it
    }

    char name = BASS;
    if (v == 0)
        name = Song[section].lead;
    else if (v == 1)
        name = Song[section].chords;
    const struct Sound * sound = Sounds + name;
    if (p->sound != sound)
    {
        p->sound = sound;
        p->width = sound->width;
        p->sweep = sound->sweep;
    }
    p->drumming = false;
    p->pitch = pitches[n];

    sid.voices[v].attdec = sound->attdec;
    sid.voices[v].susrel = sound->susrel;
    if (text[3] == '=' && sound->susrel < HOLD)
        sid.voices[v].susrel = HOLD | (sound->susrel & 0x0f);
    else if (text[3] == '>')
        fade(v);

    if (v == 2 && !Song[section].sweep)
        cutoff = 0xa0;          // open the filter for the start of each bass note
}

void start_step(char v)
{
    struct Player * p = voices + v;
    const char * text = texts[v];
    if (text[0] == '.')
    {
        if (text[3] == '>' && !p->drumming)
            fade(v);
        return;
    }
    if (text[0] == '-')
    {
        p->playing = false;
        return;
    }

    p->time = 0;
    if (text[0] == 'K')
        start_drum(v, &Kick);
    else if (text[0] == 'S')
        start_drum(v, &Snare);
    else if (text[0] == 'H')
        start_drum(v, &Hat);
    else
        start_note(v, text);
    if (starts_new(text))
    {
        p->playing = true;
        p->turn = 0;
    }
    if (p->on)
        p->meter = METER;
    draw_text(voice_row(Screen, v) + 41, text, 3);
}

// The frequency number of a note in this frame, with its slide and vibrato
unsigned play_note(struct Player * p)
{
    unsigned goal = pitches[p->note];
    // A slide goes half of the way in every frame. A slower one would sound out of tune.
    if (p->pitch < goal)
        p->pitch += (goal - p->pitch) / 2 + 1;
    else if (p->pitch > goal)
        p->pitch -= (p->pitch - goal) / 2 + 1;
    else if (p->time >= p->sound->vibrato)
    {
        int size = (pitches[p->note + 1] - goal) >> 4;      // a 16th of a semitone
        return goal + size * Waver[(p->time - p->sound->vibrato) & 7];
    }
    return p->pitch;
}

// Send everything about a voice to the SID, once in every frame.
void play_voice(char v)
{
    struct Player * p = voices + v;
    char wave;
    unsigned pitch;
    if (p->drumming)
    {
        char i = p->time < DRUM_FRAMES ? p->time : DRUM_FRAMES - 1;
        wave = p->drum->wave[i];
        pitch = p->drum->pitch[i] << 8;
    }
    else
    {
        wave = p->sound->wave | SID_CTRL_GATE;
        if (p->chord == NO_CHORD)
            pitch = play_note(p);
        else
        {
            // One note of the chord in each frame, so fast that you hear all three together
            pitch = pitches[p->note + ChordNotes[p->chord][p->turn]];
            p->turn = p->turn == 2 ? 0 : p->turn + 1;
        }
    }
    if (!p->playing || !p->on)
        wave &= ~SID_CTRL_GATE;

    p->width += p->sweep;
    if (p->width < 0x200 || p->width > 0xe00)
    {
        p->sweep = -p->sweep;
        p->width += p->sweep;
    }

    sid.voices[v].freq = pitch;
    sid.voices[v].pwm = p->width;
    sid.voices[v].ctrl = wave;
    if (p->time < 255)
        p->time++;
}

// The SID has one filter. It takes away the high part of the voices that go through it.
void play_filter(void)
{
    char through;
    if (Song[section].sweep)
    {
        through = SID_FILTER_2;
        if (cutoff < 0xd0 && (wait & 1))
            cutoff++;
    }
    else
    {
        through = voices[2].drumming ? 0 : SID_FILTER_3;        // the bass, but not the drums
        if (cutoff > 0x28)
            cutoff -= (cutoff - 0x28) / 8 + 1;
    }
    sid.ffreq = cutoff << 8;
    sid.resfilt = 0xa0 | through;       // the first digit makes the sounds near the cutoff louder
}

void start_section(char s)
{
    section = s;
    draw_text(Screen + 201, Song[s].name, 38);
    if (Song[s].sweep)
        cutoff = 0x10;
}

void next_step(void)
{
    step++;
    if (step < STEPS)
        return;
    step = 0;
    bar++;
    if (bar < Song[section].count)
        return;
    bar = 0;
    start_section(section + 1 < SECTIONS ? section + 1 : 0);
}

// Call this once in every frame.
void play_song(void)
{
    if (wait == 2)
    {
        for (char v = 0; v < VOICES; v++)
            read_step(v);
    }
    else if (wait == 0)
    {
        for (char v = 0; v < VOICES; v++)
            start_step(v);
        next_step();
        wait = SPEED;
    }
    wait--;
    for (char v = 0; v < VOICES; v++)
        play_voice(v);
    play_filter();
}

int main(void)
{
    vic.color_border = VCOL_BLACK;
    vic.color_back = VCOL_BLACK;

    for (char n = 0; n < 84; n++)
        pitches[n] = Octave6[n % 12] >> (6 - n / 12);
    for (char v = 0; v < VOICES; v++)
    {
        voices[v].sound = Sounds + BASS;
        voices[v].drumming = false;
        voices[v].note = 0;
        voices[v].chord = NO_CHORD;
        voices[v].pitch = 0;
        voices[v].width = 0x800;
        voices[v].sweep = 0;
        voices[v].playing = false;
        voices[v].on = true;
        voices[v].meter = 0;
    }

    vic.memptr = 0x17;      // the characters with small letters, to tell Am3 from AM3
    draw_screen();
    silence();
    sid.fmodevol = SID_FMODE_LP | 15;       // low-pass filter, full volume
    bar = 0;
    step = 0;
    wait = 2;
    start_section(0);

    for (;;)
    {
        vic_waitFrame();
        play_song();

        keyb_poll();
        if (keyb_key)       // a key was just pressed
        {
            char key = keyb_key & 0x3f;     // without the bits for SHIFT and "pressed"
            if (key == KSCAN_SPACE)
                break;
            for (char v = 0; v < VOICES; v++)
                if (key == VoiceKeys[v])
                {
                    voices[v].on = !voices[v].on;
                    draw_name(v);
                }
        }

        for (char v = 0; v < VOICES; v++)
            move_meter(v);
    }

    silence();
    vic.color_border = VCOL_LT_BLUE;
    vic.color_back = VCOL_BLUE;
    vic.memptr = 0x15;      // back to capitals and graphics
    clrscr();
    while (getchx()) ;      // forget the keys that were pressed
    return 0;
}
