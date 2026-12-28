#include "../scl/video_data.h"
#include "saturn/spr.h"
#include "saturn/sh2.h"
#include "../scl/video_data.inc"

Uint8 *g_spr_vram_base __attribute__((section(".cbss"))) = 0;
Uint16 g_spr_buffer_index __attribute__((section(".cbss"))) = 0;
Vdp1Cmd *g_spr_link_command __attribute__((section(".cbss"))) = 0;
Vdp1Cmd *g_spr_cmd_a __attribute__((section(".cbss"))) = 0;
Vdp1Cmd *g_spr_cmd_b __attribute__((section(".cbss"))) = 0;
Uint8 *g_spr_shade_a __attribute__((section(".cbss"))) = 0;
Uint8 *g_spr_shade_b __attribute__((section(".cbss"))) = 0;
void *g_spr_palette_a __attribute__((section(".cbss"))) = 0;
void *g_spr_palette_b __attribute__((section(".cbss"))) = 0;
Uint8 *g_spr_textures_base __attribute__((section(".cbss"))) = 0;
Uint16 g_spr_cmd_link_a __attribute__((section(".cbss"))) = 0;
Uint16 g_spr_cmd_link_b __attribute__((section(".cbss"))) = 0;
Uint16 g_spr_shade_link_a __attribute__((section(".cbss"))) = 0;
Uint16 g_spr_shade_link_b __attribute__((section(".cbss"))) = 0;
Uint16 g_spr_palette_link_a __attribute__((section(".cbss"))) = 0;
Uint16 g_spr_palette_link_b __attribute__((section(".cbss"))) = 0;
Uint16 g_spr_texture_link __attribute__((section(".cbss"))) = 0;
Vdp1Cmd *g_spr_command_buffer __attribute__((section(".cbss"))) = 0;
Uint8 *g_spr_shade_destination __attribute__((section(".cbss"))) = 0;
void *g_spr_palette_destination __attribute__((section(".cbss"))) = 0;
Uint16 g_spr_slave_shade_count __attribute__((section(".xbss"))) = 0;
SprCommand g_spr_command_pool[768] __attribute__((section(".b0"))) = { 0 };
GouraudQuad *g_spr_shade_limit __attribute__((section(".b0"))) = 0;
Rgb15 g_spr_palette_banks[256][16] __attribute__((section(".b1"))) = { 0 };
Vdp1Regs g_spr_vdp1_regs __attribute__((section(".b1"))) = { 0 };
Uint16 g_spr_clip_bottom __attribute__((section(".b1"))) = 0;
SprQueue g_spr_priority_queues[256] __attribute__((section(".b2"))) = { 0 };
Uint8 *g_spr_char_cursor __attribute__((section(".b2"))) = 0;
SprDmaEntry *g_spr_dma_cursor __attribute__((section(".b2"))) = 0;
Uint16 g_spr_queued_count __attribute__((section(".b2"))) = 0;
SprCharacter g_spr_characters[512] __attribute__((section(".b3"))) = { 0 };
Uint16 g_spr_clip_right __attribute__((section(".b3"))) = 0;
Uint16 g_spr_shade_count __attribute__((section(".b3"))) = 0;
SprCommand *g_spr_command_limit __attribute__((section(".b3"))) = 0;
Uint16 g_spr_clip_top __attribute__((section(".b3"))) = 0;
Uint16 g_spr_command_link __attribute__((section(".b3"))) = 0;
Uint16 g_spr_shade_link __attribute__((section(".b3"))) = 0;
Uint16 g_spr_clear_color __attribute__((section(".b3"))) = 0;
GouraudQuad g_spr_shade_buffer[768] __attribute__((section(".b3"))) = { 0 };
SprCommand *g_spr_command_cursor __attribute__((section(".b3"))) = 0;
GouraudQuad *g_spr_shade_cursor __attribute__((section(".b3"))) = 0;
Uint16 g_spr_clip_left __attribute__((section(".b3"))) = 0;
Uint16 g_spr_palette_link __attribute__((section(".b3"))) = 0;

#define REG(a) (*(volatile Uint16 *)(VDP1_REG_BASE + (a)))

