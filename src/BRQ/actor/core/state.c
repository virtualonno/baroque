#include "baroque/brq_internal.h"
#include "baroque/brq_render.h"
#include "baroque/brq_items.h"
#include "baroque/sys.h"
#include "baroque/brq_player.h"

/* 06060d4c */
Uint16 brq_check_actor_record(BrqObject *object, Uint16 flags)
{
    Uint16 index;
    BrqPlayerRecord *record;

    if (flags & 64) {
        index = brq_object_type(object) - 27;
        if (!(flags & 1)) {
            if (BRQ_PLAYER->records[index].state & 0x8000) {
                return 1;
            }
        } else {
            record = &BRQ_PLAYER->records[index];
            record->state &= 0x7fff;
        }
    }
    return 0;
}

/* 06060dbc */
Uint16 brq_heading_in_arc(BrqObject *a, BrqObject *b, Uint16 arc)
{
    Uint16 angle, offset, center, width;

    center = arc & 255;
    width = arc >> 8;
    angle = brq_relative_heading(a, b);
    offset = angle - center;
    offset += width;
    offset &= 255;
    width += width;
    if (offset > width) {
        return 0xffff;
    }
    return angle;
}

/* 06060dfc */
void brq_advance_object_state(BrqObject *object)
{
    object->flags &= ~1;
    brq_object_stats(object)->state++;
}

/* 06060e24 */
void brq_set_object_state(BrqObject *object, Uint16 state)
{
    object->flags &= ~1;
    brq_object_stats(object)->state = state;
}

/* 06060e50 */
void brq_wake_objects(Uint16 check_player)
{
    BrqObject *object;
    Uint16 skip;

    object = &g_brq_objects[1];
    do {
        if (object->update && object->update != (BrqObjectFn)BRQ_PAIRED_SLOT &&
            !(object->flags & 0x700) && brq_object_type(object) <= 26 &&
            brq_object_stats(object)->state == 0) {
            skip = 0;
            if (check_player == 1 && brq_shared_room(g_brq_objects, object) == 0xffff) {
                skip = 1;
            }
            if (!skip) {
                brq_advance_object_state(object);
            }
        }
        object++;
    } while (object < &g_brq_objects[15]);
}

/* 06060ef8 */
Uint16 brq_hp_percent(BrqObject *object)
{
    BrqTypeInfo *info;
    Uint32 maximum;
    Sint32 current;

    if (object != g_brq_objects) {
        info = brq_type_info(object);
        current = brq_object_stats(object)->hp;
        maximum = info->hp;
    } else {
        maximum = BRQ_PLAYER->max_hp;
        current = BRQ_PLAYER->hp;
    }
    return (current * 100) / maximum;
}

/* 06060f60 */
void brq_set_object_effect(BrqObject *object, Uint16 value, Uint16 flags)
{
    if (object >= &g_brq_objects[1] && object < &g_brq_objects[15]) {
        value += brq_object_stats(object)->attack_mod;
        if ((Sint16)value <= 0) {
            value = 1;
        }
    }
    object->attack = value;
    object->element_flags = flags;
}

/* 06060fbc */
void brq_save_object(BrqObject *object)
{
    Uint8 *src, *dst;
    Uint16 count;

    src = (Uint8 *)object;
    if (!(object->flags & 0x10)) {
        object->flags |= 0x10;
        dst = (Uint8 *)brq_object_snapshot(object);
        for (count = sizeof(BrqObject); count != 0; count--) {
            *dst++ = *src++;
        }
    }
}

/* 06060ffc */
void brq_restore_object(BrqObject *object)
{
    Vec3Fx pos, angles;
    Uint32 flags;
    Uint8 *src, *dst;
    Uint16 count;

    if (object->flags & 0x10) {
        object->flags ^= 0x10;
        flags = object->flags;
        pos.x = object->x;
        pos.y = object->y;
        pos.z = object->z;
        angles.x = object->angles.x;
        angles.y = object->angles.y;
        angles.z = object->angles.z;
        src = (Uint8 *)brq_object_snapshot(object);
        dst = (Uint8 *)object;
        for (count = sizeof(BrqObject); count != 0; count--) {
            *dst++ = *src++;
        }
        object->flags = flags;
        object->x = pos.x;
        object->y = pos.y;
        object->z = pos.z;
        object->angles.x = angles.x;
        object->angles.y = angles.y;
        object->angles.z = angles.z;
    }
}

/* 06061080 */
BrqObject *brq_object_snapshot(BrqObject *object)
{
    return (BrqObject *)(BAROQUE_LWRAM_UNPACK_BUF +
                        ((Uint8 *)object - (Uint8 *)g_brq_objects));
}
