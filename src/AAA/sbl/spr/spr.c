#include "saturn/spr.h"
#include "saturn/dma.h"
#include "../scl/video_data.h"

void SPR_2SetPalette(Uint16 pal_id, const void *src, Uint16 count)
{
    const Rgb15 *colors = src;
    Rgb15 *dst = g_spr_palette_banks[pal_id];
    Uint16 n;

    while (count--) {
        n = 16;
        do {
            *dst++ = *colors++;
        } while (--n);
    }
}

void SPR_2FillPalette(Uint16 pal_id, Rgb15 color, Uint16 count)
{
    Rgb15 *dst = g_spr_palette_banks[pal_id];
    Uint16 n;

    while (count--) {
        n = 16;
        do {
            *dst++ = color;
        } while (--n);
    }
}

void SPR_2SetChar(Uint16 char_id, const void *src, Uint16 color_mode, Uint16 w, Uint16 h)
{
    SprCharacter *character = &g_spr_characters[char_id];
    Uint32 bytes = (Uint32)w * h;
    Uint32 blocks;

    if ((color_mode & 0x38) == 0x28) {
        bytes *= 2;
    } else if ((color_mode & 0x38) == 8) {
        bytes >>= 1;
    }
    blocks = (bytes + 31) >> 5;
    character->color_mode = color_mode;
    character->size = ((w >> 3) << 8) | h;
    character->address = (Uint32)g_spr_char_cursor >> 3;
    DMA_ScuCopy(g_spr_char_cursor, src, bytes);
    while (DMA_ScuCopyResult() == DMA_CPU_BUSY) {
    }
    g_spr_char_cursor += blocks * 32;
}

void SPR_InitCharTable(void) {
    unsigned short index;
    index = 0;
    while (index < 512) {
        g_spr_characters[index].address = 0;
        index++;
    }
    g_spr_char_cursor = g_spr_textures_base;
}

void SPR_ClearQueues(void) {
    SprQueue *queue = g_spr_priority_queues;
    unsigned short remaining = 256;

    do {
        queue->first = 0;
        queue++;
    } while (--remaining != 0);
}

void SPR_2QueueCommand(SprCommand *entry, Uint16 priority)
{
    SprQueue *queue = &g_spr_priority_queues[priority];

    if (!queue->first) {
        queue->first = entry;
    } else {
        queue->last->next = entry;
    }
    queue->last = entry;
    g_spr_queued_count++;
}

void SPR_OpenCommandList(void) {
    spr_list_open = 1;
    g_spr_buffer_index ^= 1;
    if (g_spr_buffer_index != 0) {
        g_spr_command_buffer = g_spr_cmd_a;
        g_spr_command_link = g_spr_cmd_link_a;
        g_spr_shade_destination = g_spr_shade_a;
        g_spr_shade_link = g_spr_shade_link_a;
        g_spr_palette_destination = g_spr_palette_a;
        g_spr_palette_link = g_spr_palette_link_a;
    } else {
        g_spr_command_buffer = g_spr_cmd_b;
        g_spr_command_link = g_spr_cmd_link_b;
        g_spr_shade_destination = g_spr_shade_b;
        g_spr_shade_link = g_spr_shade_link_b;
        g_spr_palette_destination = g_spr_palette_b;
        g_spr_palette_link = g_spr_palette_link_b;
    }
    g_spr_command_cursor = g_spr_command_pool;
    g_spr_shade_cursor = g_spr_shade_buffer;
    g_spr_shade_count = 0;
    g_spr_command_limit = &g_spr_command_pool[767];
    g_spr_shade_limit = &g_spr_shade_buffer[767];
    g_spr_slave_shade_count = 0;
    g_spr_dma_cursor = g_spr_dma_table;
    g_spr_queued_count = 0;
    SPR_ClearQueues();
}
