#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

/* 0608259c */
void brq_use_area_item(BrqObject *item)
{
    brq_dispatch_area_item(item, g_brq_objects);
}

/* 060825b8 */
void brq_dispatch_area_item(BrqObject *item, BrqObject *target)
{
    Uint16 index;
    BrqItemAction action;

    index = (brq_object_stats(item)->item & 255) - 1;
    action = g_brq_area_actions[index];
    if (action) {
        action(item, target);
    }
}

/* 060825f8 */
void brq_radius_attack(BrqObject *item, BrqObject *target)
{
    Vec3Fx origin, pos;
    BrqObject *other;
    Fixed32 distance;

    brq_spawn_effect_pair(target);
    brq_set_object_effect(item, g_brq_radius_attack_power, 1);
    origin.y = pos.y = 0;
    origin.x = item->x;
    origin.z = item->z;
    other = &g_brq_objects[1];
    do {
        if (other != target && brq_object_has_shape(other) && brq_object_type(other) <= 26) {
            pos.x = other->x;
            pos.z = other->z;
            distance = MTH_Distance(&origin, &pos) - 640 * FIXED_ONE;
            distance -= other->shape->bounds->radius;
            if (distance <= 0) {
                brq_apply_hit(item, other, 0, 0xff000000, 0);
            }
        }
        other++;
    } while (other < &g_brq_objects[15]);
    brq_spoil_nearby_items(target, 640 * FIXED_ONE);
    brq_release_object(item);
}

/* 060826f0 */
void brq_apply_room_effect(BrqObject *item, BrqObject *target, Uint16 power, Uint16 flags)
{
    Uint16 room;
    BrqObject *other;
    BrqObjectStats *stats;

    other = &g_brq_objects[1];
    room = brq_object_room(target);
    brq_set_object_effect(item, power, flags);
    do {
        if (other != target && brq_object_has_shape(other) && brq_object_type(other) <= 26) {
            stats = brq_object_stats(other);
            if (!(other->shape && !stats->type && stats->item) && !(other->flags & 0x1000)) {
                if (room == 0xffff) {
                    if (brq_ground_distance(target, other) < 640 * FIXED_ONE) {
                        brq_apply_hit(item, other, 0, 0xff000000, 0);
                    }
                } else if (room == brq_object_room(other)) {
                    brq_apply_hit(item, other, 0, 0xff000000, 0);
                }
            }
        }
        other++;
    } while (other < &g_brq_objects[15]);
}

/* 060827f4 */
void brq_room_blast(BrqObject *item, BrqObject *target)
{
    brq_emit_hit_scatter(target);
    brq_spawn_effect_pair(target);
    brq_spawn_effect(target, brq_emit_particle_ring);
    aaa_play_sfx(0x126, 0x200, target);
    brq_apply_room_effect(item, target, g_brq_room_blast_power, 1);
    brq_spoil_nearby_items(target, 0);
    brq_release_object(item);
}

void brq_room_fire_attack(BrqObject *item, BrqObject *target)
{
    brq_apply_room_effect(item, target, g_brq_room_fire_power, 0x0001);
    brq_spoil_nearby_items(target, 0);
    brq_release_object(item);
}

void brq_room_element_b_attack(BrqObject *item, BrqObject *target)
{
    brq_apply_room_effect(item, target, g_brq_room_element_b_power, 0x0002);
    brq_release_object(item);
}

void brq_room_element_c_attack(BrqObject *item, BrqObject *target)
{
    brq_apply_room_effect(item, target, g_brq_room_element_c_power, 0x0004);
    brq_release_object(item);
}

void brq_room_paralysis(BrqObject *item, BrqObject *target)
{
    brq_apply_room_effect(item, target, 0, 0x0100);
    brq_release_object(item);
}

void brq_room_confusion(BrqObject *item, BrqObject *target)
{
    brq_apply_room_effect(item, target, 0, 0x0200);
    brq_release_object(item);
}

void brq_room_poison(BrqObject *item, BrqObject *target)
{
    brq_apply_room_effect(item, target, 0, 0x0400);
    brq_release_object(item);
}

void brq_room_blindness(BrqObject *item, BrqObject *target)
{
    brq_apply_room_effect(item, target, 0, 0x0800);
    brq_release_object(item);
}

void brq_room_weakness(BrqObject *item, BrqObject *target)
{
    brq_apply_room_effect(item, target, 0, 0x1000);
    brq_release_object(item);
}

void brq_room_delusion(BrqObject *item, BrqObject *target)
{
    brq_apply_room_effect(item, target, 0, 0x2000);
    brq_release_object(item);
}

void brq_room_slow(BrqObject *item, BrqObject *target)
{
    brq_apply_room_effect(item, target, 0, 0x4000);
    brq_release_object(item);
}
