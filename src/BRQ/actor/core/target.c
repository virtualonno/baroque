#include "baroque/brq_internal.h"
#include "baroque/brq_dungeon.h"
#include "baroque/sys.h"
#include "baroque/brq_player.h"

/* 0605f124 */
Uint32 brq_object_tile(BrqObject *object)
{
    Uint16 x, z;

    x = (object->x >> 23) + 32;
    z = 31 - (object->z >> 23);
    return g_brq_floor_grid[z * BRQ_GRID_WIDTH + x];
}

/* 0605f160 */
Uint16 brq_object_sector_room(BrqObject *object)
{
    Uint16 x, z;

    x = (object->x >> 26) + 4;
    z = 3 - (object->z >> 26);
    return g_brq_sector_rooms[z * BRQ_SECTORS + x];
}

/* 0605f198 */
Uint16 brq_object_room(BrqObject *object)
{
    Uint16 number, x, z, index;
    BrqRoom *room;
    Uint8 *tiles, *sectors;

    number = brq_object_sector_room(object);
    if (number != 255) {
        /* Four header bytes give the origin and size of the room tile mask. */
        room = brq_room(number);
        tiles = room->tiles;
        sectors = room->sectors;
        x = (object->x >> 23) + 32;
        x -= tiles[0];
        x -= (*sectors & 7) * 8;
        index = x;
        if (x >= tiles[2]) {
            return 0xffff;
        }
        z = 31 - (object->z >> 23);
        z -= tiles[1];
        z -= *sectors & 0xf8;
        if (z >= tiles[3]) {
            return 0xffff;
        }
        index += z * tiles[2];
        if (tiles[4 + index] == 255) {
            return 0xffff;
        }
        return number;
    }
    return 0xffff;
}

/* 0605f250 */
Uint16 brq_shared_room(BrqObject *a, BrqObject *b)
{
    Uint16 room;

    room = brq_object_room(a);
    if (room == 0xffff) {
        return 0xffff;
    }
    if (room == brq_object_room(b)) {
        return room;
    }
    return 0xffff;
}

/* 0605f29c */
Fixed32 brq_ground_distance(BrqObject *a, BrqObject *b)
{
    Vec3Fx from, to;

    from.y = to.y = 0;
    from.x = a->x;
    from.z = a->z;
    to.x = b->x;
    to.z = b->z;
    return MTH_Distance(&from, &to);
}

/* 0605f2d4 */
Fixed32 brq_target_distance(BrqObject *a, BrqObject *b, Fixed32 limit)
{
    Fixed32 distance;

    if (!brq_object_has_shape(b)) {
        return 0;
    }
    if (a != g_brq_objects && b == g_brq_objects && brq_object_type(a) <= 26 &&
        (a->flags & 0x08000000)) {
        return 0;
    }
    if (b->x > a->x + limit || b->x < a->x - limit ||
        b->z > a->z + limit || b->z < a->z - limit) {
        return 0;
    }
    distance = brq_ground_distance(a, b);
    if (distance > limit) {
        return 0;
    }
    return distance;
}

/* 0605f36c */
Uint16 brq_target_heading(BrqObject *a, BrqObject *b, Uint16 arc)
{
    Uint16 angle, offset, center;

    if (!brq_object_has_shape(b)) {
        return 0xffff;
    }
    if (a != g_brq_objects && b == g_brq_objects && brq_object_type(a) <= 26 &&
        (a->flags & 0x08000000)) {
        return 0xffff;
    }
    /* Low byte: facing offset. High byte: half-width, in 256ths of a turn. */
    center = arc & 255;
    arc >>= 8;
    angle = brq_relative_heading(a, b);
    offset = angle - center;
    offset += arc;
    offset &= 255;
    arc += arc;
    if (offset > arc) {
        return 0xffff;
    }
    return angle;
}

/* 0605f3fc */
Fixed32 brq_check_object_pair(BrqObject *a, BrqObject *b, Fixed32 radius, Uint16 arc)
{
    Fixed32 result;

    if (brq_target_heading(a, b, arc) != 0xffff) {
        result = brq_target_distance(a, b, radius);
    } else {
        result = 0;
    }
    return result;
}

/* 0605f448 */
Fixed32 brq_clear_shot(BrqObject *object, BrqObject *target, Fixed32 radius,
                      Uint16 arc, Fixed32 clearance)
{
    Vec3Fx velocity;
    BrqShape probe;
    BrqShape *shape;
    BrqObject *other;
    Fixed32 distance;
    Uint16 hit;

    if (!brq_object_has_shape(target)) {
        return 0;
    }
    radius = brq_check_object_pair(object, target, radius, arc);
    if (!radius) {
        return 0;
    }
    /* Trace to the target using the projectile clearance, not the actor shape. */
    velocity = object->velocity;
    shape = object->shape;
    probe.radius = clearance;
    object->shape = &probe;
    brq_set_velocity(radius, 0, brq_heading_to_object(object, target) << 16, object);
    hit = brq_trace_world(object);
    object->velocity = velocity;
    object->shape = shape;
    if (hit && g_brq_contact.distance + clearance < radius) {
        return 0;
    }
    other = g_brq_objects;
    do {
        if (other != target && brq_object_has_shape(other)) {
            distance = brq_check_object_pair(object, other, radius, arc);
            if (distance && distance < radius) {
                return 0;
            }
        }
        other++;
    } while (other < &g_brq_objects[15]);
    return radius;
}
