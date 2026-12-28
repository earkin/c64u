# sprite.c

A rocket with a flickering flame that you steer around a field of stars. It shows how to draw a sprite in several colours, animate it, and read the joystick and keyboard. For a simpler start with sprites, see [balls.md](balls.md).

```powershell
make run P=sprite    # builds it and runs it on the C64U, which resets the C64
```

| Control | What it does |
|---|---|
| Joystick in port 2, or **W A S D** | Steer |
| **SPACE** | Back to BASIC |

## How it works

| Function | What it does |
|---|---|
| `draw_row` | Turns one row of the picture from text into sprite data. |
| `draw_images` | Builds two pictures: the rocket with a short flame and with a long flame. |
| `draw_stars` | Puts 50 dots in random places. They are the same every time, because the random numbers always start the same way. |
| `wait_below_sprite` | Waits for the right moment to move the sprite. |
| `main` | Sets everything up, then repeats: read the controls, work out the new position, wait, move the sprite. |

### The picture

The rocket is drawn as text in `Rocket` and `Flame`, so you can see its shape in the code. This is a multicolour sprite: it has 12 x 21 pixels instead of 24 x 21, each twice as wide, and each pixel can be one of four things.

| In the text | Bits | Colour |
|---|---|---|
| `.` | `00` | See-through |
| `1` | `01` | Light grey, shared by all multicolour sprites |
| `2` | `10` | Red, the sprite's own colour |
| `3` | `11` | Yellow, shared by all multicolour sprites |

`draw_row` packs four pixels into each byte, so a row is 3 bytes.

### Animation

The two pictures are stored one after the other, at `$0340` and `$0380`. Every 4 frames the program switches the sprite to the other picture, which makes the flame flicker. The rocket itself is the same in both.

### Controls

The keyboard and the joystick in port 2 are connected to the same pins. The program therefore reads the keyboard first, then sets those pins back (`cia1.pra = 0xff`) before it reads the joystick. If you use both at once, the keys win.

The rocket moves `SPEED` pixels for each frame, and stops at the edges of the text area. As in `balls.c`, it is only moved after the video chip has drawn past it, so the picture never tears.

## Things to try

- Draw your own shape in `Rocket`. Keep 15 rows of 12 characters.
- Change `SPEED`, or the three colours near the start of `main`.
- Change `frame >> 2` to `frame >> 4` for a slower flame.
