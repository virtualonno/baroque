#include "saturn/dma.h"

/* DMAC channel registers are spaced 16 bytes apart. */
#define DMA_SAR(ch)  SH2_DMAC_SAR(ch)
#define DMA_DAR(ch)  SH2_DMAC_DAR(ch)
#define DMA_TCR(ch)  SH2_DMAC_TCR(ch)
#define DMA_CHCR(ch) SH2_DMAC_CHCR(ch)
#define DMA_DMAOR    SH2_DMAC_DMAOR
#define DMA_DRCR     SH2_DMAC_DRCR

void DMA_CpuSetComPrm(const DmaCpuComPrm *prm)
{
    Uint32 control = DMA_DMAOR;

    if (prm->msk & DMA_CPU_M_PR) {
        control = (control & ~8UL) | prm->pr;
    }
    if (prm->msk & DMA_CPU_M_DME) {
        control = (control & ~1UL) | prm->dme;
    }
    if (prm->msk & DMA_CPU_M_AE) {
        control &= ~DMA_CPU_ADR_ERR;
    }
    if (prm->msk & DMA_CPU_M_NMIF) {
        control &= ~2UL;
    }
    DMA_DMAOR = control;
}

void DMA_CpuSetPrm(const DmaCpuPrm *prm, Uint32 ch)
{
    Uint32 control;

    if (prm->msk & DMA_CPU_M_SAR) {
        DMA_SAR(ch) = prm->sar;
    }
    if (prm->msk & DMA_CPU_M_DAR) {
        DMA_DAR(ch) = prm->dar;
    }
    if (prm->msk & DMA_CPU_M_TCR) {
        DMA_TCR(ch) = prm->tcr;
    }
    control = DMA_CHCR(ch);
    if (prm->msk & DMA_CPU_M_DM) {
        control = (control & ~0xC000UL) | (prm->dm << 14);
    }
    if (prm->msk & DMA_CPU_M_SM) {
        control = (control & ~0x3000UL) | (prm->sm << 12);
    }
    if (prm->msk & DMA_CPU_M_TS) {
        control = (control & ~0xC00UL) | prm->ts;
    }
    if (prm->msk & DMA_CPU_M_AR) {
        control = (control & ~0x200UL) | prm->ar;
    }
    control &= ~0x10UL;
    control &= ~0x08UL;
    if (prm->msk & DMA_CPU_M_IE) {
        control = (control & ~4UL) | prm->ie;
    }
    if (prm->msk & DMA_CPU_M_TE) {
        control &= ~2UL;
    }
    DMA_CHCR(ch) = control;
    if (prm->msk & DMA_CPU_M_DRCR) {
        if (prm->drcr == 1 || prm->drcr == 2) {
            DMA_DRCR[ch] = prm->drcr;
        }
    }
}

void DMA_CpuStart(Uint32 ch)
{
    DMA_CHCR(ch) |= 1;
}

void DMA_CpuStop(Uint32 ch)
{
    Uint32 control = DMA_CHCR(ch);

    control &= ~1UL;
    DMA_CHCR(ch) = control;
}

void DMA_CpuStopAll(void)
{
    Uint32 control = DMA_DMAOR;

    control &= ~1UL;
    DMA_DMAOR = control;
}

void DMA_CpuGetComStatus(DmaCpuComStatus *status)
{
    Uint32 control = DMA_DMAOR;

    status->ae = control & DMA_CPU_ADR_ERR;
    status->nmif = control & 2;
}

Uint32 DMA_CpuTransferEnd(Uint32 ch)
{
    return DMA_CHCR(ch) & 2;
}

__asm__(".balignw 4, 0");
