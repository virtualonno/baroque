#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"

/* 06079a64 */
void brq_roll_mass_transformation(BrqInventorySlot *slot)
{
    BrqObject *object;
    BrqObjectStats *stats;
    Uint16 key;

    if (!(Uint16)brq_random_range(0, 15)) {
        object = g_brq_objects + 1;
        do {
            stats = brq_object_stats(object);
            if (object->shape && !stats->type) {
                key = brq_roll_item_key(0xb00);
                brq_initialize_item(object, key);
                object->scale.x = object->scale.y = object->scale.z = 0;
            }
        } while (++object < g_brq_objects + 65);
        aaa_play_sfx(0x11e, 0, 0);
        brq_remove_selection();
        brq_clear_tile_rect(1, 12, 23, 26);
        text_reset_glyph_cursor(62);
        text_draw_string(BRQ_MENU_TEXT(0x11a), 3, 18, 0, 0);
        text_flush_vram();
    } else {
        brq_transform_item(slot);
    }
    g_brq_item_script_result = 0;
}
