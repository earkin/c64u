// "Drunken Sailor", a traditional sea shanty. 4 beats in a bar, 8 steps.
// It is played 3 times, faster every time.

#ifndef FOLK2_H
#define FOLK2_H

#include "tune.h"

const struct Bar Folk2Bars[] = {
    // Bar 0, What shall we do with the
    { "A-4 ... A-4 A-4 A-4 ... A-4 A-4",        // melody
      "D-3 ... A-2 ... D-3 ... A-2 ...",        // bass
      "C-4 ... C-6 ... C-4 ... C-6 ..." },      // drums
    // Bar 1, drunken sailor / up she rises
    { "A-4 ... D-4 ... F-4 ... A-4 ...",
      "D-3 ... A-2 ... D-3 ... A-2 ...",
      "C-4 ... C-6 ... C-4 ... C-6 ..." },
    // Bar 2, what shall we do with the
    { "G-4 ... G-4 G-4 G-4 ... G-4 G-4",
      "C-3 ... G-2 ... C-3 ... G-2 ...",
      "C-4 ... C-6 ... C-4 ... C-6 ..." },
    // Bar 3, drunken sailor / up she rises
    { "G-4 ... C-4 ... E-4 ... G-4 ...",
      "C-3 ... G-2 ... C-3 ... G-2 ...",
      "C-4 ... C-6 ... C-4 ... C-6 ..." },
    // Bar 4, drunken sailor / up she rises, the third time
    { "A-4 ... B-4 ... C-5 ... D-5 ...",
      "D-3 ... A-2 ... D-3 ... A-2 ...",
      "C-4 ... C-6 ... C-4 ... C-6 ..." },
    // Bar 5, early in the
    { "C-5 ... A-4 ... G-4 ... E-4 ...",
      "C-3 ... G-2 ... C-3 ... A-2 ...",
      "C-4 ... C-6 ... C-4 ... C-6 ..." },
    // Bar 6, morning
    { "D-4 ... ... ... D-4 ... ... ...",
      "D-3 ... A-2 ... D-3 ... ... ...",
      "C-4 ... C-6 ... C-4 C-5 C-6 C-6" },

    // Bar 7, Way hay and
    { "A-4 ... ... ... A-4 ... ... A-4",
      "D-3 ... A-2 ... D-3 ... A-2 ...",
      "C-4 ... C-5 C-5 C-4 ... C-5 C-5" },
    // Bar 8, way hay and
    { "G-4 ... ... ... G-4 ... ... G-4",
      "C-3 ... G-2 ... C-3 ... G-2 ...",
      "C-4 ... C-5 C-5 C-4 ... C-5 C-5" }
};

const char Folk2Order[] = {
    0, 1, 2, 3, 0, 4, 5, 6,
    7, 1, 8, 3, 7, 4, 5, 6
};

const struct Tune Folk2 = {
    "DRUNKEN SAILOR", "TRADITIONAL SEA SHANTY",
    Folk2Bars, Folk2Order, sizeof(Folk2Order),
    9, 5
};

#endif
