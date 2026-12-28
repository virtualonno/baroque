#include "saturn/gfs.h"

Uint32 GFS_TransferOffset(const GfsTransfer *transfer)
{
    return transfer->offset;
}

Sint32 GFS_RemainingBytes(const GfsTransfer *transfer)
{
    return transfer->capacity * transfer->unit_size - transfer->offset;
}

GfsBlock *GFS_GetDestination(GfsTransfer *transfer, Sint32 bytes)
{
    GfsBlock *block = &g_gfs_work->destination;

    if (block->in_use) {
        return NULL;
    } else {
        block->data = transfer->buffer + transfer->offset;
        block->step = 1;
        block->bytes = bytes;
        block->in_use = TRUE;
        return block;
    }
}

void GFS_ReleaseTransferBlock(GfsTransfer *transfer, GfsBlock *block)
{
    if (transfer->mode != GFS_TRANSFER_MODE_USER)
        transfer->offset += block->bytes;
    block->in_use = FALSE;
}

void GFS_GetTransferBuffer(const GfsTransfer *transfer, Uint8 **buffer,
                           Sint32 *capacity, Sint32 *unit)
{
    *buffer = transfer->buffer;
    *capacity = transfer->capacity;
    *unit = transfer->unit_size;
}

void GFS_SetTransferBuffer(GfsTransfer *transfer, Uint8 *buffer, Sint32 capacity, Sint32 unit)
{
    transfer->buffer = buffer;
    transfer->capacity = capacity;
    transfer->unit_size = unit;
    transfer->offset = 0;
}

void GFS_SetCopyCallback(GfsFile *file, GfsTransferCallback callback, GfsFile *data)
{
    GfsTransfer *transfer = &file->transfer;

    transfer->user_data = data;
    transfer->callback = callback;
    transfer->mode = GFS_TRANSFER_MODE_USER;
}

__asm__(".balignw 4, 0");
