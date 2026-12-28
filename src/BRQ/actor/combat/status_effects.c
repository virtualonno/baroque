#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "baroque/brq_object.h"
#include "baroque/render.h"

enum {
    BRQ_STATUS_PIVOT_RISE = 0,
    BRQ_STATUS_PIVOT_HOLD = 1,
    BRQ_STATUS_PIVOT_FADE = 2
};

/* 0606a3d8 */
void brq_spawn_stat_sparks(BrqObject *object)
{
    BrqEntityRecord *record;
    Fixed32 height, angle;
    Uint16 i;

    height = brq_shape_effect_height(object) + object->y;
    angle = brq_effect_random() & 0xf80000;
    for (i = 0; i < 4; i++) {
        record = brq_spawn_effect(object, brq_update_stat_spark);
        if (!record) {
            break;
        }
        record->param_c = angle;
        record->param_b = g_brq_objects->heading;
        angle += 64 * FIXED_ONE;
        record->y = height;
    }
}

/* 0606a45c */
void brq_update_stat_spark(BrqEntityRecord *record)
{
    BrqObject *owner;
    Vec3Fx pos;
    BrqEntityRecord *trail;

    if (!(record->flags & 1)) {
        record->param_a = 2 * FIXED_ONE;
        record->param_d.value = (brq_effect_random() & 3) + 1;
        record->flags |= 0x8001;
    }
    owner = record->owner;
    if (owner == g_brq_objects) {
        record->x = owner->x + brq_velocity_x(48 * FIXED_ONE, 0, owner->angles.y);
        record->z = owner->z + brq_velocity_z(48 * FIXED_ONE, 0, owner->angles.y);
    }
    brq_rotate_offset(&pos, 0, record->param_a, 0, record->param_c, 0, record->param_b);
    pos.x += record->x;
    pos.y += record->y;
    pos.z += record->z;
    brq_draw_visible_actor((BrqObject *)record, 0, g_brq_rising_mote_mesh, &record->angles,
                           &pos, &record->scale, 67, 4, 0, 0);
    record->param_a += 5 * FIXED_ONE;
    record->param_c += 14 * FIXED_ONE;
    if (record->param_a > 35 * FIXED_ONE) {
        brq_clear_record(record);
        return;
    }
    if (!--record->param_d.value) {
        trail = brq_attach_record((BrqObject *)record, brq_update_stat_trail);
        if (trail) {
            trail->x = pos.x;
            trail->y = pos.y;
            trail->z = pos.z;
        }
        record->param_d.value = (brq_effect_random() & 3) + 1;
    }
}

/* 0606a5d4 */
void brq_update_stat_trail(BrqEntityRecord *record)
{
    if (!(record->flags & 1)) {
        record->scale.x = record->scale.y = record->scale.z = FIXED_ONE;
        record->param_a = (brq_effect_random() & 7) + 7;
        record->param_b = 0;
        record->flags |= 0x8001;
    }
    record->y += FIXED_ONE;
    brq_draw_visible_actor((BrqObject *)record, 0, g_brq_rising_mote_mesh, &record->angles,
                           (Vec3Fx *)&record->x, &record->scale, 67, 4, 0, 0);
    record->scale.x = record->scale.y ^= 0x1c000;
    if (!--record->param_a) {
        brq_clear_record(record);
    }
}

/* 0606a694 */
void brq_show_status_guard(BrqObject *object)
{
    BrqEntityRecord *record;
    BrqObject *guard;

    if (object != g_brq_objects) {
        record = brq_spawn_effect(object, brq_update_status_pivot);
        if (record) {
            record->y = brq_shape_effect_height(object) + object->y;
        }
    } else {
        guard = &g_brq_objects[65];
        do {
            if (guard->update == brq_update_status_guard) {
                guard->effect_flags &= ~1;
                return;
            }
            guard++;
        } while (guard < &g_brq_objects[73]);
        guard = brq_create_object(brq_update_status_guard, BRQ_OBJECT_POOL_EFFECTS, 0);
        if (guard) {
            guard->target = object;
        }
    }
}

/* 0606a728 */
BrqObject *brq_end_status_guard(void)
{
    BrqObject *guard = &g_brq_objects[65];

    do {
        if (guard->update == brq_update_status_guard) {
            guard->phase = 1;
            guard->delay = 10;
            return guard;
        }
        guard++;
    } while (guard < &g_brq_objects[73]);
    return NULL;
}

