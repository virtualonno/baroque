#include "../scl/video_data.h"
#include "saturn/dma.h"
#include "saturn/int.h"

Uint32 g_dma_slave_size1 __attribute__((section(".xbss"))) = 0;
Uint32 g_dma_master_size1 __attribute__((section(".xbss"))) = 0;
Uint8 *g_dma_master_dst1 __attribute__((section(".xbss"))) = 0;
Uint8 *g_dma_slave_dst1 __attribute__((section(".xbss"))) = 0;
volatile Uint8 g_dma_slave_done[2] __attribute__((section(".xbss"))) = { 0 };
IntHandler g_dma_master_handlers[2] __attribute__((section(".b1"))) = { 0 };
volatile Uint8 g_dma_master_done[2] __attribute__((section(".b1"))) = { 0 };
IntHandler g_dma_slave_handlers[2] __attribute__((section(".b2"))) = { 0 };
Uint32 g_dma_slave_vectors[2] __attribute__((section(".b2"))) = { 0 };
Uint32 g_dma_master_vectors[2] __attribute__((section(".b2"))) = { 0 };
Uint8 *g_dma_slave_dst0 __attribute__((section(".b2"))) = 0;
Uint32 g_dma_master_size0 __attribute__((section(".b2"))) = 0;
Uint32 g_dma_slave_size0 __attribute__((section(".b0"))) = 0;
Uint8 *g_dma_master_dst0 __attribute__((section(".b0"))) = 0;

#define IS_SLAVE     SH2_IS_SLAVE
#define DMA_VECTOR(ch) SH2_DMAC_VCRDMA(ch)
#define DMA_PRIORITY SH2_INTC_IPRA

extern IntHandler g_dma_slave_handlers[2], g_dma_master_handlers[2];
extern Uint32 g_dma_slave_vectors[2], g_dma_master_vectors[2];

void DMA_InstallCpuHandler(Uint32 vector, IntHandler handler, Uint32 ch)
{
    Uint32 mask = (sh2_get_sr() & 0xF0UL) >> 4;
    Uint32 sr;
    Uint32 priority;

    sh2_set_imask(15);
    if (IS_SLAVE) {
        g_dma_slave_handlers[ch] = INT_GET_CPU_VECTOR(vector);
        g_dma_slave_vectors[ch] = vector;
    } else {
        g_dma_master_handlers[ch] = INT_GET_CPU_VECTOR(vector);
        g_dma_master_vectors[ch] = vector;
    }
    INT_SET_CPU_VECTOR(vector, handler);
    DMA_VECTOR(ch) = vector;
    priority = DMA_PRIORITY;
    DMA_PRIORITY = (priority & 0xf0ff) | 0x100;
    sr = sh2_get_sr();
    sr &= ~0xf0UL;
    sr |= mask << 4;
    sh2_set_sr(sr);
}

#pragma interrupt
void DMA_CpuInterrupt0(void)
{
    IntHandler handler;
    Uint32 vector, mask, sr;
    DmaDoneFlag *done;

    if (IS_SLAVE) {
        handler = g_dma_slave_handlers[0];
        vector = g_dma_slave_vectors[0];
        done = g_dma_slave_done;
    } else {
        handler = g_dma_master_handlers[0];
        vector = g_dma_master_vectors[0];
        done = g_dma_master_done;
    }
    SH2_DMAC_CHCR(0) &= ~7UL;
    mask = (sh2_get_sr() & 0xF0UL) >> 4;
    sh2_set_imask(15);
    INT_SET_CPU_VECTOR(vector, handler);
    sr = sh2_get_sr() & ~0xF0UL;
    sh2_set_sr((mask << 4) | sr);
    *done = 2;
}

#define DMA_READ g_scl_dma_read
#define DMA_COUNT scl_dma_count

#pragma interrupt
void DMA_CpuInterrupt1(void)
{
    IntHandler handler;
    Uint32 vector, mask, sr;
    DmaDoneFlag *done;

    if (IS_SLAVE) {
        handler = g_dma_slave_handlers[1];
        vector = g_dma_slave_vectors[1];
        done = &g_dma_slave_done[1];
    } else {
        handler = g_dma_master_handlers[1];
        vector = g_dma_master_vectors[1];
        done = &g_dma_master_done[1];
    }
    SH2_DMAC_CHCR(1) &= ~7UL;
    mask = (sh2_get_sr() & 0xF0UL) >> 4;
    sh2_set_imask(15);
    INT_SET_CPU_VECTOR(vector, handler);
    sr = sh2_get_sr() & ~0xF0UL;
    sh2_set_sr((mask << 4) | sr);
    if (DMA_COUNT) {
        DMA_CpuCopyChannel1(DMA_READ->dst, DMA_READ->src, DMA_READ->words);
        if (++DMA_READ >= g_dma_queue + 320)
            DMA_READ = g_dma_queue;
        DMA_COUNT--;
    } else {
        *done = 2;
    }
}
