#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

Uint16 brq_refresh_equipment(void)
{
    BrqEquipStats base, weapon, armor, accessory;
    BrqInventorySlot *slot;
    Uint16 key, result, resist;

    BRQ_PLAYER->equipped = BRQ_PLAYER->armor = BRQ_PLAYER->accessory = 0;
    BRQ_PLAYER->damage_resistance[0] = BRQ_PLAYER->base_resist[0];
    BRQ_PLAYER->damage_resistance[1] = BRQ_PLAYER->base_resist[1];
    BRQ_PLAYER->damage_resistance[2] = BRQ_PLAYER->base_resist[2];
    slot = g_brq_inventory_slots;
    BRQ_PLAYER->resistance[0] = BRQ_PLAYER->base_resist[3];
    BRQ_PLAYER->resistance[1] = BRQ_PLAYER->base_resist[4];
    BRQ_PLAYER->resistance[2] = BRQ_PLAYER->base_resist[5];
    BRQ_PLAYER->resistance[3] = BRQ_PLAYER->base_resist[6];
    BRQ_PLAYER->resistance[4] = BRQ_PLAYER->base_resist[7];
    BRQ_PLAYER->resistance[5] = BRQ_PLAYER->base_resist[8];
    BRQ_PLAYER->resistance[6] = BRQ_PLAYER->base_resist[9];
    BRQ_PLAYER->recovery_rate = g_brq_base_recovery;
    do {
        if (slot->flags & 1) {
            key = slot->key & 255;
            switch (slot->key & 0xff00) {
            case BRQ_ITEM_CLASS_WEAPON:
                if (key == 19 && BRQ_PLAYER->equipped == key)
                    BRQ_PLAYER->equipped |= key << 8;
                else
                    BRQ_PLAYER->equipped = key;
                break;
            case BRQ_ITEM_CLASS_SHIELD:
                BRQ_PLAYER->equipped = slot->key;
                break;
            case BRQ_ITEM_CLASS_ARMOR:
                BRQ_PLAYER->armor = key;
                break;
            case BRQ_ITEM_CLASS_ACCESSORY:
                BRQ_PLAYER->accessory = key;
                break;
            }
        }
        slot++;
    } while (slot < &g_brq_inventory_slots[BRQ_INVENTORY_SLOTS]);
    if (BRQ_PLAYER->condition == BRQ_CONDITION_RECOVERY)
        BRQ_PLAYER->recovery_rate += 10;
    slot = brq_find_item(0x719, 0);
    if (slot)
        BRQ_PLAYER->recovery_rate >>= 1;

    /* Weapon 20 depends on the adjusted HP limit, so defer it to a second pass. */
    key = 0xffff;
    brq_player_attribute_stats(&base);
    result = brq_read_weapon_stats(&weapon, key);
    brq_read_equipment_stats(&armor);
    brq_read_accessory_stats(&accessory);
    BRQ_PLAYER->hp_limit = BRQ_PLAYER->max_hp + base.hp;
    BRQ_PLAYER->vitality_limit = BRQ_PLAYER->max_vitality + base.vitality;
    BRQ_PLAYER->attack_bonus = base.attack;
    BRQ_PLAYER->defense_bonus = base.armor;
    BRQ_PLAYER->contact_chance = BRQ_PLAYER->base_luck + base.defense + base.luck;
    BRQ_PLAYER->contact_status = base.flags;
    resist = base.resist;

    BRQ_PLAYER->hp_limit += weapon.hp + armor.hp + accessory.hp;
    BRQ_PLAYER->vitality_limit += weapon.vitality + armor.vitality + accessory.vitality;
    BRQ_PLAYER->attack_bonus += weapon.power + weapon.attack + armor.attack + accessory.attack;
    BRQ_PLAYER->defense_bonus += armor.power + armor.armor + weapon.armor + accessory.armor;
    BRQ_PLAYER->contact_chance += weapon.defense + weapon.luck + armor.defense + armor.luck +
                                  accessory.defense + accessory.luck;
    BRQ_PLAYER->contact_status |= weapon.flags | armor.flags | accessory.flags;
    resist |= weapon.resist | armor.resist | accessory.resist;
    if (BRQ_PLAYER->equipped == BRQ_WEAPON_LOW_HEALTH) {
        brq_read_weapon_stats(&weapon, 0);
        BRQ_PLAYER->hp_limit += weapon.hp;
        BRQ_PLAYER->vitality_limit += weapon.vitality;
        BRQ_PLAYER->attack_bonus += weapon.power + weapon.attack;
        BRQ_PLAYER->defense_bonus += weapon.armor;
        BRQ_PLAYER->contact_chance += weapon.defense + weapon.luck;
        BRQ_PLAYER->contact_status |= weapon.flags;
        resist |= weapon.resist;
    }
    if (BRQ_PLAYER->status_guard_timer || g_brq_protection_timer)
        resist |= 0x7f00;
    if (BRQ_PLAYER->element_resist_timer)
        resist |= 7;
    if (resist & 1)
        BRQ_PLAYER->damage_resistance[0] = 7;
    if (resist & 2)
        BRQ_PLAYER->damage_resistance[1] = 7;
    if (resist & 4)
        BRQ_PLAYER->damage_resistance[2] = 7;
    if (((Uint32)resist >> 8) & 1)
        BRQ_PLAYER->resistance[0] = 10;
    if (((Uint32)resist >> 9) & 1)
        BRQ_PLAYER->resistance[1] = 10;
    if (((Uint32)resist >> 10) & 1)
        BRQ_PLAYER->resistance[2] = 10;
    if (((Uint32)resist >> 11) & 1)
        BRQ_PLAYER->resistance[3] = 10;
    if (((Uint32)resist >> 12) & 1)
        BRQ_PLAYER->resistance[4] = 10;
    if (((Uint32)resist >> 13) & 1)
        BRQ_PLAYER->resistance[5] = 10;
    if (((Uint32)resist >> 14) & 1)
        BRQ_PLAYER->resistance[6] = 10;

    if (BRQ_PLAYER->equipped == BRQ_ACCESSORY_DAMAGE_DOUBLE)
        BRQ_PLAYER->contact_chance = (Sint16)BRQ_PLAYER->contact_chance >> 1;
    if (BRQ_PLAYER->armor == BRQ_ARMOR_SPECIAL_CONTACT)
        BRQ_PLAYER->contact_chance = (Sint16)BRQ_PLAYER->contact_chance >> 1;
    if ((g_brq_objects->flags & 0x20000000) && BRQ_PLAYER->condition == BRQ_CONDITION_SPECIAL)
        BRQ_PLAYER->contact_chance = 99;

    if (BRQ_PLAYER->attack_bonus > 99)
        BRQ_PLAYER->attack_bonus = 99;
    else if (BRQ_PLAYER->attack_bonus < -99)
        BRQ_PLAYER->attack_bonus = -99;
    if (BRQ_PLAYER->defense_bonus > 99)
        BRQ_PLAYER->defense_bonus = 99;
    else if (BRQ_PLAYER->defense_bonus < -99)
        BRQ_PLAYER->defense_bonus = -99;
    if (BRQ_PLAYER->max_strength > 99)
        BRQ_PLAYER->max_strength = 99;
    if (BRQ_PLAYER->max_endurance > 99)
        BRQ_PLAYER->max_endurance = 99;
    if (BRQ_PLAYER->extra_strength > 99)
        BRQ_PLAYER->extra_strength = 99;
    if (BRQ_PLAYER->extra_endurance > 99)
        BRQ_PLAYER->extra_endurance = 99;
    if (BRQ_PLAYER->strength > BRQ_PLAYER->max_strength)
        BRQ_PLAYER->strength = BRQ_PLAYER->max_strength;
    else if (BRQ_PLAYER->strength < 0)
        BRQ_PLAYER->strength = 0;
    if (BRQ_PLAYER->endurance > BRQ_PLAYER->max_endurance)
        BRQ_PLAYER->endurance = BRQ_PLAYER->max_endurance;
    else if (BRQ_PLAYER->endurance < 0)
        BRQ_PLAYER->endurance = 0;
    BRQ_PLAYER->attack = BRQ_PLAYER->strength + BRQ_PLAYER->attack_bonus + BRQ_PLAYER->extra_strength;
    BRQ_PLAYER->defense = BRQ_PLAYER->endurance + BRQ_PLAYER->defense_bonus + BRQ_PLAYER->extra_endurance;
    if ((Sint16)BRQ_PLAYER->hp_limit > 999)
        BRQ_PLAYER->hp_limit = 999;
    else if ((Sint16)BRQ_PLAYER->hp_limit < 0)
        BRQ_PLAYER->hp_limit = 0;
    if ((Sint16)BRQ_PLAYER->vitality_limit > 999)
        BRQ_PLAYER->vitality_limit = 999;
    else if ((Sint16)BRQ_PLAYER->vitality_limit < 0)
        BRQ_PLAYER->vitality_limit = 0;
    if (BRQ_PLAYER->attack > 999)
        BRQ_PLAYER->attack = 999;
    else if (BRQ_PLAYER->attack < 0)
        BRQ_PLAYER->attack = 0;
    if (BRQ_PLAYER->defense > 999)
        BRQ_PLAYER->defense = 999;
    else if (BRQ_PLAYER->defense < 0)
        BRQ_PLAYER->defense = 0;
    if ((Sint16)BRQ_PLAYER->contact_chance > 99)
        BRQ_PLAYER->contact_chance = 99;
    else if ((Sint16)BRQ_PLAYER->contact_chance < 0)
        BRQ_PLAYER->contact_chance = 0;
    if (BRQ_PLAYER->hp > (Sint16)BRQ_PLAYER->hp_limit)
        BRQ_PLAYER->hp = BRQ_PLAYER->hp_limit;
    else if (BRQ_PLAYER->hp < 0)
        BRQ_PLAYER->hp = 0;
    if (BRQ_PLAYER->vitality > (Sint16)BRQ_PLAYER->vitality_limit)
        BRQ_PLAYER->vitality = BRQ_PLAYER->vitality_limit;
    else if (BRQ_PLAYER->vitality < 0)
        BRQ_PLAYER->vitality = 0;
    return result;
}

