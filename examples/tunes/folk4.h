// "Auld Lang Syne", a traditional Scottish song for the New Year. 4 beats in a bar, 8 steps.

#ifndef FOLK4_H
#define FOLK4_H

#include "tune.h"

const struct Bar Folk4Bars[] = {
    // Bar 0, Should
    { "... ... ... ... ... ... C-4 ...",        // melody
      "... ... ... ... ... ... ... ...",        // bass
      "... ... ... ... ... ... ... ..." },      // drums
    // Bar 1, auld acquaintance
    { "F-4 ... ... F-4 F-4 ... A-4 ...",
      "F-2 ... C-3 ... F-2 ... C-3 ...",
      "C-4 ... ... ... C-6 ... ... ..." },
    // Bar 2, be forgot, and
    { "G-4 ... ... F-4 G-4 ... A-4 ...",
      "C-3 ... G-2 ... C-3 ... G-2 ...",
      "C-4 ... ... ... C-6 ... ... ..." },
    // Bar 3, never brought to
    { "F-4 ... ... F-4 A-4 ... C-5 ...",
      "F-2 ... C-3 ... F-2 ... C-3 ...",
      "C-4 ... ... ... C-6 ... ... ..." },
    // Bar 4, mind? Should
    { "D-5 ... ... ... ... ... D-5 ...",
      "A#2 ... F-2 ... A#2 ... F-2 ...",
      "C-4 ... ... ... C-6 ... C-6 ..." },
    // Bar 5, auld acquaintance / auld lang syne, my
    { "C-5 ... ... A-4 A-4 ... F-4 ...",
      "F-2 ... C-3 ... F-2 ... C-3 ...",
      "C-4 ... ... ... C-6 ... ... ..." },
    // Bar 6, days of auld lang
    { "F-4 ... ... D-4 D-4 ... C-4 ...",
      "A#2 ... ... ... C-3 ... ... ...",
      "C-4 ... ... ... C-6 ... ... ..." },
    // Bar 7, syne? For
    { "F-4 ... ... ... ... ... D-5 ...",
      "F-2 ... C-3 ... F-2 ... C-3 ...",
      "C-4 ... ... ... C-6 ... C-6 ..." },

    // Bar 8, dear, for
    { "G-4 ... ... F-4 G-4 ... D-5 ...",
      "C-3 ... G-2 ... C-3 ... G-2 ...",
      "C-4 ... ... ... C-6 ... ... ..." },
    // Bar 9, auld lang
    { "C-5 ... ... A-4 A-4 ... C-5 ...",
      "F-2 ... C-3 ... F-2 ... C-3 ...",
      "C-4 ... ... ... C-6 ... ... ..." },

    // Bar 10, the last syne
    { "F-4 ... ... ... ... ... ... ...",
      "F-2 ... C-3 ... F-2 ... ... ...",
      "C-4 ... ... ... C-6 ... ... ..." }
};

const char Folk4Order[] = {
    0,
    1, 2, 3, 4, 5, 2, 6, 7,
    5, 8, 9, 4, 5, 2, 6, 10
};

const struct Tune Folk4 = {
    "AULD LANG SYNE", "TRADITIONAL, SCOTLAND",
    Folk4Bars, Folk4Order, sizeof(Folk4Order),
    13, 13
};

#endif
