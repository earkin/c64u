// "Old MacDonald Had a Farm", a traditional children's song. 4 beats in a bar, 8 steps.
// It is played 2 times, faster the second time.

#ifndef KIDS1_H
#define KIDS1_H

#include "tune.h"

const struct Bar Kids1Bars[] = {
    // Bar 0, Old MacDonald
    { "G-4 ... G-4 ... G-4 ... D-4 ...",        // melody
      "G-2 ... D-3 ... G-2 ... D-3 ...",        // bass
      "C-4 ... C-6 ... C-4 ... C-6 ..." },      // drums
    // Bar 1, had a farm
    { "E-4 ... E-4 ... D-4 ... ... ...",
      "C-3 ... G-2 ... G-2 ... D-3 ...",
      "C-4 ... C-6 ... C-4 ... C-6 ..." },
    // Bar 2, E-I-E-I
    { "B-4 ... B-4 ... A-4 ... A-4 ...",
      "G-2 ... D-3 ... D-3 ... A-2 ...",
      "C-4 ... C-6 ... C-4 ... C-6 ..." },
    // Bar 3, O! And
    { "G-4 ... ... ... ... ... D-4 ...",
      "G-2 ... D-3 ... G-2 ... D-3 ...",
      "C-4 ... C-6 ... C-4 ... C-6 C-6" },
    // Bar 4, O! With a
    { "G-4 ... ... ... ... ... D-4 D-4",
      "G-2 ... D-3 ... G-2 ... D-3 ...",
      "C-4 ... C-6 ... C-4 C-5 C-6 C-6" },

    // Bar 5, moo moo here, and a
    { "G-4 ... G-4 ... G-4 ... D-4 D-4",
      "G-2 ... D-3 ... G-2 ... D-3 ...",
      "C-5 ... C-5 ... C-4 ... C-6 ..." },
    // Bar 6, moo moo there
    { "G-4 ... G-4 ... G-4 ... ... ...",
      "G-2 ... D-3 ... G-2 ... D-3 ...",
      "C-5 ... C-5 ... C-4 ... C-6 ..." },
    // Bar 7, here a moo, there a moo
    { "G-4 G-4 G-4 ... G-4 G-4 G-4 ...",
      "G-2 ... ... ... G-2 ... ... ...",
      "C-4 ... C-5 C-5 C-4 ... C-5 C-5" },
    // Bar 8, everywhere a moo moo
    { "G-4 G-4 G-4 G-4 G-4 ... G-4 ...",
      "G-2 ... D-3 ... G-2 ... D-3 ...",
      "C-4 ... C-5 ... C-4 C-5 C-6 C-6" },

    // Bar 9, the last O!
    { "G-4 ... ... ... ... ... ... ...",
      "G-2 ... D-3 ... G-2 ... ... ...",
      "C-4 ... C-6 C-6 C-4 ... ... ..." }
};

const char Kids1Order[] = {
    0, 1, 2, 3,
    0, 1, 2, 4,
    5, 6, 7, 8,
    0, 1, 2, 9
};

const struct Tune Kids1 = {
    "OLD MACDONALD HAD A FARM", "TRADITIONAL",
    Kids1Bars, Kids1Order, sizeof(Kids1Order),
    9, 7
};

#endif
