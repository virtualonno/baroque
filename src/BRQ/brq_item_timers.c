#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "player/item_messages.inc"

Uint32 g_brq_item_message_args[2] __attribute__((section(".b0"))) = { 0 };

void brq_tick_status_item(BrqInventorySlot *slot)
{
    if (!(slot->flags & 1) || (g_brq_objects->flags & 0x01000000))
        return;
    if (slot->progress) {
        slot->progress--;
    } else {
        slot->progress = brq_random_range(60, 900);
        if (brq_apply_status(g_brq_objects, 0x01000000) & 0x01000000)
            brq_draw_message(g_brq_msg_status_item, 0, 0);
    }
}

void brq_check_proximity_item(BrqInventorySlot *slot)
{
    BrqObject *other;

    if (!(slot->flags & 1) || slot->parasite == 11)
        return;
    other = &g_brq_objects[1];
    do {
        if (brq_object_type(other) <= 26 &&
            brq_target_distance(g_brq_objects, other, 128 * FIXED_ONE)) {
            slot->flags &= ~1;
            brq_refresh_equipment();
            aaa_play_sfx(0xaa0a, 0, NULL);
            brq_draw_message(g_brq_msg_proximity_item, 0, 0);
            return;
        }
        other++;
    } while (other < &g_brq_objects[15]);
}

void brq_tick_absorb_item(BrqInventorySlot *source)
{
    Uint16 index, i;
    BrqInventorySlot *slot;
    Uint32 text;

    if (source->level)
        return;
    if (source->progress) {
        source->progress--;
        return;
    }
    index = brq_count_active_items();
    if (index) {
        index = brq_random_range(0, index - 1);
        i = 0;
        do {
            slot = &g_brq_inventory_slots[index];
            if (slot != source && slot->key && slot->key != 0x715) {
                source->saved_flags = slot->flags;
                source->saved_key = slot->key;
                source->saved_level = slot->level;
                source->saved_parasite = slot->parasite;
                source->saved_attribute = slot->attribute;
                source->attributes = slot->attributes;
                source->hp_bonus = slot->hp_bonus;
                source->vitality_bonus = slot->vitality_bonus;
                source->attack_bonus = slot->attack_bonus;
                source->defense_bonus = slot->defense_bonus;
                source->luck_bonus = slot->luck_bonus;
                source->stored_attribute = slot->stored_attribute;
                source->tick_timer = slot->tick_timer;
                source->level = slot->key;
                text = brq_item_message_text(slot);
                brq_remove_inventory_item(index, 0);
                brq_refresh_equipment();
                aaa_play_sfx(0x111, 0, NULL);
                brq_draw_message(g_brq_msg_absorb_item, 0, text);
                break;
            }
            if (++index >= BRQ_INVENTORY_SLOTS)
                index = 0;
        } while (++i < BRQ_INVENTORY_SLOTS);
    }
    source->progress = brq_random_range(60, 600);
}

void brq_tick_alarm_item(BrqInventorySlot *slot)
{
    if (slot->progress) {
        slot->progress--;
    } else {
        slot->progress = brq_random_range(60, 600);
        aaa_play_sfx(0x131, 0, NULL);
        brq_wake_objects(1);
    }
}

void brq_tick_item_transform(BrqInventorySlot *source)
{
    Uint16 index, i;
    BrqInventorySlot *slot;
    Uint32 text;

    if (source->progress) {
        source->progress--;
        return;
    }
    source->progress = brq_random_range(60, 600);
    index = brq_count_active_items();
    if (!index)
        return;
    index = brq_random_range(0, index - 1);
    i = 0;
    do {
        slot = &g_brq_inventory_slots[index];
        if (slot != source && slot->key && slot->key != 0x717) {
            text = brq_item_message_text(slot);
            brq_initialize_item(slot, 0x717);
            brq_refresh_equipment();
            brq_draw_message(g_brq_msg_transform_item, 0, text);
            return;
        }
        if (++index >= BRQ_INVENTORY_SLOTS)
            index = 0;
    } while (++i < BRQ_INVENTORY_SLOTS);
}

Uint32 brq_item_message_text(BrqInventorySlot *slot)
{
    Uint32 text;
    Uint16 index;

    if ((slot->flags & BRQ_ITEM_IDENTIFIED) || BRQ_PLAYER->condition == 5) {
        text = (Uint32)BRQ_MENU_TEXT(*brq_item_info(slot->key)->name);
        if ((slot->key & 0xff00) == 0xd00 && slot->key != 0xd18 &&
            brq_last_attribute_row(slot)) {
            g_brq_item_message_args[0] = text;
            g_brq_item_message_args[1] = (Uint32)BRQ_MENU_TEXT(*brq_item_info(brq_item_attribute_keys(slot) >> 16)->name);
            return (Uint32)g_brq_item_message_args | 1;
        }
    } else {
        index = (slot->key >> 8) - 1;
        text = (Uint32)g_brq_inventory_item_names[index];
    }
    return text;
}

void brq_announce_nearby_item(BrqObject *object)
{
    BrqObjectStats *stats = brq_object_stats(object);
    Uint32 flags = object->flags;

    object->flags &= ~0x1000;
    if (brq_check_object_pair(g_brq_objects, object, 192 * FIXED_ONE, 0x1000)) {
        if (!(object->flags & 1)) {
            brq_draw_message(g_brq_msg_insert_only, 0, brq_item_message_text((BrqInventorySlot *)&stats->flags));
            flags |= 1;
        }
    } else {
        flags &= ~1;
    }
    object->flags = flags;
}
