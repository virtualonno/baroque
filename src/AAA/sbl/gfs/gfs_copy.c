#include "gfs_ops.h"
#include "saturn/gfs.h"
#include "saturn/dma.h"
#include "saturn/csh.h"

GfsDmaTail g_gfs_dma_tail __attribute__((section(".cbss"))) = { 0 };

Bool GFS_ScuAvailable(void)
{
    return TRUE;
}

void GFS_ScuCopy(Uint32 *dst, Sint32 dst_step, const Uint32 *src, Sint32 src_step, Uint32 bytes)
{
    DmaScuPrm prm;
    Uint32 address;

    if (dst != NULL) {
        prm.read_addr = (Uint32)src;
        prm.write_addr = (Uint32)dst;
        prm.bytes = bytes;
        if (src_step == 0) {
            prm.read_add = 0;
        } else {
            prm.read_add = 0x100;
        }
        if (dst_step == 0) {
            prm.write_add = 0;
        } else {
            address = (Uint32)dst & 0x0FFFFFFFUL;
            if (address >= 0x05A00000UL && address < 0x05FE0000UL) {
                prm.write_add = 1;
            } else {
                prm.write_add = 2;
            }
        }
        prm.mode = 0;
        prm.read_update = 0;
        prm.write_update = 0;
        prm.start_factor = 7;
        prm.mask = 3;
        g_gfs_exec_busy = GFS_EXEC_BUSY;
        DMA_ScuSetPrm(&prm, 0);
        DMA_ScuStart(0);
        CSH_Purge(dst, bytes);
    }
}

Bool GFS_ScuBusy(void)
{
    Uint32 status;

    DMA_ReadScuStatus(&status, 0);
    if (status != 1) {
        g_gfs_exec_busy = GFS_EXEC_IDLE;
        return FALSE;
    }
    return TRUE;
}

Bool GFS_DmacAvailable(Uint32 ch)
{
    return TRUE;
}

void GFS_DmacCopy(Uint32 ch, Uint32 *dst, Sint32 dst_step, const Uint32 *src,
                  Sint32 src_step, Uint32 bytes)
{
    DmaCpuComPrm com;
    DmaCpuPrm prm;
    Sint32 words = bytes >> 2;

    if (words > 0) {
        DMA_CpuStop(ch);
        com.pr = DMA_CPU_FIX;
        com.dme = DMA_CPU_ENA;
        com.msk = DMA_CPU_M_COM_ALL;
        DMA_CpuSetComPrm(&com);
        prm.sar = (Uint32)src;
        prm.dar = (Uint32)dst;
        prm.tcr = words;
        if (dst_step > 0) {
            prm.dm = DMA_CPU_AM_ADD;
        } else if (dst_step < 0) {
            prm.dm = DMA_CPU_AM_SUB;
        } else {
            prm.dm = DMA_CPU_AM_NOM;
        }
        if (src_step > 0) {
            prm.sm = DMA_CPU_AM_ADD;
        } else if (src_step < 0) {
            prm.sm = DMA_CPU_AM_SUB;
        } else {
            prm.sm = DMA_CPU_AM_NOM;
        }
        prm.ts = DMA_CPU_4;
        prm.ar = DMA_CPU_AUTO;
        prm.ie = DMA_CPU_INT_DIS;
        prm.msk = DMA_CPU_M_SAR | DMA_CPU_M_DAR | DMA_CPU_M_TCR |
                  DMA_CPU_M_DM | DMA_CPU_M_SM | DMA_CPU_M_TS |
                  DMA_CPU_M_AR | DMA_CPU_M_IE | DMA_CPU_M_TE;
        DMA_CpuSetPrm(&prm, ch);
        DMA_CpuStart(ch);
        CSH_Purge(dst, bytes);
    }
    g_gfs_dma_tail.bytes = bytes & 3;
    g_gfs_dma_tail.dst = dst + words * dst_step;
    g_gfs_dma_tail.src = src + words * src_step;
}

Bool GFS_DmacBusy(Uint32 ch)
{
    if (!DMA_CpuTransferEnd(ch)) {
        return TRUE;
    }
    GFS_CopyTail(g_gfs_dma_tail.bytes, g_gfs_dma_tail.dst, g_gfs_dma_tail.src);
    return FALSE;
}

Bool GFS_Dma0Available(void)
{
    return GFS_DmacAvailable(DMA_CPU_CH0);
}

void GFS_Dma0Copy(Uint32 *dst, Sint32 dst_step, const Uint32 *src, Sint32 src_step, Uint32 bytes)
{
    GFS_DmacCopy(DMA_CPU_CH0, dst, dst_step, src, src_step, bytes);
}

Bool GFS_Dma0Busy(void)
{
    return GFS_DmacBusy(DMA_CPU_CH0);
}

