#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/brq_dungeon.h"
#include "baroque/brq_hud.h"

enum {
    BRQ_TRAP_NOTICE_NEAR = 1,
    BRQ_TRAP_NOTICE_ROOM = 2,
    BRQ_TRAP_NOTICE_ALWAYS = 3
};

/* 06086d4c */
void brq_trap_add_or_remove_item(BrqObject *item, BrqObject *target)
{
    Fixed32 angles[8] = { 0, 0x800000, 0x200000, 0xa00000, 0xc00000, 0x600000, 0xe00000, 0x400000 };
    Vec3Fx saved, near;
    BrqObject *drop, *source;
    BrqInventorySlot *slot;
    Uint16 i, tries;
    Sint16 x, z;

    brq_trap_message(item, target);
    if (item->effect_flags) {
        drop = brq_create_object(brq_init_floor_item, BRQ_OBJECT_POOL_ITEMS, 0);
        if (!drop)
            return;
        /* Probe half a tile first, then a full tile in the same direction. */
        source = item;
        saved.x = source->x;
        saved.z = source->z;
        for (i = 0; i < 8; i++) {
            source->x = saved.x + brq_velocity_x(0x400000, 0, g_brq_objects->heading + angles[i]);
            source->z = saved.z + brq_velocity_z(0x400000, 0, g_brq_objects->heading + angles[i]);
            x = (source->x >> 23) + 32;
            z = 31 - (source->z >> 23);
            near.x = source->x;
            near.z = source->z;
            if (x >= 0 && z >= 0 && x < 64 && z < 64 && (g_brq_floor_grid[(z << 6) + x] & 255) != 255) {
                source->x = saved.x + brq_velocity_x(0x800000, 0, g_brq_objects->heading + angles[i]);
                source->z = saved.z + brq_velocity_z(0x800000, 0, g_brq_objects->heading + angles[i]);
                x = (source->x >> 23) + 32;
                z = 31 - (source->z >> 23);
                if (x >= 0 && z >= 0 && x < 64 && z < 64 && (g_brq_floor_grid[(z << 6) + x] & 255) != 255)
                    goto place_far;
                drop->x = near.x;
                drop->z = near.z;
                brq_initialize_item(drop, brq_random_item());
                drop->flags |= 0x220;
                brq_init_floor_item(drop);
                drop->update = brq_update_thrown_item;
                brq_draw_message(g_brq_msg_trap_spawn_item, 0, brq_item_message_text((BrqInventorySlot *)&brq_object_stats(drop)->flags));
                brq_spawn_effect(drop, brq_start_rising_flash);
                source->x = saved.x;
                source->z = saved.z;
                return;
            }
        }
        /* The failed search counts back down before reporting the miss. */
        while (--i) {
        }
        brq_draw_message(g_brq_msg_trap_no_space, 0, 0);
        brq_release_object(drop);
        source->x = saved.x;
        source->z = saved.z;
        return;
    } else {
        if (target == g_brq_objects) {
            i = brq_count_active_items();
            if (i) {
                i = brq_random_range(0, i - 1);
                tries = 0;
                do {
                    slot = &g_brq_inventory_slots[i];
                    if (slot->key && (Uint16)brq_can_take_item(slot)) {
                        brq_draw_message(g_brq_msg_trap_remove_item, 0, brq_item_message_text(slot));
                        brq_remove_inventory_item(i, 0);
                        brq_refresh_equipment();
                        break;
                    }
                    if (++i >= BRQ_INVENTORY_SLOTS)
                        i = 0;
                } while (++tries < BRQ_INVENTORY_SLOTS);
                aaa_play_sfx(0xaa0c, 0, NULL);
                return;
            }
        }
        goto flash;
    }

place_far:
    drop->x = source->x;
    drop->z = source->z;
    brq_initialize_item(drop, brq_random_item());
    drop->flags |= 0x220;
    brq_init_floor_item(drop);
    drop->update = brq_update_thrown_item;
    brq_draw_message(g_brq_msg_trap_spawn_item, 0, brq_item_message_text((BrqInventorySlot *)&brq_object_stats(drop)->flags));
    brq_spawn_effect(drop, brq_start_rising_flash);
    source->x = saved.x;
    source->z = saved.z;
    return;

flash:
    brq_spawn_effect(item, brq_start_rising_flash);
}

