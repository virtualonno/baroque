#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "item_handlers.inc"

/* 0607e934 */
void brq_update_thrown_item(BrqObject *item)
{
    Vec3Fx position, velocity;
    BrqObjectStats *stats, *other;
    BrqObject *target;
    Uint16 hit = 0;
    Fixed32 distance = 0, vertical;

    stats = brq_object_stats(item);
    if ((item->flags & 0x100) && !item->param) {
        target = brq_trace_actors(item, &g_brq_objects[1], 1);
        if (target) {
            brq_transfer_item_to_target(item, target);
            if (!item->update) return;
            target->flags |= 0x2000;
            other = brq_object_stats(target);
            if ((stats->item & 0xff00) == 0xb00 || other->timer) {
                distance = g_brq_contact.distance;
                hit = 2;
                if (other->timer) brq_show_status_guard(target);
            } else {
                brq_spawn_height_effect(item);
                g_brq_item_hit_actions[(Uint16)(((stats->item & 0xff00) >> 8) - 1)](item, target);
                if (!item->update) return;
            }
        } else if (stats->item == 0x10f) {
            position.x = item->x;
            position.y = item->y;
            position.z = item->z;
            velocity.x = item->velocity.x;
            velocity.y = item->velocity.y;
            velocity.z = item->velocity.z;
            brq_set_velocity(0x100000, item->pitch, item->heading ^ 0x800000, item);
            brq_actor_integrate_velocity((BrqActor *)item);
            brq_update_normal_item(item);
            item->x = position.x;
            item->y = position.y;
            item->z = position.z;
            item->velocity.x = velocity.x;
            item->velocity.y = velocity.y;
            item->velocity.z = velocity.z;
        }
    }
    if (brq_probe_horizontal(item)) {
        hit |= 2;
        if (!distance || distance > g_brq_contact.distance) distance = g_brq_contact.distance;
    }
    hit |= brq_probe_vertical(item);
    vertical = g_brq_contact.distance;
    if (hit) {
        if ((stats->item & 0xff00) == 0xc00 && !item->param &&
            (item->velocity.x || item->velocity.z)) {
            brq_item_impact(item, stats);
            return;
        }
        if (stats->item == 0x110 && item->target) {
            brq_release_object(item);
            return;
        }
        item->flags &= ~0x100;
        if (hit & 2) {
            brq_set_velocity(distance, 0, item->heading, item);
            if (!brq_probe_horizontal(item)) brq_actor_integrate_velocity((BrqActor *)item);
            item->heading ^= 0x800000;
            item->velocity.x = item->velocity.y = item->velocity.z = 0;
            item->sub_state = 192;
            if (item->flags & 0x10000) {
                item->flags &= ~0x10000;
                switch (stats->item & 0xff00) {
                case 0x500:
                    brq_initialize_item(item, 0x503);
                    stats->flags = (stats->flags & ~0x1000) | 0x8000;
                    break;
                case 0x600:
                    brq_initialize_item(item, 0x604);
                    stats->flags = (stats->flags & ~0x1000) | 0x8000;
                    break;
                }
            }
        }
        if (hit & 1) {
            brq_set_velocity(vertical, 0xc00000, 0, item);
            if (!brq_probe_vertical(item)) brq_actor_integrate_velocity((BrqActor *)item);
            item->flags &= ~0x200;
            item->update = brq_update_normal_item;
        }
        if ((stats->item & 0xff00) == 0xb00 && item->update == brq_update_normal_item)
            aaa_play_sfx(0x123, 0, item);
        else
            aaa_play_sfx(g_brq_item_hit_sounds[(Uint16)((stats->item >> 8) - 1)], 0, item);
    } else {
        brq_actor_integrate_velocity((BrqActor *)item);
        if (item->y > 0x400000) {
            brq_release_object(item);
            return;
        }
        item->velocity.y += item->sub_state << 8;
    }
    brq_update_normal_item(item);
}

/* 0607ece8 */
void brq_transfer_item_to_target(BrqObject *item, BrqObject *target)
{
    Uint8 *src, *dst;
    Uint16 i;

    if (brq_object_type(target) > 26) {
        src = (Uint8 *)&brq_object_stats(item)->flags;
        dst = (Uint8 *)&brq_object_stats(target)->flags;
        for (i = 0; i < sizeof(BrqInventorySlot); i++)
            dst[i] = src[i];
        target->flags |= 0x400;
        brq_apply_hit(item, target, 0, 0xfd000000, 0);
        brq_release_object(item);
    }
}

/* 0607ed70 */
void brq_item_impact(BrqObject *item, BrqObjectStats *target)
{
    if (target->item == 0x0c04) {
        g_brq_item_hit_actions[11](item, item);
    } else if (target->item == 0x0c15) {
        g_brq_item_hit_actions[11](item, item);
    } else {
        aaa_play_sfx(0x109, 0x200, item);
        brq_spawn_height_effect(item);
        brq_release_object(item);
    }
}

/* 0607ede0 */
void brq_begin_thrown_item(BrqObject *object)
{
    object->update = brq_check_thrown_item_hit;
    object->param = 0x100000 - (g_brq_thrown_height_adjust << 8);
    brq_set_velocity(object->param, 0, object->heading, object);
    object->state = 0;
    object->movement_heading = 0;
    aaa_play_sfx(0xaa21, 0, 0);
}

/* 0607ee44 */
void brq_check_thrown_item_hit(BrqObject *item)
{
    BrqObject *target;
    Fixed32 angle, delta;
    Uint32 flags;

    if (++item->state > 3) {
        flags = g_brq_objects->flags;
        g_brq_objects->flags |= 0x1000;
        target = brq_nearest_in_arc(item, 0x1800000, 0x8000, 0);
        g_brq_objects->flags = flags;
        if (target && target->shape && brq_object_type(target) <= 26) {
            angle = brq_heading_to_object(item, target) << 16;
            delta = (angle - item->heading) & 0xff0000;
            if (delta) {
                if (delta > 0x800000) {
                    item->movement_heading -= 0x18000;
                    if (item->movement_heading < -0x100000) item->movement_heading = -0x100000;
                    item->heading += item->movement_heading;
                    if (((item->heading - angle) & 0xff0000) > 0x800000) item->heading = angle;
                } else {
                    item->movement_heading += 0x18000;
                    if (item->movement_heading > 0x100000) item->movement_heading = 0x100000;
                    item->heading += item->movement_heading;
                    if (((item->heading - angle) & 0xff0000) < 0x800000) item->heading = angle;
                }
                item->heading &= 0xff0000;
                brq_set_velocity(item->param, 0, item->heading, item);
            }
            if (brq_ground_distance(item, target) < 0x1000000) {
                if (item->y < target->y) {
                    item->velocity.y += 0x18000;
                    if (item->velocity.y > 0x80000) item->velocity.y = 0x80000;
                } else {
                    item->velocity.y -= 0x18000;
                    if (item->velocity.y < -0x80000) item->velocity.y = -0x80000;
                }
            }
        }
    }
    brq_actor_integrate_velocity((BrqActor *)item);
    brq_update_normal_item(item);
    target = brq_trace_object_and_world(item, g_brq_objects + 1, 1);
    if (target == (BrqObject *)1 || item->state > 60) {
        g_brq_item_hit_actions[11](item, item);
    } else if (target) {
        brq_transfer_item_to_target(item, target);
        if (item->update) g_brq_item_hit_actions[11](item, target);
    }
}
