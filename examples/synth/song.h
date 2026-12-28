// "Three Voices, One Band", an original tune for synth.c. It is in A minor, and in B minor from the
// key change on. Why it is written like this:
//
//   - Each part shows something the SID can do: the filter in the intro, drums and bass in one
//     voice in the groove, slides in the verse, and vibrato in the bridge.
//   - Fast chords, a driving bass and a minor key are typical of 80s game music.
//   - It is new, because the famous C64 tunes belong to their composers or publishers.
//   - A bridge, a solo, a key change and a major chord at the end keep a long piece interesting.
//
// Every bar has 16 short steps, and 3 lines of text: the lead, the chords, and the bass together
// with the drums. A step is one of these:
//
//   A-4  C#5        play a note: its name, - or # for a sharp, and its octave
//   a-4  c#5        the same in small letters: slide to this note from the last one
//   Am3 AM3 A73     play a chord: A minor, A major, A7. Also As3 (with a fourth instead of a third)
//                   and Ao3 (diminished)
//   KIK SNR HAT     play a drum: kick, snare or hi-hat
//   ...             the last note goes on
//   ---             stop the last note
//
// To change how one note or chord sounds, put a mark in the place of the space after it:
//
//   A-4=            hold it at a steady volume, like on an organ
//   A-4>            let it fade away slowly, like on a piano
//   ...>            let the note that is playing fade away from here
//
// A slide can fade too, but not be held: the SID can only make a note louder at its start.

#ifndef SONG_H
#define SONG_H

struct Bar
{
    const char * voice[3];
};

