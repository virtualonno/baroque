#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

/* 060837e8 */
void brq_convert_room_to_class_6(BrqObject *item, BrqObject *target)
{
    Uint16 room;
    BrqObject *other;
    BrqObjectStats *stats;
    BrqInventorySlot *slot;
    Uint16 key;

    aaa_play_sfx(0xaa0f, 0, NULL);
    room = brq_object_room(target);
    if (room == 0xffff) {
        other = &g_brq_objects[1];
        do {
            if (other->shape && brq_object_type(other) <= 26 &&
                brq_ground_distance(target, other) < 640 * FIXED_ONE) {
                stats = brq_object_stats(other);
                if (!stats->timer) {
                    if (brq_object_type(other) == 9) {
                        if (stats->hp) {
                            key = 0x601;
                            brq_convert_to_floor_item(other, key, 0x1000);
                        }
                    } else if (!(other->flags & 0x1000)) {
                        key = 0x601;
                        brq_convert_to_floor_item(other, key, 0x1000);
                    }
                } else {
                    brq_show_status_guard(other);
                }
            }
            other++;
        } while (other < &g_brq_objects[15]);
    } else {
        target = &g_brq_objects[1];
        do {
            if (target->shape && brq_object_type(target) <= 26 &&
                room == brq_object_room(target)) {
                stats = brq_object_stats(target);
                if (!stats->timer) {
                    if (brq_object_type(target) == 9) {
                        stats = brq_object_stats(target);
                        if (stats->hp) {
                            key = 0x601;
                            brq_convert_to_floor_item(target, key, 0x1000);
                        }
                    } else if (!(target->flags & 0x1000)) {
                        key = 0x601;
                        brq_convert_to_floor_item(target, key, 0x1000);
                    }
                } else {
                    brq_show_status_guard(target);
                }
            }
            target++;
        } while (target < &g_brq_objects[15]);
    }
    slot = g_brq_inventory_slots;
    do {
        if ((slot->key & 0xff00) == 0x600 && (Uint16)brq_item_is_eligible(slot))
            slot->flags |= 0x1000;
        slot++;
    } while (slot < &g_brq_inventory_slots[BRQ_INVENTORY_SLOTS]);
    brq_release_object(item);
}
