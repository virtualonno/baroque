#include "dma_copy.h"

/* Channel 0 completion is polled through the uncached address alias. */
Uint32 DMA_CpuAllResult(void)
{
    DmaDoneFlag *done;
    Uint8 *dst;
    Uint32 size, mask;

    if (SH2_BCR1_SWORD & 0x8000) {
        done = g_dma_slave_done;
        mask = 0x20000000UL;
        done = (DmaDoneFlag *)((Uint32)done | mask);
    } else {
        done = g_dma_master_done;
        mask = 0x20000000UL;
        done = (DmaDoneFlag *)((Uint32)done | mask);
    }
    if (!*done)
        return DMA_CPU_BUSY;
    if (SH2_BCR1_SWORD & 0x8000) {
        size = SLAVE_SIZE;
        dst = SLAVE_DST;
    } else {
        size = MASTER_SIZE;
        dst = MASTER_DST;
    }
    CSH_Purge(dst, size);
    return DMA_CPU_END;
}
