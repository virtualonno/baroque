#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

/* 06084464 */
void brq_hit_new_target(BrqObject *item, BrqObject *target)
{
    if (target != item->target) {
        item->target = target;
        aaa_play_sfx(0x130, 0, 0);
        brq_draw_message(g_brq_msg_hit_damage, brq_apply_hit(item, target, 0, 0xff000000, 0), 0);
    }
}

/* 060844c4 */
void brq_apply_status_01(BrqObject *item, BrqObject *target)
{
    brq_apply_status(target, 0x01000000);
    brq_release_object(item);
}

/* 060844f4 */
void brq_apply_status_02(BrqObject *item, BrqObject *target)
{
    brq_apply_status(target, 0x02000000);
    brq_release_object(item);
}

/* 06084524 */
void brq_apply_status_04(BrqObject *item, BrqObject *target)
{
    brq_apply_status(target, 0x04000000);
    brq_release_object(item);
}

/* 06084554 */
void brq_apply_status_08(BrqObject *item, BrqObject *target)
{
    brq_apply_status(target, 0x08000000);
    brq_release_object(item);
}

/* 06084584 */
void brq_apply_status_10(BrqObject *item, BrqObject *target)
{
    brq_apply_status(target, 0x10000000);
    brq_release_object(item);
}

/* 060845b4 */
void brq_apply_status_20(BrqObject *item, BrqObject *target)
{
    brq_apply_status(target, 0x20000000);
    brq_release_object(item);
}

/* 060845e4 */
void brq_apply_status_40(BrqObject *item, BrqObject *target)
{
    brq_apply_status(target, 0x40000000);
    brq_release_object(item);
}

void brq_convert_target_to_flesh(BrqObject *item, BrqObject *target)
{
    aaa_play_sfx(0xaa0f, 0, 0);
    brq_convert_to_floor_item(target, brq_roll_item_key(0x600), 0x1000);
    brq_release_object(item);
}

/* 06084670 */
void brq_start_item_timer(BrqObject *item, BrqObject *target)
{
    brq_draw_message(g_brq_msg_item_effect, 0, BRQ_MENU_TEXT_ADDR(0x4fc));
    aaa_play_sfx(0xaa29, 0x200, item);
    brq_object_stats(target)->timer = 300;
    brq_release_object(item);
}

/* 060846d0 */
void brq_reduce_to_one_hp(BrqObject *item, BrqObject *target)
{
    BrqObjectStats *stats;
    Uint16 damage;

    aaa_play_sfx(0x130, 0, 0);
    stats = brq_object_stats(target);
    if (stats->hp > 1) {
        damage = stats->hp - 1;
    } else {
        damage = 0;
    }
    brq_change_hp(target, -damage);
    brq_release_object(item);
}

/* 06084734 */
void brq_launch_item(BrqObject *item, BrqObject *target)
{
    aaa_play_sfx(0x127, 0, 0);
    item->y = -FIXED_ONE;
    item->velocity.y = 8 * FIXED_ONE;
    if (brq_probe_vertical(item)) {
        brq_spawn_actor(target);
    }
    brq_release_object(item);
}

/* 06084794 */
void brq_use_target_action(BrqObject *item, BrqObject *target)
{
    brq_show_target_hp(target);
    brq_release_object(item);
}

/* 060847bc */
void brq_dispatch_item_hit(BrqObject *item, BrqObject *target)
{
    Uint16 index;
    BrqItemAction action;

    index = (brq_object_stats(item)->item & 255) - 1;
    action = g_brq_weapon_hit_actions[index];
    if (action) {
        action(item, target);
    }
}

/* 060847fc */
void brq_directed_hit(BrqObject *item, BrqObject *target)
{
    aaa_play_sfx(0xaa18, 0, 0);
    brq_draw_message(g_brq_msg_hit_damage, brq_apply_hit(item, target, 0, item->heading, 0x800c0000), 0);
    brq_release_object(item);
}

/* 0608485c */
void brq_start_delayed_hit(BrqObject *item, BrqObject *target)
{
    aaa_play_sfx(0xaa23, 0, 0);
    brq_draw_message(g_brq_msg_hit_damage, brq_apply_hit(item, target, 0, 0xff000000, 0), 0);
    item->state = 2;
    item->update = brq_finish_delayed_hit;
    item->target = target;
}

/* 060848c8 */
void brq_finish_delayed_hit(BrqObject *item)
{
    BrqObject *target;

    if (--item->state == 0) {
        target = item->target;
        if (target->update && !(target->flags & 0x1000)) {
            brq_item_hit(item, target);
        } else {
            brq_release_object(item);
        }
    }
}

/* 06084918 */
void brq_hit_next_target(BrqObject *item, BrqObject *target)
{
    if (target != item->target) {
        item->target = target;
        aaa_play_sfx(0xaa23, 0, 0);
        brq_draw_message(g_brq_msg_hit_damage, brq_apply_hit(item, target, 0, 0xff000000, 0), 0);
    }
}

