#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

void brq_apply_thrown_weapon(BrqObject *object)
{
    BrqObjectStats *stats = brq_object_stats(object);
    BrqEquipStats weapon;
    Uint16 third;

    brq_item_info(stats->item);
    object->attack += stats->amount;
    weapon.flags = 0;
    brq_add_weapon_stats(&weapon, (BrqInventorySlot *)&stats->flags, 1);
    object->element_flags = weapon.flags;
    switch (stats->item) {
    case 0x10e:
    case 0x110:
        if (!object->param) {
            object->velocity.x *= 2;
            object->velocity.z *= 2;
        }
        break;
    case 0x114:
        brq_refresh_equipment();
        third = (Sint16)BRQ_PLAYER->hp_limit / 3;
        if (BRQ_PLAYER->hp < third)
            object->attack += object->attack >> 1;
        else if (BRQ_PLAYER->hp < third * 2)
            object->attack += object->attack / 10 << 1;
        break;
    case 0x117:
        if (BRQ_PLAYER->hp > 1)
            brq_lose_hp(1);
        break;
    case 0x119:
        stats->amount = 0;
        break;
    }
}
