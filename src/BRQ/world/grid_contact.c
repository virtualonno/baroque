#include "baroque/brq_internal.h"
#include "baroque/brq_render.h"
#include "baroque/render.h"
#include "room_geometry.inc"

/* 0606f418 */
void brq_resolve_grid_contact(Sint16 col, Sint16 row, BrqObject *object)
{
    Vec3Fx pos, local, velocity;
    BrqContact contact;
    Uint16 cell, tile, rotation;

    if (col < 0 || col >= 64 || row < 0 || row >= 64 || g_brq_contact.hit)
        return;
    cell = g_brq_floor_grid[row * 64 + col];
    tile = (Uint8)cell;
    if (tile == 255)
        return;
    pos.x = object->x + (0xfc00000 - MTH_IntToFixed((Sint16)(col * 128)));
    pos.y = object->y;
    pos.z = object->z - (0xfc00000 - MTH_IntToFixed((Sint16)(row * 128)));
    /* Regular tiles store their contact geometry in a rotated frame. */
    if (tile <= 235) {
        if (!g_brq_fixtures->tile_properties[tile])
            return;
        rotation = (cell & 0xc000) >> 14;
        MTH_TransformDirection(&pos, &g_brq_contact_rotations[rotation].rot, &local);
        MTH_TransformDirection(&object->velocity, &g_brq_contact_rotations[rotation].rot, &velocity);
        brq_resolve_mesh_contact(local.x, local.y, local.z, &velocity, object->shape->radius,
                     g_brq_fixtures->tile_properties[tile], &g_brq_contact);
        /* Test the second surface as well, retaining the nearer contact. */
        if ((cell & 0xf00) == 0x100) {
            rotation = ((cell >> 12) + 2) & 3;
            MTH_TransformDirection(&pos, &g_brq_contact_rotations[rotation].rot, &local);
            MTH_TransformDirection(&object->velocity, &g_brq_contact_rotations[rotation].rot, &velocity);
            if (!g_brq_contact.hit) {
                brq_resolve_mesh_contact(local.x, local.y, local.z, &velocity, object->shape->radius,
                             g_brq_fixtures->special_properties[19], &g_brq_contact);
            } else {
                brq_resolve_mesh_contact(local.x, local.y, local.z, &velocity, object->shape->radius,
                             g_brq_fixtures->special_properties[19], &contact);
                if (contact.hit && g_brq_contact.distance > contact.distance) {
                    g_brq_contact.hit = contact.hit;
                    g_brq_contact.x = contact.x;
                    g_brq_contact.z = contact.z;
                    g_brq_contact.distance = contact.distance;
                }
            }
        }
    } else {
        tile -= 236;
        if (g_brq_fixtures->special_properties[tile])
            brq_resolve_mesh_contact(pos.x, pos.y, pos.z, &object->velocity, object->shape->radius,
                         g_brq_fixtures->special_properties[tile], &g_brq_contact);
    }
}
