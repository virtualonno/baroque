#include "baroque/brq_items.h"

typedef struct BrqPulseTarget {
    BrqObject *object;
    Fixed32 distance;
} BrqPulseTarget;

Uint16 brq_apply_pulse(BrqObject *item, BrqObject *target)
{
    BrqPulseTarget targets[15], *entry;
    BrqObject *other;
    Uint16 count, room, i, j;
    Fixed32 distance;
    Uint32 direction;

    count = 0;
    entry = targets;
    other = g_brq_objects;
    room = brq_object_room(target);
    do {
        if (other->shape && other != target && !(other->flags & 0x1000) &&
            brq_object_type(other) <= 26) {
            if (room == 0xffff) {
                if (brq_ground_distance(target, other) < 640 * FIXED_ONE) {
                    entry->object = other;
                    entry->distance = brq_ground_distance(item, other);
                    entry++;
                    count++;
                }
            } else if (room == brq_object_room(other)) {
                entry->object = other;
                entry->distance = brq_ground_distance(item, other);
                entry++;
                count++;
            }
        }
        other++;
    } while (other < &g_brq_objects[15]);
    if (!count)
        return 0;

    /* Apply the strongest impulse to the farthest actor first. */
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (targets[i].distance < targets[j].distance) {
                distance = targets[i].distance;
                targets[i].distance = targets[j].distance;
                targets[j].distance = distance;
                other = targets[i].object;
                targets[i].object = targets[j].object;
                targets[j].object = other;
            }
        }
    }
    brq_set_object_effect(item, 0, 0);
    distance = 16 * FIXED_ONE;
    entry = targets;
    for (j = 0; j < count; j++) {
        other = entry->object;
        if (other->shape && other != target && !(other->flags & 0x1000) &&
            brq_object_type(other) <= 26) {
            direction = (Uint32)brq_heading_to_object(target, other) << 16;
            brq_apply_hit(item, other, 40 * FIXED_ONE, direction | 0xfc000000,
                         distance | 0x80000000);
            distance -= FIXED_ONE / 2;
        }
        entry++;
    }
    return 1;
}

void brq_update_pulse(BrqObject *item)
{
    if (!brq_apply_pulse(item, item->target) || !--item->spread.hit[0])
        brq_release_object(item);
}

void brq_start_pulse(BrqObject *item, BrqObject *target)
{
    item->update = brq_update_pulse;
    item->target = target;
    item->spread.hit[0] = 4;
    aaa_play_sfx(0xaa18, 0, NULL);
    if (!brq_apply_pulse(item, target))
        brq_release_object(item);
}
