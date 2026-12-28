#include "saturn/vdp1.h"
#include "baroque/brq_object.h"
#include "baroque/brq_vram.h"

enum {
    BRQ_SPRITE_NIBBLE_FIRST = 0,
    BRQ_SPRITE_NIBBLE_SECOND = 1,
    BRQ_SPRITE_NIBBLE_THIRD = 2,
    BRQ_SPRITE_NIBBLE_FOURTH = 3,
    BRQ_SPRITE_NIBBLE_FIFTH = 4,
    BRQ_SPRITE_NIBBLE_SIXTH = 5,
    BRQ_SPRITE_NIBBLE_SEVENTH = 6,
    BRQ_SPRITE_NIBBLE_EIGHTH = 7
};

/* 060648c8 */
Uint16 brq_erode_sprite(BrqObject *object, Uint16 count, Uint16 step)
{
    Uint32 row[16], prev[16];
    BrqObjectStats *stats;
    BrqSprCharTbl *tbl;
    Uint16 changed, width, height, x, y, i, limit;
    Uint32 *pixels, word, above, below, up, down, left, right;

    limit = 0;
    changed = 0;
    stats = brq_object_stats(object);
    tbl = &g_spr_characters[stats->type & 255];
    do {
        pixels = VDP1_VRAM_AT_U32(tbl->addr * 8);
        width = (tbl->xy_size & 0xff00) >> 5;
        height = tbl->xy_size & 255;
        /* Cache the original scanlines before eroding the sprite in place. */
        for (i = 0; i < width / 8; i++) {
            row[i] = pixels[i];
            prev[i] = 0;
        }
        above = up = 0;
        below = pixels[width / 4];
        down = below & 0xf0000000;
        left = 0;
        right = *pixels & 0x0f000000;
        y = height;
        do {
            x = 0;
            do {
                /* Each VDP1 word holds eight four-bit pixels, high nibble first. */
                word = *pixels;
                if (word && (!up || !down || !left || !right)) {
                    changed = 1;
                    switch (x & 7) {
                    case BRQ_SPRITE_NIBBLE_FIRST: *pixels &= 0x0fffffff; break;
                    case BRQ_SPRITE_NIBBLE_SECOND: *pixels &= 0xf0ffffff; break;
                    case BRQ_SPRITE_NIBBLE_THIRD: *pixels &= 0xff0fffff; break;
                    case BRQ_SPRITE_NIBBLE_FOURTH: *pixels &= 0xfff0ffff; break;
                    case BRQ_SPRITE_NIBBLE_FIFTH: *pixels &= 0xffff0fff; break;
                    case BRQ_SPRITE_NIBBLE_SIXTH: *pixels &= 0xfffff0ff; break;
                    case BRQ_SPRITE_NIBBLE_SEVENTH: *pixels &= 0xffffff0f; break;
                    case BRQ_SPRITE_NIBBLE_EIGHTH: *pixels &= 0xfffffff0; break;
                    }
                }
                switch (x & 7) {
                case BRQ_SPRITE_NIBBLE_FIRST:
                    up = above & 0x0f000000;
                    down = below & 0x0f000000;
                    left = word & 0xf0000000;
                    right = word & 0x00f00000;
                    break;
                case BRQ_SPRITE_NIBBLE_SECOND:
                    up = above & 0x00f00000;
                    down = below & 0x00f00000;
                    left = word & 0x0f000000;
                    right = word & 0x000f0000;
                    break;
                case BRQ_SPRITE_NIBBLE_THIRD:
                    up = above & 0x000f0000;
                    down = below & 0x000f0000;
                    left = word & 0x00f00000;
                    right = word & 0x0000f000;
                    break;
                case BRQ_SPRITE_NIBBLE_FOURTH:
                    up = above & 0x0000f000;
                    down = below & 0x0000f000;
                    left = word & 0x000f0000;
                    right = word & 0x00000f00;
                    break;
                case BRQ_SPRITE_NIBBLE_FIFTH:
                    up = above & 0x00000f00;
                    down = below & 0x00000f00;
                    left = word & 0x0000f000;
                    right = word & 0x000000f0;
                    break;
                case BRQ_SPRITE_NIBBLE_SIXTH:
                    up = above & 0x000000f0;
                    down = below & 0x000000f0;
                    left = word & 0x00000f00;
                    right = word & 0x0000000f;
                    break;
                case BRQ_SPRITE_NIBBLE_SEVENTH:
                    up = above & 0x0000000f;
                    down = below & 0x0000000f;
                    left = word & 0x000000f0;
                    if (x >= width - 2)
                        right = 0;
                    else
                        right = pixels[1] & 0xf0000000;
                    break;
                case BRQ_SPRITE_NIBBLE_EIGHTH:
                    if (x < width - 1) {
                        above = prev[(x + 1) / 8U];
                        up = above & 0xf0000000;
                        if (y != 1) {
                            below = pixels[width / 8 + 1];
                            down = below & 0xf0000000;
                        }
                        left = word & 15;
                        right = pixels[1] & 0x0f000000;
                    }
                    pixels++;
                    break;
                }
            } while (++x < width);
            for (i = 0; i < width / 8; i++) {
                prev[i] = row[i];
                row[i] = pixels[i];
            }
            above = prev[0];
            up = above & 0xf0000000;
            if (y > 2) {
                below = pixels[width / 8];
                down = below & 0xf0000000;
            } else {
                below = down = 0;
            }
            left = 0;
            right = *pixels & 0x0f000000;
        } while (--y);
        if (!--count)
            break;
        limit += step;
        if (stats->anim_timer < limit) {
            changed = 1;
            break;
        }
        tbl++;
    } while (1);
    stats->anim_timer++;
    return changed;
}
