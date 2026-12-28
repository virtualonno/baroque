#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"

/* 0605d050 */
void brq_update_bounds(BrqObject *object)
{
    Fixed32 offset;

    offset = object->shape->bounds->radius;
    object->min_x = object->x - offset;
    object->max_x = object->x + offset;
    object->max_z = object->z + offset;
    object->min_z = object->z - offset;
    offset = object->shape->bounds->y0;
    object->y0 = object->y + offset;
    offset = object->shape->bounds->y1;
    object->y1 = object->y + offset;
}

/* 0605d0a8 */
Uint16 brq_object_index(BrqObject *object)
{
    Uint16 offset;

    offset = (Uint8 *)object - (Uint8 *)g_brq_objects;
    if (offset != 0) {
        offset /= sizeof(BrqObject);
    }
    return offset;
}

/* 0605d0d8 */
BrqObjectStats *brq_object_stats(BrqObject *object)
{
    if (object < &g_brq_objects[1] || object >= &g_brq_objects[65]) {
        return NULL;
    }
    return &g_brq_object_stats[brq_object_index(object)];
}

/* 0605d118 */
BrqObject *brq_find_object_slot(Uint16 first, Uint16 end)
{
    BrqObject *slot;

    slot = &g_brq_objects[first];
    do {
        if (slot->update == NULL) {
            return slot;
        }
        slot++;
    } while (slot < &g_brq_objects[end]);
    return NULL;
}

/* 0605d150 */
BrqObject *brq_create_object(BrqObjectFn update, Uint16 first, Uint16 flags)
{
    Uint16 end;
    BrqObject *slot, *other;
    Sint32 distance, farthest;

    switch (first) {
    case BRQ_OBJECT_POOL_PLAYER:  end = 1; break;
    case BRQ_OBJECT_POOL_ACTORS:  end = BRQ_OBJECT_POOL_ITEMS; break;
    case BRQ_OBJECT_POOL_ITEMS: end = BRQ_OBJECT_POOL_EFFECTS; break;
    case BRQ_OBJECT_POOL_EFFECTS: end = BRQ_OBJECT_POOL_LINKED_SPRITES; break;
    case BRQ_OBJECT_POOL_LINKED_SPRITES: end = BRQ_OBJECT_COUNT; break;
    default: return NULL;
    }
    slot = brq_find_object_slot(first, end);
    if (slot == NULL && first == BRQ_OBJECT_POOL_ITEMS) {
        farthest = 0;
        other = &g_brq_objects[15];
        do {
            if (other->update != NULL) {
                distance = brq_ground_distance(other, g_brq_objects);
                if (distance > farthest) {
                    farthest = distance;
                    slot = other;
                }
            }
            other++;
        } while (other < &g_brq_objects[65]);
        if (slot != NULL) {
            brq_release_object(slot);
        }
    }
    if (slot != NULL) {
        if (flags == BRQ_PAIRED_SLOT) {
            other = slot + 1;
            if (other < &g_brq_objects[end] && other->update == NULL) {
                other->update = (BrqObjectFn)BRQ_PAIRED_SLOT;
                other->flags |= 0x1000;
            } else {
                return NULL;
            }
        }
        slot->update = update;
        slot->id = g_brq_next_object_id | flags;
        brq_advance_object_id();
    }
    return slot;
}

/* 0605d26c */
void brq_advance_object_id(void)
{
    if (++g_brq_next_object_id > 255) {
        g_brq_next_object_id = 1;
    }
}

/* 0605d290 */
BrqEntityRecord *brq_find_record(Uint16 first)
{
    BrqEntityRecord *slot;

    slot = &g_brq_effect_records[first];
    do {
        if (slot->update == NULL) {
            return slot;
        }
        slot++;
    } while (slot < &g_brq_effect_records[BRQ_RECORD_COUNT]);
    return NULL;
}

/* 0605d2c4 */
BrqEntityRecord *brq_attach_record(BrqObject *owner, void (*update)(BrqEntityRecord *))
{
    BrqEntityRecord *record;

    record = brq_find_record(0);
    if (record == NULL) {
        return NULL;
    }
    record->update = update;
    record->x = owner->x;
    record->y = owner->y;
    record->z = owner->z;
    record->owner = owner;
    record->id = g_brq_next_object_id;
    brq_advance_object_id();
    return record;
}

BrqEntityRecord *brq_entity_check_id(BrqEntityRecord *rec, Uint16 id)
{
    if (rec->id == id) {
        return rec;
    }
    return NULL;
}

BrqEntitySlot *brq_alloc_entity_slot(Uint16 start_idx)
{
    BrqEntitySlot *slot;

    slot = &g_brq_entities[start_idx];
    do {
        if (slot->handler == NULL) {
            return slot;
        }
        slot++;
    } while (slot < &g_brq_entities[BRQ_MAX_ENTITIES]);
    return NULL;
}

/* 0605d370 */
BrqEntitySlot *brq_create_entity(void (*handler)(BrqEntitySlot *))
{
    BrqEntitySlot *slot;

    slot = brq_alloc_entity_slot(0);
    if (slot != NULL) {
        slot->handler = handler;
    }
    return slot;
}

/* 0605d394 */
BrqActor *brq_spawn_actor(BrqObject *object)
{
    BrqActor *actor;

    actor = g_brq_actor_head++;
    if (g_brq_actor_head >= &g_brq_actors[BRQ_MAX_ACTORS]) {
        g_brq_actor_head = g_brq_actors;
    }
    actor->update = brq_update_trail_marker;
    actor->x = object->x;
    actor->y = 0;
    actor->z = object->z;
    actor->type = brq_object_type(object);
    actor->extra[0] = actor->extra[1] = actor->extra[2] = actor->extra[3] = 0;
    actor->vx = actor->vy = actor->vz = actor->flags = 0;
    actor->header[0] = actor->header[1] = actor->header[2] = 0;
    actor->state = 0;
    return actor;
}

/* 0605d40c */
void brq_release_object(BrqObject *object)
{
    Uint16 extra;

    extra = 0;
    if (object->id & BRQ_PAIRED_SLOT) {
        extra = 1;
    }
    do {
        brq_clear_object(object);
        object++;
    } while (extra-- != 0);
}

/* 0605d460 */
void brq_clear_objects(void)
{
    BrqObject *object;

    object = g_brq_objects;
    do {
        brq_clear_object(object);
        object++;
    } while (object < &g_brq_objects[BRQ_OBJECT_COUNT]);
}

/* 0605d4a0 */
void brq_clear_object(BrqObject *object)
{
    Uint8 *p;
    Uint8 *stats;
    Uint16 count;

    p = (Uint8 *)object;
    if (object >= &g_brq_objects[1] && object < &g_brq_objects[65]) {
        stats = (Uint8 *)brq_object_stats(object);
        for (count = sizeof(BrqObjectStats); count != 0; count--) {
            *stats++ = 0;
        }
    }
    for (count = sizeof(BrqObject); count != 0; count--) {
        *p++ = 0;
    }
}

/* 0605d4f4 */
void brq_clear_record(BrqEntityRecord *record)
{
    Uint8 *p;
    Uint16 count;

    p = (Uint8 *)record;
    for (count = sizeof(BrqEntityRecord); count != 0; count--) {
        *p++ = 0;
    }
}

/* 0605d510 */
void brq_clear_records(void)
{
    BrqEntityRecord *record;

    record = g_brq_effect_records;
    do {
        brq_clear_record(record);
        record++;
    } while (record < &g_brq_effect_records[BRQ_RECORD_COUNT]);
}
