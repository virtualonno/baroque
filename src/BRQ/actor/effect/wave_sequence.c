#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "baroque/brq_object.h"

enum {
    BRQ_WAVE_VARIANT_04 = 4,
    BRQ_WAVE_VARIANT_08 = 8,
    BRQ_WAVE_VARIANT_10 = 16,
    BRQ_WAVE_VARIANT_20 = 32,
    BRQ_WAVE_VARIANT_100 = 0x100,
    BRQ_WAVE_VARIANT_200 = 0x200,
    BRQ_WAVE_VARIANT_400 = 0x400
};

typedef struct BrqWaveHitView { unsigned char pad_0x00[104]; Uint16 first; Uint8 step; } BrqWaveHitView;

typedef struct BrqEffectProgress {
    unsigned char pad_0x00[100];
    Uint8 rate;
    unsigned char pad_0x65;
    Uint16 intensity, frame, progress;
} BrqEffectProgress;

typedef struct BrqWaveState {
    unsigned char pad_0x00[96];
    Uint8 flags, delay, active;
    unsigned char pad_0x63;
    Uint8 rate;
    unsigned char pad_0x65;
    Uint16 intensity, frame, progress, saved;
} BrqWaveState;

typedef union BrqWaveView {
    BrqObject *object;
    BrqWaveState *state;
    BrqWaveHitView *hit;
} BrqWaveView;

static __inline__ BrqWaveState *brq_wave_state(BrqObject *object)
{
    BrqWaveView view;
    view.object = object;
    return view.state;
}

static __inline__ BrqWaveHitView *brq_wave_hit_view(BrqObject *object)
{
    BrqWaveView view;
    view.object = object;
    return view.hit;
}

#define WAVE(obj) brq_wave_state(obj)

/* 06068af8 */
Uint16 brq_test_wave_hit(BrqObject *object, Vec3Fx *hit)
{
    Vec3Fx offset, side, *point;
    BrqEntityRecord *child;
    BrqEntitySlot *fixture;
    Uint16 first, step, result, count;
    Sint16 frame;

    first = brq_wave_hit_view(object)->first;
    step = brq_wave_hit_view(object)->step;
    if (step > 12) step = 12;
    brq_set_velocity(0x400000, 0, g_brq_objects->angles.y, object);
    result = 255;
    count = 0;
    for (frame = step - 1; frame > first; frame--) {
        if (count < 3 && frame > 0) {
            point = &g_brq_wave_points[frame];
            offset.x = point->x;
            offset.y = point->y;
            offset.z = 0;
            if (object->scale.x < 0) offset.x = -offset.x;
            brq_rotate_offset(&offset, offset.x, offset.y, 0, object->angles.z, 0, g_brq_objects->angles.y);
            switch (object->effect_flags & 0x600) {
            default:
                object->x = g_brq_objects->x + offset.x;
                object->y = g_brq_objects->y + offset.y;
                object->z = g_brq_objects->z + offset.z;
                break;
            case BRQ_WAVE_VARIANT_400:
                brq_rotate_offset(&side, 0x140000, 0, 0x200000, 0, 0, g_brq_objects->angles.y);
                object->x = g_brq_objects->x + offset.x + side.x;
                object->y = g_brq_objects->y + offset.y + side.y;
                object->z = g_brq_objects->z + offset.z + side.z;
                break;
            case BRQ_WAVE_VARIANT_200:
                brq_rotate_offset(&side, -0x140000, 0, 0x200000, 0, 0, g_brq_objects->angles.y);
                object->x = g_brq_objects->x + offset.x + side.x;
                object->y = g_brq_objects->y + offset.y + side.y;
                object->z = g_brq_objects->z + offset.z + side.z;
                break;
            }
            if ((object->effect_flags & 0x4000) && (count == 0 || count == 2) && (Uint16)(frame - 1) < 9) {
                child = brq_attach_record(object, brq_update_scattered_particle);
                if (child) {
                    child->x = object->x + brq_velocity_x(0x380000, 0, g_brq_objects->angles.y);
                    child->y = object->y;
                    child->z = object->z + brq_velocity_z(0x380000, 0, g_brq_objects->angles.y);
                    child->param_a = g_brq_objects->angles.y;
                }
            }
            if (brq_trace_world(object)) {
                if (object->effect_flags & 0x4000) aaa_play_sfx(0x114, 0x100, object);
                aaa_play_sfx(0x11a, 0, NULL);
                g_brq_impact_target = g_brq_objects;
                g_brq_impact_cooldown = 3;
                hit->x = object->x;
                hit->y = object->y;
                hit->z = object->z;
                result = frame;
                fixture = brq_trace_fixtures(object);
                if (fixture) fixture->flags |= 0x100;
                break;
            }
        }
        count++;
    }
    return result;
}

