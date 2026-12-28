#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/brq_vram.h"
#include "baroque/brq_object.h"

/* 0607f31c */
void brq_update_floor_item_model(BrqObject *item, Uint16 alternate)
{
    Vec3Fx angles, scale;
    BrqObjectStats *stats;
    BrqObject *other, *sprite;
    Uint16 group;
    Uint32 index;
    Uint16 sprite_slot;

    stats = brq_object_stats(item);
    group = ((stats->item & 0xff00) >> 8) - 1;
    if ((stats->item & 0xff00) == 0xb00) {
        if (item->flags & 0x200) {
            if (!(item->flags & 0x100)) brq_check_player_item_contact(item);
        } else {
            if (BRQ_PLAYER->condition == 17) brq_announce_nearby_item(item);
            /* The original tests trap 4 both alone and in the 4-5 pair. */
            if (item->effect_flags &&
                ((Uint16)((index = stats->item & 255) - 2) <= 1 || index == 4 ||
                 (Uint16)(index - 4) <= 1 || (Uint16)(index - 6) <= 1 ||
                 index == 14 || index == 19)) {
                if (!(item->flags & 0x100)) brq_check_player_item_contact(item);
            } else {
                brq_update_floor_trap(item);
                if (!item->update) return;
            }
        }
        if (item->effect_flags) group = 14;
    } else if (!(item->flags & 0x100)) {
        brq_check_player_item_contact(item);
    }

    /* In sprite mode, reuse a visible actor's image or reserve a hidden slot.
     * sprite_slot first records whether the chosen image is already staged. */
    if (g_brq_objects->flags & 0x20000000) {
        if (!brq_in_view(item)) return;
        sprite = NULL;
        other = &g_brq_objects[1];
        sprite_slot = 0;
        do {
            stats = brq_object_stats(other);
            if (other != item && other->update && !(other->flags & 0x1000) && stats->type &&
                (brq_object_type(other) <= 26 || other->y == 0x7fff0000)) {
                sprite = other;
                if (brq_in_view(sprite) || sprite->y == 0x7fff0000) {
                    sprite_slot = 1;
                    break;
                }
            }
            other++;
        } while (other < &g_brq_objects[15]);
        if (!sprite) {
            other = brq_create_object(brq_release_if_player_inactive, BRQ_OBJECT_POOL_ACTORS, 0);
            if (!other) return;
            other->y = 0x7fff0000;
            stats = brq_object_stats(other);
            group = brq_object_index(other) - 1;
            stats->type = group * 8 + 119;
            stats->sprite_addr = g_brq_dynamic_sprite_base + group * 0x2000;
            brq_stage_actor_sprites(other, 1);
        } else if (!sprite_slot) {
            brq_stage_actor_sprites(sprite, 1);
            stats = brq_object_stats(sprite);
        }
        sprite_slot = stats->type & 255;
        scale.x = scale.y = scale.z = FIXED_ONE;
        brq_draw_visible_actor(item, 0, g_brq_floor_item_mesh, NULL, (Vec3Fx *)&item->x, &scale,
                               sprite_slot, sprite_slot - 98, 0, 0);
        return;
    }
    scale.x = scale.y = scale.z = FIXED_ONE;
    if (alternate) {
        angles.x = item->angles.x;
        angles.y = item->angles.y;
        angles.z = item->angles.z;
        if (item->scale.x | item->scale.y | item->scale.z) {
            scale.x = item->scale.x;
            scale.y = item->scale.y;
            scale.z = item->scale.z;
        }
    } else {
        angles.x = angles.y = angles.z = 0;
        switch (stats->item & 0xff00) {
        case 0x500:
            if (!(stats->flags & 0x1000)) {
                if (!item->scale.y) {
                    item->scale.x -= 0x400;
                    scale.x = scale.y = scale.z += item->scale.x;
                    if (item->scale.x == -0x1000) item->scale.y++;
                } else {
                    item->scale.x += 0x100;
                    scale.x = scale.y = scale.z += item->scale.x;
                    if (scale.x > FIXED_ONE) scale.x = scale.y = scale.z = FIXED_ONE;
                    if (item->scale.x > 0x1c00) {
                        item->scale.x = 0;
                        item->scale.y = 0;
                    }
                }
            }
            break;
        case 0xd00:
            if ((stats->item & 255) != 24 && (brq_rng_next() & 15) < 3)
                scale.x += brq_rng_next() & 0x1c00;
            break;
        default:
            if (item->scale.x | item->scale.y | item->scale.z) {
                scale.x = item->scale.x;
                scale.y = item->scale.y;
                scale.z = item->scale.z;
            }
            break;
        }
    }
    brq_draw_visible_actor(item, 0, &g_brq_item_meshes[group], &angles, (Vec3Fx *)&item->x,
                           &scale, group, g_brq_item_palette_pairs[group][0] + 8, 0, 0);
}

/* 0607f720 */
void brq_release_if_player_inactive(BrqObject *object)
{
    if (!(g_brq_objects[0].flags & 0x20000000)) {
        brq_release_object(object);
    }
}

/* 0607f74c */
void brq_start_vertical_motion(BrqObject *object)
{
    object->update = brq_update_floor_item;
    object->state = 200;
    if (object->y > -0x280000) {
        object->velocity.y = -0x10000;
    } else {
        object->velocity.y = 0x10000;
    }
    object->scale.x = object->scale.y = 0x10000;
}

void brq_update_floor_item(BrqObject *item)
{
    if (item->state) {
        if (--item->state < 8) {
            item->scale.x -= 0x2000;
            item->scale.y -= 0x2000;
            if (item->scale.x <= 0)
                item->scale.x = item->scale.y = 1;
        }
        if (item->y > -0x280000) {
            item->velocity.y -= 0x1999;
            if (item->velocity.y < -0x10000)
                item->velocity.y = -0x10000;
        } else {
            item->velocity.y += 0x1999;
            if (item->velocity.y > 0x10000)
                item->velocity.y = 0x10000;
        }
        item->y += item->velocity.y;
        brq_check_player_item_contact(item);
        brq_draw_item_model(item, (Vec3Fx *)&item->x);
    } else {
        brq_release_object(item);
    }
}

/* 0607f84c */
void brq_draw_item_model(BrqObject *object, Vec3Fx *position)
{
    Vec3Fx scale;
    Uint16 group;

    if (object->scale.x | object->scale.y | object->scale.z) {
        scale.x = object->scale.x;
        scale.y = object->scale.y;
        scale.z = object->scale.z;
    } else
        scale.x = scale.y = scale.z = 0x10000;

    group = (brq_object_stats(object)->item >> 8) - 1;
    brq_draw_visible_actor(object, 0, &g_brq_item_meshes[group], &g_brq_item_model_scales,
                           position, &scale, group, g_brq_item_palette_pairs[group][0] + 8, 0, 0);
}
