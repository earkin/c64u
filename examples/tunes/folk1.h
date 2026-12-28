// "Korobeiniki", a traditional Russian song, known from the game Tetris. 4 beats in a bar, 8 steps.
// It is played 3 times, faster every time.

#ifndef FOLK1_H
#define FOLK1_H

#include "tune.h"

const struct Bar Folk1Bars[] = {
    // Bar 0
    { "E-5 ... B-4 C-5 D-5 ... C-5 B-4",        // melody
      "E-2 ... B-2 ... E-2 ... B-2 ...",        // bass
      "C-4 ... C-6 ... C-4 ... C-6 ..." },      // drums
    // Bar 1
    { "A-4 ... A-4 C-5 E-5 ... D-5 C-5",
      "A-2 ... E-3 ... A-2 ... E-3 ...",
      "C-4 ... C-6 ... C-4 ... C-6 ..." },
    // Bar 2
    { "B-4 ... ... C-5 D-5 ... E-5 ...",
      "E-2 ... B-2 ... E-2 ... B-2 ...",
      "C-4 ... C-6 ... C-4 ... C-6 ..." },
    // Bar 3
    { "C-5 ... A-4 ... A-4 ... ... ...",
      "A-2 ... E-3 ... A-2 ... ... ...",
      "C-4 ... C-6 ... C-4 ... C-6 C-6" },

    // Bar 4, the higher part
    { "D-5 ... ... F-5 A-5 ... G-5 F-5",
      "D-3 ... A-2 ... D-3 ... A-2 ...",
      "C-4 ... C-6 C-6 C-4 ... C-6 C-6" },
    // Bar 5
    { "E-5 ... ... C-5 E-5 ... D-5 C-5",
      "C-3 ... G-2 ... C-3 ... G-2 ...",
      "C-4 ... C-6 C-6 C-4 ... C-6 C-6" },
    // Bar 6
    { "B-4 ... B-4 C-5 D-5 ... E-5 ...",
      "E-2 ... B-2 ... E-2 ... B-2 ...",
      "C-4 ... C-6 C-6 C-4 ... C-6 C-6" },
    // Bar 7
    { "C-5 ... A-4 ... A-4 ... ... ...",
      "A-2 ... E-3 ... A-2 ... ... ...",
      "C-4 ... C-6 ... C-4 C-5 C-6 C-6" }
};

const char Folk1Order[] = {
    0, 1, 2, 3,
    4, 5, 6, 7
};

const struct Tune Folk1 = {
    "KOROBEINIKI", "TRADITIONAL, RUSSIA",
    Folk1Bars, Folk1Order, sizeof(Folk1Order),
    9, 5
};

#endif
