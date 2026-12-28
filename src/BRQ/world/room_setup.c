#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"
#include "baroque/render.h"

/* 06059538 */
void brq_place_room_marker(void)
{
    BrqObject *object;
    BrqEntitySlot *marker;

    object = brq_find_object_slot(15, 65);
    object->shape = g_brq_objects->shape;
    g_brq_exit_marker = object;
    while (!brq_try_spawn_rooms(object, 0x40ff)) {
    }
    marker = brq_create_entity(brq_update_room_marker);
    marker->position.x = object->x;
    marker->position.z = object->z;
    g_brq_exit_marker = (BrqObject *)marker;
    brq_release_object(object);
}
