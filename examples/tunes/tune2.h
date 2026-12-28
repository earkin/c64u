// "Ode to Joy" by Ludwig van Beethoven, a short arrangement. 4 beats in a bar, 8 steps.

#ifndef TUNE2_H
#define TUNE2_H

#include "tune.h"

const struct Bar Tune2Bars[] = {
    // Bar 0
    { "E-4 ... E-4 ... F-4 ... G-4 ...",        // melody
      "C-3 ... G-2 ... C-3 ... G-2 ...",        // bass
      "C-5 ... C-6 ... C-5 ... C-6 ..." },      // drums
    // Bar 1
    { "G-4 ... F-4 ... E-4 ... D-4 ...",
      "G-2 ... D-3 ... C-3 ... G-2 ...",
      "C-5 ... C-6 ... C-5 ... C-6 ..." },
    // Bar 2
    { "C-4 ... C-4 ... D-4 ... E-4 ...",
      "C-3 ... E-3 ... G-2 ... C-3 ...",
      "C-5 ... C-6 ... C-5 ... C-6 ..." },
    // Bar 3, the end of the first line
    { "E-4 ... ... D-4 D-4 ... ... ...",
      "C-3 ... ... G-2 G-2 ... D-3 ...",
      "C-5 ... C-6 ... C-5 ... C-6 C-6" },
    // Bar 4, the end of the second and last lines
    { "D-4 ... ... C-4 C-4 ... ... ...",
      "G-2 ... ... C-3 C-3 ... G-2 ...",
      "C-5 ... C-6 ... C-5 C-5 C-6 C-6" },

    // Bar 5, the third line
    { "D-4 ... D-4 ... E-4 ... C-4 ...",
      "G-2 ... G-2 ... C-3 ... C-3 ...",
      "... ... C-6 ... ... ... C-6 ..." },
    // Bar 6
    { "D-4 ... E-4 F-4 E-4 ... C-4 ...",
      "G-2 ... D-3 ... C-3 ... C-3 ...",
      "... ... C-6 ... ... ... C-6 ..." },
    // Bar 7
    { "D-4 ... E-4 F-4 E-4 ... D-4 ...",
      "G-2 ... D-3 ... E-3 ... G-2 ...",
      "... ... C-6 ... ... ... C-6 ..." },
    // Bar 8
    { "C-4 ... D-4 ... G-3 ... ... ...",
      "A-2 ... F#2 ... G-2 ... ... ...",
      "... ... C-6 ... C-5 C-5 C-6 C-6" }
};

const char Tune2Order[] = {
    0, 1, 2, 3,
    0, 1, 2, 4,
    5, 6, 7, 8,
    0, 1, 2, 4
};

const struct Tune Tune2 = {
    "ODE TO JOY", "LUDWIG VAN BEETHOVEN",
    Tune2Bars, Tune2Order, sizeof(Tune2Order),
    11, 11
};

#endif
