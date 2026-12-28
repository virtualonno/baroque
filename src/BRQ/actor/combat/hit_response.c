#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "effect_motion.inc"

enum {
    BRQ_HIT_EQUIPPED_NONE = 0,
    BRQ_HIT_EQUIPPED_SPECIAL = 0x0201,
    BRQ_HIT_STATUS_01 = 1,
    BRQ_HIT_STATUS_02 = 2,
    BRQ_HIT_STATUS_04 = 4
};

/* 060636e0 */
Uint16 brq_apply_hit(BrqObject *source, BrqObject *target, Uint32 mode,
                    Uint32 direction, Uint32 flags)
{
    BrqObjectStats *stats;
    BrqInventorySlot *slot;
    BrqEntityRecord *effect;
    Uint16 damage, bit, delay, index;
    Uint16 status;

    stats = brq_object_stats(target);
    if (target == g_brq_objects) {
        if (BRQ_PLAYER->status_guard_timer || g_brq_protection_timer)
            return 0;
    } else {
        if (!stats)
            return 0;
        if (stats->timer) {
            brq_show_status_guard(target);
            return 0;
        }
    }

    /* The two status-only modes carry the contact bits in the high word.
     * Only 0xfc also supplies a knockback heading. */
    damage = 0;
    target->flags |= 0x100;
    if (direction == 0xfd000000) {
        BRQ_PLAYER->contact_status = (Sint32)mode >> 16;
        direction = 0xff000000;
        if (target == g_brq_objects) {
            if (BRQ_PLAYER->hp <= 0)
                target->flags |= 0x1000;
        } else if (stats->hp <= 0) {
            target->flags |= 0x1000;
        }
    } else if ((direction & 0xff000000) == 0xfc000000) {
        BRQ_PLAYER->contact_status = (Sint32)mode >> 16;
        direction &= 0xffffff;
        if (target == g_brq_objects) {
            if (BRQ_PLAYER->hp <= 0)
                target->flags |= 0x1000;
        } else if (stats->hp <= 0) {
            target->flags |= 0x1000;
        }
    } else {
        damage = brq_deal_contact_damage(source, target, mode);
    }

    if (target == g_brq_objects) {
        if (BRQ_PLAYER->armor == 13) {
            slot = brq_find_item(BRQ_PLAYER->armor | 0x300, 1);
            if (!(slot->flags & 0x2000) && slot->level > 0 && !--slot->level)
                brq_draw_message(g_brq_msg_hit_response, 0, 0);
        }
        if (BRQ_PLAYER->condition == 3 && direction != 0xfe000000) {
            flags = 0;
            direction = 0xff000000;
        }
    }

    if (direction == 0xfe000000) {
        target->flags |= 0x200;
        if (target->flags & 0x1000)
            target->flags |= 0x800;
    } else if (brq_object_type(target) == 19 && stats->state <= 4) {
        flags = 0;
        direction = 0xff000000;
    }
    if (target->flags & 0x1000) {
        if (source == g_brq_objects)
            target->flags |= 0x800;
        if (source >= &g_brq_objects[15] && source < &g_brq_objects[65]) {
            stats = brq_object_stats(source);
            if ((stats->item & 0xff00) != 0xb00)
                target->flags |= 0x800;
        }
    }

    /* Only the player and ordinary enemies enter the knockback handlers. */
    if (target == g_brq_objects)
        bit = 1;
    else if (brq_object_type(target) <= 26)
        bit = 1;
    else {
        if (source == g_brq_objects)
            target->flags |= 0x800;
        else
            target->flags &= ~0x800;
        bit = 0;
    }
    if (bit) {
        brq_save_object(target);
        if (direction == 0xff000000) {
            if (target == g_brq_objects && g_brq_tilt_controller->effect_flags != 0xffff)
                g_brq_tilt_controller->effect_flags = 1;
            brq_finish_knockback(target);
        } else if (direction == 0xfe000000) {
            brq_init_nonplayer_update(target);
        } else {
            if (flags & 0x80000000) {
                target->update = brq_slide_until_hit;
                flags ^= 0x80000000;
            } else if (flags & 0x40000000) {
                target->update = brq_slide_with_limit;
                target->work_x = source->x >> 16;
                target->work_z = source->z >> 16;
                flags ^= 0x40000000;
            } else {
                target->update = brq_decay_knockback;
                flags <<= 2;
            }
            target->param = flags;
            target->movement_heading = direction;
            if (target == g_brq_objects && g_brq_tilt_controller->effect_flags != 0xffff)
                g_brq_tilt_controller->effect_flags = 1;
        }
    }

    /* Stagger the contact effects, starting one frame after impact. */
    if (source == g_brq_objects)
        status = BRQ_PLAYER->contact_status;
    else if (source < g_brq_objects || source >= g_brq_objects + BRQ_OBJECT_COUNT) {
        if ((BrqEntitySlot *)source >= g_brq_entities &&
            (BrqEntitySlot *)source < g_brq_entities + BRQ_MAX_ENTITIES) {
            BrqEntitySlot *entity = (BrqEntitySlot *)source;
            status = entity->flags >> 16;
        }
        else
            status = 0;
    } else
        status = source->element_flags;

    if (target != g_brq_objects) {
        if (BRQ_PLAYER->equipped && BRQ_PLAYER->equipped != 0x201) {
            if (damage & 0x8000)
                aaa_play_sfx(0x113, 0, target);
            else
                aaa_play_sfx(0x112, 0, target);
        }
        bit = delay = 1;
        do {
            if (!status) {
                if (source == g_brq_objects) {
                    switch (BRQ_PLAYER->equipped) {
                    case BRQ_HIT_EQUIPPED_NONE: index = 3; break;
                    case BRQ_HIT_EQUIPPED_SPECIAL: index = 0xffff; break;
                    default: index = 0; break;
                    }
                } else {
                    index = 0xffff;
                }
            } else {
                switch (status & bit) {
                case BRQ_HIT_STATUS_01: index = 1; break;
                case BRQ_HIT_STATUS_02: index = 2; break;
                case BRQ_HIT_STATUS_04: index = 7; break;
                default: index = 0xffff; break;
                }
            }
            if (index != 0xffff) {
                effect = brq_spawn_effect(target, brq_delay_hit_effect);
                if (effect) {
                    effect->param_a = (Sint32)g_brq_hit_effect_callbacks[index];
                    effect->age = delay;
                    effect->owner = target;
                    delay += 3;
                }
            }
            if (damage & 0x8000) {
                damage &= 0x7fff;
                effect = brq_spawn_effect(target, g_brq_hit_effect_callbacks[5]);
                if (effect)
                    effect->owner = target;
            }
            status &= ~bit;
            if (!status)
                break;
            bit <<= 1;
        } while (1);
    } else {
        if (BRQ_PLAYER->hp <= (Sint16)((Sint16)BRQ_PLAYER->hp_limit / 3)) {
            g_brq_equipment_effect_flags = (g_brq_equipment_effect_flags & ~3) | 2;
            aaa_play_sfx(0xaa03, 0, NULL);
        } else {
            g_brq_equipment_effect_flags = (g_brq_equipment_effect_flags & ~3) | 1;
            aaa_play_sfx(0xaa01, 0, NULL);
        }
        bit = delay = 1;
        do {
            if (!status)
                index = 0xffff;
            else {
                switch (status & bit) {
                case BRQ_HIT_STATUS_01: index = 1; break;
                case BRQ_HIT_STATUS_02: index = 2; break;
                case BRQ_HIT_STATUS_04: index = 7; break;
                default: index = 0xffff; break;
                }
            }
            if (index != 0xffff) {
                effect = brq_spawn_effect(target, brq_delay_hit_effect);
                if (effect) {
                    effect->param_a = (Sint32)g_brq_hit_effect_callbacks[index];
                    effect->age = delay;
                    effect->owner = target;
                    delay += 3;
                }
            }
            status &= ~bit;
            if (!status)
                break;
            bit <<= 1;
        } while (1);
        if (BRQ_PLAYER->condition == 18 && !brq_random_range(0, 49))
            brq_spawn_at_player();
    }
    return damage;
}
