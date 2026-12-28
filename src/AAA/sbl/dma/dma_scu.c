#include "saturn/csh.h"
#include "saturn/dma.h"
#include "saturn/hw.h"
#include "saturn/int.h"

Uint8 *g_dma_scu_dst __attribute__((section(".cbss"))) = 0;
Uint32 g_dma_scu_bytes __attribute__((section(".cbss"))) = 0;
Uint8 g_dma_scu_used __attribute__((section(".cbss"))) = 0;
Uint8 g_dma_scu_ready __attribute__((section(".cbss"))) = 0;
DmaVectors g_dma_scu_saved_vectors __attribute__((section(".cbss"))) = { 0 };
DmaVectors g_dma_cpu_saved_vectors __attribute__((section(".b0"))) = { 0 };
Uint8 g_dma_scu_status[4] __attribute__((section(".b0"))) = { 0 };

#define DMA_SCU_READY  g_dma_scu_ready
#define DMA_SCU_STATUS g_dma_scu_status

#define SCU_SAVED (&g_dma_scu_saved_vectors)
#define CPU_SAVED (&g_dma_cpu_saved_vectors)

static __inline__ IntHandler saved_vector(const DmaVectors *table, Uint32 level)
{
    return level == 0 ? table->named.end0 : level == 1 ? table->named.end1 : table->named.end2;
}

static __inline__ void restore_dma_vectors(Uint32 level, Uint32 vector)
{
    Uint32 mask = (sh2_get_sr() & 0xF0UL) >> 4;

    sh2_set_imask(15);
    DMA_SCU_STATUS[level] = 0;
    INT_SetScuVector(vector, saved_vector(SCU_SAVED, level));
    INT_SET_CPU_VECTOR(vector, saved_vector(CPU_SAVED, level));
    DMA_SCU_STATUS[level] = 0;
    sh2_restore_imask(mask);
}

#define DMA_LEVEL_REG(offset, level) \
    (*(volatile Uint32 *)(SCU_REG_BASE + (offset) + sizeof(ScuDmaChRegs) * (level)))

#define DMA_SCU_DST    g_dma_scu_dst
#define DMA_SCU_BYTES  g_dma_scu_bytes
#define DMA_SCU_USED   g_dma_scu_used

/* This fallback is an out-of-line call, not the compiler builtin. */
extern void dma_memcpy(void *dst, const void *src, Uint32 bytes) __asm__("_memcpy");
void DMA_ScuSetPrm(const DmaScuPrm *prm, Uint32 level);
void DMA_ScuStart(Uint32 level);
void DMA_ReadScuStatus(Uint32 *status, Uint32 level);
void DMA_ScuEnd0(void);
void DMA_ScuEnd1(void);
void DMA_ScuEnd2(void);

void DMA_ScuInit(void)
{
    Uint32 level = (sh2_get_sr() & 0xF0UL) >> 4;

    sh2_set_imask(15);
    INT_CHANGE_SCU_MASK(~SCU_INT_DMA0_END, 0);
    DMA_SCU_READY = 0;
    sh2_restore_imask(level);
}

/* The SCU cannot transfer to or from low work RAM. Test both aliases. */
void DMA_ScuCopy(void *dst, const void *src, Uint32 bytes)
{
    DmaScuPrm prm;
    Uint32 sr;
    Uint32 mask = (sh2_get_sr() & 0xF0UL) >> 4;

    sh2_set_imask(15);
    if ((dst >= SATURN_LWRAM_UNCACHED_START_PTR && dst < SATURN_LWRAM_UNCACHED_END_PTR) ||
        (dst >= SATURN_LWRAM_START_PTR && dst < SATURN_LWRAM_END_PTR) ||
        (src >= SATURN_LWRAM_UNCACHED_START_PTR && src < SATURN_LWRAM_UNCACHED_END_PTR) ||
        (src >= SATURN_LWRAM_START_PTR && src < SATURN_LWRAM_END_PTR)) {
        DMA_SCU_USED = 0;
        dma_memcpy(dst, src, bytes);
    } else {
        DMA_SCU_USED = 1;
        DMA_SCU_DST = dst;
        DMA_SCU_BYTES = bytes;
        prm.read_addr = (Uint32)src;
        prm.write_addr = (Uint32)dst;
        prm.bytes = bytes;
        prm.read_add = 0x100;
        if (((Uint32)dst >= SATURN_SCU_BUS_UNCACHED_START && (Uint32)dst < SATURN_SCU_BUS_UNCACHED_END) ||
            ((Uint32)dst >= SATURN_SCU_BUS_CACHED_START && (Uint32)dst < SATURN_SCU_BUS_CACHED_END)) {
            prm.write_add = 1;
        } else {
            prm.write_add = 2;
        }
        prm.mode = 0;
        prm.read_update = 0;
        prm.write_update = 0;
        prm.start_factor = 7;
        prm.mask = 3;
        DMA_ScuSetPrm(&prm, 0);
        DMA_ScuStart(0);
    }
    DMA_SCU_READY = 1;
    sr = sh2_get_sr();
    sr &= ~0xF0UL;
    sr |= mask << 4;
    sh2_set_sr(sr);
}