/* 06068d6c */
void brq_emit_wave_segment(BrqObject *object, Uint16 stop, Uint16 first, Uint16 end, Uint16 intensity)
{
    Vec3Fx offset, position;
    BrqEntityRecord *child;
    Sint16 frame;
    Uint16 mode;

    object->x = g_brq_objects->x + brq_velocity_x(-0x180000, 0, g_brq_objects->angles.y);
    object->y = g_brq_objects->y;
    object->z = g_brq_objects->z + brq_velocity_z(-0x180000, 0, g_brq_objects->angles.y);
    for (frame = first; frame < end; frame++) {
        mode = 0;
        if (intensity > 6) mode = 0x100;
        if (frame == 6 && !(object->spread.hit[0] & 0x80)) {
            object->spread.hit[0] |= 0x80;
            brq_resolve_melee();
            if (object->effect_flags & 0x8000) {
                aaa_play_sfx(0x132, 0, NULL);
                child = brq_spawn_effect(g_brq_objects, brq_update_wave_trail);
                if (child) child->angles.y = g_brq_objects->heading;
                if (object->effect_flags & 0x100) {
                    child = brq_spawn_effect(g_brq_objects, brq_update_wave_trail);
                    if (child) {
                        child->angles.y = (g_brq_objects->heading - 0x140000) & 0xff0000;
                        child->displacement.x = 1;
                    }
                    child = brq_spawn_effect(g_brq_objects, brq_update_wave_trail);
                    if (child) {
                        child->angles.y = (g_brq_objects->heading + 0x140000) & 0xff0000;
                        child->displacement.x = 1;
                    }
                }
            }
        }
        switch (object->effect_flags & 0x700) {
        default:
            aaa_submit_model(NULL, &g_brqWaveAttackMeshes[frame], &object->angles, (Vec3Fx *)&object->x,
                             &object->scale, intensity + 15, 12, NULL, mode);
            break;
        case BRQ_WAVE_VARIANT_400:
            brq_rotate_offset(&offset, 0x140000, 0, 0x200000, 0, 0, g_brq_objects->angles.y);
            position.x = g_brq_objects->x + offset.x;
            position.y = object->y + 0x80000;
            position.z = g_brq_objects->z + offset.z;
            aaa_submit_model(NULL, &g_brqWaveAttackMeshes[frame], &object->angles, &position,
                             &object->scale, intensity + 15, 12, NULL, mode);
            break;
        case BRQ_WAVE_VARIANT_200:
            brq_rotate_offset(&offset, -0x140000, 0, 0x200000, 0, 0, g_brq_objects->angles.y);
            position.x = g_brq_objects->x + offset.x;
            position.y = object->y + 0x80000;
            position.z = g_brq_objects->z + offset.z;
            aaa_submit_model(NULL, &g_brqWaveAttackMeshes[frame], &object->angles, &position,
                             &object->scale, intensity + 15, 12, NULL, mode);
            break;
        }
        intensity--;
        if (frame == stop) break;
    }
}

void brq_advance_wave_effect(BrqObject *object)
{
    BrqEffectProgress *effect = (BrqEffectProgress *)object;
    Uint16 frame = effect->frame;
    Uint16 step = effect->progress >> 8;
    Uint16 intensity = effect->intensity >> 8;

    if (step > 12)
        step = 12;
    brq_emit_wave_segment((BrqObject *)effect, 255, frame, step, intensity);
    effect->progress += g_brq_wave_rates[effect->rate];
    step = effect->progress >> 8;
    if (*(Uint8 *)&effect->intensity != 15) {
        effect->intensity += g_brq_wave_rates[effect->rate];
        if (effect->intensity > 0xf00)
            effect->intensity = 0xf00;
    }
    if (step > 12) {
        effect->frame = step - 12;
        if (step - 12 > 11)
            brq_release_object((BrqObject *)effect);
    }
}

