#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"

/* 060626e8 */
void brq_transfer_item(BrqObject *from, BrqObject *to)
{
    brq_move_object_item(from, to);
}
