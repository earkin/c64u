# synth.c

A synthesizer for the SID, the C64's sound chip, that plays "Three Voices, One Band", an original piece of a little over two minutes. The SID has only three voices. This example uses tricks from C64 game music to make them sound like many more.

If you are new to the SID, start with [sound.c](sound.md). It explains notes, instruments and timing.

```powershell
make run P=synth    # builds it and runs it on the C64U, which resets the C64
```

The sound comes from the C64U itself. The viewer on the PC only shows the picture.

| Key | What it does |
|---|---|
| **1**, **2**, **3** | Turn the lead, the chords, or the bass and drums off or on |
| **SPACE** | Back to BASIC |

Turn off two of the voices to hear what the third one does.

## The tricks

| Trick | How it works | Listen for it in |
|---|---|---|
| Chords on one voice | The voice changes its note 50 times a second, going around the three notes of the chord. You hear them together. | The whole piece |
| Drums and bass on one voice | A drum is so short that the bass can play in the gaps between the drums. | From GROOVE on |
| Slides | The pitch moves quickly from one note to the next, without a new start. | VERSE and CHORUS |
| Vibrato | After half a second, a long note starts to waver a little, as if sung. | BRIDGE and ENDING |
| Changing the pulse width | The shape of the wave moves all the time, so the sound isn't flat. | CHORUS |
| Moving the filter | The filter takes away the high part of a sound. It opens slowly on the chords in the intro, and closes quickly on every bass note later. | INTRO and GROOVE |

## The piece

**"Three Voices, One Band"** was written for this example. It is named after the trick it is built on: the SID's three voices pretend to be a full band. It is in A minor, moves up to B minor for the last chorus, and ends on a bright B major chord.

The screen shows the name of the piece, and of the part that is playing. To change the name, edit the text in `draw_screen` in [synth.c](synth.c). There is room for 38 characters.

| Part | Bars | What happens |
|---|---|---|
| INTRO | 4 | Only the chords, while the filter opens. Then the hi-hat and snare come in. |
| GROOVE | 4 | Bass and drums start. |
| VERSE | 8 | The tune, over the chords Am F C G Am F Dm E7. |
| CHORUS | 8 | Higher, louder and with a busier bass. |
| VERSE | 8 | The same bars as before, with a plucked sound. |
| CHORUS | 8 | The same bars again. |
| BRIDGE | 8 | Slower and softer. The bass notes fade away. |
| SOLO | 8 | Fast notes over chords that each lead to the next, as in baroque music. |
| KEY CHANGE | 1 | From here on, everything is 2 semitones higher. |
| LAST CHORUS | 8 | The chorus in the new key. |
| ENDING | 3 | A last major chord that fades away, and a silence. Then the piece starts again. |

## Why this piece

The piece was written for this example, instead of using a tune that already exists, for four reasons:

- **It shows what the SID can do.** Each part features something the simpler player in [sound.c](sound.md) can't do: the filter opens in the INTRO, drums and bass share a voice in the GROOVE, the lead slides in the VERSE, and long notes have vibrato in the BRIDGE.
- **It sounds like a C64.** Chords played as very fast notes, a driving bass and a minor key are typical of 80s game music, which is where these tricks come from.
- **It avoids copyright problems.** The famous C64 tunes belong to their composers or publishers. For the same reason, the tunes in `sound.c` are old classics and traditional songs.
- **It goes somewhere.** A piece of more than two minutes gets dull if it only repeats, so this one has a quiet bridge, a fast solo, a key change and a bright last chord.

The chords of the SOLO follow a pattern that Bach and Vivaldi used a lot: each chord leads to the next one, five notes lower. It suits the SID, because one voice that plays fast broken chords sounds like several.

## Why it may sound familiar

The piece isn't based on a particular tune, but it uses chord patterns that are in many well-known songs:

| Part | Chords | Also used in |
|---|---|---|
| VERSE | Am F C G | "Zombie" by The Cranberries, in another key, and many other pop songs |
| CHORUS | F G Em Am | "Never Gonna Give You Up" by Rick Astley, in another key, and a lot of Japanese pop and game music |
| SOLO | Am Dm G C F Bdim E7 | "I Will Survive" by Gloria Gaynor and "Fly Me to the Moon", with nearly the same chords in the same order |

