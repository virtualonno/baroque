#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

/* 060624e8 */
void brq_check_contact_message(BrqObject *object)
{
    Uint16 index;
    Uint32 bit, flags;

    index = brq_object_type(object) - 27;
    if (g_brq_contact_messages[index]) {
        bit = 1U << index;
        if (!(BRQ_PLAYER->seen_messages & bit)) {
            flags = object->flags;
            object->flags &= ~0x1000;
            if (brq_check_object_pair(g_brq_objects, object, 0xc00000, 0x1000)) {
                BRQ_PLAYER->seen_messages |= bit;
                brq_draw_message(g_brq_contact_messages[index], 0, 0);
            }
            object->flags = flags;
        }
    }
}
