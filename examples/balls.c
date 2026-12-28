// Eight bouncing balls, drawn with the C64's hardware sprites.
// Press SPACE to go back to BASIC.
//
// Build it and run it on the C64U:  make run P=balls

#include <c64/vic.h>
#include <c64/sprites.h>
#include <conio.h>
#include <stdio.h>

#define BALLS   8
#define UNIT    16      // positions and speeds are in 1/16 pixel
#define LEFT    24      // sprite positions at the edges of the text area
#define RIGHT   320
#define FLOOR   229
#define GRAVITY 2

char * const Screen = (char *)0x0400;
char * const Image  = (char *)0x0340;   // unused tape buffer, sprite block 0x0340 / 64

const char Colors[BALLS] = {
    VCOL_RED, VCOL_ORANGE, VCOL_YELLOW, VCOL_LT_GREEN,
    VCOL_CYAN, VCOL_LT_BLUE, VCOL_PURPLE, VCOL_WHITE
};

struct Ball
{
    int x, y;       // position
    int vx, vy;     // speed
    int bounce;     // upward speed after hitting the floor
};

struct Ball balls[BALLS];

// Draw a 21 pixel wide ball, with a small gap as a highlight.
void draw_ball(void)
{
    for (int y = 0; y < 21; y++)
    {
        for (int column = 0; column < 3; column++)
        {
            char bits = 0;
            for (int bit = 0; bit < 8; bit++)
            {
                int dx = 2 * (8 * column + bit) - 23;
                int dy = 2 * y - 20;
                bits <<= 1;
                if (dx * dx + dy * dy <= 441 && (dx + 7) * (dx + 7) + (dy + 8) * (dy + 8) > 20)
                    bits |= 1;
            }
            Image[3 * y + column] = bits;
        }
    }
}

void move_ball(struct Ball * b)
{
    b->x += b->vx;
    if (b->x < LEFT * UNIT || b->x > RIGHT * UNIT)
    {
        b->vx = -b->vx;
        b->x += 2 * b->vx;
    }

    b->vy += GRAVITY;
    b->y += b->vy;
    if (b->y > FLOOR * UNIT)
    {
        b->y = FLOOR * UNIT;
        b->vy = -b->bounce;
    }
}

// Wait until the picture has been drawn past the lowest ball. Moving a sprite while it is being
// drawn would tear it.
void wait_below_floor(void)
{
    while (vic.raster > FLOOR + 21 || (vic.ctrl1 & VIC_CTRL1_RST8)) ;
    while (vic.raster <= FLOOR + 21 && !(vic.ctrl1 & VIC_CTRL1_RST8)) ;
}

int main(void)
{
    clrscr();
    vic.color_border = VCOL_DARK_GREY;
    vic.color_back = VCOL_BLACK;
    printf("BOUNCING BALLS IN C - SPACE TO STOP\n");

    draw_ball();
    spr_init(Screen);
    for (int i = 0; i < BALLS; i++)
    {
        balls[i].x = (LEFT + 20 + 36 * i) * UNIT;
        balls[i].y = (FLOOR - 20 * i) * UNIT;
        balls[i].vx = i & 1 ? -12 - 2 * i : 12 + 2 * i;
        balls[i].vy = 0;
        balls[i].bounce = 62 + 6 * i;
        spr_set(i, true, balls[i].x / UNIT, balls[i].y / UNIT, (unsigned)Image / 64, Colors[i], false, false, false);
    }

    int sx[BALLS], sy[BALLS];
    while (getchx() != ' ')
    {
        // Do the slow work first, so the sprites themselves can be moved quickly.
        for (int i = 0; i < BALLS; i++)
        {
            move_ball(balls + i);
            sx[i] = balls[i].x / UNIT;
            sy[i] = balls[i].y / UNIT;
        }
        wait_below_floor();
        for (int i = 0; i < BALLS; i++)
            spr_move(i, sx[i], sy[i]);
    }

    vic.spr_enable = 0;
    vic.color_border = VCOL_LT_BLUE;
    vic.color_back = VCOL_BLUE;
    clrscr();
    return 0;
}