/* 0608497c */
void brq_start_spread_hit(BrqObject *item, BrqObject *target)
{
    aaa_play_sfx(0xaa23, 0, 0);
    brq_draw_message(g_brq_msg_hit_damage, brq_apply_hit(item, target, 0, 0xff000000, 0), 0);
    item->target = target;
    item->param = 0;
    item->spread.word = 0;
    item->update = brq_update_spread_hit;
}

/* 060849f0 */
void brq_update_spread_hit(BrqObject *item)
{
    Vec3Fx pos, velocity;
    BrqObject *hit;

    pos.x = item->x;
    pos.y = item->y;
    pos.z = item->z;
    velocity.x = item->velocity.x;
    velocity.y = item->velocity.y;
    velocity.z = item->velocity.z;
    if (!item->spread.hit[0]) {
        brq_set_velocity(item->param, 0, item->heading, item);
        brq_actor_integrate_velocity((BrqActor *)item);
        brq_update_normal_item(item);
        hit = brq_trace_actors(item, &g_brq_objects[1], 0);
        if (hit && hit != item->target) {
            aaa_play_sfx(0xaa23, 0, 0);
            brq_apply_hit(item, hit, 0, 0xff000000, 0);
            item->spread.hit[0] = 1;
        }
        item->x = pos.x;
        item->y = pos.y;
        item->z = pos.z;
        item->velocity.x = velocity.x;
        item->velocity.y = velocity.y;
        item->velocity.z = velocity.z;
    }
    if (!item->spread.hit[1]) {
        brq_set_velocity(item->param, 0, (item->heading - 0x200000) & 0xff0000, item);
        brq_actor_integrate_velocity((BrqActor *)item);
        brq_update_normal_item(item);
        hit = brq_trace_actors(item, &g_brq_objects[1], 0);
        if (hit && hit != item->target) {
            aaa_play_sfx(0xaa23, 0, 0);
            brq_apply_hit(item, hit, 0, 0xff000000, 0);
            item->spread.hit[1] = 1;
        }
        item->x = pos.x;
        item->y = pos.y;
        item->z = pos.z;
        item->velocity.x = velocity.x;
        item->velocity.y = velocity.y;
        item->velocity.z = velocity.z;
    }
    if (!item->spread.hit[2]) {
        brq_set_velocity(item->param, 0, (item->heading + 0x200000) & 0xff0000, item);
        brq_actor_integrate_velocity((BrqActor *)item);
        brq_update_normal_item(item);
        hit = brq_trace_actors(item, &g_brq_objects[1], 0);
        if (hit && hit != item->target) {
            aaa_play_sfx(0xaa23, 0, 0);
            brq_apply_hit(item, hit, 0, 0xff000000, 0);
            item->spread.hit[2] = 1;
        }
        item->x = pos.x;
        item->y = pos.y;
        item->z = pos.z;
        item->velocity.x = velocity.x;
        item->velocity.y = velocity.y;
        item->velocity.z = velocity.z;
    }
    item->param += 16 * FIXED_ONE;
    if (item->param > 64 * FIXED_ONE) {
        brq_release_object(item);
    }
}

/* 06084c14 */
void brq_area_hit(BrqObject *item, BrqObject *target)
{
    Vec3Fx origin, pos;
    BrqObject *other;
    Fixed32 distance;

    brq_emit_hit_scatter(target);
    item->x = target->x;
    item->z = target->z;
    item->y = 0;
    brq_set_object_effect(item, item->attack, 1);
    origin.y = pos.y = 0;
    origin.x = item->x;
    origin.z = item->z;
    other = &g_brq_objects[1];
    do {
        if (other->shape && !(other->flags & 0x1000)) {
            pos.x = other->x;
            pos.z = other->z;
            distance = MTH_Distance(&origin, &pos) - 128 * FIXED_ONE;
            distance -= other->shape->bounds->radius;
            if (distance <= 0) {
                brq_draw_message(g_brq_msg_hit_damage, brq_apply_hit(item, other, 0, 0xff000000, 0), 0);
            }
        }
        other++;
    } while (other < &g_brq_objects[15]);
    brq_release_object(item);
}

/* 06084d00 */
void brq_roll_item_failure(BrqObject *item, BrqObject *target)
{
    if (brq_random_range(0, 15) <= 8) {
        brq_draw_message(g_brq_msg_miss, 0, 0);
        brq_release_object(item);
    } else {
        brq_item_hit(item, target);
    }
}

/* 06084d58 */
void brq_healing_hit(BrqObject *item, BrqObject *target)
{
    if (item->element_flags & 0x1000) {
        brq_item_hit(item, target);
        return;
    }
    brq_spawn_stat_sparks(target);
    aaa_play_sfx(0xaa29, 0, 0);
    brq_change_hp(target, item->attack);
    if (item->attack < 999) {
        brq_draw_message(g_brq_msg_item_hit_amount, item->attack, 0);
    } else {
        brq_draw_message(g_brq_msg_item_hit, 0, 0);
    }
    brq_release_object(item);
}

/* 06084df8 */
void brq_dispatch_item_power(BrqObject *item, BrqObject *target)
{
    Uint16 index;
    BrqItemAction action;

    index = (brq_object_stats(item)->item & 255) - 1;
    action = g_brq_secondary_hit_actions[index];
    if (action) {
        action(item, target);
    }
}
