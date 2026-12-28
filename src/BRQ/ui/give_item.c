#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

typedef Fixed32 (*BrqPairCheckFn)(BrqObject *, BrqObject *, Fixed32, Uint16);

void brq_give_selected_item(void)
{
    BrqInventorySlot *slot = brq_item_at_cursor(g_brq_item_cursor);
    BrqObject *object = g_brq_objects + 1;
    Uint8 *target;
    Uint16 type, i;

    do {
        BrqPairCheckFn check = brq_check_object_pair;
        Uint16 *delay = &g_brq_item_cycle_delay;

        type = brq_object_type(object);
        if (type > 26 && type != 29 &&
            check(g_brq_objects, object, 0x800000, 0x1800)) {
            target = (Uint8 *)&brq_object_stats(object)->flags;
            for (i = 0; i < sizeof(*slot); i++)
                target[i] = ((Uint8 *)slot)[i];
            object->flags |= 0x400;
            brq_remove_selection();
            brq_draw_inventory_stats();
            g_brq_item_use_mode = 1;
            *delay = 1;
            return;
        }
    } while (++object < g_brq_objects + 15);
    brq_show_item_message(0x52c);
    g_brq_item_use_mode = 0;
    g_brq_item_cycle_delay = 100;
}
