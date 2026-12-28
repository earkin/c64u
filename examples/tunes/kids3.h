// "This Old Man", a traditional children's song. 4 beats in a bar, 8 steps.
// It is played 3 times, faster every time.

#ifndef KIDS3_H
#define KIDS3_H

#include "tune.h"

const struct Bar Kids3Bars[] = {
    // Bar 0, This old man / he played one
    { "G-4 ... E-4 ... G-4 ... ... ...",        // melody
      "C-3 ... G-2 ... C-3 ... G-2 ...",        // bass
      "C-4 ... C-6 ... C-4 ... C-6 ..." },      // drums
    // Bar 1, he played knick-knack
    { "A-4 ... G-4 ... F-4 ... E-4 ...",
      "F-2 ... C-3 ... F-2 ... C-3 ...",
      "C-4 ... C-6 ... C-4 ... C-6 ..." },
    // Bar 2, on my thumb, with a
    { "D-4 ... E-4 ... F-4 ... E-4 F-4",
      "G-2 ... C-3 ... G-2 ... G-2 ...",
      "C-4 ... C-6 ... C-4 ... C-6 C-6" },
    // Bar 3, knick-knack paddy-whack
    { "G-4 ... C-4 ... C-4 C-4 C-4 ...",
      "C-3 ... G-2 ... C-3 ... G-2 ...",
      "C-6 ... C-6 ... C-5 C-5 C-4 ..." },
    // Bar 4, give a dog a bone
    { "C-4 D-4 E-4 F-4 G-4 ... ... ...",
      "C-3 ... G-2 ... C-3 ... G-2 ...",
      "C-4 ... C-6 ... C-4 ... C-6 C-6" },
    // Bar 5, this old man came
    { "G-4 ... D-4 ... D-4 ... F-4 ...",
      "G-2 ... D-3 ... G-2 ... D-3 ...",
      "C-4 ... C-6 ... C-4 ... C-6 ..." },
    // Bar 6, rolling home
    { "E-4 ... D-4 ... C-4 ... ... ...",
      "C-3 ... G-2 ... C-3 ... ... ...",
      "C-4 ... C-6 ... C-4 C-5 C-6 C-6" }
};

const char Kids3Order[] = {
    0, 0, 1, 2,
    3, 4, 5, 6
};

const struct Tune Kids3 = {
    "THIS OLD MAN", "TRADITIONAL",
    Kids3Bars, Kids3Order, sizeof(Kids3Order),
    9, 5
};

#endif
