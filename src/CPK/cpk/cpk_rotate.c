#include "saturn/cpk.h"

/* Rotate a word buffer left, saving the prefix across the overlapping move. */
void cpk_rotate_words(Uint32 *scratch, Uint32 *buf, Sint32 count, Sint32 shift)
{
    count -= shift;
    cpk_move_words(scratch, buf, shift);
    cpk_move_words(buf, buf + shift, count);
    cpk_move_words(buf + count, scratch, shift);
}
