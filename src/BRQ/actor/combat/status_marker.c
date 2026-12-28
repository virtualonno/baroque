#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "baroque/brq_object.h"

void brq_spawn_status_marker(BrqObject *object, Uint16 mode)
{
    BrqEntityRecord *record = brq_spawn_effect(object, brq_update_status_marker);

    if (record) {
        record->y = brq_shape_effect_height(object) + object->y;
        if (mode) {
            record->scale.z = 10;
        } else {
            record->scale.z = 0;
        }
    }
}

void brq_update_status_marker(BrqEntityRecord *record)
{
    Fixed32 spacing[] = { -0x80000, 0x20000, -0x30000, 0x70000 };
    Vec3Fx offset, scale;
    union { Sint32 word; Uint8 delay[4]; } timers;
    BrqObject *owner;
    Fixed32 speed;
    Uint8 i, active, phase;

    owner = record->owner;
    if (owner->flags & 0x1000) {
        brq_clear_record(record);
        return;
    }
    if (!(record->flags & 1)) {
        record->param_a = record->param_b = record->param_c = record->param_d.value = 0x10001000;
        record->displacement.x = record->displacement.y = record->displacement.z = record->param_e = record->y;
        record->origin.x = -(brq_effect_random() & 0xc000);
        record->origin.y = -(brq_effect_random() & 0xc000);
        record->origin.z = -(brq_effect_random() & 0xc000);
        record->scale.x = -(brq_effect_random() & 0xc000);
        phase = brq_effect_random() & 1;
        timers.delay[0] = phase;
        timers.delay[1] = (phase + 2) & 7;
        timers.delay[2] = (phase + 4) & 7;
        timers.delay[3] = (phase + 6) & 7;
        record->scale.y = timers.word;
        record->flags |= 0x8001;
    }
    timers.word = record->scale.y;
    active = 0;
    for (i = 0; i < 4; i++) {
        if (!timers.delay[i]) {
            scale.x = (((SaturnUint32Alias *)&record->param_a)[i] & 0xffff0000) >> 12;
            scale.y = (((SaturnUint32Alias *)&record->param_a)[i] & 0xffff) << 4;
            scale.z = FIXED_ONE;
            brq_rotate_offset(&offset, spacing[i], 0, 0, 0, 0, g_brq_objects->heading);
            record->x = offset.x + owner->x;
            record->z = offset.z + owner->z;
            switch (i) {
            case 0: speed = record->origin.x -= 0x2000 + (brq_effect_random() & 0x1c7f); break;
            case 1: speed = record->origin.y -= 0x2000 + (brq_effect_random() & 0x1c7f); break;
            case 2: speed = record->origin.z -= 0x2000 + (brq_effect_random() & 0x1c7f); break;
            case 3: speed = record->scale.x -= 0x2000 + (brq_effect_random() & 0x1c7f); break;
            default: speed = 0; break;
            }
            if (speed > -0x30000) {
                record->y = ((SaturnSint32Alias *)&record->displacement.x)[i] += speed;
                brq_draw_visible_actor((BrqObject *)record, 0, g_brq_status_marker_mesh, &record->angles,
                                       (Vec3Fx *)&record->x, &scale, 68, 1, g_brq_status_marker_shades, 4);
                active++;
                scale.x += 0x7ae;
                scale.y += 0x1999;
                ((SaturnUint32Alias *)&record->param_a)[i] = (scale.x << 12) & 0xffff0000;
                ((SaturnUint32Alias *)&record->param_a)[i] |= (scale.y >> 4) & 0xffff;
            } else if (record->scale.z) {
                record->scale.z--;
                active++;
                switch (i) {
                case 0: record->origin.x = -(brq_effect_random() & 0xc000); break;
                case 1: record->origin.y = -(brq_effect_random() & 0xc000); break;
                case 2: record->origin.z = -(brq_effect_random() & 0xc000); break;
                case 3: record->scale.x = -(brq_effect_random() & 0xc000); break;
                }
                ((SaturnUint32Alias *)&record->param_a)[i] = 0x10001000;
                ((SaturnSint32Alias *)&record->displacement.x)[i] = brq_shape_effect_height(owner) + owner->y;
            }
        } else {
            active++;
            timers.delay[i]--;
        }
    }
    record->scale.y = timers.word;
    if (!active) brq_clear_record(record);
}
