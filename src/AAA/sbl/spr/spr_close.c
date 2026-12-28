#include "../scl/video_data.h"
#include "saturn/spr.h"
#include "saturn/scl.h"
#include "saturn/dma.h"

void SPR_2CloseCommand(void)
{
    Vdp1Cmd *cmd;
    Uint32 queue;
    SprCommand *head;
    SprCommand *entry;
    SprDmaEntry *dma;
    Sint16 count, available;
    Uint16 i;

    /* The two SH-2s fill the shading table from opposite ends. */
    if (g_spr_shade_count)
        SCL_QueueCopy(g_spr_shade_destination, g_spr_shade_buffer, (Uint8 *)g_spr_shade_cursor - (Uint8 *)g_spr_shade_buffer);
    if (g_spr_slave_shade_count)
        SCL_QueueCopy(g_spr_shade_destination + (768 - g_spr_slave_shade_count) * 8, g_spr_shade_limit + 1,
                     (Uint8 *)(g_spr_shade_buffer + 768) - (Uint8 *)(g_spr_shade_limit + 1));
    SCL_QueueCopy(g_spr_palette_destination, g_spr_palette_banks, 8192);

    cmd = g_spr_command_buffer;
    if (spr_frame_interval & 0x8000) {
        cmd[0].ctrl = VDP1_CTRL_CMD_SCLIP;
        cmd[0].xc = g_spr_clip_right;
        cmd[0].yc = g_spr_clip_bottom;
        cmd[1].ctrl = VDP1_CTRL_CMD_UCLIP;
        cmd[1].xa = g_spr_clip_left;
        cmd[1].ya = g_spr_clip_top;
        cmd[1].xc = g_spr_clip_right;
        cmd[1].yc = g_spr_clip_bottom;
        cmd[2].ctrl = VDP1_CTRL_CMD_LCOORD;
        cmd[2].xa = SPR_COORD_ORIGIN;
        cmd[2].ya = SPR_COORD_ORIGIN;
        cmd[3].ctrl = VDP1_CTRL_CMD_POLY;
        cmd[3].pmod = 0x8E8;
        cmd[3].colr = g_spr_clear_color;
        cmd[3].xa = g_spr_clip_left;
        cmd[3].ya = g_spr_clip_top;
        cmd[3].xb = g_spr_clip_right;
        cmd[3].yb = g_spr_clip_top;
        cmd[3].xc = g_spr_clip_right;
        cmd[3].yc = g_spr_clip_bottom;
        cmd[3].xd = g_spr_clip_left;
        cmd[3].yd = g_spr_clip_bottom;
    }

    /* Four setup commands and END leave 507 slots. Preserve clip and
     * coordinate commands even when drawing commands have to be dropped. */
    cmd += 4;
    count = g_spr_queued_count;
    available = 507;
    queue = (Uint32)&g_spr_priority_queues[255];
    i = 256;
    do {
        head = ((SprQueue *)queue)->first;
        if (head) {
            entry = head;
            while (entry && available) {
                if ((entry->cmd.ctrl & 8) || count <= available) {
                    g_spr_dma_cursor->src = (Uint32)entry;
                    g_spr_dma_cursor->dst = cmd;
                    entry->cmd.ctrl |= VDP1_CTRL_JUMP_NEXT;
                    g_spr_dma_cursor++;
                    cmd++;
                    available--;
                }
                count--;
                entry = entry->next;
            }
        }
        queue -= sizeof(SprQueue);
    } while (--i);

    /* Mark the last indirect DMA source and terminate the VDP1 list. */
    dma = g_spr_dma_cursor - 1;
    dma->src |= 0x80000000UL;
    while (DMA_CpuResult1() == DMA_CPU_BUSY) {
    }
    cmd->ctrl = VDP1_CTRL_END;
    if (g_spr_queued_count) {
        SPR_2StartDma(g_spr_dma_table);
        while (SPR_2DmaResult() == DMA_CPU_BUSY) {
        }
    }
    if (spr_frame_interval & 0x8000)
        g_spr_link_command->link = g_spr_command_link;
    else
        g_spr_link_command->link = g_spr_command_link + 16;
    g_spr_link_command->ctrl = 0x5000;
}
