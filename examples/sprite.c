// A rocket you can steer: one multicolour sprite with an animated flame.
// Move with a joystick in port 2, or with W A S D. Press SPACE to go back to BASIC.
//
// Build it and run it on the C64U:  make run P=sprite

#include <c64/cia.h>
#include <c64/joystick.h>
#include <c64/keyboard.h>
#include <c64/sprites.h>
#include <c64/vic.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>

#define LEFT    24      // sprite positions at the edges of the text area
#define RIGHT   320
#define TOP     50
#define BOTTOM  229
#define SPEED   2       // pixels per frame

char * const Screen = (char *)0x0400;
char * const Color  = (char *)0xd800;
char * const Images = (char *)0x0340;   // unused tape buffer, room for two 64 byte images
#define FIRST_IMAGE (0x0340 / 64)

// The picture, 12 x 21 pixels. A multicolour pixel is twice as wide as a normal one.
//   .  see-through    1  light grey    2  the sprite's own colour    3  yellow
const char * const Rocket[15] = {
    ".....11.....",
    ".....11.....",
    "....1221....",
    "....1221....",
    "...122221...",
    "...123321...",
    "...123321...",
    "...122221...",
    "...122221...",
    "..11222211..",
    ".1212222121.",
    "122122221221",
    "122122221221",
    "111.1221.111",
    "1...1111...1"
};

const char * const Flame[2][6] = {
    {
        "....3333....",
        "....3333....",
        ".....33.....",
        ".....33.....",
        "............",
        "............"
    },
    {
        "....3333....",
        "....3333....",
        "....3333....",
        ".....33.....",
        ".....33.....",
        ".....33....."
    }
};

// Turn one row of the picture into 3 sprite bytes, 2 bits for each pixel.
void draw_row(char * image, char row, const char * pixels)
{
    for (char i = 0; i < 3; i++)
    {
        char bits = 0;
        for (char j = 0; j < 4; j++)
        {
            char p = pixels[4 * i + j];
            bits <<= 2;
            if (p != '.')
                bits |= p - '0';
        }
        image[3 * row + i] = bits;
    }
}

void draw_images(void)
{
    for (char f = 0; f < 2; f++)
    {
        char * image = Images + 64 * f;
        for (char row = 0; row < 15; row++)
            draw_row(image, row, Rocket[row]);
        for (char row = 0; row < 6; row++)
            draw_row(image, 15 + row, Flame[f][row]);
    }
}

void draw_stars(void)
{
    for (char i = 0; i < 50; i++)
    {
        int pos = 80 + rand() % 920;
        Screen[pos] = '.';
        Color[pos] = i & 1 ? VCOL_MED_GREY : VCOL_WHITE;
    }
}

// Wait until the picture has been drawn past the lowest sprite position. Moving a sprite while
// it is being drawn would tear it.
void wait_below_sprite(void)
{
    while (vic.raster > BOTTOM + 21 || (vic.ctrl1 & VIC_CTRL1_RST8)) ;
    while (vic.raster <= BOTTOM + 21 && !(vic.ctrl1 & VIC_CTRL1_RST8)) ;
}

int main(void)
{
    clrscr();
    vic.color_border = VCOL_BLACK;
    vic.color_back = VCOL_BLACK;
    printf("JOYSTICK 2 OR W A S D - SPACE TO STOP\n");
    draw_stars();
    draw_images();

    int x = (LEFT + RIGHT) / 2;
    int y = 150;
    char frame = 0;

    spr_init(Screen);
    vic.spr_mcolor0 = VCOL_LT_GREY;
    vic.spr_mcolor1 = VCOL_YELLOW;
    spr_set(0, true, x, y, FIRST_IMAGE, VCOL_RED, true, false, false);

    for (;;)
    {
        keyb_poll();
        if (key_pressed(KSCAN_SPACE))
            break;

        cia1.pra = 0xff;    // the keyboard and joystick 2 share this port
        joy_poll(0);        // 0 is port 2
        int dx = joyx[0], dy = joyy[0];
        if (key_pressed(KSCAN_A)) dx = -1;
        if (key_pressed(KSCAN_D)) dx = 1;
        if (key_pressed(KSCAN_W)) dy = -1;
        if (key_pressed(KSCAN_S)) dy = 1;

        x += SPEED * dx;
        y += SPEED * dy;
        if (x < LEFT) x = LEFT;
        if (x > RIGHT) x = RIGHT;
        if (y < TOP) y = TOP;
        if (y > BOTTOM) y = BOTTOM;
        frame++;

        wait_below_sprite();
        spr_move(0, x, y);
        spr_image(0, FIRST_IMAGE + ((frame >> 2) & 1));     // next flame every 4 frames
    }

    vic.spr_enable = 0;
    vic.color_border = VCOL_LT_BLUE;
    vic.color_back = VCOL_BLUE;
    clrscr();
    while (getchx()) ;      // forget the keys used for steering
    return 0;
}
