#include "baroque/brq_internal.h"
#include "baroque/brq_dungeon.h"

typedef struct BrqFloorId { Uint16 floor; } BrqFloorId;
typedef BrqFloorId BrqFloorIdAlias __attribute__((__may_alias__));

/* 0606fdd0 */
void brq_build_room_chain(Uint16 remaining)
{
    BrqRoom *room, *end, *current;
    Uint16 link;
    BrqExit *exit, *limit;
    Uint16 x, z, i, count, direction, max, group;

    link = 1;
    group = ((BrqFloorIdAlias *)&g_brq_stage_key)->floor & 0xff00;
    if (!group || group == 0x300) {
        z = x = 0;
    } else {
        x = z = 3;
    }

    /* Use the designated first room, or search from a random room. */
    room = g_brq_dungeon->rooms;
    for (i = 0; i < g_brq_dungeon->count; i++, room++) {
        if (room->flags & 1)
            break;
    }
    if (i == g_brq_dungeon->count) {
        room = g_brq_dungeon->rooms;
        end = room + i;
        room += brq_random_range(0, i - 1);
        while (room->flags & 2) {
            if (++room == end)
                room = g_brq_dungeon->rooms;
            if (!--i)
                break;
        }
    }
    for (;;) {
        if (!(g_brq_stage_key & 0xff00) || (g_brq_stage_key & 0xff00) == 0x300)
            max = 7;
        else
            max = 6;
        i = brq_room_fits(room, x, z, max, max);
        if (i) {
            brq_place_room(room, x, z);
            remaining--;
            break;
        }
        i = brq_random_range(0, 31);
        x += i;
        x &= 7;
        if (x == 7)
            x = 6;
        else if (!x)
            x = 1;
        z += (i & 24) >> 3;
        z &= 7;
        if (z == 7)
            z = 6;
        else if (!z)
            z = 1;
    }
    if (!remaining)
        return;

    /* Extend the chain through a free exit until all rooms are placed. */
    current = room;
restart:
    count = current->exit_count;
    if (!count)
        return;
    exit = current->exits;
    limit = exit + count;
    exit += brq_random_range(0, count - 1);
    for (;;) {
        if (!(exit->flags & 0x3000)) {
            direction = exit->flags & BRQ_EXIT_DIRECTION;
            z = direction >> 8;
            x = (exit->x >> 3) + g_brq_exit_offsets[z].x;
            z = (exit->z >> 3) + g_brq_exit_offsets[z].z;
            if (x > 7 || z > 7) {
                exit->flags |= 0x1000;
            } else {
                end = brq_place_connecting_room(direction ^ 0x200, x, z, link);
                if (end) {
                    if (end != (BrqRoom *)1) {
                        exit->flags |= BRQ_EXIT_LINKED | link;
                        if (!--remaining)
                            return;
                        link++;
                        current = end;
                        goto restart;
                    }
                } else {
                    exit->flags |= 0x1000;
                }
            }
        }
        if (!--count) {
            current->flags |= 0x1000;
            current = brq_find_placed_room();
            if (!current)
                return;
            goto restart;
        }
        if (++exit == limit)
            exit = current->exits;
    }
}
