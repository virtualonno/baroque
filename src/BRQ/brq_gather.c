#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/brq_dungeon.h"

/* 06082b84 */
void brq_gather_room(BrqObject *item, BrqObject *target)
{
    BrqObject *other;
    BrqObjectStats *stats;
    BrqRoom *room;
    Uint16 number, cell;
    Uint32 tile;
    Sint16 x, z, left, width, height;

    aaa_play_sfx(0xaaa6, 0, NULL);
    number = brq_object_room(target);
    if (number != 0xffff) {
        room = brq_room(number);
        if ((room->flags & BRQ_ROOM_PLACED) && !brq_room_allowed(item, 255, room))
            goto done;
    }
    other = &g_brq_objects[1];
    if (number == 0xffff) {
        /* Outside rooms, scan a 13 by 13 square centered on the target. */
        x = (target->x >> 23) + 32;
        z = 25 - (target->z >> 23);
        x -= 6;
        left = x;
        height = width = 13;
        do {
            do {
                if (x >= 0 && z >= 0 && x < 64 && z < 64) {
                    tile = g_brq_floor_grid[z * BRQ_GRID_WIDTH + x] & 255;
                    if (tile != 255 && tile > 235) {
                        cell = z * BRQ_GRID_WIDTH + x;
                        brq_center_on_tile(item, cell);
                        if (brq_can_place_on_tile(item, cell, g_brq_floor_grid)) {
                            other = brq_find_warp_candidate(target, other, number, 0);
                            if (!other)
                                goto done;
                            brq_center_on_tile(other, cell);
                            if (other >= &g_brq_objects[15]) {
                                other->y = 0;
                            } else {
                                stats = brq_object_stats(other);
                                if (other->shape && !stats->type && stats->item)
                                    other->y = 0;
                            }
                            brq_spawn_effect(other, brq_start_large_flash);
                            if (++other == &g_brq_objects[65])
                                goto done;
                        }
                    }
                }
                x++;
            } while (--width);
            width = 13;
            z++;
            x = left;
        } while (--height);
    } else {
        do {
            other = brq_find_warp_candidate(target, other, number, 0);
            if (!other)
                break;
            if (brq_place_in_room(other, number)) {
                if (other >= &g_brq_objects[15]) {
                    other->y = 0;
                } else {
                    stats = brq_object_stats(other);
                    if (other->shape && !stats->type && stats->item)
                        other->y = 0;
                }
                brq_spawn_effect(other, brq_start_large_flash);
            }
            other++;
        } while (other < &g_brq_objects[65]);
    }
done:
    brq_release_object(item);
}
