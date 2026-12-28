#include "saturn/spr.h"
#include "saturn/int.h"
#include "saturn/dma.h"

void SPR_2EnableDma(void)
{
    Uint32 mask = (sh2_get_sr() & 0xF0UL) >> 4;

    sh2_set_imask(15);
    INT_CHANGE_SCU_MASK(~SCU_INT_DMA1_END, 0);
    sh2_restore_imask(mask);
}

void SPR_2StartDma(const SprDmaEntry *descriptors)
{
    DmaScuPrm prm;
    Uint32 mask = (sh2_get_sr() & 0xF0UL) >> 4;

    sh2_set_imask(15);
    /* In indirect mode the descriptor list supplies the addresses and
     * byte counts. Only program the write-address slot with its base. */
    prm.write_addr = (Uint32)descriptors;
    prm.read_add = 0x100;
    prm.write_add = 1;
    prm.mode = 0x01000000UL;
    prm.read_update = 0;
    prm.write_update = 0;
    prm.start_factor = 7;
    prm.mask = 2;
    DMA_ScuSetPrm(&prm, 0);
    DMA_ScuStart(0);
    sh2_restore_imask(mask);
}

Uint32 SPR_2DmaResult(void)
{
    Uint32 status;
    Uint32 mask = (sh2_get_sr() & 0xF0UL) >> 4;

    sh2_set_imask(15);
    DMA_ReadScuStatus(&status, 0);
    if (status == 1) {
        sh2_restore_imask(mask);
        return DMA_CPU_BUSY;
    }
    sh2_restore_imask(mask);
    return DMA_CPU_END;
}
