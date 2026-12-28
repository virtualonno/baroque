#include "saturn/types.h"
#include "saturn/sh2.h"
#include "baroque/sys.h"

void DMA_CpuMemCopy4(void *dst, const void *src, Uint32 count)
{
    DmaCpuComPrm com_prm;
    DmaCpuPrm prm;

    DMA_CpuStop(DMA_CPU_CH0);

    com_prm.pr = DMA_CPU_FIX;
    com_prm.dme = DMA_CPU_ENA;
    com_prm.msk = DMA_CPU_M_COM_ALL;
    DMA_CpuSetComPrm(&com_prm);

    prm.sar = (Uint32)src;
    prm.dar = (Uint32)dst;
    prm.tcr = count;
    prm.dm = DMA_CPU_AM_ADD;
    prm.sm = DMA_CPU_AM_ADD;
    prm.ts = DMA_CPU_4;
    prm.ar = DMA_CPU_AUTO;
    prm.ie = DMA_CPU_INT_DIS;
    prm.msk = DMA_CPU_M_SAR | DMA_CPU_M_DAR | DMA_CPU_M_TCR |
              DMA_CPU_M_DM  | DMA_CPU_M_SM  | DMA_CPU_M_TS  |
              DMA_CPU_M_AR  | DMA_CPU_M_IE  | DMA_CPU_M_TE;
    DMA_CpuSetPrm(&prm, DMA_CPU_CH0);

    DMA_CpuStart(DMA_CPU_CH0);

    g_dma_cpu_last_dst = dst;
    g_dma_cpu_last_size = count * 4;
}
