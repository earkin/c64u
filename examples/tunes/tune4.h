// "Can-Can" (Galop infernal) by Jacques Offenbach, a short arrangement. 4 beats in a bar, 8 steps.
// It is played 3 times, faster every time.

#ifndef TUNE4_H
#define TUNE4_H

#include "tune.h"

const struct Bar Tune4Bars[] = {
    // Bar 0
    { "G-4 ... ... ... A-4 C-5 B-4 A-4",        // melody
      "G-2 ... D-3 ... D-3 ... A-2 ...",        // bass
      "C-4 ... C-6 ... C-4 ... C-6 ..." },      // drums
    // Bar 1
    { "D-5 ... D-5 ... D-5 E-5 B-4 C-5",
      "G-2 ... D-3 ... G-2 ... D-3 ...",
      "C-4 ... C-6 ... C-4 ... C-6 ..." },
    // Bar 2
    { "A-4 ... A-4 ... A-4 C-5 B-4 A-4",
      "D-3 ... A-2 ... D-3 ... A-2 ...",
      "C-4 ... C-6 ... C-4 ... C-6 ..." },
    // Bar 3, the end of the first line
    { "G-4 G-5 F#5 E-5 D-5 C-5 B-4 A-4",
      "G-2 ... B-2 ... D-3 ... F#2 ...",
      "C-4 ... C-6 ... C-4 ... C-6 C-6" },
    // Bar 4, the end of the second line
    { "G-4 D-5 A-4 B-4 G-4 ... ... ...",
      "G-2 ... D-3 ... G-2 ... ... ...",
      "C-4 ... C-6 ... C-4 C-5 C-6 C-6" }
};

const char Tune4Order[] = {
    0, 1, 2, 3,
    0, 1, 2, 4
};

const struct Tune Tune4 = {
    "CAN-CAN", "JACQUES OFFENBACH",
    Tune4Bars, Tune4Order, sizeof(Tune4Order),
    9, 5
};

#endif
