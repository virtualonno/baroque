#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/brq_player.h"

/* 0607f9c4 */
void brq_clear_matching_slot(BrqInventorySlot *item)
{
    BrqInventorySlot *slot;
    Uint16 i;

    if (item->flags & 0x200) {
        slot = g_brq_reserve_slots;
        do {
            for (i = 0; i < sizeof(*item); i++) {
                if (((Uint8 *)item)[i] != ((Uint8 *)slot)[i])
                    break;
            }
            if (i == sizeof(*item)) {
                slot->key = 0;
                break;
            }
        } while (++slot < g_brq_reserve_slots + 20);
    } else if (item->flags & 0x100) {
        slot = g_brq_reserve_slots + 20;
        do {
            for (i = 0; i < sizeof(*item); i++) {
                if (((Uint8 *)item)[i] != ((Uint8 *)slot)[i])
                    break;
            }
            if (i == sizeof(*item)) {
                slot->key = 0;
                break;
            }
        } while (++slot < g_brq_reserve_slots + 30);
    }
}

Uint16 brq_remove_inventory_item(Uint16 key, Uint16 mode)
{
    Uint16 saved = g_brq_item_cursor;
    Uint16 index, found;
    BrqInventorySlot *slot;

    if (!(key & 0xff00)) {
        index = key;
    } else {
        found = 0;
        index = 0;
        slot = g_brq_inventory_slots;
        do {
            if (!mode)
                found = slot->key == key && (slot->flags & 1);
            if (found)
                break;
            index++;
            slot++;
        } while (slot < g_brq_inventory_slots + 20);
    }
    if (index < 10)
        g_brq_item_cursor = index;
    else
        g_brq_item_cursor = 0xa00 | (index - 10);
    brq_remove_selection();
    index = g_brq_item_cursor;
    g_brq_item_cursor = saved;
    return index;
}

/* 0607faf4 */
Uint16 brq_take_random_item(BrqObject *object)
{
    Uint16 count, index;
    BrqInventorySlot *slot, *taken;
    BrqItemInfo *info;

    count = brq_count_active_items();
    if (!count)
        return 0;
    index = brq_random_range(0, count - 1);
    for (count = 0; count < BRQ_INVENTORY_SLOTS; count++) {
        slot = &g_brq_inventory_slots[index];
        if (slot->key && (Uint16)brq_can_take_item(slot)) {
            taken = (BrqInventorySlot *)&brq_object_stats(object)->flags;
            for (count = 0; count < sizeof(*taken); count++)
                ((Uint8 *)taken)[count] = ((Uint8 *)slot)[count];
            count = 1;
            if (taken->flags & 1) {
                if (taken->key == 0x119 || taken->key == 0x30f) {
                    taken->level = 0;
                } else if (taken->key == 0x11a || taken->key == 0x312 || taken->key == 0x40d) {
                    aaa_play_sfx(0x11c, 0, NULL);
                    info = brq_item_info(taken->key);
                    brq_draw_message(g_brq_msg_inventory_tick, 0, (Uint32)BRQ_MENU_TEXT(*info->name));
                    count = 0;
                }
            }
            taken->flags &= ~0xffUL;
            taken->kill_count = 0;
            brq_remove_inventory_item(index, 0);
            brq_refresh_equipment();
            return count;
        }
        if (++index >= BRQ_INVENTORY_SLOTS)
            index = 0;
    }
    return 0;
}

/* 0607fc58 */
Bool brq_can_take_item(BrqInventorySlot *slot)
{
    if (BRQ_PLAYER->condition == BRQ_CONDITION_ITEM_LOCK) {
        return 0;
    }
    return 1;
}

