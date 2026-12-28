# raster.asm

Four coloured bars that glide up and down over the whole picture, borders included. It is written in 6502 assembly for the 64tass assembler, because it has to change a colour at an exact moment on every line.

```powershell
make run P=raster    # builds it and runs it on the C64U, which resets the C64
```

Press **SPACE** to go back to BASIC.

## The idea

The C64 draws its picture one line at a time, from top to bottom, 50 times a second on a PAL machine. The line being drawn is called the raster line. The border has only one colour setting, but if the program changes it at the start of every line, each line gets its own colour.

The program first turns the normal screen off. The border colour then fills the whole picture, and the video chip no longer takes time from the processor.

## How it works

| Part of the code | What it does |
|---|---|
| Lines after `* = $0801` | A tiny BASIC program, `10 SYS` and the address of `start`, so that `RUN` starts the assembly code. |
| `start` | Turns interrupts off so nothing disturbs the timing, saves the current settings, and turns the screen off. |
| `frame` | Sets every line in the `colours` table to black. |
| `nextbar` | Copies the 16 colours of each bar into the table, at the height given by the sine table. |
| `line` | Waits for each raster line in turn and sets the border to that line's colour. |
| End of `line` | Checks for SPACE. If it isn't pressed, everything starts again for the next frame. |

### Movement

`sine` holds 256 heights that follow a sine wave, worked out by the assembler while building. `phase` moves one step along it each frame, so a full up-and-down movement takes 256 frames, about 5 seconds. Each bar is 16 steps ahead of the one before, which makes them follow each other.

### Timing

The table is worked out after the last bar line has been drawn and before the next picture begins. That is a time of about 66 lines on a PAL machine. An NTSC picture has fewer lines, so there would not be enough time and the bars should be expected to flicker.

### Memory

| Address | Use |
|---|---|
| `$D011` | Screen on/off, and the highest bit of the raster line |
| `$D012` | The other 8 bits of the raster line |
| `$D020` | Border colour |
| `$DC00`, `$DC01` | Keyboard |
| `$C000` | The `colours` table, one byte for each line |
| `$FB`, `$FC` | The variables `phase` and `source` |

## Things to try

- Change the colour numbers (0 to 15) in `bars`. Each row is one bar, from top to bottom.
- Write `inc phase` twice to double the speed.
- Add another row of 16 colours to `bars`. The code uses the size of the block, so nothing else needs to change. There should be time for two more bars on a PAL machine.
