// "In the Hall of the Mountain King" by Edvard Grieg, a short arrangement.
// 4 beats in a bar, 8 steps. It is played 4 times, faster every time.

#ifndef TUNE1_H
#define TUNE1_H

#include "tune.h"

const struct Bar Tune1Bars[] = {
    // Bar 0
    { "B-3 C#4 D-4 E-4 F#4 D-4 F#4 ...",        // melody
      "B-2 ... F#2 ... B-2 ... F#2 ...",        // bass
      "... ... C-6 ... ... ... C-6 ..." },      // drums
    // Bar 1
    { "F-4 C#4 F-4 ... E-4 C-4 E-4 ...",
      "C#3 ... C#3 ... C-3 ... C-3 ...",
      "... ... C-6 ... ... ... C-6 ..." },
    // Bar 2
    { "B-3 C#4 D-4 E-4 F#4 D-4 F#4 B-4",
      "B-2 ... F#2 ... B-2 ... F#2 ...",
      "... ... C-6 ... ... ... C-6 ..." },
    // Bar 3
    { "A-4 F#4 D-4 F#4 A-4 ... ... ...",
      "D-3 ... A-2 ... D-3 ... A-2 ...",
      "... ... C-6 ... C-5 C-5 C-6 C-6" },

    // Bar 4, the higher part
    { "F#4 G#4 A#4 B-4 C#5 A#4 C#5 ...",
      "F#2 ... C#3 ... F#2 ... C#3 ...",
      "C-5 ... C-6 ... C-5 ... C-6 ..." },
    // Bar 5
    { "D-5 A#4 D-5 ... C#5 A#4 C#5 ...",
      "D-3 ... A#2 ... C#3 ... F#2 ...",
      "C-5 ... C-6 ... C-5 ... C-6 ..." },
    // Bar 6
    { "D-5 A#4 D-5 ... C#5 ... ... ...",
      "D-3 ... A#2 ... F#2 ... F#2 ...",
      "C-5 ... C-6 ... C-5 C-5 C-6 C-6" }
};

const char Tune1Order[] = {
    0, 1, 2, 3,
    4, 5, 4, 6,
    0, 1, 2, 3
};

const struct Tune Tune1 = {
    "IN THE HALL OF THE MOUNTAIN KING", "EDVARD GRIEG",
    Tune1Bars, Tune1Order, sizeof(Tune1Order),
    11, 5
};

#endif
