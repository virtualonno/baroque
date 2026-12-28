#include "dma_copy.h"

void DMA_CpuAllCopy4(void *dst, const void *src, Uint32 count)
{
    DMA_CPU_START_COPY_CH0(dst, src, count, DMA_CPU_4, 4);
}

void scl_copy_longwords(Uint32 *dst, const Uint32 *src, Uint32 count)
{
    while (count--) {
        *dst++ = *src++;
    }
}

__asm__(".balignw 4, 0");
