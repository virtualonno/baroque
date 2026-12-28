#if !defined(SATURN_DMA_H)
#define SATURN_DMA_H

#include "saturn/sh2.h"
#include "saturn/scu.h"
#include "saturn/int.h"

typedef volatile Uint8 DmaDoneFlag;

/* Saved SCU/CPU interrupt vectors restored on SCU DMA completion. */
typedef union DmaVectors {
    struct {
        IntHandler end0, end1, end2;
    } named;
    IntHandler vector[3];
} DmaVectors;

extern Uint8 *g_dma_scu_dst;
extern Uint32 g_dma_scu_bytes;
extern Uint8 g_dma_scu_used;
extern Uint8 g_dma_scu_ready;
extern DmaVectors g_dma_scu_saved_vectors;
extern DmaVectors g_dma_cpu_saved_vectors;
extern Uint8 g_dma_scu_status[];
extern volatile Uint8 g_dma_slave_done[2], g_dma_master_done[2];

typedef struct DmaScuPrm {
    Uint32 read_addr;
    Uint32 write_addr;
    Uint32 bytes;
    Uint32 read_add;
    Uint32 write_add;
    Uint32 mode;
    Uint32 read_update;
    Uint32 write_update;
    Uint32 start_factor;
    Uint32 mask;
} DmaScuPrm;

void DMA_ScuSetPrm(const DmaScuPrm *prm, Uint32 level);
void DMA_ScuEnd0(void);
void DMA_ScuEnd1(void);
void DMA_ScuEnd2(void);
void DMA_ScuInit(void);
void DMA_ScuStart(Uint32 level);
void DMA_ScuCopy(void *dst, const void *src, Uint32 bytes);
Uint32 DMA_ScuCopyResult(void);
void DMA_ReadScuStatus(Uint32 *status, Uint32 level);
void DMA_CpuSetComPrm(const DmaCpuComPrm *prm);
void DMA_CpuSetPrm(const DmaCpuPrm *prm, Uint32 ch);
void DMA_CpuStart(Uint32 ch);
void DMA_CpuStop(Uint32 ch);
void DMA_CpuStopAll(void);
void DMA_CpuGetComStatus(DmaCpuComStatus *status);
Uint32 DMA_CpuGetStatus(Uint32 ch);
Uint32 DMA_CpuTransferEnd(Uint32 ch);
Uint32 DMA_CpuResult1(void);
void DMA_CpuAllCopy4(void *dst, const void *src, Uint32 count);
void DMA_CpuCopyChannel1(void *dst, const void *src, Uint32 count);
void DMA_CpuCopyHalfwords(void *dst, const void *src, Uint32 count);
Uint32 DMA_CpuAllResult(void);
void DMA_CopyHalfwords(volatile Uint16 *dst, const Uint16 *src, Uint32 words);
void scl_copy_longwords(Uint32 *dst, const Uint32 *src, Uint32 count);

#endif
