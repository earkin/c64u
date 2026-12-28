# sound.c

A music player for the SID, the C64's sound chip. The SID can play three sounds at once, called voices, and this example uses them for melody, bass and drums. It comes with three groups of tunes. It plays all the tunes in a group one after the other, and then starts that group again.

**Classics**

| Key | File | Tune | Played |
|---|---|---|---|
| **F1** | [tune1.h](tunes/tune1.h) | "In the Hall of the Mountain King" by Edvard Grieg | 4 times, faster every time |
| **F3** | [tune2.h](tunes/tune2.h) | "Ode to Joy" by Ludwig van Beethoven | Once |
| **F5** | [tune3.h](tunes/tune3.h) | "Für Elise" by Ludwig van Beethoven, without drums | Once |
| **F7** | [tune4.h](tunes/tune4.h) | "Can-Can" by Jacques Offenbach | 3 times, faster every time |

**Kids' songs**, all traditional

| Key | File | Tune | Played |
|---|---|---|---|
| **F1** | [kids1.h](tunes/kids1.h) | "Old MacDonald Had a Farm" | 2 times, faster the second time |
| **F3** | [kids2.h](tunes/kids2.h) | "Pop Goes the Weasel" | 4 times, faster every time |
| **F5** | [kids3.h](tunes/kids3.h) | "This Old Man" | 3 times, faster every time |
| **F7** | [kids4.h](tunes/kids4.h) | "Row, Row, Row Your Boat", as a round: the bass plays the same song, but starts later | 2 times, faster the second time |

**Folk songs**, all traditional

| Key | File | Tune | Played |
|---|---|---|---|
| **F1** | [folk1.h](tunes/folk1.h) | "Korobeiniki" from Russia, known from the game Tetris | 3 times, faster every time |
| **F3** | [folk2.h](tunes/folk2.h) | "Drunken Sailor", a sea shanty | 3 times, faster every time |
| **F5** | [folk3.h](tunes/folk3.h) | "Greensleeves" from England | Once |
| **F7** | [folk4.h](tunes/folk4.h) | "Auld Lang Syne" from Scotland, for the New Year | Once |

```powershell
make run P=sound    # builds it and runs it on the C64U, which resets the C64
```

In VS Code, open `sound.c` before you choose **Run this file on the C64U**. The tune files are part of it and can't run by themselves.

The sound comes from the C64U itself. The viewer on the PC only shows the picture.

| Control | What it does |
|---|---|
| **F1**, **F3**, **F5**, **F7** | Play a tune in this group from the beginning |
| **G** | Go to the next group |
| Joystick in port 2, left or right | Previous or next tune |
| Joystick in port 2, up or down | Previous or next group |
| **1**, **2**, **3** | Turn the melody, bass or drums off or on |
| **SPACE** | Back to BASIC |

## How a tune is written

A tune is a list of bars, written like a score. Each bar has a line for the melody, the bass and the drums, and notes above each other play at the same time:

```c
// Bar 0
{ "B-3 C#4 D-4 E-4 F#4 D-4 F#4 ...",        // melody
  "B-2 ... F#2 ... B-2 ... F#2 ...",        // bass
  "... ... C-6 ... ... ... C-6 ..." },      // drums
```

Every line is divided into steps. A step is one of these:

| Step | Meaning |
|---|---|
| `C#4` | Play C sharp in octave 4 |
| `D-4` | Play D in octave 4, without a sharp |
| `...` | No new note, so the last one goes on for another step |
| `---` | Stop the last note, for a silence until the next one |

For the drums, a higher note is a sharper sound.

### How long a note lasts

A note has no length of its own. It lasts until the next note or `---` in the same line, so you make it longer by adding `...` after it:

```c
"A-4 ... --- C-4 E-4 A-4"
```

Here the first `A-4` lasts 2 steps and is followed by 1 step of silence. The `C-4` and `E-4` last 1 step each. The last `A-4` goes on into the next bar if that starts with `...`.

The speed at the end of the tune file says how many frames a step takes. There are 50 frames in a second on a PAL machine, so at speed 11 a step is 0.22 seconds.

### Hold a note, or let it fade

What a note does while it lasts depends on its instrument. The melody drops to a medium volume and stays there. A bass note fades out in about 0.3 seconds and a drum in about 0.1, even with many `...` after it.

To change that for one note, put a mark in the place of the space after it:

