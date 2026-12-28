#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"
#include "baroque/brq_vram.h"
#include "baroque/sys.h"
#include "baroque/bright.h"

/* 0606df24 */
void brq_tick_dialog_sequence(BrqEntityRecord *record)
{
    switch (record->param_a) {
    case 5:
        if (!text_get_flags()) {
            aaa_play_sfx(0xaaa6, 0, NULL);
            text_begin_box(BRQ_LWRAM_DIALOG_STR_A, 0xffff, 16, 2, 0, 1, 40);
        } else {
            record->param_a--;
        }
        break;
    case 6:
        if (!text_get_flags()) {
            text_begin_box(BRQ_LWRAM_DIALOG_STR_B, 0xffff, 16, 2, 0, 1, 40);
        } else {
            record->param_a--;
        }
        break;
    }
    record->param_a++;
}

/* 0606dfdc */
void brq_spawn_dialog_particles(BrqEntityRecord *record)
{
    BrqEntityRecord *children[2];

    if (record->age++ > 3) {
        /* Retail indexes the pair by the post-increment age, not the loop
         * counter. The first store can run past children before age resets. */
        for (record->param_b = 0; record->param_b < 2; record->param_b++) {
            if ((children[record->age] = brq_attach_record(g_brq_objects, brq_update_drifting_mesh))) {
                if (brq_rng_next() & 1)
                    record->param_a = g_brq_objects->angles.y + ((brq_rng_next() & 0x8f) << 16);
                else
                    record->param_a = g_brq_objects->angles.y - ((brq_rng_next() & 0x8f) << 16);
                record->origin.x = ((brq_rng_next() & 0x80) + 160) * 65536.0;
                children[record->age]->x += brq_velocity_x(record->origin.x, 0, record->param_a);
                children[record->age]->z += brq_velocity_z(record->origin.x, 0, record->param_a);
            }
            record->age = 0;
        }
    }
}
