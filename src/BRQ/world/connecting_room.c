#include "baroque/brq_internal.h"
#include "baroque/brq_dungeon.h"

/* 0607064c */
BrqRoom *brq_find_placed_room(void)
{
    BrqRoom *room = g_brq_dungeon->rooms;
    Uint16 n = g_brq_dungeon->count;
    Uint16 flags;

    do {
        flags = room->flags;
        if ((flags & 0x3000) == BRQ_ROOM_PLACED) {
            return room;
        }
        room++;
    } while (--n);
    return NULL;
}

/* 06070688 */
BrqRoom *brq_place_connecting_room(Uint16 direction, Uint16 x, Uint16 z, Uint16 link)
{
    Uint16 pass, count, retry, left, top;
    BrqRoom *room, *end;
    BrqExit *exit;
    int eligible;

    for (pass = 0; pass < 2; pass++) {
        retry = 0;
        room = g_brq_dungeon->rooms;
        count = g_brq_dungeon->count;
        end = room + count;
        room += brq_random_range(0, count - 1);
        do {
            if (!pass) {
                eligible = (room->flags & 0x2003) == 1;
            } else {
                eligible = !(room->flags & 0x2002);
            }
            if (eligible) {
                exit = brq_find_exit(room, direction);
                if (exit) {
                    left = x - (exit->x >> 3);
                    top = z - (exit->z >> 3);
                    if (brq_room_fits(room, left, top, 7, 7)) {
                        brq_place_room(room, left, top);
                        exit->flags |= link | BRQ_EXIT_LINKED;
                        return room;
                    }
                }
                if (!pass) retry = 1;
            }
            if (++room == end) room = g_brq_dungeon->rooms;
        } while (--count);
        if (retry) return (BrqRoom *)1;
    }
    return NULL;
}

/* 060707d4 */
BrqExit *brq_find_exit(BrqRoom *room, Uint16 direction)
{
    Uint16 n = room->exit_count;
    BrqExit *exit;

    if (n) {
        exit = room->exits;
        do {
            if (direction == (exit->flags & BRQ_EXIT_DIRECTION)) {
                return exit;
            }
            exit++;
        } while (--n);
    }
    return NULL;
}

/* 0607080c */
void brq_link_rooms(void)
{
    BrqRoom *room;
    BrqExit *exit;
    Uint16 rooms, n;

    room = g_brq_dungeon->rooms;
    rooms = g_brq_dungeon->count;
    do {
        exit = room->exits;
        n = room->exit_count;
        while (n) {
            if (exit->flags & 255) {
                brq_pair_exit(room, exit);
            }
            exit++;
            n--;
        }
        room++;
    } while (--rooms);

    room = g_brq_dungeon->rooms;
    rooms = g_brq_dungeon->count;
    do {
        if (room->flags & BRQ_ROOM_PLACED) {
            exit = room->exits;
            n = room->exit_count;
            while (n) {
                if (!(exit->flags & BRQ_EXIT_LINKED)) {
                    Uint16 direction = exit->flags - 0x100;

                    brq_route_room_exit(exit, direction & BRQ_EXIT_DIRECTION);
                }
                exit++;
                n--;
            }
        }
        room++;
    } while (--rooms);

    room = g_brq_dungeon->rooms;
    rooms = g_brq_dungeon->count;
    do {
        if (room->flags & BRQ_ROOM_PLACED) {
            exit = room->exits;
            n = room->exit_count;
            while (n) {
                if (!(exit->flags & BRQ_EXIT_LINKED)) {
                    brq_seal_exit(exit);
                }
                exit++;
                n--;
            }
        }
        room++;
    } while (--rooms);
}

/* 06070928 */
void brq_pair_exit(BrqRoom *room, BrqExit *exit)
{
    Uint16 id = exit->flags & 255;
    BrqRoom *other = g_brq_dungeon->rooms;
    Uint16 rooms = g_brq_dungeon->count;
    BrqExit *match;
    Uint16 n;

    do {
        if (other != room) {
            match = other->exits;
            n = other->exit_count;
            do {
                if (id == (match->flags & 255)) {
                    switch (exit->flags & BRQ_EXIT_DIRECTION) {
                    case BRQ_EXIT_NORTH:
                        brq_join_vertical(match, exit);
                        break;
                    case BRQ_EXIT_SOUTH:
                        brq_join_vertical(exit, match);
                        break;
                    case BRQ_EXIT_WEST:
                        brq_join_horizontal(match, exit);
                        break;
                    case BRQ_EXIT_EAST:
                        brq_join_horizontal(exit, match);
                        break;
                    }
                    match->flags &= 0xff00;
                    exit->flags &= 0xff00;
                    return;
                }
                match++;
            } while (--n);
        }
        other++;
    } while (--rooms);
}

/* 060709f8 */
void brq_join_vertical(BrqExit *start, BrqExit *end)
{
    Sint16 x = start->x;
    Sint16 z = start->z + 1;
    Sint16 length = end->z - z - 1;
    Sint16 offset;

    brq_set_tile(x, z, 0xfb);
    z++;
    while (--length) {
        if ((z & 7) == 7 && (offset = end->x - start->x) != 0) {
            if (offset < 0) {
                offset = -offset;
                brq_set_tile(x, z, 0xf1);
                x--;
                while (--offset) {
                    brq_set_tile(x, z, 0xed);
                    x--;
                }
                brq_set_tile(x, z, 0xee);
            } else {
                brq_set_tile(x, z, 0xf0);
                x++;
                while (--offset) {
                    brq_set_tile(x, z, 0xed);
                    x++;
                }
                brq_set_tile(x, z, 0xef);
            }
            z++;
            if (!--length) {
                break;
            }
        }
        brq_set_tile(x, z, 0xec);
        z++;
    }
    brq_set_tile(x, z, 0xfc);
}

/* 06070b24 */
void brq_join_horizontal(BrqExit *start, BrqExit *end)
{
    Sint16 x = start->x + 1;
    Sint16 z = start->z;
    Sint16 length = end->x - x - 1;
    Sint16 offset;

    brq_set_tile(x, z, 0xfd);
    x++;
    while (--length) {
        if ((x & 7) == 7 && (offset = end->z - start->z) != 0) {
            if (offset < 0) {
                offset = -offset;
                brq_set_tile(x, z, 0xf1);
                z--;
                while (--offset) {
                    brq_set_tile(x, z, 0xec);
                    z--;
                }
                brq_set_tile(x, z, 0xee);
            } else {
                brq_set_tile(x, z, 0xef);
                z++;
                while (--offset) {
                    brq_set_tile(x, z, 0xec);
                    z++;
                }
                brq_set_tile(x, z, 0xf0);
            }
            x++;
            if (!--length) {
                break;
            }
        }
        brq_set_tile(x, z, 0xed);
        x++;
    }
    brq_set_tile(x, z, 0xfe);
}

/* 06070c50 */
void brq_set_tile(Uint16 x, Uint16 z, Uint16 tile)
{
    Uint16 index = x + z * BRQ_GRID_WIDTH;

    g_brq_floor_grid[index] = (g_brq_floor_grid[index] & 0xffffff00) | tile;
}
