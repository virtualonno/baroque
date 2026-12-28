#include "saturn/cpk.h"

/* Save the prefix in scratch storage before sliding the remainder down. */
void cpk_rotate_bytes(Uint8 *scratch, Uint8 *buf, Sint32 count, Sint32 shift)
{
    count -= shift;
    cpk_move_bytes(scratch, buf, shift);
    cpk_move_bytes(buf, buf + shift, count);
    cpk_move_bytes(buf + count, scratch, shift);
}
