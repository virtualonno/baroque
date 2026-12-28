#if !defined(AAA_DMA_COPY_H)
#define AAA_DMA_COPY_H

#include "saturn/dma.h"
#include "saturn/sh2.h"
#include "saturn/int.h"
#include "saturn/csh.h"

/* BCR1 bit 15 identifies the slave SH-2. The CPUs use separate cache lines
 * for their two DMA completion flags. */
#define IS_SLAVE SH2_IS_SLAVE

extern Uint32 g_dma_slave_size1;
extern Uint32 g_dma_master_size1;
extern Uint8 *g_dma_master_dst1;
extern Uint8 *g_dma_slave_dst1;
extern Uint8 *g_dma_slave_dst0;
extern Uint32 g_dma_master_size0;
extern Uint32 g_dma_slave_size0;
extern Uint8 *g_dma_master_dst0;

#define SLAVE_DONE_CH0  g_dma_slave_done[0]
#define SLAVE_DONE_CH1  g_dma_slave_done[1]
#define MASTER_DONE_CH0 g_dma_master_done[0]
#define MASTER_DONE_CH1 g_dma_master_done[1]
#define SLAVE_DST       g_dma_slave_dst0
#define SLAVE_SIZE      g_dma_slave_size0
#define MASTER_DST      g_dma_master_dst0
#define MASTER_SIZE     g_dma_master_size0

#define SLAVE_SIZE1     g_dma_slave_size1
#define MASTER_SIZE1    g_dma_master_size1
#define MASTER_DST1     g_dma_master_dst1
#define SLAVE_DST1      g_dma_slave_dst1

void DMA_InstallCpuHandler(Uint32 vector, IntHandler handler, Uint32 ch);
void DMA_CpuInterrupt0(void);
void DMA_CpuInterrupt1(void);

#define DMA_CPU_START_COPY_CH0(dst, src, count, unit_size, elem_bytes) do { \
    DmaCpuComPrm com;                                                       \
    DmaCpuPrm prm;                                                          \
                                                                            \
    DMA_CpuStop(DMA_CPU_CH0);                                               \
    com.pr = 8;  /* DMAOR.PR: round-robin priority */                       \
    com.dme = DMA_CPU_ENA;                                                  \
    com.msk = DMA_CPU_M_COM_ALL;                                            \
    DMA_CpuSetComPrm(&com);                                                 \
                                                                            \
    prm.sar = (Uint32)(src);                                                \
    prm.dar = (Uint32)(dst);                                                \
    prm.tcr = (count);                                                      \
    prm.dm = DMA_CPU_AM_ADD;                                                \
    prm.sm = DMA_CPU_AM_ADD;                                                \
    prm.ts = (unit_size);                                                   \
    prm.ar = DMA_CPU_AUTO;                                                  \
    prm.ie = DMA_CPU_INT_ENA;                                               \
    prm.msk = DMA_CPU_M_SAR | DMA_CPU_M_DAR | DMA_CPU_M_TCR |               \
              DMA_CPU_M_DM | DMA_CPU_M_SM | DMA_CPU_M_TS |                  \
              DMA_CPU_M_AR | DMA_CPU_M_IE | DMA_CPU_M_TE;                   \
    DMA_CpuSetPrm(&prm, DMA_CPU_CH0);                                       \
    DMA_InstallCpuHandler(0x6D, DMA_CpuInterrupt0, DMA_CPU_CH0);            \
    if (IS_SLAVE) {                                                         \
        SLAVE_DONE_CH0 = 0;                                                 \
        SLAVE_DST = (dst);                                                  \
        SLAVE_SIZE = (count) * (elem_bytes);                                \
    } else {                                                                \
        MASTER_DONE_CH0 = 0;                                                \
        MASTER_DST = (dst);                                                 \
        MASTER_SIZE = (count) * (elem_bytes);                               \
    }                                                                       \
    DMA_CpuStart(DMA_CPU_CH0);                                              \
} while (0)

#endif
