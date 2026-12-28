#include "saturn/scl.h"

/* 06062590 */
void brq_upload_bg_palette(const Rgb15 *colors, Uint16 count)
{
    SCL_SetColRam(128, colors, count, 2);
}

/* 060625b4 */
void brq_upload_bg_tiles(const Uint8 *tiles, Uint32 bytes)
{
    SCL_CopyVram(VDP2_VRAM_A1_PTR, tiles, bytes);
}