Uint32 DMA_ScuCopyResult(void)
{
    Uint32 status, sr, mask, keep;

    mask = (sh2_get_sr() & 0xF0UL) >> 4;
    sr = sh2_get_sr();
    keep = ~0xF0UL;
    sh2_set_sr((sr & ~0xF0UL) | 0xF0UL);
    if (DMA_SCU_READY == 1 && DMA_SCU_USED) {
        DMA_ReadScuStatus(&status, 0);
        if (status == 1) {
            sr = sh2_get_sr() & keep;
            sh2_set_sr((mask << 4) | sr);
            return DMA_CPU_BUSY;
        }
        CSH_Purge(DMA_SCU_DST, DMA_SCU_BYTES);
    }
    sr = sh2_get_sr() & keep;
    sh2_set_sr((mask << 4) | sr);
    return DMA_CPU_END;
}

void DMA_ScuSetPrm(const DmaScuPrm *prm, Uint32 level)
{
    if (prm->mask & 1) {
        DMA_LEVEL_REG(0x00, level) = prm->read_addr;
    }
    if (prm->mask & 2) {
        DMA_LEVEL_REG(0x04, level) = prm->write_addr;
    }
    DMA_LEVEL_REG(0x08, level) = prm->bytes;
    DMA_LEVEL_REG(0x0C, level) = prm->read_add | prm->write_add;
    DMA_LEVEL_REG(0x14, level) = prm->mode | (prm->read_update << 16) |
                               (prm->write_update << 8) | prm->start_factor;
}

void DMA_ScuStart(Uint32 level)
{
    Uint32 vector;
    IntHandler handler;
    Uint32 sr;
    Uint32 mask = (sh2_get_sr() & 0xF0UL) >> 4;

    sh2_set_imask(15);
    /* Internal callers pass SCU DMA levels 0..2; the saved tables have three entries. */
    switch (level) {
    case 0:
        vector = 0x4B;
        handler = DMA_ScuEnd0;
        break;
    case 1:
        vector = 0x4A;
        handler = DMA_ScuEnd1;
        break;
    case 2:
        vector = 0x49;
        handler = DMA_ScuEnd2;
        break;
    }
    ((IntHandlerSlot *)SCU_SAVED)[level].handler = INT_GetScuVector(vector);
    ((IntHandlerSlot *)CPU_SAVED)[level].handler = INT_GET_CPU_VECTOR(vector);
    DMA_SCU_STATUS[level] = 1;
    INT_SetScuVector(vector, handler);
    INT_SET_CPU_VECTOR(vector, NULL);
    DMA_LEVEL_REG(0x10, level) = 0x101;
    sr = sh2_get_sr();
    sr &= ~0xF0UL;
    sr |= mask << 4;
    sh2_set_sr(sr);
}

void DMA_ReadScuStatus(Uint32 *status, Uint32 level)
{
    Uint32 mask = (sh2_get_sr() & 0xF0UL) >> 4;

    sh2_set_imask(15);
    *status = g_dma_scu_status[level];
    sh2_restore_imask(mask);
}

void DMA_ScuEnd0(void)
{
    restore_dma_vectors(0, 0x4B);
}

void DMA_ScuEnd1(void)
{
    restore_dma_vectors(1, 0x4A);
}

void DMA_ScuEnd2(void)
{
    restore_dma_vectors(2, 0x49);
}
