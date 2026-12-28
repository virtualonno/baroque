#include "baroque/brq_internal.h"
#include "baroque/brq_render.h"

Uint16 brq_probe_object_tiles(BrqObject *object, Uint16 special)
{
    Vec3Fx position;
    Uint16 i, offset, result = 0;
    Uint32 tile;
    BrqMesh *blocked;

    position.x = object->x;
    position.y = object->y;
    position.z = object->z;
    i = 0;
    do {
        offset = i * 2;
        object->x = position.x + g_brq_tile_probe_offsets[offset];
        object->z = position.z + g_brq_tile_probe_offsets[offset + 1];
        tile = brq_object_tile(object) & 255;
        if (tile <= 235) {
            blocked = g_brq_fixtures->tile_properties[tile];
            if (blocked && !blocked->radius)
                blocked = NULL;
        } else {
            blocked = (BrqMesh *)1;
        }
        if (special) {
            if (tile != 255 && tile > 235) {
                result = 1;
                break;
            }
        } else if (blocked) {
            result = 1;
            break;
        }
    } while (++i < 8);
    object->x = position.x;
    object->y = position.y;
    object->z = position.z;
    return result;
}