/* 060870ec */
void brq_trap_remove_item(BrqObject *item, BrqObject *target)
{
    brq_trap_message(item, target);
    if (target == g_brq_objects) {
        if (BRQ_PLAYER->condition) {
            brq_draw_message(g_brq_msg_trap_remove_item, 0,
                         (Uint32)BRQ_MENU_TEXT(*brq_item_info(0x900 | BRQ_PLAYER->condition)->name));
            aaa_play_sfx(0xaa1f, 0, 0);
            BRQ_PLAYER->condition = 0;
        } else {
            brq_draw_message(g_brq_msg_trap_no_item, 0, 0);
        }
    } else {
        brq_spawn_effect(item, brq_start_rising_flash);
    }
}

/* 06087198 */
void brq_reverse_floor_traps(BrqObject *item, BrqObject *target)
{
    BrqObjectStats *stats;
    Uint16 changed;

    brq_trap_message(item, target);
    aaa_play_sfx(0xaa0f, 0, 0);
    target = &g_brq_objects[1];
    changed = 0;
    do {
        stats = brq_object_stats(target);
        if (target->shape && !stats->type && (stats->item & 0xff00) == 0xb00) {
            target->effect_flags ^= 1;
            changed = 1;
        }
        target++;
    } while (target < &g_brq_objects[65]);
    if (changed) {
        brq_draw_message(g_brq_msg_traps_reversed, 0, 0);
    }
}

/* 06087234 */
void brq_trap_raise_limit(BrqObject *item, BrqObject *target)
{
    brq_trap_message(item, target);
    if (item->effect_flags) {
        if (target == g_brq_objects) {
            BRQ_PLAYER->max_vitality += 5;
            aaa_play_sfx(0xaa29, 0, 0);
            brq_refresh_equipment();
            brq_gain_vitality(0);
            brq_draw_message(g_brq_msg_max_vitality_gain, 5, 0);
        } else {
            brq_spawn_effect(item, brq_start_rising_flash);
        }
    } else if (target == g_brq_objects) {
        BRQ_PLAYER->max_hp += 5;
        aaa_play_sfx(0xaa29, 0, 0);
        brq_refresh_equipment();
        brq_draw_message(g_brq_msg_max_hp_gain, 5, 0);
        brq_gain_hp(0);
    } else {
        brq_spawn_effect(item, brq_start_rising_flash);
    }
}

/* 06087308 */
void brq_trap_status_20(BrqObject *item, BrqObject *target)
{
    if (item->effect_flags) {
        if (target->flags & 0x20000000) {
            brq_trap_message(item, target);
            brq_clear_status(target, 0x20000000);
        } else {
            if (!(item->flags & 0x100)) {
                brq_check_player_item_contact(item);
            }
            if (!g_brq_contact_item) {
                brq_trap_message(item, target);
            }
        }
    } else {
        brq_trap_message(item, target);
        brq_trap_damage_nearby(item, target, 0, 0x2000);
    }
}

/* 060873a4 */
void brq_trap_message(BrqObject *item, BrqObject *target)
{
    BrqObjectStats *stats = brq_object_stats(item);
    Uint16 mode;
    Uint16 show;

    if (target == g_brq_objects) {
        brq_draw_message(g_brq_msg_player_triggered_trap, 0, brq_item_message_text((BrqInventorySlot *)&stats->flags));
    } else {
        mode = g_brq_trap_notice_base[stats->item & 255];
        switch (mode) {
        case BRQ_TRAP_NOTICE_NEAR:
            if (brq_target_distance(item, g_brq_objects, BRQ_TRAP_RADIUS)) {
                show = 1;
            } else {
                show = 0;
            }
            break;
        case BRQ_TRAP_NOTICE_ROOM:
            if (brq_object_room(item) == 0xffff) {
                if (brq_target_distance(item, g_brq_objects, BRQ_TRAP_RADIUS)) {
                    show = 1;
                } else {
                    show = 0;
                }
            } else if (brq_shared_room(item, g_brq_objects) == 0xffff) {
                show = 0;
            } else {
                show = 1;
            }
            break;
        case BRQ_TRAP_NOTICE_ALWAYS:
            show = 1;
            break;
        default:
            show = 0;
            break;
        }
        if (show) {
            brq_draw_message(g_brq_msg_actor_triggered_trap, 0, brq_item_message_text((BrqInventorySlot *)&stats->flags));
        }
    }
}
