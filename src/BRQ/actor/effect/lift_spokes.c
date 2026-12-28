#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"
#include "baroque/sys.h"

typedef union BrqSpoke {
    Uint32 word;
    struct {
        Uint8 limit, height, unused, falling;
    } state;
} BrqSpoke;

/* 0606a200 */
void brq_update_lift_spokes(BrqEntityRecord *record)
{
    BrqObject *owner = record->owner;
    Vec3Fx angles;
    BrqSpoke spoke;
    Uint16 i;

    /* The eight packed spoke states occupy the effect work area at +60.
     * Only the limit, height and direction bytes participate in the animation. */
    if (!(record->flags & 1)) {
        record->origin.x = record->x;
        record->origin.z = record->z;
        aaa_play_sfx(0x118, 0x200, owner);
        for (i = 0; i < 8; i++) {
            spoke.state.limit = (brq_effect_random() & 3) + 4;
            spoke.state.height = 1;
            spoke.state.falling = 0;
            ((SaturnUint32Alias *)&record->param_a)[i] = spoke.word;
        }
        record->angles.z = brq_effect_random() & 0xf0000;
        record->flags |= 1;
    }
    angles.y = angles.x = angles.z = 0;
    record->x = record->origin.x + brq_velocity_x(-0x40000, 0, g_brq_objects->angles.y);
    record->z = record->origin.z + brq_velocity_z(-0x40000, 0, g_brq_objects->angles.y);
    angles.z = record->angles.z;
    for (i = 0; i < 8; i++) {
        spoke.word = ((SaturnUint32Alias *)&record->param_a)[i];
        record->scale.y = spoke.state.height << 16;
        brq_draw_visible_actor((BrqObject *)record, 0, g_brq_lift_spoke_mesh, &angles,
                               (Vec3Fx *)&record->x, &record->scale, 0, 0, g_brq_lift_spoke_shades, 0x100);
        if (!spoke.state.falling) {
            if (spoke.state.height == spoke.state.limit)
                spoke.state.falling |= 1;
            else
                spoke.state.height++;
        } else {
            if (spoke.state.height == 1)
                spoke.state.falling = 0;
            else
                spoke.state.height--;
        }
        ((SaturnUint32Alias *)&record->param_a)[i] = spoke.word;
        angles.z = (angles.z + 0x200000) & 0xff0000;
    }
    record->angles.z = (record->angles.z + 0x20000) & 0xff0000;
    record->scale.x -= 0x1000;
    if (!record->scale.x)
        brq_clear_record(record);
}