The BRIDGE also ends in the same way as the chords of "I Will Survive": on an E chord that starts with an A in it, and then settles.

Many songs share their chords, and it is the melody that makes them different. To hear which one you recognise, press **1** to turn the lead off. If the piece still reminds you of a song, it is the chords or the bass.

## How the music is written

The music is in [synth/song.h](synth/song.h). Every bar has 16 steps and three lines: the lead, the chords, and the bass together with the drums.

```c
// Bar 16: F
{ "A-5=... ... ... g-5 ... F-5 ... ... ... E-5 ... F-5 ... G-5 ...",
  "FM3 ... ... ... ... ... ... ... FM3 ... ... ... ... ... ... ...",
  "KIK F-2 F-3 F-2 SNR F-2 F-3 F-2 KIK F-2 F-3 F-2 SNR F-2 F-3 F-2" },
```

| Step | Meaning |
|---|---|
| `A-4`, `C#5` | Play a note: its name, `-` or `#` for a sharp, and its octave |
| `a-4`, `c#5` | The same in small letters: slide to this note from the last one |
| `Am3`, `AM3`, `A73` | Play a chord: A minor, A major or A7, starting in octave 3 |
| `As3`, `Ao3` | A chord with a fourth instead of a third, and a diminished chord |
| `KIK`, `SNR`, `HAT` | Play a drum: kick, snare or hi-hat |
| `...` | The last note goes on |
| `---` | Stop the last note |

As in `sound.c`, a mark after a step changes how one note or chord sounds:

| Mark | Meaning |
|---|---|
| `A-4=` | Hold it at a steady volume, like on an organ |
| `A-4>` | Let it fade away slowly, like on a piano |
| `...>` | Let the note that is playing fade away from here |

A slide can fade, but `=` does nothing on it. The SID can only make a note louder at its start.

At the end of the file, `Song` puts the parts in order. Each part says which bars to play, how many semitones higher, which sounds to use for the lead and the chords, and what the filter does.

## How the player works

Once every frame, `play_song` checks if it is time for the next step, and then sends new settings to the SID for every voice.

| Function | What it does |
|---|---|
| `play_song` | Keeps time and calls the others. |
| `read_step` | Gets the next step of a voice. If it is a new note, it stops the old one 2 frames early so that the SID starts the new one on time. |
| `start_step` | Does what the step says. |
| `start_note`, `start_drum` | Start a note, chord or slide, or a drum. |
| `fade` | Lets a note fall slowly to silence. |
| `play_voice` | Sends the pitch, wave and pulse width of a voice to the SID. This is where chords and drums get a new pitch in every frame. |
| `play_note` | Works out the pitch of a single note, with its slide and vibrato. |
| `play_filter` | Moves the filter. |
| `next_step`, `start_section` | Go to the next step, bar or part of the song. |
| `move_meter`, `draw_screen`, `draw_text`, `draw_name` | Draw the text and the moving bars. |

### Sounds

Each line of `Sounds` is one instrument: the wave, how the volume changes, the pulse width and how fast it moves, and how long to wait before the vibrato starts. A part of the song can choose any of them for the lead and the chords.

### Drums

A drum has a wave and a pitch for each of its first 8 frames. The kick is a click and then a tone that falls quickly. The snare is a short tone and then noise. The hi-hat is only a little high noise.

### Timing

A step is 6 frames, so on a PAL machine there are 125 beats in a minute. On an NTSC machine the piece plays about 20% faster and slightly higher.

## Things to try

- In `Song`, change the order of the parts, or use another sound such as `SOFT` or `PLUCK` for the lead.
- Change `SPEED` to 5 for a faster piece, or to 7 for a slower one.
- In `Sounds`, change `SID_CTRL_RECT` for the lead to `SID_CTRL_SAW`.
- Write your own bars. Every line needs exactly 16 steps.