| Mark | Meaning |
|---|---|
| `A-4=` | Hold the note at a steady volume until it ends, like on an organ |
| `A-4>` | Let the note fade away slowly, like on a piano |
| `...>` | Let the note that is playing fade away from here |

```c
"A-4=... ... ... C-5>... ... ... E-5=... ...>..."
```

Here `A-4` is held for 4 steps, `C-5` fades for 4 steps, and `E-5` is held for 2 steps and then fades.

The mark can follow the last step in a line too, just before the closing quote. "Für Elise" in [tune3.h](tunes/tune3.h) uses `>` for every note, because it is a piano piece.

`HOLD` and `FADE` in `sound.c` set how loud a held note is and how long a note takes to fade away.

### Bars, order and speed

Each bar is written once. A second list, such as `Tune1Order`, gives the numbers of the bars in the order to play them, so a bar can be used many times.

At the end of the file, `struct Tune` puts it together: title, composer, bars, order and speed. [tune.h](tunes/tune.h) describes each part.

## Add your own tune

1. In the `tunes` folder, copy `tune4.h`, the shortest one, to `tune5.h`. Change every `Tune4` to `Tune5` and `TUNE4` to `TUNE5`.
2. Write your bars, their order, the title and the composer.
3. In `sound.c`, add `#include "tunes/tune5.h"` below the others, and `&Tune5` to one of the lists: `Classics`, `KidsSongs` or `FolkSongs`.

Only the first four tunes in a group have a key, so use the joystick to reach the fifth, or put yours earlier in the list.

To make a new group, add a list like `FolkSongs` and a line for it in `Groups`.

The rules for a tune:

- All three lines of a bar must have the same number of steps. Different bars can have different numbers.
- Use octaves 1 to 6. There are no flats, so write B flat as `A#`.
- Write the title and the composer in upper case.
- The speeds are in frames for each step, so lower is faster. Use 3 or more. The tune is played again, 2 frames faster, until it reaches the second speed. If the two are the same, it is played once.

## How the player works

| Function | What it does |
|---|---|
| `load_tune` | Starts a tune from the beginning and shows its title. |
| `play_tune` | Keeps time. It is called once every frame, starts the next notes when it is time, and loads the next tune when this one is over. |
| `next_step` | Moves on to the next step or bar, or plays the tune again, faster. |
| `load_group` | Goes to a group and starts its first tune. |
| `next`, `previous` | Find the next or previous tune or group. The first comes after the last. |
| `start_step` | Does what a step says: starts a note, stops it or lets it fade. |
| `start_note`, `end_note` | Start a note, and stop the old one just before it. |
| `fade` | Lets a note fall slowly to silence. |
| `frequency` | Turns a note such as `C#4` into the number the SID needs. |
| `switch_voice` | Turns a voice off or on. |
| `move_meter` | Moves the bar on the screen that shows when a voice plays a note. |
| `draw_screen`, `draw_text`, `draw_name` | Draw the text on the screen. |
| `silence` | Sets all the SID's settings to 0. |

### Notes

The SID doesn't know about notes, only frequency numbers. `Octave6` has the numbers for the 12 notes of octave 6. Going down one octave halves the frequency, so `frequency` divides the number by 2 for each octave.

### Instruments

`Instruments` sets how each voice sounds. The wave gives the tone, and the other settings say how the volume changes during a note.

| Voice | Wave | Volume |
|---|---|---|
| Melody | Pulse | Starts at once, falls to a medium level, and stays there |
| Bass | Sawtooth | Starts at once and fades away, like a plucked string |
| Drums | Noise | Starts at once and fades away very quickly |

The program also changes the width of the melody's pulse wave a little in every frame, which makes it sound fuller. `load_tune` sets it back, so that a tune always starts with the same sound.

### Timing

`wait` counts down the frames until the next step. Two frames before each new note, `end_note` stops the old one and sets its volume times to 0. This avoids a known problem in the SID, where a note can start up to 33 milliseconds late if the chip is still busy with the last one.

The speed and the frequency numbers are for a PAL machine. On an NTSC machine, the tunes play about 20% faster and slightly higher.

## Things to try

- Change some notes in a tune file, or the order of the bars.
- Add `=` or `>` after some long notes in a tune, and listen to the difference.
- Change `SID_CTRL_RECT` in `sound.c` to `SID_CTRL_SAW` or `SID_CTRL_TRI` for a different melody sound.
- Change the last two numbers in a tune file to make it faster or slower.
- See [synth.c](synth.md) for chords, slides, vibrato and filters.