const struct Bar Bars[] = {
    // Intro: only the chords, while the filter opens
    // Bar 0: Am
    { "--- ... ... ... ... ... ... ... ... ... ... ... ... ... ... ...",
      "Am3 ... ... Am3 ... ... Am3 ... Am3 ... ... Am3 ... ... Am3 ...",
      "--- ... ... ... ... ... ... ... ... ... ... ... ... ... ... ..." },
    // Bar 1: F
    { "... ... ... ... ... ... ... ... ... ... ... ... ... ... ... ...",
      "FM3 ... ... FM3 ... ... FM3 ... FM3 ... ... FM3 ... ... FM3 ...",
      "... ... ... ... ... ... ... ... ... ... ... ... ... ... ... ..." },
    // Bar 2: Dm
    { "... ... ... ... ... ... ... ... ... ... ... ... ... ... ... ...",
      "Dm4 ... ... Dm4 ... ... Dm4 ... Dm4 ... ... Dm4 ... ... Dm4 ...",
      "... ... HAT ... ... ... HAT ... ... ... HAT ... ... ... HAT HAT" },
    // Bar 3: E7
    { "... ... ... ... ... ... ... ... ... ... ... ... ... ... ... ...",
      "E73 ... ... E73 ... ... E73 ... E73 ... ... E73 ... ... E73 ...",
      "... ... HAT ... ... ... HAT ... SNR ... SNR ... SNR SNR SNR SNR" },

    // Groove: bass and drums come in
    // Bar 4: Am
    { "... ... ... ... ... ... ... ... ... ... ... ... ... ... ... ...",
      "Am3 ... ... Am3 ... ... Am3 ... Am3 ... ... Am3 ... ... Am3 ...",
      "KIK ... A-2 A-2 SNR ... A-3 ... KIK A-2 ... A-2 SNR ... A-2 G-2" },
    // Bar 5: F
    { "... ... ... ... ... ... ... ... ... ... ... ... ... ... ... ...",
      "FM3 ... ... FM3 ... ... FM3 ... FM3 ... ... FM3 ... ... FM3 ...",
      "KIK ... F-2 F-2 SNR ... F-3 ... KIK F-2 ... F-2 SNR ... F-2 E-3" },
    // Bar 6: Dm
    { "... ... ... ... ... ... ... ... ... ... ... ... ... ... ... ...",
      "Dm4 ... ... Dm4 ... ... Dm4 ... Dm4 ... ... Dm4 ... ... Dm4 ...",
      "KIK ... D-3 D-3 SNR ... D-4 ... KIK D-3 ... D-3 SNR ... D-3 F-2" },
    // Bar 7: E7
    { "... ... ... ... ... ... ... ... E-4 ... G#4 ... B-4 ... D-5 ...",
      "E73 ... ... E73 ... ... E73 ... E73 ... ... E73 ... ... E73 ...",
      "KIK ... E-2 E-2 SNR ... E-3 ... KIK E-2 ... E-2 SNR ... E-2 G#2" },

    // Verse
    // Bar 8: Am
    { "A-4 ... ... C-5 ... ... E-5 ... ... ... D-5 ... C-5 ... B-4 ...",
      "Am3 ... ... Am3 ... ... Am3 ... Am3 ... ... Am3 ... ... Am3 ...",
      "KIK ... A-2 A-2 SNR ... A-3 ... KIK A-2 ... A-2 SNR ... A-2 G-2" },
    // Bar 9: F
    { "C-5 ... ... A-4 ... ... F-4 ... ... ... A-4 ... C-5 ... D-5 ...",
      "FM3 ... ... FM3 ... ... FM3 ... FM3 ... ... FM3 ... ... FM3 ...",
      "KIK ... F-2 F-2 SNR ... F-3 ... KIK F-2 ... F-2 SNR ... F-2 B-2" },
    // Bar 10: C
    { "E-5 ... ... G-5 ... ... E-5 ... ... ... D-5 ... C-5 ... D-5 ...",
      "CM4 ... ... CM4 ... ... CM4 ... CM4 ... ... CM4 ... ... CM4 ...",
      "KIK ... C-3 C-3 SNR ... C-4 ... KIK C-3 ... C-3 SNR ... C-3 B-2" },
    // Bar 11: G
    { "B-4 ... ... D-5 ... ... G-5 ... ... ... f-5 ... E-5 ... D-5 ...",
      "GM3 ... ... GM3 ... ... GM3 ... GM3 ... ... GM3 ... ... GM3 ...",
      "KIK ... G-2 G-2 SNR ... G-3 ... KIK G-2 ... G-2 SNR ... G-2 G#2" },
    // Bar 12: Am
    { "E-5 ... ... C-5 ... ... A-4 ... ... ... B-4 ... C-5 ... E-5 ...",
      "Am3 ... ... Am3 ... ... Am3 ... Am3 ... ... Am3 ... ... Am3 ...",
      "KIK ... A-2 A-2 SNR ... A-3 ... KIK A-2 ... A-2 SNR ... A-2 G-2" },
    // Bar 13: F
    { "F-5 ... ... C-5 ... ... A-4 ... ... ... C-5 ... D-5 ... F-5 ...",
      "FM3 ... ... FM3 ... ... FM3 ... FM3 ... ... FM3 ... ... FM3 ...",
      "KIK ... F-2 F-2 SNR ... F-3 ... KIK F-2 ... F-2 SNR ... F-2 E-3" },
    // Bar 14: Dm
    { "E-5 ... D-5 ... ... ... A-4 ... D-5 ... F-5 ... a-5 ... ... ...",
      "Dm4 ... ... Dm4 ... ... Dm4 ... Dm4 ... ... Dm4 ... ... Dm4 ...",
      "KIK ... D-3 D-3 SNR ... D-4 ... KIK D-3 ... D-3 SNR ... D-3 F-2" },
    // Bar 15: E7
    { "G#5 ... ... E-5 ... ... B-4 ... ... ... D-5 ... B-4 ... G#4 ...",
      "E73 ... ... E73 ... ... E73 ... E73 ... ... E73 ... ... E73 ...",
      "KIK ... E-2 E-2 SNR ... E-3 ... KIK E-2 ... E-2 SNR ... SNR SNR" },

    // Chorus
    // Bar 16: F
    { "A-5=... ... ... g-5 ... F-5 ... ... ... E-5 ... F-5 ... G-5 ...",
      "FM3 ... ... ... ... ... ... ... FM3 ... ... ... ... ... ... ...",
      "KIK F-2 F-3 F-2 SNR F-2 F-3 F-2 KIK F-2 F-3 F-2 SNR F-2 F-3 F-2" },
    // Bar 17: G
    { "G-5=... ... ... f-5 ... D-5 ... ... ... B-4 ... D-5 ... F-5 ...",
      "GM3 ... ... ... ... ... ... ... GM3 ... ... ... ... ... ... ...",
      "KIK G-2 G-3 G-2 SNR G-2 G-3 G-2 KIK G-2 G-3 G-2 SNR G-2 G-3 F-2" },
    // Bar 18: Em
    { "G-5=... ... ... E-5 ... B-4 ... ... ... D-5 ... E-5 ... G-5 ...",
      "Em4 ... ... ... ... ... ... ... Em4 ... ... ... ... ... ... ...",
      "KIK E-2 E-3 E-2 SNR E-2 E-3 E-2 KIK E-2 E-3 E-2 SNR E-2 E-3 G-2" },
    // Bar 19: Am
    { "C-6=... ... ... b-5 ... A-5 ... ... ... E-5 ... G-5 ... A-5 ...",
      "Am3 ... ... ... ... ... ... ... Am3 ... ... ... ... ... ... ...",
      "KIK A-2 A-3 A-2 SNR A-2 A-3 A-2 KIK A-2 A-3 A-2 SNR A-2 A-3 C-3" },
    // Bar 20: Dm
    { "F-5 ... A-5 ... ... ... D-5 ... F-5 ... ... ... E-5 ... F-5 ...",
      "Dm4 ... ... ... ... ... ... ... Dm4 ... ... ... ... ... ... ...",
      "KIK D-3 D-4 D-3 SNR D-3 D-4 D-3 KIK D-3 D-4 D-3 SNR D-3 D-4 A-2" },
    // Bar 21: G, then G7
    { "D-5 ... G-5 ... ... ... B-4 ... F-5 ... ... ... E-5 ... D-5 ...",
      "GM3 ... ... ... ... ... ... ... G73 ... ... ... ... ... ... ...",
      "KIK G-2 G-3 G-2 SNR G-2 G-3 G-2 KIK G-2 G-3 G-2 SNR G-2 G-3 B-2" },
    // Bar 22: C
    { "E-5 ... G-5 ... ... ... C-5 ... E-5 ... ... ... D-5 ... C-5 ...",
      "CM4 ... ... ... ... ... ... ... CM4 ... ... ... ... ... ... ...",
      "KIK C-3 C-4 C-3 SNR C-3 C-4 C-3 KIK C-3 C-4 C-3 SNR C-3 C-4 D-3" },
    // Bar 23: E7
    { "B-4 ... ... ... G#4 ... B-4 ... D-5 ... F-5 ... e-5 ... ... ...",
      "E73 ... ... ... ... ... ... ... E73 ... ... ... ... ... ... ...",
      "KIK E-2 E-3 E-2 SNR E-2 E-3 E-2 KIK E-2 SNR E-2 SNR SNR SNR SNR" },

    // Bridge: slower, and softer
    // Bar 24: F
    { "C-5 ... ... ... ... ... ... ... A-4 ... ... ... C-5 ... ... ...",
      "FM3 ... ... ... ... ... ... ... FM3 ... ... ... ... ... ... ...",
      "F-2>... ... ... ... ... F-2 ... SNR ... ... ... C-3>... F-2 ..." },
    // Bar 25: C
    { "G-5 ... ... ... ... ... ... ... e-5 ... ... ... C-5 ... ... ...",
      "CM4 ... ... ... ... ... ... ... CM4 ... ... ... ... ... ... ...",
      "C-3>... ... ... ... ... C-3 ... SNR ... ... ... G-2>... C-3 ..." },
    // Bar 26: Dm
    { "F-5 ... ... ... ... ... E-5 ... D-5 ... ... ... ... ... A-4 ...",
      "Dm4 ... ... ... ... ... ... ... Dm4 ... ... ... ... ... ... ...",
      "D-3>... ... ... ... ... D-3 ... SNR ... ... ... A-2>... D-3 ..." },
    // Bar 27: Am
    { "C-5 ... ... ... ... ... B-4 ... A-4>... ... ... ... ... --- ...",
      "Am3 ... ... ... ... ... ... ... Am3 ... ... ... ... ... ... ...",
      "A-2>... ... ... ... ... A-2 ... SNR ... ... ... E-2>... A-2 ..." },
    // Bar 28: F
    { "A-4 ... ... ... C-5 ... ... ... F-5 ... ... ... a-5 ... ... ...",
      "FM3 ... ... ... ... ... ... ... FM3 ... ... ... ... ... ... ...",
      "F-2>... ... ... ... ... F-2 ... SNR ... ... ... C-3>... F-2 ..." },
    // Bar 29: C
    { "G-5 ... ... ... ... ... E-5 ... C-5 ... ... ... ... ... D-5 ...",
      "CM4 ... ... ... ... ... ... ... CM4 ... ... ... ... ... ... ...",
      "C-3>... ... ... ... ... C-3 ... SNR ... ... ... G-2>... C-3 ..." },
    // Bar 30: B diminished
    { "F-5 ... ... ... ... ... ... ... D-5 ... ... ... B-4>... ... ...",
      "Bo3 ... ... ... ... ... ... ... Bo3 ... ... ... ... ... ... ...",
      "B-2>... ... ... ... ... B-2 ... SNR ... ... ... F-2>... B-2 ..." },
    // Bar 31: E, first with A instead of G#, then E7
    { "A-4 ... ... ... ... ... ... ... g#4 ... ... ... B-4 ... ... ...",
      "Es3 ... ... ... ... ... ... ... E73 ... ... ... ... ... ... ...",
      "E-2 ... ... ... ... ... E-2 ... SNR ... ... ... SNR ... SNR SNR" },

    // Solo: every chord leads to the next, five notes lower, as in baroque music
    // Bar 32: Am
    { "C-5 A-4 E-4 A-4 C-5 E-5 A-5 E-5 C-6 A-5 E-5 A-5 G-5 E-5 C-5 E-5",
      "Am3 ... ... ... Am3 ... ... ... Am3 ... ... ... Am3 ... ... ...",
      "KIK A-2 ... A-2 SNR ... E-2 ... KIK A-2 ... A-2 SNR ... E-2 C-3" },
    // Bar 33: Dm
    { "F-5 D-5 A-4 D-5 F-5 A-5 D-6 A-5 F-5 D-5 A-4 D-5 C-5 A-4 F-4 A-4",
      "Dm4 ... ... ... Dm4 ... ... ... Dm4 ... ... ... Dm4 ... ... ...",
      "KIK D-3 ... D-3 SNR ... A-2 ... KIK D-3 ... D-3 SNR ... A-2 A-2" },
    // Bar 34: G
    { "B-4 G-4 D-4 G-4 B-4 D-5 G-5 D-5 B-5 G-5 D-5 G-5 F-5 D-5 B-4 D-5",
      "GM3 ... ... ... GM3 ... ... ... GM3 ... ... ... GM3 ... ... ...",
      "KIK G-2 ... G-2 SNR ... D-3 ... KIK G-2 ... G-2 SNR ... D-3 B-2" },
    // Bar 35: C
    { "E-5 C-5 G-4 C-5 E-5 G-5 C-6 G-5 E-5 C-5 G-4 C-5 B-4 G-4 E-4 G-4",
      "CM4 ... ... ... CM4 ... ... ... CM4 ... ... ... CM4 ... ... ...",
      "KIK C-3 ... C-3 SNR ... G-2 ... KIK C-3 ... C-3 SNR ... G-2 G-2" },
    // Bar 36: F
    { "A-4 F-4 C-4 F-4 A-4 C-5 F-5 C-5 A-5 F-5 C-5 F-5 E-5 C-5 A-4 C-5",
      "FM3 ... ... ... FM3 ... ... ... FM3 ... ... ... FM3 ... ... ...",
      "KIK F-2 ... F-2 SNR ... C-3 ... KIK F-2 ... F-2 SNR ... C-3 A-2" },
    // Bar 37: B diminished
    { "D-5 B-4 F-4 B-4 D-5 F-5 B-5 F-5 D-5 B-4 F-4 B-4 A-4 F-4 D-4 F-4",
      "Bo3 ... ... ... Bo3 ... ... ... Bo3 ... ... ... Bo3 ... ... ...",
      "KIK B-2 ... B-2 SNR ... F-2 ... KIK B-2 ... B-2 SNR ... F-2 F-2" },
    // Bar 38: E7
    { "G#4 E-4 B-3 E-4 G#4 B-4 E-5 B-4 G#5 E-5 B-4 E-5 D-5 B-4 G#4 B-4",
      "E73 ... ... ... E73 ... ... ... E73 ... ... ... E73 ... ... ...",
      "KIK E-2 ... E-2 SNR ... B-2 ... KIK E-2 ... E-2 SNR ... B-2 G#2" },
    // Bar 39: Am
    { "C-5 A-4 E-4 A-4 C-5 E-5 A-5 E-5 C-6=... ... ... b-5 ... a-5 ...",
      "Am3 ... ... ... Am3 ... ... ... Am3 ... ... ... Am3 ... ... ...",
      "KIK A-2 ... A-2 SNR ... E-2 ... KIK A-2 ... A-2 SNR ... E-2 A-2" },

    // Key change: this bar and the rest are played 2 semitones higher
    // Bar 40: E7
    { "E-4 ... G#4 ... B-4 ... D-5 ... E-5 F-5 G#5 F-5 G#5 ... B-5 ...",
      "E73 ... ... E73 ... ... E73 ... E73 ... ... E73 ... ... E73 ...",
      "KIK E-2 SNR E-2 KIK E-2 SNR E-2 SNR SNR SNR SNR SNR SNR SNR SNR" },

    // Ending
    // Bar 41: Am
    { "A-5 ... ... E-5 ... ... C-5 ... A-4 ... ... E-4 ... ... A-4 ...",
      "Am3 ... ... Am3 ... ... Am3 ... Am3 ... ... Am3 ... ... Am3 ...",
      "KIK ... A-2 A-2 SNR ... A-3 ... KIK A-2 ... A-2 SNR ... A-2 G#2" },
    // Bar 42: A major, a bright last chord after a sad tune
    { "c#5>... ... ... ... ... ... ... ... ... ... ... ... ... ... ...",
      "AM3>... ... ... ... ... ... ... ... ... ... ... ... ... ... ...",
      "KIK ... A-2>... ... ... ... ... ... ... ... ... ... ... ... ..." },
    // Bar 43: silence
    { "--- ... ... ... ... ... ... ... ... ... ... ... ... ... ... ...",
      "--- ... ... ... ... ... ... ... ... ... ... ... ... ... ... ...",
      "--- ... ... ... ... ... ... ... ... ... ... ... ... ... ... ..." }
};

