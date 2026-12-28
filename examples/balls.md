# balls.c

Eight balls bouncing around the screen. It shows how to use sprites: small pictures that the C64's video chip draws and moves on top of the screen by itself. The chip has eight of them, and this example uses them all.

```powershell
make run P=balls    # builds it and runs it on the C64U, which resets the C64
```

Press **SPACE** to go back to BASIC.

## How it works

| Function | What it does |
|---|---|
| `draw_ball` | Draws the ball into memory. |
| `move_ball` | Moves one ball and bounces it off the sides and the floor. |
| `wait_below_floor` | Waits for the right moment to move the sprites. |
| `main` | Sets everything up, then repeats: work out the new positions, wait, move the sprites. |

### The picture

A sprite is 24 x 21 pixels, one bit for each pixel. `draw_ball` goes through the pixels and turns on those inside a circle, except for a small spot near the top left that looks like a highlight. Distances are counted in half pixels, because the middle of a 24 pixel wide sprite falls between two pixels.

All eight sprites use this one picture, each with its own colour. It is stored at `$0340`, in memory that the C64 only uses for tape loading. The video chip finds it by its block number, which is the address divided by 64.

### Movement

Positions and speeds are whole numbers that count sixteenths of a pixel (`UNIT`). This gives smooth, slow movement without decimal numbers, which are slow on a C64.

Each frame, `GRAVITY` is added to the downward speed. At the floor, the ball gets a fixed upward speed, `bounce`, so it never loses height. Each ball has a different one: the first rises about 60 pixels and the last about 165.

### No tearing

If a sprite moves while the video chip is drawing it, the top and bottom halves show different positions. So the program works out all the positions first, waits until the chip has drawn past the lowest possible ball, and only then moves the sprites. This wait also keeps the speed steady at one step for each frame.

## Things to try

- Change `GRAVITY` to 3 or 4 for lower, quicker bounces. With 1, the highest balls would leave the top of the screen and show up again at the bottom, unless you also make `bounce` smaller.
- Change the colours in `Colors`.
- Change the last two `false` values in `spr_set` to `true` to make the balls twice as wide and twice as tall. They will then go partly past the right and bottom edges, because `RIGHT` and `FLOOR` are for the normal size.
