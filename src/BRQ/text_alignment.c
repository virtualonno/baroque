#include "saturn/types.h"

/* The final 16-byte alignment before the sprite packs is not zero-filled.
 * These unused bytes repeat the same buffer positions from 0x06063854,
 * 0x28000 bytes earlier in the overlay. They are not part of __mulsi3. */
const Uint8 brq_text_alignment[12] = {
    0x3b, 0x10, 0x8b, 0x23, 0x52, 0xaa, 0x91, 0x0d, 0x22, 0x1b, 0x91, 0x0c
};
