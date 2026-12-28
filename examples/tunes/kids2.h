// "Pop Goes the Weasel", a traditional children's song. 2 beats in a bar, 6 steps.
// It is played 4 times, faster every time.

#ifndef KIDS2_H
#define KIDS2_H

#include "tune.h"

const struct Bar Kids2Bars[] = {
    // Bar 0, All around the
    { "C-4 ... C-4 D-4 ... D-4",        // melody
      "C-3 ... G-3 G-2 ... D-3",        // bass
      "C-4 ... C-6 C-4 ... C-6" },      // drums
    // Bar 1, mulberry bush, the
    { "E-4 G-4 E-4 C-4 ... G-3",
      "C-3 ... G-3 C-3 ... G-2",
      "C-4 ... C-6 C-4 ... C-6" },
    // Bar 2, weasel, the
    { "E-4 ... ... C-4 ... G-3",
      "C-3 ... G-3 C-3 ... G-2",
      "C-4 ... C-6 C-4 ... C-6" },
    // Bar 3, all in good fun
    { "E-4 G-4 E-4 C-4 ... ...",
      "C-3 ... G-3 C-3 ... ...",
      "C-4 ... C-6 C-4 ... ..." },
    // Bar 4, POP! goes the
    { "A-4 ... ... D-4 ... F-4",
      "F-2 ... C-3 G-2 ... D-3",
      "C-6 C-5 C-4 C-4 ... C-6" },
    // Bar 5, weasel
    { "E-4 ... ... C-4 ... ...",
      "C-3 ... G-2 C-3 ... ...",
      "C-4 ... C-6 C-4 ... ..." }
};

const char Kids2Order[] = {
    0, 1,
    0, 2,
    0, 3,
    4, 5
};

const struct Tune Kids2 = {
    "POP GOES THE WEASEL", "TRADITIONAL",
    Kids2Bars, Kids2Order, sizeof(Kids2Order),
    11, 5
};

#endif