void brq_player_attribute_stats(BrqEquipStats *stats)
{
    stats->power = 0;
    stats->defense = 0;
    stats->flags = 0;
    stats->resist = 0;
    stats->attack = 0;
    stats->armor = 0;
    stats->hp = 0;
    stats->vitality = 0;
    stats->luck = 0;
    if (!BRQ_PLAYER->attribute_id)
        return;
    if (BRQ_PLAYER->attributes & 0x2)
        stats->flags |= 1;
    if (BRQ_PLAYER->attributes & 0x4)
        stats->flags |= 2;
    if (BRQ_PLAYER->attributes & 0x8)
        stats->flags |= 4;
    if (BRQ_PLAYER->attributes & 0x10)
        stats->hp += BRQ_PLAYER->attr_hp_bonus;
    if (BRQ_PLAYER->attributes & 0x20)
        stats->vitality += BRQ_PLAYER->attr_vitality_bonus;
    if (BRQ_PLAYER->attributes & 0x40)
        stats->attack += BRQ_PLAYER->attr_attack_bonus;
    if (BRQ_PLAYER->attributes & 0x80)
        stats->armor += BRQ_PLAYER->attr_defense_bonus;
    if (BRQ_PLAYER->attributes & 0x100)
        stats->luck += BRQ_PLAYER->attr_luck_bonus;
    if (BRQ_PLAYER->attributes & 0x200)
        stats->resist |= 0x100;
    if (BRQ_PLAYER->attributes & 0x400)
        stats->resist |= 0x200;
    if (BRQ_PLAYER->attributes & 0x800)
        stats->resist |= 0x400;
    if (BRQ_PLAYER->attributes & 0x1000)
        stats->resist |= 0x800;
    if (BRQ_PLAYER->attributes & 0x2000)
        stats->resist |= 0x1000;
    if (BRQ_PLAYER->attributes & 0x4000)
        stats->resist |= 0x2000;
    if (BRQ_PLAYER->attributes & 0x8000)
        stats->resist |= 0x4000;
}
