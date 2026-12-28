#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"
#include "baroque/sys.h"

/* The emitter uses the spread word as its radius and the following
 * two words for the angle and the frame countdown. */
#define SPIRAL_HEADING(o) (*(SaturnSint32Alias *)&(o)->work_x)
#define SPIRAL_DELAY(o)   (*(Uint8 *)&(o)->work_word)

/* 0606be0c */
void brq_emit_spiral_pair(BrqObject *object)
{
    Vec3Fx offset;
    BrqEntityRecord *child;
    Fixed32 heading;
    Uint16 sound, play_sound;

    if (!object->spread.word) {
        object->spread.word = 96 * FIXED_ONE;
        SPIRAL_HEADING(object) = brq_effect_random() & 0xfc0000;
        SPIRAL_DELAY(object) = 8;
        object->scale.x = FIXED_ONE;
    }
    if (!--SPIRAL_DELAY(object)) {
        SPIRAL_DELAY(object) = 2;
        heading = SPIRAL_HEADING(object);
        /* Both arms share the sound roll but choose their own variant. */
        sound = brq_effect_random() & 1;

        child = brq_attach_record(object, brq_update_scatter_trail);
        if (child) {
            child->param_b = brq_effect_random() & 1;
            brq_rotate_offset(&offset, 0, 0, object->spread.word, 0, 0, heading);
            child->x = object->x + offset.x;
            child->z = object->z + offset.z;
            if (sound)
                aaa_play_sfx(0x11d, 0x200, child);
        }

        child = brq_attach_record(object, brq_update_scatter_trail);
        if (child) {
            child->param_b = brq_effect_random() & 1;
            brq_rotate_offset(&offset, 0, 0, object->spread.word, 0, 0, heading + 0x800000);
            child->x = object->x + offset.x;
            child->z = object->z + offset.z;
            play_sound = sound != 0;
            if (play_sound)
                aaa_play_sfx(0x11d, 0x200, child);
        }

        SPIRAL_HEADING(object) = (SPIRAL_HEADING(object) + 0x200000) & 0xff0000;
        object->spread.word += 30 * FIXED_ONE;
    }
    object->scale.x += 0x6666;
    if (object->scale.x > 10 * FIXED_ONE)
        brq_release_object(object);
}

/* 0606bfac */
void brq_spawn_compound_effect(BrqObject *owner)
{
    BrqObject *object;
    BrqEntityRecord *record;

    object = brq_create_object(brq_emit_spiral_pair, BRQ_OBJECT_POOL_EFFECTS, 0);
    if (object != NULL) {
        object->x = owner->x;
        object->z = owner->z;
        object->spread.word = 0;
    }
    brq_spawn_effect(owner, brq_emit_particle_ring);
    brq_spawn_effect(owner, brq_update_expanding_ring);
    record = brq_spawn_effect(owner, brq_update_paired_ring);
    if (record != NULL) {
        record->y = -48 * FIXED_ONE;
        record->param_e = 24;
    }
}
