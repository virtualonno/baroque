#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

enum {
    BRQ_ITEM_KEY_STATUS_EFFECT_A = 0x070d,
    BRQ_ITEM_KEY_STATUS_EFFECT_B = 0x070e,
    BRQ_ITEM_KEY_STATUS_EFFECT_C = 0x070f,
    BRQ_ITEM_KEY_STATUS_EFFECT_D = 0x0716,
    BRQ_ITEM_KEY_HEAL_ITEM = 0x0110,
    BRQ_ITEM_KEY_TARGET_HP = 0x0905,
    BRQ_ITEM_KEY_DAMAGE_ITEM = 0x090d,
    BRQ_ITEM_KEY_AREA_DAMAGE = 0x0912,
    BRQ_ITEM_KEY_STATUS_ITEM = 0x0913,
    BRQ_ITEM_KEY_GUARD_ITEM = 0x0914,
    BRQ_ITEM_KEY_TIMER_ITEM = 0x0915,
    BRQ_ITEM_KEY_RESTORE_ITEM = 0x0916
};

/* 0607f024 */
void brq_item_hit(BrqObject *item, BrqObject *target)
{
    BrqObject *effect;
    Uint16 damage;

    switch (brq_object_stats(item)->item) {
    case BRQ_ITEM_KEY_SPECIAL_WEAPON:
    case BRQ_ITEM_KEY_SPECIAL_ARMOR:
    case BRQ_ITEM_KEY_SPECIAL_ACCESSORY:
    case BRQ_ITEM_KEY_STATUS_EFFECT_A:
    case BRQ_ITEM_KEY_STATUS_EFFECT_B:
    case BRQ_ITEM_KEY_STATUS_EFFECT_C:
        aaa_play_sfx(0x11c, 0x200, item);
        break;
    case BRQ_ITEM_KEY_STATUS_EFFECT_D:
        aaa_play_sfx(0x131, 0x200, item);
        brq_wake_objects(1);
        break;
    case BRQ_ITEM_KEY_HEAL_ITEM:
        aaa_play_sfx(0x132, 0x200, item);
        break;
    case BRQ_ITEM_KEY_TARGET_HP:
        brq_show_target_hp(target);
        brq_release_object(item);
        return;
    case BRQ_ITEM_KEY_DAMAGE_ITEM:
        aaa_play_sfx(0x130, 0x200, item);
        damage = brq_apply_hit(item, target, 0, item->heading, 0xc0000);
        brq_draw_message(g_brq_msg_hit_damage, damage, 0);
        brq_release_object(item);
        return;
    case BRQ_ITEM_KEY_AREA_DAMAGE:
        effect = brq_create_object(brq_hit_nearby_enemies, BRQ_OBJECT_POOL_ITEMS, 0);
        if (effect) {
            effect->x = item->x;
            effect->z = item->z;
        }
        brq_release_object(item);
        return;
    case BRQ_ITEM_KEY_STATUS_ITEM:
        brq_set_object_effect(item, 80, 1);
        break;
    case BRQ_ITEM_KEY_GUARD_ITEM:
        brq_apply_status(target, BRQ_STATUS_EFFECT_20);
        brq_release_object(item);
        return;
    case BRQ_ITEM_KEY_TIMER_ITEM:
        brq_draw_message(g_brq_msg_item_effect, 0, BRQ_MENU_TEXT_ADDR(0x4fc));
        aaa_play_sfx(0xaa29, 0x200, item);
        brq_object_stats(target)->timer = 300;
        brq_release_object(item);
        return;
    case BRQ_ITEM_KEY_RESTORE_ITEM:
        brq_spawn_stat_sparks(target);
        brq_change_hp(target, 999);
        brq_draw_message(g_brq_msg_item_hit, 0, 0);
        aaa_play_sfx(0xaa11, 0, target);
        brq_release_object(item);
        return;
    default:
        aaa_play_sfx(0x130, 0x200, item);
        break;
    }
    damage = brq_apply_hit(item, target, 0, 0xff000000, 0);
    brq_draw_message(g_brq_msg_hit_damage, damage, 0);
    brq_release_object(item);
}
