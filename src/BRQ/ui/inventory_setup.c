#include "baroque/brq_internal.h"
#include "baroque/brq_vram.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"
#include "baroque/audio.h"
#include "inventory_art.inc"

/* 06077680 */
void brq_setup_inventory_display(void)
{
    Uint16 *dst, *src;
    Uint16 x, y;

    aaa_play_sfx(0xaa08, 0, NULL);
    aaa_audio_duck_bgm();
    text_init();
    text_reset_glyph_cursor(0);
    SCL_SetPosition(5, 0, 0);
    SCL_SetReduction(1, 0);
    SCL_SetColMixMode(0, 0, 0);
    SCL_SetColMixRate(4, 12);
    SCL_EnableColMix(4);
    SCL_SetPriority(1, 7);
    SCL_SetPriority(4, 6);
    DMA_CpuAllCopy4(BRQ_VRAM_HUD_TILES_U32, BRQ_LWRAM_INV_TILES_A, 0x600);
    while (DMA_CpuAllResult() == 2) {}
    DMA_CpuAllCopy4(BRQ_VRAM_INV_TILES_U32, BRQ_LWRAM_INV_TILES_B, 0x480);
    while (DMA_CpuAllResult() == 2) {}
    dst = BRQ_VRAM_HUD_MAP_U16;
    for (x = 0; x < 4096; x++)
        *dst++ = 0x2400;
    src = BRQ_LWRAM_INV_MAP_U16;
    for (y = 0; y < 28; y++) {
        dst = BRQ_VRAM_HUD_MAP_U16 + y * 64;
        for (x = 0; x < 44; x++)
            *dst++ = *src++ + 0x400;
    }
    SCL_SetColRam(16, BRQ_LWRAM_INV_PAL(0x00UL), 16, 1);
    SCL_SetColRam(32, BRQ_LWRAM_INV_PAL(0x40UL), 16, 1);
    SCL_SetColRam(48, BRQ_LWRAM_INV_PAL(0x20UL), 4, 1);
    SCL_SetColRam(64, BRQ_LWRAM_INV_PAL(0x28UL), 4, 1);
    SCL_SetColRam(80, BRQ_LWRAM_INV_PAL(0x30UL), 4, 1);
    SCL_SetColRam(96, BRQ_LWRAM_INV_PAL(0x38UL), 4, 1);
    SCL_SetColRam(0, BRQ_LWRAM_INV_PAL(0x20UL), 16, 1);
    if (BRQ_PLAYER->floor & 255) {
        brq_blit_inventory_tiles(g_brq_inventory_top_left, 3, 1, 8, 2);
        brq_draw_inventory_value(BRQ_PLAYER->floor & 255, 11, 1, 0);
    }
    brq_blit_inventory_tiles(g_brq_inventory_level_frame, 3, 3, 10, 2);
    brq_blit_inventory_tiles(g_brq_inventory_level_label, 3, 5, 3, 1);
    brq_blit_inventory_tiles(g_brq_inventory_hp_label, 5, 7, 2, 1);
    brq_blit_inventory_tiles(g_brq_inventory_vt_label, 5, 8, 2, 1);
    brq_blit_inventory_tiles(g_brq_inventory_attack_label, 5, 9, 3, 1);
    brq_blit_inventory_tiles(g_brq_inventory_defense_label, 5, 10, 3, 1);
    brq_blit_inventory_tiles(g_brq_inventory_stat_divider, 12, 7, 1, 4);
    brq_blit_inventory_tiles(g_brq_inventory_top_right, 27, 1, 8, 2);
    brq_draw_inventory_stats();
    BRQ_PLAYER->flags |= 0x20;
    SCL_EnableDisplay(5);
}
