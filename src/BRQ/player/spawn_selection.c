#include "baroque/brq_internal.h"
#include "baroque/bright.h"
#include "baroque/brq_items.h"
#include "baroque/brq_dungeon.h"
#include "item_models.inc"

/* 0607e254 */
BrqObject *brq_spawn_selected_item(BrqObjectFn update, Uint16 cursor)
{
    BrqObject *item;
    BrqObjectStats *stats;
    Uint8 *src;
    BrqInventorySlot *dst;
    Uint16 i;

    item = brq_create_object(update, BRQ_OBJECT_POOL_ITEMS, 0);
    if (item) {
        stats = brq_object_stats(item);
        src = (Uint8 *)brq_item_at_cursor(cursor);
        /* The last 44 bytes of a world item hold its inventory record. */
        dst = (BrqInventorySlot *)&stats->flags;
        for (i = 0; i < sizeof(BrqInventorySlot); i++) {
            ((Uint8 *)dst)[i] = src[i];
        }
        dst->flags &= 0xffffff00;
        dst->kill_count = 0;
        brq_set_item_shape(item);
    }
    return item;
}

/* 0607e2cc */
void brq_set_item_shape(BrqObject *item)
{
    Uint16 index = (brq_object_stats(item)->item >> 8) - 1;

    item->shape = &g_brq_item_shapes[index];
    item->flags |= 0x1000;
}
