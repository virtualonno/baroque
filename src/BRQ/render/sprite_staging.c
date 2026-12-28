#include "baroque/brq_internal.h"
#include "baroque/brq_render.h"
#include "baroque/brq_vram.h"
#include "baroque/sys.h"

/* 060595a8 */
void brq_reserve_sprite_region(Uint16 type, Uint32 size)
{
    Uint16 i, prev;

    if (type == 24)
        type = 3;
    else if (type == 25)
        type = 9;
    else if (type == 26)
        type = 18;
    for (i = 0; i < 8; i++) {
        if (!g_brq_sprite_regions[i].start) {
            if (!i) {
                g_brq_sprite_regions[i].start = 0x280000;
            } else {
                prev = i - 1;
                if (type == 23 && g_brq_sprite_regions[prev].type == 10)
                    g_brq_sprite_regions[i].start = g_brq_sprite_regions[prev].start + 0x1e000;
                else if (g_brq_sprite_regions[prev].end - g_brq_sprite_regions[prev].start < 0x10000) {
                    if ((g_brq_sprite_regions[prev].start & 0xf000) == 0xe000)
                        g_brq_sprite_regions[i].start = g_brq_sprite_regions[prev].start + 0x2000;
                    else
                        g_brq_sprite_regions[i].start = g_brq_sprite_regions[prev].start + 0x10000;
                } else {
                    g_brq_sprite_regions[i].start = g_brq_sprite_regions[prev].start + 0x20000;
                }
            }
            g_brq_sprite_regions[i].end = g_brq_sprite_regions[i].start + size;
            g_brq_sprite_regions[i].type = type;
            break;
        }
        if (g_brq_sprite_regions[i].type == type)
            break;
    }
}

/* 0x060596a8 */
void brq_stage_sprite_pack(const BrqSpritePack *pack)
{
    const BrqSpriteChar *entry;
    BrqSprCharTbl *tbl;
    Uint32 vram_addr;
    Uint16 count;
    Uint16 size;

    SPR_2SetPalette(0x85, BAROQUE_LWRAM_UNPACK_CONST_U8 + pack->pal_offset, pack->pal_count);
    vram_addr = g_brq_tile_sprite_base;
    tbl = &g_spr_staging_chars;
    entry = pack->chars;
    count = pack->count;
    do {
        tbl->mode = 8;
        tbl->addr = vram_addr >> 3;
        tbl->xy_size = ((entry->width << 5) & 0xff00) | entry->height;
        size = (entry->width * entry->height) >> 1;
        if (size != 0) {
            DMA_ScuCopy((Uint8 *)vram_addr, BAROQUE_LWRAM_UNPACK_CONST_U8 + entry->offset, size);
            while (DMA_ScuCopyResult() == 2) {
            }
            vram_addr += (size + 31) & 0xffe0;
        }
        tbl++;
        entry++;
        count--;
    } while (count != 0);
}
