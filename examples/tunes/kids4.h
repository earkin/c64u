// "Row, Row, Row Your Boat", a traditional children's song. 2 beats in a bar, 6 steps.
// It is a round: the bass sings the same song as the melody, but starts 2 bars later.
// It is played 2 times, faster the second time.

#ifndef KIDS4_H
#define KIDS4_H

#include "tune.h"

const struct Bar Kids4Bars[] = {
    // Bar 0, Row, row / the bass is at: life is but a
    { "C-4 ... ... C-4 ... ...",        // melody
      "G-3 ... F-3 E-3 ... D-3",        // bass
      "C-4 ... C-6 C-4 ... C-6" },      // drums
    // Bar 1, row your boat / dream
    { "C-4 ... D-4 E-4 ... ...",
      "C-3 ... ... ... ... ...",
      "C-4 ... C-6 C-4 ... C-6" },
    // Bar 2, gently down the / Row, row
    { "E-4 ... D-4 E-4 ... F-4",
      "C-3 ... ... C-3 ... ...",
      "C-4 ... C-6 C-4 ... C-6" },
    // Bar 3, stream / row your boat
    { "G-4 ... ... ... ... ...",
      "C-3 ... D-3 E-3 ... ...",
      "C-4 ... C-6 C-4 ... C-6" },
    // Bar 4, merrily, merrily / gently down the
    { "C-5 C-5 C-5 G-4 G-4 G-4",
      "E-3 ... D-3 E-3 ... F-3",
      "C-4 C-6 C-6 C-4 C-6 C-6" },
    // Bar 5, merrily, merrily / stream
    { "E-4 E-4 E-4 C-4 C-4 C-4",
      "G-3 ... ... ... ... ...",
      "C-4 C-6 C-6 C-4 C-6 C-6" },
    // Bar 6, life is but a / merrily, merrily
    { "G-4 ... F-4 E-4 ... D-4",
      "C-4 C-4 C-4 G-3 G-3 G-3",
      "C-4 ... C-6 C-4 ... C-6" },
    // Bar 7, dream / merrily, merrily
    { "C-4 ... ... ... ... ...",
      "E-3 E-3 E-3 C-3 C-3 C-3",
      "C-4 ... C-6 C-4 ... C-6" },

    // Bars 8 and 9, the start: the same as 0 and 1, before the bass comes in
    { "C-4 ... ... C-4 ... ...",
      "... ... ... ... ... ...",
      "C-4 ... C-6 C-4 ... C-6" },
    { "C-4 ... D-4 E-4 ... ...",
      "... ... ... ... ... ...",
      "C-4 ... C-6 C-4 ... C-6" },

    // Bars 10 and 11, the end: the bass sings the last two bars alone
    { "--- ... ... ... ... ...",
      "G-3 ... F-3 E-3 ... D-3",
      "C-4 ... C-6 C-4 ... C-6" },
    { "... ... ... ... ... ...",
      "C-3 ... ... ... ... ...",
      "C-4 ... ... ... ... ..." }
};

const char Kids4Order[] = {
    8, 9, 2, 3, 4, 5, 6, 7,
    0, 1, 2, 3, 4, 5, 6, 7,
    10, 11
};

const struct Tune Kids4 = {
    "ROW, ROW, ROW YOUR BOAT", "TRADITIONAL",
    Kids4Bars, Kids4Order, sizeof(Kids4Order),
    9, 7
};

#endif
