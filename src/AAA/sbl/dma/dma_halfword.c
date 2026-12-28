#include "dma_copy.h"

void DMA_CpuCopyHalfwords(void *dst, const void *src, Uint32 count)
{
    DMA_CPU_START_COPY_CH0(dst, src, count, DMA_CPU_2, 2);
}

void DMA_CopyHalfwords(volatile Uint16 *dst, const Uint16 *src, Uint32 words)
{
    while (words--) {
        *dst++ = *src++;
    }
}

__asm__(".balignw 4, 0");
