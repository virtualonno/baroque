#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/brq_render.h"

/* 0607f248 */
void brq_show_target_hp(BrqObject *target)
{
    aaa_play_sfx(0xaa0e, 0, 0);
    brq_draw_message(g_brq_msg_target_hp, brq_object_stats(target)->hp, 0);
}

/* 0607f290 */
void brq_init_floor_item(BrqObject *item)
{
    brq_set_item_shape(item);
    if ((brq_object_stats(item)->item & 0xff00) == 0xb00) {
        item->effect_flags = brq_random_range(0, 1);
    }
    item->update = brq_update_normal_item;
    item->sub_state = 192;
}

/* 0607f2ec */
void brq_update_normal_item(BrqObject *item)
{
    brq_update_floor_item_model(item, 0);
}

/* 0607f304 */
void brq_update_alternate_item(BrqObject *item)
{
    brq_update_floor_item_model(item, 1);
}
