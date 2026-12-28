#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/brq_object.h"
#include "baroque/sys.h"

/* 0606b9c4 */
void brq_update_sweep_hits(BrqObject *object)
{
    BrqObject *target;
    Sint16 arc;

    if (!(object->flags & 1)) {
        object->spread.hit[0] = 120;
        object->spread.hit[1] = 1;
        object->flags |= 1;
    }
    if (!--object->spread.hit[0]) {
        brq_release_object(object);
        return;
    }
    if (!--object->spread.hit[1]) {
        object->spread.hit[1] = 15;
        brq_set_object_effect(object, 70, 1);
        object->x = g_brq_objects->x;
        object->z = g_brq_objects->z;
        arc = ((g_brq_objects->heading >> 16) & 0xff) | 0x1800;
        target = g_brq_objects + 1;
        do {
            if (target->shape && !(target->flags & 0x1700) &&
                brq_check_object_pair(object, target, 0xc00000, arc))
                brq_apply_hit(object, target, 0, 0xff000000, 0);
        } while (++target < g_brq_objects + 15);
    }
}

/* 0606babc */
void brq_update_scattered_flare(BrqEntityRecord *record)
{
    Uint16 flags = 0;
    Fixed32 heading, pitch, speed;

    if (!(record->flags & 1)) {
        record->y = -0x400000;
        record->x = g_brq_objects->x + brq_velocity_x(0x40000, 0, g_brq_objects->heading);
        record->z = g_brq_objects->z + brq_velocity_z(0x40000, 0, g_brq_objects->heading);
        record->y = -0x320000;
        heading = (brq_rng_next() & 0x30000) - 0x20000;
        pitch = (brq_rng_next() & 0x70000) - 0x40000;
        heading += record->param_a;
        speed = (brq_rng_next() & 0x1c000) + 0x48000;
        brq_set_velocity(speed, pitch, heading, (BrqObject *)record);
        record->scale.x = record->scale.y = record->scale.z = 0x6666;
        record->param_a = 0;
        record->param_b = 2;
        record->flags |= 0x8001;
    }
    record->x += record->origin.x;
    record->y += record->origin.y;
    record->z += record->origin.z;
    if (record->param_a == 6)
        flags = 0x100;
    brq_draw_visible_actor((BrqObject *)record, 0, g_brqImpactMesh2, &record->angles,
                           (Vec3Fx *)&record->x, &record->scale, record->param_a + 56, 0, 0, flags);
    if (record->param_a < 6)
        record->scale.x = record->scale.y = record->scale.z += 0xa3d;
    else
        record->origin.y -= 0xcccc;
    if (!--record->param_b) {
        record->param_b = (brq_effect_random() & 1) + 2;
        if (++record->param_a == 7)
            brq_clear_record(record);
    }
}

/* 0606bc74 */
void brq_update_sweep_effect(BrqObject *object)
{
    BrqEntityRecord *record;

    if (!object->spread.hit[0]) {
        aaa_play_sfx(0x114, 0, 0);
        object->spread.hit[0] = 128;
        object->angles.y = (brq_rng_next() & 0x3f0000) - 0x200000;
        if (object->angles.y < 0)
            object->spread.hit[1] = 0;
        else
            object->spread.hit[1] = 1;
    }
    record = brq_spawn_effect(object, brq_update_scattered_flare);
    if (record)
        record->param_a = g_brq_objects->heading + object->angles.y;
    if (!object->spread.hit[1]) {
        object->angles.y -= 0x40000;
        if (object->angles.y < -0x200000)
            object->spread.hit[1] ^= 1;
    } else {
        object->angles.y += 0x40000;
        if (object->angles.y > 0x200000)
            object->spread.hit[1] ^= 1;
    }
    if (!--object->spread.hit[0])
        brq_release_object(object);
    else if (!(object->spread.hit[0] & 15))
        aaa_play_sfx(0x114, 0, 0);
}

/* 0606bd6c */
void brq_scan_sweeping_effects(void)
{
    BrqObject *object = g_brq_objects + 15;
    BrqObject *effect;

    do {
        if (object->update == brq_update_sweep_hits) {
            object->flags &= ~1UL;
            effect = object->target;
            effect->spread.hit[0] = 0;
            return;
        }
    } while (++object < g_brq_objects + 65);
    effect = brq_create_object(brq_update_sweep_effect, BRQ_OBJECT_POOL_EFFECTS, 0);
    object = brq_create_object(brq_update_sweep_hits, BRQ_OBJECT_POOL_ITEMS, 0);
    if (object) {
        brq_object_stats(object)->flags |= 0x80;
        object->x = g_brq_objects->x;
        object->z = g_brq_objects->z;
        object->target = effect;
    } else {
        brq_release_object(effect);
    }
}
