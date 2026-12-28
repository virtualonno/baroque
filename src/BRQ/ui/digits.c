#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "saturn/types.h"

void brq_blit_tile_rect(Uint16 *tiles, Uint16 attributes, Uint16 width, Uint16 height, Uint16 x, Uint16 y) {
    Uint16 *destination = BAROQUE_LWRAM_TEXT_MAP_U16 + (y * 64 + x);
    Uint16 remaining;

    while (height-- != 0) {
        remaining = width;
        while (remaining != 0) {
            *destination++ = (*tiles++ | attributes) + 0x400;
            remaining--;
        }
        destination += 64 - width;
    }
}

void brq_draw_three_digits(Uint32 value, Uint16 x, Uint16 y) {
    Uint8 digits[3];
    Uint16 index;
    Uint16 started = 0;

    brq_u32_to_digits(value, digits, 3);
    for (index = 0; index < 2; index++) {
        if (digits[index] != 0 || started != 0) {
            started = 1;
            brq_blit_tile_rect(&g_brq_small_digits[digits[index]], 0x1000, 1, 1, x, y);
        }
        x++;
    }
    brq_blit_tile_rect(&g_brq_small_digits[digits[2]], 0x1000, 1, 1, x, y);
}

Uint16 brq_draw_eight_digits(Uint32 value, Uint16 x, Uint16 y) {
    Uint8 digits[8];
    Uint16 index;
    Uint16 started = 0;

    brq_u32_to_digits(value, digits, 8);
    for (index = 0; index < 7; index++) {
        if (digits[index] != 0 || started != 0) {
            started = 1;
            brq_blit_tile_rect(&g_brq_small_digits[digits[index]], 0x1000, 1, 1, x, y);
            x++;
        }
    }
    brq_blit_tile_rect(&g_brq_small_digits[digits[7]], 0x1000, 1, 1, x, y);
    x++;
    return x;
}

void brq_draw_square_digits(Uint32 value, Uint16 x, Uint16 y) {
    Uint8 digits[2];
    Uint16 index;
    Uint16 started = 0;

    brq_u32_to_digits(value, digits, 2);
    for (index = 0; index < 1; index++) {
        if (digits[index] != 0 || started != 0) {
            started = 1;
            brq_blit_tile_rect(g_brq_square_digits[digits[index]], 0x1000, 2, 2, x, y);
            x += 2;
        }
    }
    brq_blit_tile_rect(g_brq_square_digits[digits[1]], 0x1000, 2, 2, x, y);
}

void brq_draw_tall_digits(Uint32 value, Uint16 x, Uint16 y) {
    Uint8 digits[2];
    Uint16 index;
    Uint16 started = 0;

    brq_u32_to_digits(value, digits, 2);
    for (index = 0; index < 1; index++) {
        if (digits[index] != 0 || started != 0) {
            started = 1;
            brq_blit_tile_rect(g_brq_tall_digits[digits[index]], 0x1000, 2, 3, x, y);
            x += 2;
        }
    }
    brq_blit_tile_rect(g_brq_tall_digits[digits[1]], 0x1000, 2, 3, x, y);
}