void brq_update_wave_sequence(BrqObject *object)
{
    BrqObject *copy;
    BrqEntityRecord *child;
    Vec3Fx hit;
    Uint16 rate, frame, step, intensity, stop, done, count, limit;
    Sint16 i;
    Uint8 *src, *dst;

    /* First tick initializes swing orientation and spawns paired side arcs for triple-slash (0x100). */
    if (!(object->effect_flags & 1)) {
        object->shape = &g_brq_unarmed_shape;
        WAVE(object)->saved = object->effect_flags;
        object->effect_flags |= 1;
        object->angles.x = 0;
        object->angles.y = 0;
        object->angles.z = 0;
        object->target = NULL;
        object->state = 1;
        object->scale.x = object->scale.y = object->scale.z = FIXED_ONE;
        switch (object->effect_flags & 0x728) {
        case BRQ_WAVE_VARIANT_08:
        case BRQ_WAVE_VARIANT_20:
            object->effect_flags |= 0x80;
            object->scale.x = -FIXED_ONE;
            break;
        case BRQ_WAVE_VARIANT_100:
            g_brq_wave_repeat_count = 3;
            object->angles.z = 0xd80000;
            copy = brq_create_object(brq_update_wave_sequence, BRQ_OBJECT_POOL_EFFECTS, 0);
            WAVE(copy)->rate = WAVE(object)->rate;
            copy->effect_flags = (object->effect_flags & 2) | 0x400;
            WAVE(copy)->delay = (7 - WAVE(object)->rate) / 2 + 1;
            copy = brq_create_object(brq_update_wave_sequence, BRQ_OBJECT_POOL_EFFECTS, 0);
            WAVE(copy)->rate = WAVE(object)->rate;
            copy->effect_flags = (object->effect_flags & 2) | 0x200;
            WAVE(copy)->delay = (7 - WAVE(object)->rate) / 2 + 3;
            break;
        case BRQ_WAVE_VARIANT_400:
            object->angles.z = 0xf80000;
            break;
        case BRQ_WAVE_VARIANT_200:
            object->angles.z = 0x80000;
            object->scale.x = -FIXED_ONE;
            break;
        default:
            object->effect_flags |= 0x40;
            break;
        }
        WAVE(object)->flags = 0;
        WAVE(object)->active = 1;
        WAVE(object)->frame = 0;
        WAVE(object)->progress = g_brq_wave_rates[WAVE(object)->rate];
        WAVE(object)->intensity = WAVE(object)->progress - 256;
        if (object->effect_flags & 0x4000)
            aaa_play_sfx(0x114, 0, NULL);
        else
            aaa_play_sfx(0x100, 0, NULL);
        g_brq_impact_target = g_brq_objects;
        g_brq_impact_cooldown = 3;
    }
    if (WAVE(object)->delay) {
        WAVE(object)->delay--;
        return;
    }
    rate = g_brq_wave_rates[WAVE(object)->rate];
    frame = WAVE(object)->frame;
    step = WAVE(object)->progress >> 8;
    intensity = WAVE(object)->intensity >> 8;
    if (step > 12) step = 12;
    /* Trace the active wave arc against world geometry; wall impact spawns four fragments and aborts. */
    stop = brq_test_wave_hit(object, &hit);
    brq_emit_wave_segment(object, stop, frame, step, intensity);
    if (stop != 255) {
        if (!(object->effect_flags & 0x700) || !--g_brq_wave_repeat_count)
            g_brq_objects->flags &= ~0x40;
        for (i = 0; i < 4; i++) {
            child = brq_attach_record(object, brq_update_wave_fragments);
            if (!child) break;
            child->param_b = g_brq_objects->angles.y;
            child->x = hit.x;
            child->y = hit.y;
            child->z = hit.z;
            if (object->effect_flags & 0x80)
                child->scale.x = -FIXED_ONE;
            else
                child->scale.x = FIXED_ONE;
            child->angles.z = object->angles.z;
        }
        brq_release_object(object);
        return;
    }
    WAVE(object)->progress += rate;
    step = WAVE(object)->progress >> 8;
    if (*(Uint8 *)&WAVE(object)->intensity != 15) {
        WAVE(object)->intensity += rate;
        if (WAVE(object)->intensity > 0xf00)
            WAVE(object)->intensity = 0xf00;
    }
    limit = (object->effect_flags & 2) ? 7 : 11;
    if (step > 12) {
        WAVE(object)->frame = step - 12;
        if (step - 12 > limit) {
            /* Chained swings (bit 1) clone a fading tail onto brq_advance_wave_effect and rotate for the follow-up. */
            done = 0;
            if (object->effect_flags & 2) {
                copy = brq_create_object(brq_update_wave_sequence, BRQ_OBJECT_POOL_EFFECTS, 0);
                if (copy) {
                    dst = (Uint8 *)copy;
                    src = (Uint8 *)object;
                    count = sizeof(*copy);
                    do {
                        *dst++ = *src++;
                    } while (--count);
                    copy->update = brq_advance_wave_effect;
                }
                switch (object->effect_flags & 0x73c) {
                case BRQ_WAVE_VARIANT_04:
                default:
                    object->angles.z = 0x700000;
                    object->effect_flags &= ~2;
                    break;
                case BRQ_WAVE_VARIANT_08:
                    object->angles.z = 0x900000;
                    object->effect_flags &= ~2;
                    break;
                case BRQ_WAVE_VARIANT_10:
                    if (object->effect_flags & 0x40) {
                        if (object->angles.z) {
                            object->angles.z = 0;
                            object->scale.x = -FIXED_ONE;
                            object->effect_flags &= ~0x40;
                            object->effect_flags |= 0x80;
                        } else {
                            object->angles.z = 0x700000;
                        }
                    } else if (object->angles.z) {
                        done++;
                    } else {
                        object->angles.z = 0x900000;
                        object->effect_flags &= ~2;
                    }
                    break;
                case BRQ_WAVE_VARIANT_100:
                case BRQ_WAVE_VARIANT_200:
                case BRQ_WAVE_VARIANT_400:
                    if (!(object->effect_flags & 0x800)) {
                        object->effect_flags &= ~2;
                        object->effect_flags |= 0x800;
                        object->angles.z += 0x800000;
                    } else {
                        done++;
                    }
                    break;
                }
            } else {
                switch (object->effect_flags & 0x30) {
                case BRQ_WAVE_VARIANT_10:
                    if (object->effect_flags & 0x100) {
                        object->effect_flags = WAVE(object)->saved & 0xf7ee;
                        return;
                    }
                    if (!(object->effect_flags & 0x80)) {
                        object->effect_flags |= 0x80;
                        object->scale.x = -FIXED_ONE;
                    } else {
                        done = 1;
                    }
                    break;
                case BRQ_WAVE_VARIANT_20:
                    if (!(object->effect_flags & 0x40)) {
                        object->effect_flags |= 0x40;
                        object->scale.x = FIXED_ONE;
                    } else {
                        done = 1;
                    }
                    break;
                default:
                    done++;
                    break;
                }
            }
            if (done) {
                if (!(object->effect_flags & 0x700) || !--g_brq_wave_repeat_count)
                    g_brq_objects->flags &= ~0x40;
                brq_release_object(object);
            } else {
                WAVE(object)->flags &= 0x7f;
                WAVE(object)->frame = 0;
                WAVE(object)->progress = g_brq_wave_rates[WAVE(object)->rate];
                WAVE(object)->intensity = WAVE(object)->progress - 256;
                if (object->effect_flags & 0x4000)
                    aaa_play_sfx(0x114, 0, NULL);
                else
                    aaa_play_sfx(0x100, 0, NULL);
                g_brq_impact_target = g_brq_objects;
                g_brq_impact_cooldown = 3;
            }
        }
    }
}
