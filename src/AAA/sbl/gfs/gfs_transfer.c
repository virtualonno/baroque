#include "gfs_ops.h"
#include "saturn/gfs.h"

const GfsCopyOps g_gfs_copy_ops[4] = {
    { GFS_ScuAvailable, GFS_ScuCopy, GFS_ScuBusy },
    { GFS_Dma0Available, GFS_Dma0Copy, GFS_Dma0Busy },
    { GFS_Dma1Available, GFS_Dma1Copy, GFS_Dma1Busy },
    { GFS_SoftwareAvailable, GFS_SoftwareCopy, GFS_SoftwareBusy }
};

Sint32 GFS_SetTransferMode(GfsTransfer *transfer, Sint32 mode);
void GFS_SetTransferUnit(GfsTransfer *transfer, Sint32 bytes);

GfsTransfer *GFS_InitTransfer(GfsTransfer *transfer)
{
    transfer->buffer = NULL;
    transfer->capacity = 0;
    transfer->offset = 0;
    transfer->source = NULL;
    transfer->destination = NULL;
    transfer->max_sectors = 1;
    transfer->requested = 0;
    transfer->completed = 0;
    transfer->source_offset = 0;
    GFS_SetTransferUnit(transfer, 1);
    transfer->state = GFS_TRANSFER_STAGE_IDLE;
    GFS_SetTransferMode(transfer, GFS_TRANSFER_MODE_SOFTWARE);
    return transfer;
}

Sint32 GFS_SetTransferMode(GfsTransfer *transfer, Sint32 mode)
{
    Sint32 previous;

    transfer->user_data = NULL;
    transfer->callback = NULL;
    previous = transfer->mode;
    transfer->mode = mode;
    return previous;
}

void GFS_SetTransferUnit(GfsTransfer *transfer, Sint32 bytes)
{
    transfer->unit_size = bytes;
}

void GFS_RequestTransfer(GfsTransfer *transfer, Sint32 sectors)
{
    transfer->requested = sectors;
    transfer->completed = 0;
    if (transfer->state == GFS_TRANSFER_DONE) {
        transfer->state = GFS_TRANSFER_STAGE_IDLE;
        if (transfer->mode == GFS_TRANSFER_MODE_SCU ||
            transfer->mode == GFS_TRANSFER_MODE_DMA0 ||
            transfer->mode == GFS_TRANSFER_MODE_DMA1) {
            transfer->offset = ((transfer->offset + 3) >> 2) << 2;
        }
    }
}

Sint32 GFS_RequestedSectors(const GfsTransfer *transfer)
{
    return transfer->requested;
}

Sint32 GFS_CompletedSectors(const GfsTransfer *transfer)
{
    return transfer->completed;
}

Sint32 GFS_SetMaxSectors(GfsTransfer *transfer, Sint32 sectors)
{
    Sint32 previous = transfer->max_sectors;

    transfer->max_sectors = sectors;
    return previous;
}

void GFS_EnableTransfer(GfsTransfer *transfer)
{
    transfer->enabled = TRUE;
}

void GFS_DisableTransfer(GfsTransfer *transfer)
{
    transfer->enabled = FALSE;
}
