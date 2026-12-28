#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/brq_hud.h"
#include "baroque/brq_save.h"

/* 060629e0 */
Uint16 brq_deal_contact_damage(BrqObject *source, BrqObject *target, Uint32 mode)
{
    Uint16 damage, flags, hp;

    if (target != g_brq_objects && brq_object_type(target) > 26) {
        if (source == g_brq_objects)
            brq_refresh_equipment();
        brq_calculate_contact_damage(source, target, 0);
        return 0;
    }
    flags = 0;
    if (source == g_brq_objects) {
        flags = brq_refresh_equipment();
        if (BRQ_PLAYER->equipped == 28 && (flags & 0x8000))
            brq_draw_message(g_brq_msg_contact_damage, 0, 0);
    } else if (target == g_brq_objects) {
        brq_refresh_equipment();
    }
    damage = brq_calculate_contact_damage(source, target, mode);
    if (brq_roll_contact(source)) {
        damage += damage / 2;
        if (source == g_brq_objects)
            flags |= 0x8000;
    }
    if (target == g_brq_objects) {
        brq_lose_hp(damage);
        hp = BRQ_PLAYER->hp;
    } else {
        brq_change_hp(target, -damage);
        hp = brq_object_stats(target)->hp;
    }
    if (!hp)
        target->flags |= 0x1000;
    else
        brq_apply_contact_status(source, target);
    return flags | damage;
}

/* 06062b24 */
Uint16 brq_calculate_contact_damage(BrqObject *source, BrqObject *target, Fixed32 range)
{
    BrqObjectStats *stats;
    BrqTypeInfo *type;
    Uint16 attack, defense, bonus, resistance;
    Uint32 element, both;
    Uint16 mask;
    Fixed32 distance;

    stats = brq_object_stats(target);
    if (source == g_brq_objects) {
        attack = BRQ_PLAYER->attack;
        element = BRQ_PLAYER->contact_status;
        mask = brq_resistance_mask(target);
        type = brq_type_info(target);
        defense = type->defense + stats->defense_mod;
        if ((Sint16)defense <= 0)
            defense = 1;
    } else {
        if (source < g_brq_objects || source >= g_brq_objects + BRQ_OBJECT_COUNT) {
            if ((BrqEntitySlot *)source >= g_brq_entities &&
                (BrqEntitySlot *)source < g_brq_entities + BRQ_MAX_ENTITIES) {
                BrqEntitySlot *entity = (BrqEntitySlot *)source;
                attack = entity->attack;
                element = entity->flags >> 16;
            } else {
                attack = 0;
                element = 0;
            }
        } else {
            attack = source->attack;
            element = source->element_flags;
        }
        mask = brq_resistance_mask(target);
        if (target == g_brq_objects) {
            defense = BRQ_PLAYER->defense;
        } else {
            type = brq_type_info(target);
            defense = type->defense + stats->defense_mod;
            if ((Sint16)defense <= 0)
                defense = 1;
        }
    }
    element &= 7U;
    mask &= 7U;
    bonus = attack / 10;
    if (!source->shape || !target->shape)
        range = 0;
    if (range) {
        distance = source->shape->bounds->radius + target->shape->bounds->radius;
        range -= distance;
        distance = brq_ground_distance(source, target) - distance;
        if ((Sint32)range < 0)
            range = 0;
        if (distance < 0)
            distance = 0;
        range = (Sint32)range / 3;
        if (distance < range)
            attack += bonus;
        else if (distance < range * 2)
            attack += bonus / 2;
    }
    attack -= defense;
    if ((Sint16)attack <= 0)
        attack = 1;
    if (element) {
        both = element;
        both &= mask;
        mask = both;
        if (mask) {
            resistance = 7;
            if (target == g_brq_objects) {
                if (!BRQ_PLAYER->element_resist_timer) {
                    if ((element & 1) && BRQ_PLAYER->damage_resistance[0] < resistance)
                        resistance = BRQ_PLAYER->damage_resistance[0];
                    if ((element & 2) && BRQ_PLAYER->damage_resistance[1] < resistance)
                        resistance = BRQ_PLAYER->damage_resistance[1];
                    if ((element & 4) && BRQ_PLAYER->damage_resistance[2] < resistance)
                        resistance = BRQ_PLAYER->damage_resistance[2];
                }
            } else if (!stats->resistance_timer) {
                type = brq_type_info(target);
                if ((element & 1) && type->damage_resistance[0] < resistance)
                    resistance = type->damage_resistance[0];
                if ((element & 2) && type->damage_resistance[1] < resistance)
                    resistance = type->damage_resistance[1];
                if ((element & 4) && type->damage_resistance[2] < resistance)
                    resistance = type->damage_resistance[2];
            }
        } else {
            resistance = 0;
        }
        bonus = attack * (7 - resistance);
        attack += bonus / 10;
        target->flags |= element << 16;
    }
    return attack;
}

