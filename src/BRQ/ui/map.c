#include "baroque/sys.h"
#include "baroque/bright.h"
#include "baroque/brq_vram.h"
#include "baroque/brq_dungeon.h"
#include "baroque/brq_hud.h"
#include "saturn/scl.h"

#define MAP_PIXELS BRQ_LWRAM_MAP_PIXELS_U32
#define MAP_VISIBLE 0x80000000UL

/* 06074b90 */
void brq_open_map(void)
{
    g_brq_overlay_state.update = brq_init_map;
}

/* 06074ba8 */
void brq_init_map(void)
{
    SCL_SetWindow(1, 112, 72, 240, 200);
    SCL_SetWindowMode(0x8000, 1, 0, 1);
    SCL_EnableWindow(0x8000, 1);
    SCL_SetColMixMode(0, 0, 0);
    SCL_SetColMixRate(4, 12);
    SCL_EnableColMix(4);
    SCL_FillColRam(97, 0x7fff, 1, 4);
    SCL_FillColRam(98, 0x0c1f, 1, 4);
    SCL_FillColRam(99, 0x7ca5, 1, 4);
    brq_clear_map_pixels();
    brq_draw_map();
    brq_show_map_tiles();
    g_brq_overlay_state.update = brq_update_map;
    g_brq_overlay_state.state.frame = 0xf8;
}

/* 06074c74 */
void brq_update_map(void)
{
    if (!(g_brq_pads[0].held & g_brq_map_button)) {
        brq_hide_map_tiles();
        SCL_DisableColMix(4);
        SCL_DisableWindow(0x8000, 1);
        g_brq_overlay_state.update = NULL;
        text_clear_sub_window();
        return;
    }
    if (!(++g_brq_overlay_timer & 0x80)) {
        if (g_brq_overlay_timer < 8) {
            SCL_FillColRam(98, 0x0c1f, 1, 4);
            SCL_FillColRam(99, 0x5ef7, 1, 4);
        } else {
            SCL_FillColRam(98, 0x5ef7, 1, 4);
            SCL_FillColRam(99, 0x7ca5, 1, 4);
        }
        g_brq_overlay_timer &= 15;
    }
}

/* 06074d30 */
void brq_clear_map_pixels(void)
{
    Uint32 *p = MAP_PIXELS;

    do {
        *p++ = 0;
    } while (p < MAP_PIXELS + 2048);
}

/* 06074d50 */
void brq_show_map_tiles(void)
{
    Uint16 *row;
    Uint16 x, y, tile;

    for (y = 8; y < 64; y++) {
        row = BRQ_LWRAM_HUD_MAP_U16 + (y << 6);
        for (x = 0; x < 64; x++) {
            *row++ = 0;
        }
    }
    tile = 0x6600;
    for (y = 0; y < 16; y++) {
        row = BRQ_LWRAM_HUD_MAP_AT_U16(0x1CUL) + (y + 9) * 64;
        for (x = 0; x < 16; x++) {
            *row++ = tile;
            tile++;
        }
    }
    brq_flush_hud();
}

/* 06074ddc */
void brq_hide_map_tiles(void)
{
    Uint16 *row;
    Uint16 x, y;

    for (y = 0; y < 16; y++) {
        row = BRQ_LWRAM_HUD_MAP_AT_U16(0x1CUL) + (y + 9) * 64;
        for (x = 0; x < 16; x++) {
            *row++ = 0;
        }
    }
    brq_flush_hud();
}

/* 06074e2c */
void brq_draw_map(void)
{
    BrqRoom *room;
    BrqExit *exit;
    Uint8 *tiles, *sectors;
    Uint16 rooms, map_cell, height, count, index;
    Uint16 marker, x, z;
    Uint32 *cell, *pixel;
    Uint32 color;

    room = brq_room(0);
    rooms = brq_room_count();
    do {
        tiles = room->tiles;
        sectors = room->sectors;
        if (room->flags & 0x4000) {
            x = (*sectors & 7) << 3;
            x += tiles[0];
            z = *sectors & 0xf8;
            z += tiles[1];
            index = x + (z << 6);
            map_cell = tiles[2];
            height = tiles[3];
            tiles += 4;
            do {
                cell = &g_brq_floor_grid[index];
                count = map_cell;
                do {
                    if (*tiles != 255) {
                        if (*cell & MAP_VISIBLE) {
                            height = 1;
                            break;
                        }
                        *cell |= MAP_VISIBLE;
                    }
                    tiles++;
                    cell++;
                } while (--count);
                index += 64;
            } while (--height);
            if (!count && (count = room->exit_count) != 0) {
                exit = room->exits;
                do {
                    if (exit->flags & BRQ_EXIT_LINKED) {
                        index = exit->z << 6;
                        index += exit->x;
                        switch (exit->flags & BRQ_EXIT_DIRECTION) {
                        case BRQ_EXIT_NORTH:
                            index -= 64;
                            break;
                        case BRQ_EXIT_EAST:
                            index++;
                            break;
                        case BRQ_EXIT_SOUTH:
                            index += 64;
                            break;
                        case BRQ_EXIT_WEST:
                            index--;
                            break;
                        }
                        g_brq_floor_grid[index] |= MAP_VISIBLE;
                    }
                    exit++;
                } while (--count);
            }
        }
        room++;
    } while (--rooms);

    x = (g_brq_objects[0].x >> 23) + 32;
    z = 31 - (g_brq_objects[0].z >> 23);
    map_cell = x + (z << 6);
    if (g_brq_exit_marker) {
        x = (g_brq_exit_marker->x >> 23) + 32;
        z = 31 - (g_brq_exit_marker->z >> 23);
        marker = x + (z << 6);
        if (!(g_brq_floor_grid[marker] & MAP_VISIBLE)) {
            marker = 0xffff;
        }
    } else {
        marker = 0xffff;
    }
    /* Four by four map squares fit in each 8x8, 4-bit background tile. */
    cell = g_brq_floor_grid;
    for (index = 0; index < 4096; index++) {
        if (*cell++ & MAP_VISIBLE) {
            pixel = MAP_PIXELS + (((index >> 4) & 0xfff0) + ((index & 63) >> 2)) * 8;
            if (index == map_cell) {
                color = 0x22000000;
            } else if (index == marker) {
                color = 0x33000000;
            } else {
                color = 0x11000000;
            }
            color >>= (index & 3) << 3;
            pixel += ((index >> 6) & 3) * 2;
            *pixel++ |= color;
            *pixel |= color;
        }
    }
    SCL_CopyReg(BRQ_VRAM_MAP_CELLS_PTR, MAP_PIXELS, 0x2000);
}
