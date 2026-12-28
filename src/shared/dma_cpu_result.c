#include "saturn/types.h"
#include "saturn/sh2.h"
#include "baroque/sys.h"

Uint32 DMA_CpuResult(void)
{
    DmaCpuComStatus com_status;

    DMA_CpuGetComStatus(&com_status);
    if (com_status.ae == DMA_CPU_ADR_ERR) {
        return DMA_CPU_FAIL;
    }
    if (DMA_CpuGetStatus(DMA_CPU_CH0) == 0) {
        return DMA_CPU_BUSY;
    }
    CSH_Purge(g_dma_cpu_last_dst, g_dma_cpu_last_size);
    return DMA_CPU_END;
}