Bool GFS_Dma1Available(void)
{
    return GFS_DmacAvailable(DMA_CPU_CH1);
}

void GFS_Dma1Copy(Uint32 *dst, Sint32 dst_step, const Uint32 *src, Sint32 src_step, Uint32 bytes)
{
    GFS_DmacCopy(DMA_CPU_CH1, dst, dst_step, src, src_step, bytes);
}

Bool GFS_Dma1Busy(void)
{
    return GFS_DmacBusy(DMA_CPU_CH1);
}

Bool GFS_SoftwareAvailable(void)
{
    return TRUE;
}

void GFS_SoftwareCopy(Uint32 *dst, Sint32 dst_step, const Uint32 *src, Sint32 src_step, Uint32 bytes)
{
    Sint32 words;
    Sint32 i;

    if (dst != NULL) {
        words = bytes >> 2;
        for (i = 0; i < words; i++) {
            *dst = *src;
            dst += dst_step;
            src += src_step;
        }
        GFS_CopyTail(bytes & 3, dst, src);
    }
}

Bool GFS_SoftwareBusy(void)
{
    return FALSE;
}

/* The SCU cannot write to low work RAM or the CD / sound bus through
 * this path. Use the CPU copy routine for those destinations. */
#define GFS_CPU_DEST(a) (((a) >= 0x00200000 && (a) < 0x00300000) || \
                         ((a) >= 0x02000000 && (a) < 0x05900000))

Bool GFS_CopyAvailable(GfsTransfer *transfer)
{
    Sint32 mode = transfer->mode;
    Uint8 *dst = transfer->destination->data;

    if (mode != GFS_TRANSFER_MODE_NONE) {
        if (mode == GFS_TRANSFER_MODE_USER) {
            return TRUE;
        }
    } else {
        Uint32 address = (Uint32)dst & 0x0FFFFFFFUL;

        if (GFS_CPU_DEST(address)) {
            mode = GFS_TRANSFER_MODE_SOFTWARE;
        }
    }
    return g_gfs_copy_ops[mode].available();
}

Bool GFS_CopyBlock(GfsFile *file)
{
    GfsTransfer *transfer = &file->transfer;
    GfsBlock *src = transfer->source;
    GfsBlock *dst = transfer->destination;
    Sint32 sectors, bytes, mode, src_step, dst_step;
    Uint32 *out;
    const Uint32 *in;

    mode = transfer->mode;
    if (mode == GFS_TRANSFER_MODE_USER) {
        sectors = transfer->callback(transfer->user_data, src->sectors);
        if (sectors >= 0) {
            src->sectors = sectors;
            dst->sectors = sectors;
            bytes = sectors * transfer->unit_size;
            src->bytes = bytes;
            dst->bytes = bytes;
            transfer->source_offset = bytes;
        } else {
            src->bytes = sectors;
            return FALSE;
        }
    } else {
        if (!transfer->source_offset && !GFS_BeginBlock(src, &file->reader)) {
            return FALSE;
        }
        src_step = src->step;
        in = (const Uint32 *)((const Uint8 *)src->data + src_step * transfer->source_offset);
        dst_step = dst->step;
        out = (Uint32 *)dst->data;
        bytes = dst->bytes;
        mode = transfer->mode;
        if (mode == GFS_TRANSFER_MODE_NONE) {
            Uint32 address = (Uint32)out & 0x0FFFFFFFUL;

            if (GFS_CPU_DEST(address)) {
                mode = GFS_TRANSFER_MODE_SOFTWARE;
            }
        }
        g_gfs_copy_ops[mode].copy(out, dst_step, in, src_step, bytes);
        transfer->source_offset += bytes;
    }
    return TRUE;
}

Bool GFS_CopyBusy(GfsTransfer *transfer)
{
    Sint32 mode = transfer->mode;
    Uint8 *dst = transfer->destination->data;

    if (mode != GFS_TRANSFER_MODE_NONE) {
        if (mode == GFS_TRANSFER_MODE_USER) {
            return transfer->destination->sectors < 0;
        }
    } else {
        Uint32 address = (Uint32)dst & 0x0FFFFFFFUL;

        if (GFS_CPU_DEST(address)) {
            mode = GFS_TRANSFER_MODE_SOFTWARE;
        }
    }
    return g_gfs_copy_ops[mode].busy();
}

/* A fixed-address CD data port must be read once, even for a short tail. */
void GFS_CopyTail(Sint32 bytes, void *dest, const Uint32 *src)
{
    Uint32 word;
    Uint8 *dst = dest;
    Sint32 i;

    if (bytes > 0) {
        word = *src;
        for (i = 0; i < bytes; i++) {
            *dst++ = ((Uint8 *)&word)[i];
        }
    }
}
