#include "dma_copy.h"

void DMA_CpuCopyChannel1(void *dst, const void *src, Uint32 count)
{
    DmaCpuComPrm com;
    DmaCpuPrm prm;

    DMA_CpuStop(DMA_CPU_CH1);
    com.pr = 8;  /* DMAOR.PR: round-robin priority */
    com.dme = DMA_CPU_ENA;
    com.msk = DMA_CPU_M_COM_ALL;
    DMA_CpuSetComPrm(&com);

    prm.sar = (Uint32)src;
    prm.dar = (Uint32)dst;
    prm.tcr = count;
    prm.dm = DMA_CPU_AM_ADD;
    prm.sm = DMA_CPU_AM_ADD;
    prm.ts = DMA_CPU_4;
    prm.ar = DMA_CPU_AUTO;
    prm.ie = DMA_CPU_INT_ENA;
    prm.msk = DMA_CPU_M_SAR | DMA_CPU_M_DAR | DMA_CPU_M_TCR |
              DMA_CPU_M_DM | DMA_CPU_M_SM | DMA_CPU_M_TS |
              DMA_CPU_M_AR | DMA_CPU_M_IE | DMA_CPU_M_TE;
    DMA_CpuSetPrm(&prm, DMA_CPU_CH1);
    DMA_InstallCpuHandler(0x6C, DMA_CpuInterrupt1, DMA_CPU_CH1);
    if (IS_SLAVE) {
        SLAVE_DONE_CH1 = 0;
        SLAVE_DST1 = dst;
        SLAVE_SIZE1 = count * 4;
    } else {
        MASTER_DONE_CH1 = 0;
        MASTER_DST1 = dst;
        MASTER_SIZE1 = count * 4;
    }
    DMA_CpuStart(DMA_CPU_CH1);
}

Uint32 DMA_CpuResult1(void)
{
    void *dst;
    Uint32 size;

    if (!(IS_SLAVE ? SLAVE_DONE_CH1 : MASTER_DONE_CH1)) {
        return DMA_CPU_BUSY;
    }
    if (IS_SLAVE) {
        size = SLAVE_SIZE1;
        dst = SLAVE_DST1;
    } else {
        size = MASTER_SIZE1;
        dst = MASTER_DST1;
    }
    CSH_Purge(dst, size);
    return DMA_CPU_END;
}

void INT_InitScu(void)
{
    MASTER_DONE_CH0 = MASTER_DONE_CH1 = SLAVE_DONE_CH0 = SLAVE_DONE_CH1 = 2;
}
