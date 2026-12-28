#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/brq_dungeon.h"

void brq_restore_and_warp(BrqObject *item, BrqObject *target)
{
    if (target == g_brq_objects)
        brq_restore_points(3);
    brq_warp_to_exit(item, target);
}

void brq_warp_to_exit(BrqObject *item, BrqObject *target)
{
    Uint16 room;

    room = g_brq_stage_key & 0xff00;
    if (!room || room == 0x300) {
        if (target == g_brq_objects)
            aaa_play_sfx(0x10f, 0, NULL);
        else
            aaa_play_sfx(0x130, 0, NULL);
        brq_draw_message(g_brq_msg_warp_failed, 0, 0);
    } else if (g_brq_exit_marker) {
        room = brq_object_sector_room(g_brq_exit_marker);
        if (brq_object_room(target) == room) {
            if (target == g_brq_objects)
                aaa_play_sfx(0x10f, 0, NULL);
            else
                aaa_play_sfx(0x130, 0, NULL);
            brq_draw_message(g_brq_msg_warp_failed, 0, 0);
        } else {
            aaa_play_sfx(0xaaa6, 0, NULL);
            brq_place_in_room(target, room);
            brq_draw_message(g_brq_msg_warp_room, 0, 0);
        }
    }
    brq_release_object(item);
}

void brq_warp_random_room(BrqObject *item, BrqObject *target)
{
    Uint16 room;

    if (target == g_brq_objects)
        brq_restore_points(3);
    room = g_brq_stage_key & 0xff00;
    if (!room || room == 0x300) {
        if (target == g_brq_objects)
            aaa_play_sfx(0x10f, 0, NULL);
        else
            aaa_play_sfx(0x130, 0, NULL);
        brq_draw_message(g_brq_msg_warp_failed, 0, 0);
        brq_release_object(item);
        return;
    }
    if (g_brq_exit_marker) {
        room = brq_object_sector_room(g_brq_exit_marker);
        if (brq_object_room(target) == room) {
            if (target == g_brq_objects)
                aaa_play_sfx(0x10f, 0, NULL);
            else
                aaa_play_sfx(0x130, 0, NULL);
            brq_draw_message(g_brq_msg_warp_failed, 0, 0);
            brq_release_object(item);
            return;
        }
    }
    aaa_play_sfx(0xaaa6, 0, NULL);
    room = brq_pick_spawn_room(target, 0x80ff);
    if (room != 0xffff && brq_place_in_room(target, room)) {
        brq_draw_message(g_brq_msg_warp_room, 0, 0);
        brq_release_object(item);
    } else {
        brq_warp_to_exit(item, target);
    }
}

void brq_warp_to_floor_item(BrqObject *item, BrqObject *target)
{
    BrqObject *other;
    BrqObjectStats *stats;
    Uint16 room;

    if (target == g_brq_objects)
        brq_restore_points(3);
    room = g_brq_stage_key & 0xff00;
    if (!room || room == 0x300) {
        brq_release_object(item);
        return;
    }
    other = &g_brq_objects[1];
    do {
        stats = brq_object_stats(other);
        if (item != other && other->shape && !stats->type && stats->item) {
            room = brq_object_sector_room(other);
            if (brq_object_sector_room(target) == room) {
                if (target == g_brq_objects)
                    aaa_play_sfx(0x10f, 0, NULL);
                else
                    aaa_play_sfx(0x130, 0, NULL);
                brq_draw_message(g_brq_msg_warp_failed, 0, 0);
                brq_release_object(item);
                return;
            }
            if (room != 255 && brq_room_allowed(other, 255, brq_room(room)) &&
                brq_place_in_room(target, room)) {
                aaa_play_sfx(0xaaa6, 0, NULL);
                brq_draw_message(g_brq_msg_warp_room, 0, 0);
                brq_release_object(item);
                return;
            }
        }
        other++;
    } while (other < &g_brq_objects[65]);
    brq_warp_to_exit(item, target);
}

void brq_warp_to_marked_exit(BrqObject *item, BrqObject *target)
{
    Uint16 room;

    if (target == g_brq_objects)
        brq_restore_points(3);
    if (!g_brq_exit_marker) {
        if (target == g_brq_objects)
            aaa_play_sfx(0x10f, 0, NULL);
        else
            aaa_play_sfx(0x130, 0, NULL);
        brq_draw_message(g_brq_msg_warp_failed, 0, 0);
        brq_release_object(item);
        return;
    }
    room = brq_object_sector_room(g_brq_exit_marker);
    if (brq_object_room(target) == room) {
        if (target == g_brq_objects)
            aaa_play_sfx(0x10f, 0, NULL);
        else
            aaa_play_sfx(0x130, 0, NULL);
        brq_draw_message(g_brq_msg_warp_failed, 0, 0);
        brq_release_object(item);
        return;
    }
    if (brq_room(room)->flags & 0x4000) {
        aaa_play_sfx(0xaaa6, 0, NULL);
        brq_warp_to_exit(item, target);
    } else {
        brq_draw_message(g_brq_msg_warp_failed, 0, 0);
        brq_release_object(item);
        if (target == g_brq_objects)
            aaa_play_sfx(0x10f, 0, NULL);
        else
            aaa_play_sfx(0x130, 0, NULL);
    }
}
