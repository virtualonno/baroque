#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

void brq_setup_item_launch(BrqObject *object)
{
    BrqObjectStats *stats;
    BrqItemInfo *info;
    Uint16 group;
    BrqObjectFn setup;

    if (object->state) {
        object->state--;
        return;
    }
    stats = brq_object_stats(object);
    object->flags |= 0x320;
    object->x = g_brq_objects->x;
    object->y = g_brq_objects->y;
    object->z = g_brq_objects->z;
    object->pitch = 0;
    if (object->param == 2) {
        object->heading = brq_rng_next() & 0xff0000;
        object->param = 0;
    } else {
        object->heading = g_brq_objects->angles.y;
    }
    if (!object->param) {
        aaa_play_sfx(0x102, 0, 0);
        group = (stats->item >> 8) - 1;
        brq_set_velocity(0x100000, object->pitch, object->heading, object);
        object->sub_state = g_brq_launch_parameters[group];
    } else {
        aaa_play_sfx(0x104, 0, 0);
        object->y += 0x198000;
        brq_set_velocity(0xc0000, object->pitch, object->heading, object);
        object->sub_state = 0xc0;
    }
    info = brq_item_info(stats->item);
    object->attack = info->throw_power;
    object->element_flags = 0;
    if (!object->param && BRQ_PLAYER->condition == 8) {
        object->attack += 10;
        object->velocity.x *= 2;
        object->velocity.z *= 2;
    }
    object->update = brq_update_thrown_item;
    setup = g_brq_launch_setup_base[stats->item >> 8];
    if (setup)
        setup(object);
}
