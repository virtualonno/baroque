#include "baroque/brq.h"

/* 06087b88 */
void brq_copy_save_bytes(Uint8 *destination, const Uint8 *source, Uint16 count)
{
    while (count != 0) {
        *destination++ = *source++;
        count--;
    }
}
