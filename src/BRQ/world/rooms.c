#include "baroque/brq_internal.h"
#include "baroque/brq_vram.h"
#include "baroque/brq_dungeon.h"

typedef struct BrqRoomExtension {
    Uint16 room;
    BrqRoomEntry *entries;
    Uint16 count;
} BrqRoomExtension;

BrqDungeon *g_brq_dungeon __attribute__((section(".b0"))) = 0;
BrqShadeCache g_brq_shade_cache[2] __attribute__((section(".b1"))) = { 0 };
Uint32 g_brq_floor_grid[BRQ_GRID_WIDTH * BRQ_GRID_WIDTH] __attribute__((section(".xbss"))) = { 0 };
Uint16 g_brq_lighting_phase __attribute__((section(".b2"))) = 0;
Uint8 g_brq_sector_rooms[BRQ_SECTORS * BRQ_SECTORS] __attribute__((section(".b3"))) = { 0 };

/* 0606fb50 */
void brq_set_dungeon(BrqDungeon *dungeon)
{
    g_brq_dungeon = dungeon;
}

/* 0606fb60 */
BrqRoom *brq_room(Uint16 index)
{
    BrqRoom *room;

    if (index < g_brq_dungeon->count) {
        room = &g_brq_dungeon->rooms[index];
    } else {
        room = NULL;
    }
    return room;
}

/* 0606fb90 */
Uint16 brq_room_index(BrqRoom *room)
{
    return ((Uint32)room - (Uint32)g_brq_dungeon->rooms) / sizeof(BrqRoom);
}

/* 0606fbb4 */
Uint16 brq_room_count(void)
{
    return g_brq_dungeon->count;
}

/* 0606fbcc */
void brq_set_room_mode(Uint16 index, Uint16 mode)
{
    BrqRoom *room;

    if (index < g_brq_dungeon->count) {
        room = &g_brq_dungeon->rooms[index];
        if (mode) {
            room->flags = (room->flags & 0xff00) | 0x71;
        } else {
            room->flags |= 2;
        }
    }
}

/* 0606fc10 */
void brq_extend_rooms(BrqRoomExtension *ext, Uint16 count)
{
    Uint16 pass, n;
    BrqRoomEntry *dst, *src, *start;
    BrqRoom *room;

    dst = BRQ_LWRAM_ROOM_LIST_PTR;
    do {
        start = dst;
        if (ext->room >= g_brq_dungeon->count) {
            return;
        }
        room = &g_brq_dungeon->rooms[ext->room];
        for (pass = 0; pass < 2; pass++) {
            if (pass == 0) {
                src = room->entries;
                n = room->entry_count;
            } else {
                src = ext->entries;
                n = ext->count;
            }
            while (n) {
                dst->id = src->id;
                dst->data = src->data;
                dst++;
                src++;
                n--;
            }
        }
        room->entries = start;
        room->entry_count += ext->count;
        ext++;
    } while (--count);
}

/* 0606fcb0 */
void brq_generate_layout(Uint16 floor)
{
    brq_reset_layout();
    brq_build_room_chain(floor);
    brq_link_rooms();
}

/* 0606fce4 */
void brq_reset_layout(void)
{
    BrqRoom *room;
    BrqExit *exit;
    Uint8 *sector;
    Uint32 *cell;
    Uint16 n, remaining, exits;
    Uint16 origin, x, z;

    /* The occupancy grid is cleared four packed sector indices at a time. */
    cell = (Uint32 *)g_brq_sector_rooms;
    for (remaining = 0; remaining < 16; remaining++) {
        *cell++ = 0xffffffff;
    }
    cell = g_brq_floor_grid;
    for (remaining = 0; remaining < BRQ_GRID_WIDTH * BRQ_GRID_WIDTH; remaining++) {
        *cell++ = 0xffffff;
    }
    room = g_brq_dungeon->rooms;
    remaining = g_brq_dungeon->count;
    do {
        room->flags &= 0xff;
        n = room->sector_count;
        sector = room->sectors;
        origin = *sector;
        x = (origin & 7) << 3;
        z = origin & 0xf8;
        do {
            *sector++ -= origin;
        } while (--n);
        exit = room->exits;
        exits = room->exit_count;
        if (exits) {
            do {
                exit->flags &= BRQ_EXIT_DIRECTION;
                exit->x -= x;
                exit->z -= z;
                exit++;
            } while (--exits);
        }
        room++;
    } while (--remaining);
}
