#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "baroque/brq_object.h"

/* 0606e6c0 */
Uint16 brq_trace_world(BrqObject *object)
{
    brq_probe_heights(object);
    brq_queue_wall_hit(object);
    brq_find_geometry_contact(object);
    return g_brq_contact.hit;
}

/* 0606e6fc */
Uint16 brq_probe_heights(BrqObject *object)
{
    Fixed32 y;
    Uint16 hit;

    if (!object->shape) {
        g_brq_contact.hit = 0;
        return 0;
    }
    y = object->y;
    if (object == g_brq_objects) {
        object->y += 0x330000;
    }
    object->y -= object->shape->radius;
    hit = brq_trace_grid(object);
    if (!hit && !(object->flags & 32)) {
        if (object == g_brq_objects) {
            object->y = y + 0x330000 + object->shape->radius;
        } else {
            object->y = y + object->shape->radius;
        }
        hit = brq_trace_grid(object);
    }
    object->y = y;
    return hit;
}

/* 0606e788 */
BrqEntitySlot *brq_trace_fixtures(BrqObject *object)
{
    g_brq_contact.hit = 0;
    return brq_find_geometry_contact(object);
}

/* 0606e7a8 */
BrqEntitySlot *brq_find_geometry_contact(BrqObject *object)
{
    Vec3Fx pos, velocity;
    BrqContact contact;
    BrqEntitySlot *slot, *hit = NULL;
    Fixed32 saved_x;

    slot = g_brq_entity_slots;
    do {
        if (!slot->geometry)
            continue;
        pos.x = object->x - slot->position.x;
        if (pos.x > 0x1000000 || pos.x < -0x1000000)
            continue;
        pos.z = object->z - slot->position.z;
        if (pos.z > 0x1000000 || pos.z < -0x1000000)
            continue;
        pos.y = object->y;
        if (object == g_brq_objects)
            pos.y += 0x330000;
        pos.y -= object->shape->radius;
        pos.y -= slot->position.y;
        velocity.y = object->velocity.y;
        /* Transform both the contact point and the motion into slot space. */
        switch (slot->flags & 0xc000) {
        case BRQ_FIXTURE_NORTH:
            velocity.x = object->velocity.x;
            velocity.z = object->velocity.z;
            break;
        case BRQ_FIXTURE_WEST:
            saved_x = pos.x;
            pos.x = pos.z;
            pos.z = -saved_x;
            velocity.x = object->velocity.z;
            velocity.z = -object->velocity.x;
            break;
        case BRQ_FIXTURE_SOUTH:
            pos.x = -pos.x;
            pos.z = -pos.z;
            velocity.x = -object->velocity.x;
            velocity.z = -object->velocity.z;
            break;
        default:
            saved_x = pos.x;
            pos.x = -pos.z;
            pos.z = saved_x;
            velocity.x = -object->velocity.z;
            velocity.z = object->velocity.x;
            break;
        }
        brq_resolve_mesh_contact(pos.x, pos.y, pos.z, &velocity, object->shape->radius,
                     slot->geometry, &contact);
        if (contact.hit) {
            if (g_brq_contact.hit) {
                if (g_brq_contact.distance > contact.distance) {
                    g_brq_contact.hit = contact.hit;
                    g_brq_contact.distance = contact.distance;
                    g_brq_contact.x = contact.x;
                    g_brq_contact.z = contact.z;
                    hit = slot;
                }
            } else {
                g_brq_contact.hit = contact.hit;
                g_brq_contact.distance = contact.distance;
                g_brq_contact.x = contact.x;
                g_brq_contact.z = contact.z;
                hit = slot;
            }
        }
    } while (++slot < &g_brq_entity_slots[30]);
    return hit;
}
