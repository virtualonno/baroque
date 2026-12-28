#include "saturn/gfs.h"

void GFS_WaitTransferIdle(GfsFile *file, Sint32 sectors)
{
    GfsTransfer *transfer = &file->transfer;
    Sint32 status;

    g_gfs_work->transfer_timeout = 0;
    while (transfer->state != GFS_TRANSFER_STAGE_IDLE &&
           transfer->state != GFS_TRANSFER_DONE &&
           transfer->state != GFS_TRANSFER_STAGE_BLOCKED) {
        GFS_PollRequestedCopy(file, &status);
        if (++g_gfs_work->transfer_timeout > 0x600000) {
            break;
        }
    }
    if (transfer->source != NULL) {
        GFS_ReleaseBlock(file, transfer->source, sectors);
        transfer->completed += transfer->source->sectors;
        transfer->source = NULL;
    }
    if (transfer->destination != NULL) {
        GFS_ReleaseTransferBlock(transfer, transfer->destination);
        transfer->destination = NULL;
    }
    transfer->state = GFS_TRANSFER_DONE;
}

/* Hardware copy modes can take a second step on an active transfer. */
Sint32 GFS_PollTransferMode(GfsFile *file, Sint32 *status)
{
    GfsTransfer *transfer = &file->transfer;
    Sint32 limit, i, result = GFS_TRANSFER_DONE;

    switch (transfer->mode) {
    case GFS_TRANSFER_MODE_NONE:
    case GFS_TRANSFER_MODE_SCU:
    case GFS_TRANSFER_MODE_DMA0:
        limit = 1;
        if (transfer->state != GFS_TRANSFER_STAGE_IDLE) {
            limit = 2;
        }
        break;
    case GFS_TRANSFER_MODE_DMA1:
    case GFS_TRANSFER_MODE_USER:
    default:
        limit = 1;
        break;
    }
    for (i = 0; i < limit; i++) {
        result = GFS_PollRequestedCopy(file, status);
        if (result == GFS_TRANSFER_STAGE_BLOCKED) break;
        if (result != GFS_TRANSFER_STAGE_IDLE && result != GFS_TRANSFER_DONE) break;
    }
    return result;
}

/* Discard requested sectors without borrowing a destination block. */
Sint32 GFS_CheckTransferRequest(GfsFile *file)
{
    GfsTransfer *transfer = &file->transfer;

    if (transfer->requested <= 0) {
        return GFS_TRANSFER_DONE;
    }
    if (!transfer->enabled) {
        return transfer->state;
    }
    switch (transfer->state) {
    case GFS_TRANSFER_STAGE_IDLE:
        GFS_PrepareNextBlock(file);
        if (transfer->source == NULL) {
            break;
        }
        transfer->state = GFS_TRANSFER_STAGE_RELEASE;
        /* fall through */
    case GFS_TRANSFER_STAGE_RELEASE:
        GFS_ReleaseBlock(file, transfer->source, -1);
        transfer->completed += transfer->source->sectors;
        transfer->source = NULL;
        if (transfer->completed >= transfer->requested) {
            transfer->state = GFS_TRANSFER_DONE;
        } else {
            transfer->state = GFS_TRANSFER_STAGE_IDLE;
        }
        break;
    }
    return transfer->state;
}

/* Continue through ready stages in the same call. A blocked stage keeps
 * its state and its borrowed blocks until the next poll. */
Sint32 GFS_PollRequestedCopy(GfsFile *file, Sint32 *status)
{
    GfsTransfer *transfer = &file->transfer;
    Sint32 copied = 0;

    if (transfer->requested <= 0) {
        *status = copied;
        return GFS_TRANSFER_DONE;
    }
    if (transfer->enabled) {
        switch (transfer->state) {
        case GFS_TRANSFER_STAGE_IDLE:
            GFS_PrepareNextBlock(file);
            if (!transfer->source) break;
            transfer->state = GFS_TRANSFER_STAGE_SOURCE;
            /* fall through */
        case GFS_TRANSFER_STAGE_SOURCE:
            GFS_ComputeTransferBytes(transfer);
            if (!transfer->destination) break;
            transfer->state = GFS_TRANSFER_STAGE_DESTINATION;
            /* fall through */
        case GFS_TRANSFER_STAGE_DESTINATION:
            if (!GFS_CopyAvailable(transfer)) break;
            transfer->state = GFS_TRANSFER_STAGE_COPY;
            /* fall through */
        case GFS_TRANSFER_STAGE_COPY:
            if (!GFS_CopyBlock(file)) break;
            transfer->state = GFS_TRANSFER_STAGE_BUSY;
            /* fall through */
        case GFS_TRANSFER_STAGE_BUSY:
            if (GFS_CopyBusy(transfer) > 0) break;
            copied = 1;
            transfer->state = GFS_TRANSFER_STAGE_RELEASE;
            /* fall through */
        case GFS_TRANSFER_STAGE_RELEASE:
            if (transfer->source_offset == transfer->source->bytes) {
                GFS_ReleaseBlock(file, transfer->source, -1);
                transfer->completed += transfer->source->sectors;
                transfer->source = NULL;
            }
            GFS_ReleaseTransferBlock(transfer, transfer->destination);
            transfer->destination = NULL;
            if (transfer->completed >= transfer->requested) {
                transfer->state = GFS_TRANSFER_DONE;
            } else {
                transfer->state = GFS_TRANSFER_STAGE_IDLE;
            }
            break;
        }
    }
    *status = copied;
    return transfer->state;
}

void GFS_PrepareNextBlock(GfsFile *file)
{
    GfsTransfer *transfer = &file->transfer;
    Sint32 count = transfer->requested - transfer->completed;
    Sint32 remaining;

    if (count > transfer->max_sectors) {
        count = transfer->max_sectors;
    }
    if (transfer->unit_size > 1) {
        if (transfer->source != NULL) {
            count = (transfer->source->bytes - transfer->source_offset) / transfer->unit_size;
        }
        remaining = GFS_RemainingBytes(transfer) / transfer->unit_size;
        if (count > remaining) {
            count = remaining;
        }
    }
    if (transfer->source == NULL) {
        transfer->source = GFS_AcquireBlock(file, count);
        if (transfer->source != NULL) {
            transfer->source_offset = 0;
        }
    }
}

void GFS_ComputeTransferBytes(GfsTransfer *transfer)
{
    Sint32 bytes;

    if (transfer->unit_size > 1) {
        bytes = transfer->source->bytes;
    } else {
        bytes = transfer->source->bytes - transfer->source_offset;
        bytes = bytes < GFS_RemainingBytes(transfer) ? bytes : GFS_RemainingBytes(transfer);
    }
    transfer->destination = GFS_GetDestination(transfer, bytes);
}