// A part of the song: which bars to play, and how they sound. Several parts can share their bars.
struct Section
{
    const char * name;
    char first, count;      // the first bar, and how many
    char higher;            // play the notes this many semitones higher
    char lead, chords;      // the sounds of these voices, see Sounds in synth.c
    bool sweep;             // true: slowly open the filter on the chords, false: filter the bass
};

const struct Section Song[] = {
    { "INTRO",        0, 4, 0, LEAD,   STAB, true  },
    { "GROOVE",       4, 4, 0, LEAD,   STAB, false },
    { "VERSE",        8, 8, 0, LEAD,   STAB, false },
    { "CHORUS",      16, 8, 0, BRIGHT, PAD,  false },
    { "VERSE",        8, 8, 0, PLUCK,  STAB, false },
    { "CHORUS",      16, 8, 0, BRIGHT, PAD,  false },
    { "BRIDGE",      24, 8, 0, SOFT,   PAD,  false },
    { "SOLO",        32, 8, 0, PLUCK,  STAB, false },
    { "KEY CHANGE",  40, 1, 2, PLUCK,  STAB, false },
    { "LAST CHORUS", 16, 8, 2, BRIGHT, PAD,  false },
    { "ENDING",      41, 3, 2, LEAD,   PAD,  false }
};

#define SECTIONS (sizeof(Song) / sizeof(Song[0]))

#endif
