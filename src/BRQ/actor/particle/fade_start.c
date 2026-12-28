#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "baroque/brq_object.h"
#include "baroque/brq_items.h"
#include "baroque/brq_render.h"

/* 06064348 */
void brq_start_object_fade(BrqObject *object)
{
    BrqPaletteTask fade;

    object->state = 10;
    object->sub_state = 0;
    object->spread.word = object->y;
    object->update = brq_start_actor_fade;
    fade.bank = (brq_object_stats(object)->type & 255) - 98;
    fade.range = 8;
    fade.target = 0xd39f;
    fade.rate = 0x201;
    brq_start_fade(&fade);
    object->work_word = object->scale.x;
    *(SaturnUint32Alias *)&object->phase = object->scale.y;
}

/* 060643d0 */
void brq_start_actor_fade(BrqObject *object)
{
    Vec3Fx position;
    BrqObjectStats *stats;
    BrqTypeInfo *info;
    Uint16 i, index, roll;
    Uint16 *items, *flags, *weights;

    if (object->state) {
        object->state--;
    } else {
        index = object->sub_state;
        if (!(g_brq_fade_offsets[index] | g_brq_fade_offsets[index + 2]) && brq_object_type(object) <= 26) {
            i = brq_object_type(object) - 1;
            aaa_play_sfx(g_brq_fade_sounds[i * 2], 0x200, object);
        }
        if (!(g_brq_fade_offsets[index] | g_brq_fade_offsets[index + 1])) {
            if (object->flags & 0x800)
                brq_award_experience(object);
            if (brq_object_type(object) > 26) {
                brq_release_object(object);
                return;
            }
            object->y = object->spread.word;
            roll = brq_random_range(0, 255);
            info = brq_type_info(object);
            items = info->drop_keys;
            flags = info->drop_flags;
            weights = info->drop_weights;
            for (;;) {
                if (roll < *weights) {
                    stats = brq_object_stats(object);
                    if (stats->item) {
                        position.x = object->x;
                        position.y = object->y + (object->shape->bounds->y0 >> 1);
                        position.z = object->z;
                        for (i = 0; i < sizeof(BrqObject); i++)
                            ((Uint8 *)object)[i] = 0;
                        stats->type = 0;
                        object->x = position.x;
                        object->y = position.y;
                        object->z = position.z;
                        brq_init_floor_item(object);
                        object->update = brq_update_thrown_item;
                        object->flags |= 0x220;
                    } else {
                        if (!*items) {
                            brq_convert_to_floor_item(object, brq_random_item(), 0);
                        } else if ((i = *items) == 0xe00) {
                            i |= brq_object_type(object) + 128;
                            brq_convert_to_floor_item(object, i, *flags);
                            brq_start_vertical_motion(object);
                        } else {
                            brq_convert_to_floor_item(object, i, *flags);
                        }
                    }
                    return;
                }
                roll -= *weights;
                items++;
                flags++;
                weights++;
            }
        }
        object->scale.x = MTH_Mul(object->work_word, g_brq_fade_offsets[index]);
        object->scale.y = MTH_Mul(*(SaturnSint32Alias *)&object->phase, g_brq_fade_offsets[index + 1]);
        object->y -= g_brq_fade_offsets[index + 2];
        object->sub_state += 3;
    }
    brq_draw_actor_frame(object);
}

/* 06064628 */
void brq_init_nonplayer_update(BrqObject *object)
{
    object->update = brq_update_nonplayer;
    object->state = 0;
    object->sub_state = 0;
    object->work_word = object->scale.x;
    *(SaturnUint32Alias *)&object->phase = object->scale.y;
}

/* 06064660 */
void brq_update_nonplayer(BrqObject *object)
{
    if (object != g_brq_objects)
        brq_start_palette_fade(object);
}

/* 06064684 */
void brq_start_palette_fade(BrqObject *object)
{
    BrqPaletteTask fade;
    Fixed32 y;
    BrqEntityRecord *child;
    Uint16 i, index;

    index = object->sub_state;
    if (!(g_brq_fade_positions[index] | g_brq_fade_positions[index + 1] | g_brq_fade_positions[index + 2])) {
        if ((object->flags & 0x1000) && brq_object_type(object) <= 26) {
            index = object->sub_state += 3;
            fade.bank = (brq_object_stats(object)->type & 255) - 98;
            fade.range = 8;
            fade.target = 0x8c59;
            fade.rate = 0x401;
            brq_start_fade(&fade);
            y = object->y;
            object->y = -FIXED_ONE;
            object->velocity.y = 8 * FIXED_ONE;
            if (brq_probe_vertical(object) && brq_object_type(object) <= 26)
                brq_spawn_actor(object);
            object->y = y;
        } else {
            object->flags &= ~0x800;
            brq_restore_object(object);
            brq_draw_actor_frame(object);
            return;
        }
    }
    if (!(g_brq_fade_positions[index] | g_brq_fade_positions[index + 2])) {
        i = brq_object_type(object) - 1;
        aaa_play_sfx(g_brq_fade_sounds[i * 2], 0x200, object);
    }
    if (!(g_brq_fade_positions[index] | g_brq_fade_positions[index + 1])) {
        brq_release_linked_object(object);
        if (object->flags & 0x800)
            brq_award_experience(object);
        for (i = 0; i < 6; i++) {
            child = brq_attach_record(object, brq_update_flutter);
            if (child) {
                child->x = object->x;
                child->y = object->y;
                child->z = object->z;
                child->param_a = i;
            }
        }
        brq_release_object(object);
        return;
    }
    object->scale.x = MTH_Mul(object->work_word, g_brq_fade_positions[index]);
    object->scale.y = MTH_Mul(*(SaturnSint32Alias *)&object->phase, g_brq_fade_positions[index + 1]);
    object->y -= g_brq_fade_positions[index + 2];
    object->sub_state += 3;
    brq_draw_actor_frame(object);
}
