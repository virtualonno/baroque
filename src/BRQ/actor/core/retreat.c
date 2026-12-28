#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "baroque/brq_player.h"
#include "baroque/brq_object.h"

void brq_retreat_from_player(BrqObject *object, Fixed32 speed, Uint32 turn);

/* 0605fd84 */
void brq_reset_object_counter(BrqObject *object)
{
    brq_object_stats(object)->move_heading = 0;
}

/* 0605fda0 */
Uint16 brq_wander(BrqObject *object, Fixed32 speed, Uint32 turn)
{
    Vec3Fx velocity;
    BrqObjectStats *stats;
    Fixed32 heading;

    if (object->flags & 0x01000000)
        return 0;
    if (object->flags & 0x40000000)
        speed >>= 2;
    if (object->flags & 0x08000000) {
        brq_retreat_from_player(object, speed, turn);
        return 0;
    }
    velocity = object->velocity;
    stats = brq_object_stats(object);
    if (!stats->move_heading)
        stats->move_heading = brq_random_range(0, 255) | 0x8000;
    heading = (stats->move_heading & 255) << 16;
    if (!turn)
        object->heading = heading;
    else
        object->heading = brq_approach_heading(object, heading, turn & 0xffffff);
    if (object->heading == heading)
        stats->move_heading = 0;
    if (!(turn & 0x80000000)) {
        brq_set_velocity(speed, 0, object->heading, object);
        if (!brq_trace_object_and_world(object, g_brq_objects, 0))
            brq_actor_integrate_velocity((BrqActor *)object);
    }
    object->velocity = velocity;
    return stats->move_heading;
}

/* 0605fecc */
void brq_retreat_from_player(BrqObject *object, Fixed32 speed, Uint32 turn)
{
    Vec3Fx velocity;
    BrqObjectStats *stats;
    Fixed32 heading;

    velocity = object->velocity;
    stats = brq_object_stats(object);
    if (!stats->move_heading)
        stats->move_heading = (brq_heading_to_object(object, g_brq_objects) ^ 0x80) | 0x8000;
    heading = (stats->move_heading & 255) << 16;
    if (!turn)
        object->heading = heading;
    else
        object->heading = brq_approach_heading(object, heading, turn & 0xffffff);
    if (object->heading == heading)
        stats->move_heading = 0;
    if (!(turn & 0x80000000)) {
        brq_set_velocity(speed, 0, object->heading, object);
        if (!brq_trace_object_and_world(object, g_brq_objects, 0))
            brq_actor_integrate_velocity((BrqActor *)object);
    }
    object->velocity = velocity;
}

/* 0605ffac */
void brq_init_object_counters(BrqObject *object)
{
    BrqObjectStats *stats;

    stats = brq_object_stats(object);
    stats->scale_index = 0;
    stats->scale_timer = 1;
}