/* 0607fc7c */
void brq_store_reserve_items(void)
{
    Uint16 i;
    BrqInventorySlot *src;
    BrqInventorySlot *dst;

    for (i = 0; i < 20 * sizeof(BrqInventorySlot); i++)
        ((Uint8 *)g_brq_reserve_slots)[i] = 0;

    src = g_brq_inventory_slots;
    dst = g_brq_reserve_slots;
    if (src->key) {
        do {
            if (src->parasite == 7) {
                for (i = 0; i < sizeof(*src); i++)
                    ((Uint8 *)dst)[i] = ((Uint8 *)src)[i];
                dst->parasite = 10;
                dst->flags |= 0x200;
                dst->flags &= ~0xffUL;
                dst->kill_count = 0;
                dst++;
            }
            src++;
        } while (src < g_brq_inventory_slots + BRQ_INVENTORY_SLOTS && src->key);
    }
}

/* 0607fd18 */
Uint16 brq_store_object_item(BrqObject *object)
{
    BrqInventorySlot *slot = g_brq_reserve_slots + 20;
    Uint8 *data;
    Uint16 i;

    while (slot->key) {
        if (++slot >= g_brq_reserve_slots + 30)
            break;
    }
    if (slot == g_brq_reserve_slots + 30)
        return 0;

    data = (Uint8 *)brq_object_stats(object) + 60;
    for (i = 0; i < sizeof(*slot); i++)
        ((Uint8 *)slot)[i] = data[i];
    slot->flags |= 0x100;
    slot->flags &= ~0xffUL;
    slot->kill_count = 0;
    return 1;
}

void brq_spawn_floor_reserve(void)
{
    Uint16 group;
    BrqInventorySlot *slot;
    Fixed32 heading;
    BrqObject *item;

    if (!BRQ_PLAYER->run_count)
        return;
    group = BRQ_PLAYER->exit_floor & 0xf00;
    if (!group) {
        if (BRQ_PLAYER->floor != 0)
            return;
    } else if (group == 0x200) {
        if (BRQ_PLAYER->floor != 0x201)
            return;
    } else if (group == 0x100) {
        if (BRQ_PLAYER->floor != 0x100)
            return;
    }
    group = g_brq_stage_key & 0xf00;
    slot = g_brq_reserve_slots;
    heading = 0;
    do {
        if (slot->key) {
            if (!group)
                item = brq_spawn_reserve_item(slot, BRQ_PLAYER->exit_x, BRQ_PLAYER->exit_z,
                                              0x80000, heading);
            else
                item = brq_spawn_reserve_item(slot, 0, 0, -0x10000, 0);
            if (!item)
                break;
        }
        heading += 0xc0000;
    } while (++slot < g_brq_reserve_slots + 20);
}

/* 0607fe78 */
void brq_place_reserve_items(void)
{
    BrqInventorySlot *slot;
    Fixed32 heading;

    if (g_brq_run_count) {
        slot = g_brq_reserve_slots + 20;
        heading = 0;
        do {
            if (slot->key) {
                if (!brq_spawn_reserve_item(slot, -0x7000000, 0x8800000, 0xb00000, heading) &&
                    !brq_spawn_reserve_item(slot, -0x6000000, 0xb000000, 0xb00000, heading))
                    break;
            }
            heading += 0x100000;
        } while (++slot < g_brq_reserve_slots + 30);
    }
}

/* 0607ff14 */
BrqObject *brq_spawn_reserve_item(BrqInventorySlot *slot, Fixed32 x, Fixed32 z,
                                  Fixed32 radius, Fixed32 heading)
{
    BrqObject *item = brq_create_object(brq_update_normal_item, BRQ_OBJECT_POOL_ITEMS, 0);
    Uint8 *dst;
    Uint16 i;

    if (item) {
        dst = (Uint8 *)&brq_object_stats(item)->flags;
        for (i = 0; i < sizeof(*slot); i++)
            dst[i] = ((Uint8 *)slot)[i];
        brq_set_item_shape(item);
        if (radius == -0x10000) {
            if (!brq_try_spawn_rooms(item, 0x40ff)) {
                brq_release_object(item);
                return NULL;
            }
        } else {
            brq_set_velocity(radius, 0, heading, item);
            item->x = x + item->velocity.x;
            item->z = z + item->velocity.z;
            item->velocity.x = item->velocity.y = item->velocity.z = 0;
        }
    }
    return item;
}
