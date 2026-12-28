#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/brq_hud.h"

void brq_mark_room_inventory(BrqObject *item, BrqObject *target)
{
    BrqInventorySlot *slot;

    brq_spawn_effect_burst(target);
    aaa_play_sfx(0xaa0b, 0, NULL);
    brq_apply_room_effect(item, target, g_brq_mark_inventory_power, 0x1000);
    slot = g_brq_inventory_slots;
    do {
        if (!(slot->flags & 0x2000) &&
            ((slot->key & 0xff00) == 0x600 || (slot->key & 0xff00) == 0x500) &&
            (Uint16)brq_item_is_eligible(slot))
            slot->flags |= 0x1000;
        slot++;
    } while (slot < &g_brq_inventory_slots[BRQ_INVENTORY_SLOTS]);
    brq_release_object(item);
}