/* 06062dd0 */
Uint16 brq_resistance_mask(BrqObject *object)
{
    BrqTypeInfo *type;
    Uint16 mask = 0;

    if (object == g_brq_objects) {
        if (BRQ_PLAYER->damage_resistance[0])
            mask |= 0x0001;
        if (BRQ_PLAYER->damage_resistance[1])
            mask |= 0x0002;
        if (BRQ_PLAYER->damage_resistance[2])
            mask |= 0x0004;
        if (BRQ_PLAYER->resistance[0])
            mask |= 0x0100;
        if (BRQ_PLAYER->resistance[1])
            mask |= 0x0200;
        if (BRQ_PLAYER->resistance[2])
            mask |= 0x0400;
        if (BRQ_PLAYER->resistance[3])
            mask |= 0x0800;
        if (BRQ_PLAYER->resistance[4])
            mask |= 0x1000;
        if (BRQ_PLAYER->resistance[5])
            mask |= 0x2000;
        if (BRQ_PLAYER->resistance[6])
            mask |= 0x4000;
        if (BRQ_PLAYER->element_resist_timer)
            mask |= 7;
    } else {
        type = brq_type_info(object);
        if (type) {
            if (type->damage_resistance[0])
                mask |= 0x0001;
            if (type->damage_resistance[1])
                mask |= 0x0002;
            if (type->damage_resistance[2])
                mask |= 0x0004;
            if (type->resistance[0])
                mask |= 0x0100;
            if (type->resistance[1])
                mask |= 0x0200;
            if (type->resistance[2])
                mask |= 0x0400;
            if (type->resistance[3])
                mask |= 0x0800;
            if (type->resistance[4])
                mask |= 0x1000;
            if (type->resistance[5])
                mask |= 0x2000;
            if (type->resistance[6])
                mask |= 0x4000;
            if (brq_object_stats(object)->resistance_timer)
                mask |= 7;
        }
    }
    return mask;
}

/* 06062fb0 */
Uint16 brq_roll_contact(BrqObject *object)
{
    Uint16 chance;
    BrqObjectStats *stats;

    if (object < g_brq_objects || object >= &g_brq_objects[BRQ_OBJECT_COUNT])
        return 0;
    if (object == g_brq_objects)
        chance = BRQ_PLAYER->contact_chance;
    else {
        if (object >= &g_brq_objects[15])
            return 0;
        stats = brq_object_stats(object);
        chance = brq_type_info(object)->crit_chance + stats->contact_chance;
    }
    if ((Uint16)brq_random_range(0, 255) < chance)
        return 1;
    return 0;
}

/* 06063038 */
void brq_apply_contact_status(BrqObject *source, BrqObject *target)
{
    Uint16 status;

    if (source < g_brq_objects || source >= &g_brq_objects[BRQ_OBJECT_COUNT]) {
        status = 0;
        if ((BrqEntitySlot *)source >= g_brq_entity_slots && (BrqEntitySlot *)source < &g_brq_entity_slots[30]) {
            BrqEntitySlot *entity = (BrqEntitySlot *)source;
            status = entity->flags >> 16;
        }
    } else if (source == g_brq_objects) {
        status = BRQ_PLAYER->contact_status;
        if (BRQ_PLAYER->equipped == 27 && brq_random_range(0, 15) <= 12)
            status &= ~0x100;
    } else {
        status = source->element_flags;
    }
    brq_apply_status(target, (Uint32)status << 16);
}

/* 060630cc */
Uint16 brq_roll_status_mask(BrqObject *object, Uint16 mask)
{
    BrqTypeInfo *type;
    Uint16 result = 0;

    if (object == g_brq_objects) {
        if ((mask & 0x0100) && (Uint16)brq_random_range(0, 9) < 10 - BRQ_PLAYER->resistance[0])
            result |= 0x0100;
        if ((mask & 0x0200) && (Uint16)brq_random_range(0, 9) < 10 - BRQ_PLAYER->resistance[1])
            result |= 0x0200;
        if ((mask & 0x0400) && (Uint16)brq_random_range(0, 9) < 10 - BRQ_PLAYER->resistance[2])
            result |= 0x0400;
        if ((mask & 0x0800) && (Uint16)brq_random_range(0, 9) < 10 - BRQ_PLAYER->resistance[3])
            result |= 0x0800;
        if ((mask & 0x1000) && (Uint16)brq_random_range(0, 9) < 10 - BRQ_PLAYER->resistance[4])
            result |= 0x1000;
        if ((mask & 0x2000) && (Uint16)brq_random_range(0, 9) < 10 - BRQ_PLAYER->resistance[5])
            result |= 0x2000;
        if ((mask & 0x4000) && (Uint16)brq_random_range(0, 9) < 10 - BRQ_PLAYER->resistance[6])
            result |= 0x4000;
    } else {
        type = brq_type_info(object);
        if ((mask & 0x0100) && (Uint16)brq_random_range(0, 9) < 10 - type->resistance[0])
            result |= 0x0100;
        if ((mask & 0x0200) && (Uint16)brq_random_range(0, 9) < 10 - type->resistance[1])
            result |= 0x0200;
        if ((mask & 0x0400) && (Uint16)brq_random_range(0, 9) < 10 - type->resistance[2])
            result |= 0x0400;
        if ((mask & 0x0800) && (Uint16)brq_random_range(0, 9) < 10 - type->resistance[3])
            result |= 0x0800;
        if ((mask & 0x1000) && (Uint16)brq_random_range(0, 9) < 10 - type->resistance[4])
            result |= 0x1000;
        if ((mask & 0x2000) && (Uint16)brq_random_range(0, 9) < 10 - type->resistance[5])
            result |= 0x2000;
        if ((mask & 0x4000) && (Uint16)brq_random_range(0, 9) < 10 - type->resistance[6])
            result |= 0x4000;
    }
    return result;
}
