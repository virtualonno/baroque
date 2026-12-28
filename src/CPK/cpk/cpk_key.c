#include "saturn/cpk.h"

#define DISTANCE(a, b) (((a) - (b)) < 0 ? (b) - (a) : (a) - (b))

/* Compare the sum of the three channel differences. In 32-bit mode
 * transparent pixels retain their color; in 16-bit mode they become zero. */
void cpk_key_32(Uint32 key, Sint32 range, Sint32 *p, Sint32 **limit)
{
    Sint32 blue = (key >> 16) & 255;
    Sint32 green = (key >> 8) & 255;
    Sint32 red = key & 255;
    Sint32 *end = *limit;

    for (; p < end; p++) {
        Sint32 pixel = *p;
        Sint32 b, g;

        b = DISTANCE(blue, ((pixel >> 16) & 255));
        g = DISTANCE(green, ((pixel >> 8) & 255));
        if (b + g + DISTANCE(red, (pixel & 255)) <= range) {
            *p = pixel & 0x7fffffffUL;
        }
    }
}

void cpk_key_16(Uint32 key, Sint32 range, Sint16 *p, Sint16 **limit)
{
    Sint32 blue = (key >> 19) & 31;
    Sint32 green = (key >> 11) & 31;
    Sint32 red = (key >> 3) & 31;
    Sint16 *end = *limit;

    for (; p < end; p++) {
        Sint32 pixel = *p;
        if (DISTANCE(blue, ((pixel >> 10) & 31)) +
            DISTANCE(green, ((pixel >> 5) & 31)) +
            DISTANCE(red, (pixel & 31)) <= range) {
            *p = 0;
        }
    }
}
