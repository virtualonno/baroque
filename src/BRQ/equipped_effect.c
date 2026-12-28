#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

Uint32 brq_equipped_effect_params(void);

void brq_create_equipped_effect(BrqObject *player)
{
    BrqObject *effect;
    Uint32 parameters;

    switch (BRQ_PLAYER->equipped) {
    case BRQ_OBJECT_EFFECT_UNARMED:
        brq_create_object(brq_update_unarmed_effect, BRQ_OBJECT_POOL_EFFECTS, 0);
        break;
    case BRQ_OBJECT_EFFECT_IMPACT:
        brq_create_object(brq_update_impact_projectile, BRQ_OBJECT_POOL_EFFECTS, 0);
        break;
    default:
        effect = brq_create_object(brq_update_wave_sequence, BRQ_OBJECT_POOL_EFFECTS, 0);
        parameters = brq_equipped_effect_params();
        *(Uint8 *)&effect->work_x = parameters >> 16;
        effect->effect_flags = parameters;
        break;
    }
}

/* 06064d24 */
Uint32 brq_equipped_effect_params(void)
{
    Uint16 flags, power, key;

    if (BRQ_PLAYER->equipped == 0x1313) {
        flags = 0x10;
        key = 0x113;
    } else {
        switch (BRQ_PLAYER->equipped) {
        case BRQ_EQUIPPED_EFFECT_STAFF:
            flags = 2;
            break;
        case BRQ_EQUIPPED_EFFECT_WAVE:
            flags = 0x100;
            break;
        case BRQ_EQUIPPED_EFFECT_BLADE:
            flags = 0x4000;
            break;
        case BRQ_EQUIPPED_EFFECT_GUN:
            flags = 0x8000;
            break;
        default:
            flags = 0;
            break;
        }
        key = BRQ_PLAYER->equipped | 0x100;
    }
    power = brq_item_info(key)->targets[4];
    if (BRQ_PLAYER->equipped == BRQ_WEAPON_LOW_HEALTH &&
        BRQ_PLAYER->hp < (Sint16)((Sint16)BRQ_PLAYER->hp_limit / 3))
        power = 7;
    if (brq_equipped_attributes() & 0x10000)
        power += 2;
    if (BRQ_PLAYER->condition == BRQ_CONDITION_ICE)
        flags |= 2;
    else if (BRQ_PLAYER->condition == BRQ_CONDITION_POISON)
        flags |= 0x8000;
    else if (BRQ_PLAYER->condition == BRQ_CONDITION_CURSE)
        flags |= 0x100;
    g_brq_equipment_effect_flags &= ~0x1c;
    if (flags & 0x100) {
        if (!brq_random_range(0, 5))
            g_brq_equipment_effect_flags |= 4;
        else
            flags &= ~0x100;
    }
    if (flags & 0x8000) {
        if (!brq_random_range(0, 3))
            g_brq_equipment_effect_flags |= 16;
        else
            flags &= ~0x8000;
    }
    if ((BRQ_PLAYER->equipped == BRQ_EQUIPPED_EFFECT_FIRE || BRQ_PLAYER->condition == BRQ_CONDITION_FIRE) &&
        !brq_random_range(0, 2))
        g_brq_equipment_effect_flags |= 8;
    if ((g_brq_objects->flags & 0x20000000) && BRQ_PLAYER->condition == BRQ_CONDITION_SPECIAL)
        power = 7;
    if (power > 7)
        power = 7;
    return ((Uint32)power << 16) | flags;
}
