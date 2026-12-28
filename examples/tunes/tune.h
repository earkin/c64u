// How a tune is written, for the player in sound.c. See for example tune1.h, kids1.h or folk1.h.

#ifndef TUNE_H
#define TUNE_H

#define VOICES  3       // melody, bass and drums

// One bar of music, with one line of text for each voice. Every step is a note, dots or
// dashes, with a space in between:
//
//   C#4    C sharp in octave 4. Without a sharp it is C-4. Use octaves 1 to 6.
//   ...    no new note, the last one goes on for another step
//   ---    stop the last note, for a silence until the next one
//
// A note sounds the way its instrument does, see sound.c. To change that for one note, put a
// mark in the place of the space after it:
//
//   C#4=   hold it at a steady volume, like on an organ
//   C#4>   let it fade away slowly, like on a piano
//   ...>   let the note that is playing fade away from here
//
// A bar can have any number of steps, but it must be the same for all three voices. For the
// drums, a higher note is a sharper sound.
struct Bar
{
    const char * voice[VOICES];
};

struct Tune
{
    const char * title;         // in upper case, up to 38 characters
    const char * composer;
    const struct Bar * bars;    // the bars, each written down once
    const char * order;         // which bars to play, one after the other
    char length;                // how many bars that is
    char slowest;               // frames for each step, 3 or more. Lower is faster.
    char fastest;               // the tune is played again, 2 frames faster, until it gets here
};

#endif