void SPR_2Initial(void)
{
    Uint32 mask, sr;
    Uint8 *p;
    Uint16 i;

    TASK_InitLock(6);
    SPR_2EnableDma();
    mask = (sh2_get_sr() & 0xF0UL) >> 4;
    sh2_set_imask(15);
    p = (Uint8 *)&g_spr_vdp1_regs;
    i = sizeof(g_spr_vdp1_regs);
    do {
        *p++ = 0;
    } while (--i);
    SPR_2SelectTvMode(0, 0);
    g_spr_vdp1_regs.fbcr = 0;
    REG(2) = g_spr_vdp1_regs.fbcr;
    g_spr_vdp1_regs.ptmr = 2;
    REG(4) = g_spr_vdp1_regs.ptmr;
    g_spr_vdp1_regs.ewdr = 0x8000;
    REG(6) = g_spr_vdp1_regs.ewdr;
    g_spr_vdp1_regs.ewlr = 0;
    REG(8) = g_spr_vdp1_regs.ewlr;
    g_spr_vdp1_regs.ewrr = 0x8000;
    REG(10) = g_spr_vdp1_regs.ewrr;
    g_spr_vram_base = VDP1_VRAM_U8;
    g_spr_link_command = (Vdp1Cmd *)g_spr_vram_base;
    g_spr_link_command->ctrl = VDP1_CTRL_END;
    sr = sh2_get_sr();
    sr &= ~0xF0UL;
    sr |= mask << 4;
    sh2_set_sr(sr);

    /* VRAM starts with a jump command. Each frame buffer has its own
     * command, Gouraud and palette tables; textures follow both sets. */
    g_spr_cmd_a = (Vdp1Cmd *)(g_spr_vram_base + 32);
    g_spr_shade_a = (Uint8 *)g_spr_cmd_a + 0x4000;
    g_spr_palette_a = g_spr_shade_a + 0x1800;
    g_spr_cmd_b = (Vdp1Cmd *)((Uint8 *)g_spr_palette_a + 0x2000);
    g_spr_shade_b = (Uint8 *)g_spr_cmd_b + 0x4000;
    g_spr_palette_b = g_spr_shade_b + 0x1800;
    g_spr_textures_base = (Uint8 *)g_spr_palette_b + 0x2000;

    /* VDP1 command addresses are expressed in eight-byte units. */
    g_spr_cmd_link_a = (Uint32)((Uint8 *)g_spr_cmd_a - g_spr_vram_base) >> 3;
    g_spr_cmd_link_b = (Uint32)((Uint8 *)g_spr_cmd_b - g_spr_vram_base) >> 3;
    g_spr_shade_link_a = (Uint32)(g_spr_shade_a - g_spr_vram_base) >> 3;
    g_spr_shade_link_b = (Uint32)(g_spr_shade_b - g_spr_vram_base) >> 3;
    g_spr_palette_link_a = (Uint32)((Uint8 *)g_spr_palette_a - g_spr_vram_base) >> 3;
    g_spr_palette_link_b = (Uint32)((Uint8 *)g_spr_palette_b - g_spr_vram_base) >> 3;
    g_spr_texture_link = (Uint32)(g_spr_textures_base - g_spr_vram_base) >> 3;

    SPR_InitEntryTable();
    SPR_InitCharTable();
    SPR_ClearQueues();

    g_spr_command_buffer = g_spr_cmd_a;
    g_spr_command_link = g_spr_cmd_link_a;
    g_spr_shade_destination = g_spr_shade_a;
    g_spr_shade_link = g_spr_shade_link_a;
    g_spr_palette_destination = g_spr_palette_a;
    g_spr_palette_link = g_spr_palette_link_a;
    g_spr_command_cursor = g_spr_command_pool;
    g_spr_shade_cursor = g_spr_shade_buffer;
    g_spr_shade_count = 0;
    g_spr_command_limit = &g_spr_command_pool[767];
    g_spr_shade_limit = &g_spr_shade_buffer[767];
    g_spr_slave_shade_count = 0;
    g_spr_dma_cursor = g_spr_dma_table;
    g_spr_queued_count = 0;
    g_spr_buffer_index = 0;
    spr_list_open = 0;
    spr_display_enabled = 1;
}

void SPR_InitEntryTable(void) {
    unsigned int *entry = (unsigned int *)g_spr_dma_table;
    unsigned short remaining = 512;
    do {
        *entry = 32;
        entry += 3;
    } while (--remaining != 0);
}