/* 0606a76c */
void brq_update_status_pivot(BrqEntityRecord *record)
{
    BrqObject *owner;
    Vec3Fx axis;
    RenderTransform *pivot;

    if (!(record->flags & 1)) {
        record->param_e = 0;
        record->param_a = 0x8000;
        record->param_b = 1;
        record->flags |= 0x8001;
    }
    owner = record->owner;
    record->x = owner->x + brq_velocity_x(-0x40000, 0, g_brq_objects->angles.y);
    record->z = owner->z + brq_velocity_z(-0x40000, 0, g_brq_objects->angles.y);
    axis.x = record->param_a;
    axis.y = axis.z = 0;
    pivot = aaa_submit_camera_pivot(NULL, (Vec3Fx *)&record->x, &axis);
    brq_draw_visible_actor((BrqObject *)record, (Sint32)pivot, &g_brq_status_pivot_mesh[record->param_c],
                           &record->angles, (Vec3Fx *)&record->x, &record->scale, 0, 0,
                           &g_brq_status_shades[record->param_c], 0);
    switch ((Sint32)record->param_e) {
    case BRQ_STATUS_PIVOT_RISE:
        if (record->param_a) {
            record->param_a -= 0x1999;
            if (record->param_a < 0)
                record->param_a = 0;
        } else if (++record->param_c == 4) {
            record->param_e++;
        }
        break;
    case BRQ_STATUS_PIVOT_HOLD:
        if (!--record->param_b)
            record->param_e++;
        break;
    case BRQ_STATUS_PIVOT_FADE:
        record->param_a -= FIXED_ONE;
        record->scale.y -= 0x3333;
        if (record->scale.y < 0)
            brq_clear_record(record);
        break;
    }
}

/* 0606a8ec */
void brq_update_status_guard(BrqObject *object)
{
    Vec3Fx offset;
    BrqObject *player;

    if (!(object->effect_flags & 1)) {
        aaa_play_sfx(0xaab5, 0, 0);
        object->scale.x = 2 * FIXED_ONE;
        object->scale.y = 0x16000;
        object->scale.z = FIXED_ONE;
        object->phase = 0;
        object->effect_flags |= 1;
    }
    object->y = -51 * FIXED_ONE;
    player = g_brq_objects;
    brq_rotate_offset(&offset, 0, 0, 16 * FIXED_ONE, 0, 0, player->angles.y);
    object->x = player->x + offset.x;
    object->z = player->z + offset.z;
    brq_draw_visible_actor(object, 0, g_brq_status_effect_mesh, &object->angles, (Vec3Fx *)&object->x,
                           &object->scale, 0, 0, 0, 0);
    switch (object->phase) {
    case BRQ_STATUS_PIVOT_RISE:
        object->scale.x -= 0x1999;
        object->scale.y -= 0x1199;
        if (object->scale.x <= 0x8400) {
            object->phase = 255;
        }
        break;
    case BRQ_STATUS_PIVOT_HOLD:
        if (!object->delay) {
            object->scale.x += 0x1999;
            object->scale.y += 0x1199;
            if (object->scale.x > 2 * FIXED_ONE) {
                brq_release_object(object);
            }
        } else if (!--object->delay) {
            aaa_play_sfx(0xaab5, 0, 0);
        }
        break;
    }
}

/* 0606aa50 */
void brq_spawn_height_effect(BrqObject *object)
{
    BrqEntityRecord *record = brq_spawn_effect(object, brq_update_status_orbit);

    if (record) {
        record->origin.x = object->x;
        record->origin.y = brq_shape_effect_height(object) + object->y;
        record->origin.z = object->z;
        record->param_b = 0;
    }
}

/* 0606aa9c */
void brq_update_status_orbit(BrqEntityRecord *record)
{
    Vec3Fx offset;
    Fixed32 centers[10] = {
        0, 0, 0, -0x50000, 0x50000, 0, 0, 0x50000, -0x50000, 0
    };
    Fixed32 angle;
    Uint16 i;

    if (!(record->flags & 1)) {
        record->x = record->origin.x + brq_velocity_x(-0x40000, 0, g_brq_objects->angles.y);
        record->z = record->origin.z + brq_velocity_z(-0x40000, 0, g_brq_objects->angles.y);
        record->y = record->origin.y + centers[record->param_b * 2 + 1];
        brq_rotate_offset(&offset, centers[record->param_b * 2], 0, 0, 0, 0, g_brq_objects->angles.y);
        record->x += offset.x;
        record->z += offset.z;
        record->param_a = -FIXED_ONE;
        record->flags |= 1;
    }
    angle = record->angles.z;
    for (i = 0; i < 4; i++) {
        brq_rotate_offset(&offset, 0, record->param_a, 0, record->angles.z, 0, g_brq_objects->angles.y);
        offset.x += record->x;
        offset.y += record->y;
        offset.z += record->z;
        if (!record->param_b)
            brq_draw_visible_actor((BrqObject *)record, 0, g_brq_status_mesh_a, &record->angles,
                                   &offset, &record->scale, 0, 0, 0, 0);
        else
            brq_draw_visible_actor((BrqObject *)record, 0, g_brq_status_mesh_b, &record->angles,
                                   &offset, &record->scale, 0, 0, 0, 0);
        record->angles.z += 0x400000;
    }
    record->angles.z = angle + 0x200000;
    record->param_a -= FIXED_ONE;
    if (record->param_a < -0x40000) {
        if (record->param_b && ++record->param_b != 5)
            record->flags &= ~1;
        else
            brq_clear_record(record);
    }
}
