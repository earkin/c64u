// "Fur Elise" by Ludwig van Beethoven, a short arrangement. 3 beats in a bar, 6 steps.
// It is a piano piece, so every note fades away (>) and there are no drums.

#ifndef TUNE3_H
#define TUNE3_H

#include "tune.h"

const struct Bar Tune3Bars[] = {
    // Bar 0, only the two notes that lead into the tune
    { "... ... ... ... E-5>D#5>",       // melody
      "... ... ... ... ... ...",        // bass
      "... ... ... ... ... ..." },      // drums
    // Bar 1
    { "E-5>D#5>E-5>B-4>D-5>C-5>",
      "... ... ... ... ... ...",
      "... ... ... ... ... ..." },
    // Bar 2
    { "A-4>... --- C-4>E-4>A-4>",
      "A-2>E-3>A-3>... ... ...",
      "... ... ... ... ... ..." },
    // Bar 3
    { "B-4>... --- E-4>G#4>B-4>",
      "E-2>E-3>G#3>... ... ...",
      "... ... ... ... ... ..." },
    // Bar 4
    { "C-5>... --- E-4>E-5>D#5>",
      "A-2>E-3>A-3>... ... ...",
      "... ... ... ... ... ..." },
    // Bar 5
    { "B-4>... --- E-4>C-5>B-4>",
      "E-2>E-3>G#3>... ... ...",
      "... ... ... ... ... ..." },
    // Bar 6, an ending that goes back to bar 1
    { "A-4>... ... ... E-5>D#5>",
      "A-2>E-3>A-3>... ... ...",
      "... ... ... ... ... ..." },
    // Bar 7, an ending that goes on to bar 8
    { "A-4>... --- B-4>C-5>D-5>",
      "A-2>E-3>A-3>... ... ...",
      "... ... ... ... ... ..." },

    // Bar 8, the middle part
    { "E-5>... ... G-4>F-5>E-5>",
      "C-3>G-3>C-4>... ... ...",
      "... ... ... ... ... ..." },
    // Bar 9
    { "D-5>... ... F-4>E-5>D-5>",
      "G-2>G-3>B-3>... ... ...",
      "... ... ... ... ... ..." },
    // Bar 10
    { "C-5>... ... E-4>D-5>C-5>",
      "A-2>E-3>A-3>... ... ...",
      "... ... ... ... ... ..." },
    // Bar 11
    { "B-4>... --- E-4>E-5>D#5>",
      "E-2>E-3>G#3>... ... ...",
      "... ... ... ... ... ..." },

    // Bar 12, the last one
    { "A-4>... ... ... ... ...",
      "A-2>E-3>A-3>... ... ...",
      "... ... ... ... ... ..." }
};

const char Tune3Order[] = {
    0,
    1, 2, 3, 4, 1, 2, 5, 6,
    1, 2, 3, 4, 1, 2, 5, 7,
    8, 9, 10, 11,
    1, 2, 3, 4, 1, 2, 5, 12
};

const struct Tune Tune3 = {
    "FUR ELISE", "LUDWIG VAN BEETHOVEN",
    Tune3Bars, Tune3Order, sizeof(Tune3Order),
    11, 11
};

#endif
