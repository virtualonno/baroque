#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/brq_hud.h"

void brq_finish_knockback(BrqObject *object);

/* The hit sequence staggers its effects by three frames per status bit. */
void brq_delay_hit_effect(BrqEntityRecord *record)
{
    if (!--record->age)
        record->update = (BrqRecordFn)record->param_a;
}

/* 06063cdc */
void brq_decay_knockback(BrqObject *object)
{
    Uint32 flags;

    flags = object->flags;
    object->flags &= ~8;
    brq_set_velocity(object->param, 0, object->movement_heading, object);
    if (!brq_trace_object_and_world(object, g_brq_objects, 0)) {
        brq_actor_integrate_velocity((BrqActor *)object);
    } else if (g_brq_contact.distance > 0x8000) {
        brq_set_velocity(g_brq_contact.distance, 0, object->movement_heading, object);
        if (!brq_trace_object_and_world(object, g_brq_objects, 0))
            brq_actor_integrate_velocity((BrqActor *)object);
    }
    object->flags = flags;
    if (object != g_brq_objects)
        brq_draw_actor_frame(object);
    object->param >>= 1;
    if (object->param < FIXED_ONE)
        brq_finish_knockback(object);
}

/* 06063d94 */
void brq_slide_until_hit(BrqObject *object)
{
    Uint32 flags;

    flags = object->flags;
    object->flags &= ~8;
    brq_set_velocity(object->param, 0, object->movement_heading, object);
    if (!brq_trace_object_and_world(object, g_brq_objects, 0)) {
        brq_actor_integrate_velocity((BrqActor *)object);
    } else {
        if (g_brq_contact.distance > 0x8000) {
            brq_set_velocity(g_brq_contact.distance, 0, object->movement_heading, object);
            if (!brq_trace_object_and_world(object, g_brq_objects, 0))
                brq_actor_integrate_velocity((BrqActor *)object);
        }
        object->param = 0;
    }
    object->flags = flags;
    if (object != g_brq_objects)
        brq_draw_actor_frame(object);
    if (!object->param)
        brq_finish_knockback(object);
}

/* 06063e58 */
void brq_slide_with_limit(BrqObject *object)
{
    Uint32 flags;
    Vec3Fx start;

    flags = object->flags;
    object->flags &= ~8;
    brq_set_velocity(object->param, 0, object->movement_heading, object);
    if (!brq_trace_object_and_world(object, g_brq_objects, 0)) {
        brq_actor_integrate_velocity((BrqActor *)object);
    } else {
        if (g_brq_contact.distance > 0x8000) {
            brq_set_velocity(g_brq_contact.distance, 0, object->movement_heading, object);
            if (!brq_trace_object_and_world(object, g_brq_objects, 0))
                brq_actor_integrate_velocity((BrqActor *)object);
        }
        object->param = 0;
    }
    object->flags = flags;
    start.x = object->work_x << 16;
    start.y = 0;
    start.z = object->work_z << 16;
    if (MTH_Distance(&start, (Vec3Fx *)&object->x) > 0x1800000)
        object->param = 0;
    if (object != g_brq_objects)
        brq_draw_actor_frame(object);
    if (!object->param)
        brq_finish_knockback(object);
}

/* 06063f58 */
void brq_play_tilt_sequence(BrqObject *object)
{
    Fixed32 x, z;

    switch (object->effect_flags) {
    case 1:
        object->sub_state = 0;
        object->effect_flags++;
        /* fall through */
    case 2:
        if (g_brq_objects->flags & 0x1000) {
            object->effect_flags = 0xffff;
            return;
        }
        x = g_brq_knockback_offsets[object->sub_state];
        z = g_brq_knockback_offsets[object->sub_state + 1];
        if (x == -1 && z == -1) {
            object->effect_flags = 0;
            return;
        }
        g_brq_objects->angles.x = x;
        g_brq_objects->angles.z = z;
        object->sub_state += 2;
        break;
    }
}

/* 06063fe0 */
void brq_finish_knockback(BrqObject *object)
{
    if (object == g_brq_objects) {
        brq_restore_object(object);
        g_brq_contact_item = 0;
        if (object->flags & 0x1000) {
            if (BRQ_PLAYER->condition == 6) {
                object->flags &= ~0x1000;
                g_brq_tilt_controller->effect_flags = 0;
                brq_gain_hp(999);
                brq_gain_vitality(999);
                BRQ_PLAYER->condition = 10;
                brq_start_lift_effect(object);
                brq_draw_message(g_brq_msg_knockback_end, 0, 0);
            } else {
                brq_begin_floor_exit(object);
                g_brq_tilt_controller->effect_flags = 0xffff;
            }
        }
    } else if ((object->flags & 0x1000) && brq_object_type(object) <= 26) {
        brq_release_linked_object(object);
        brq_start_lift_effect(object);
    } else {
        object->flags &= ~0x800;
        brq_restore_object(object);
    }
}
