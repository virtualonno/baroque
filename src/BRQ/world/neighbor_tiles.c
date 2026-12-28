#include "baroque/brq_internal.h"
#include "baroque/brq_render.h"

/* 0605ec1c */
Uint16 brq_can_place_on_tile(BrqObject *object, Uint16 cell, void *map)
{
    Uint32 tile;
    Vec3Fx position;
    BrqObject *other;
    BrqEntitySlot *slot;

    if (map == g_brq_floor_grid)
        tile = ((Uint32 *)map)[cell] & 255;
    else
        tile = ((Uint8 *)map)[cell];
    if (tile == 255)
        return 0;
    if (tile <= 235 && g_brq_fixtures->tile_properties[tile] &&
        g_brq_fixtures->tile_properties[tile]->radius)
        return 0;
    position.x = object->x & 0xff800000;
    position.z = object->z & 0xff800000;
    other = g_brq_objects;
    do {
        if (other != object && other->update && (Uint32)other->update != 0x8000 &&
            (other->x & 0xff800000) == position.x && (other->z & 0xff800000) == position.z)
            return 0;
        other++;
    } while (other < &g_brq_objects[BRQ_OBJECT_COUNT]);
    slot = g_brq_entity_slots;
    do {
        if (slot->handler && (slot->position.x & 0xff800000) == position.x &&
            (slot->position.z & 0xff800000) == position.z)
            return 0;
        slot++;
    } while (slot < &g_brq_entity_slots[30]);
    if (brq_trace_actors(object, g_brq_objects, 3))
        return 0;
    if (object == g_brq_objects)
        return 1;
    if (brq_object_type(object) <= 26 && object != g_brq_exit_marker)
        return 1;
    if (tile > 235 || brq_probe_object_tiles(object, object == g_brq_exit_marker))
        return 0;
    return 1;
}
