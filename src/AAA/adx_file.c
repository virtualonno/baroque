#include "baroque/adx.h"
#include "saturn/cdc.h"
#include "saturn/gfs.h"

void adx_file_set_mode(AdxCdHandle *file, Sint32 mode)
{
    if (file != NULL) {
        file->mode = mode;
    }
}

Sint32 adx_file_request_sectors(AdxCdHandle *file, Sint32 count)
{
    Sint32 mask;

    if (file == NULL) {
        return 0;
    }
    mask = adx_cd_lock();
    if (adx_cd_get_stat(NULL) == -1) {
        count = 0;
    } else {
        if (count > file->sector_count - file->position) {
            count = file->sector_count - file->position;
        }
        if (count < 0) {
            count = 0;
        }
        count = adx_cd_start_read(file->id, file->filter, file->start_fad + file->position, count);
        if (count > 0) {
            file->read_start = g_adx_read_fad - file->start_fad;
            file->position = file->read_start + g_adx_read_sectors;
            file->read_end = file->position;
            file->read_count = g_adx_read_sectors;
            if (file->read_count == count) {
                file->read_offset = 0;
            }
        }
    }
    adx_cd_unlock(mask);
    return count;
}

void adx_file_read_noop(AdxCdHandle *file, Sint32 count, Sint32 fad, Sint32 start)
{
}

Sint32 adx_file_remaining_sectors(AdxCdHandle *file)
{
    Sint32 remaining = 0;
    Sint32 mask = adx_cd_lock();
    Sint32 fad = adx_cd_get_fad(file->id);

    if (fad == -1) {
        remaining = 0;
    } else if (fad == -2) {
        remaining = -1;
    } else {
        remaining = file->start_fad + file->read_start + file->read_count - fad;
        adx_file_read_noop(file, file->read_count, fad, file->read_start);
    }
    adx_cd_unlock(mask);
    return remaining;
}

Sint32 adx_file_request_if_space(AdxCdHandle *file, Sint32 count, Sint32 capacity)
{
    Sint32 mask, pending, space;
    Sint32 result = 0;

    if (file == NULL) {
        return 0;
    }
    mask = adx_cd_lock();
    pending = adx_file_remaining_sectors(file);
    if (pending != -1) {
        space = capacity - adx_file_sector_count(file) - pending;
        space = space < 0 ? 0 : space;
        space = count < space ? count : space;
        result = adx_file_request_sectors(file, space);
    }
    adx_cd_unlock(mask);
    return result;
}

Sint32 adx_file_request_below_threshold(AdxCdHandle *file, Sint32 count, Sint32 capacity, Sint32 threshold)
{
    Sint32 mask, pending, space, buffered;
    Sint32 result = 0;

    if (file == NULL) {
        return 0;
    }
    mask = adx_cd_lock();
    pending = adx_file_remaining_sectors(file);
    if (pending != -1) {
        buffered = adx_file_sector_count(file) + pending;
        if (buffered <= threshold) {
            space = capacity - buffered;
            if (count > space) {
                count = space;
            }
            count = count < 0 ? 0 : count;
            result = adx_file_request_sectors(file, count);
        }
    }
    adx_cd_unlock(mask);
    return result;
}

Sint32 adx_file_sector_count(AdxCdHandle *file)
{
    Sint32 i, mask, result, count;

    if (file == NULL) {
        return 0;
    }
    for (i = 0; i < 10; i++) {
        mask = adx_cd_lock();
        result = CDC_GetSectorCount(file->filter, &count);
        adx_cd_unlock(mask);
        if (result == 0) {
            return count;
        }
        adx_cd_wait_ms(1);
    }
    return 0;
}

Sint32 adx_file_drive_position(AdxCdHandle *file)
{
    Sint32 mask, fad;
    Sint32 pos;

    if (file == NULL) {
        return -1;
    }
    mask = adx_cd_lock();
    pos = -1;
    if (adx_cd_get_stat(&fad) == 3 && fad >= file->start_fad &&
        fad < file->start_fad + file->sector_count) {
        pos = fad - file->start_fad;
    }
    adx_cd_unlock(mask);
    return pos;
}

void adx_file_stop_read(AdxCdHandle *file)
{
    Sint32 mask, fad, i, status;

    if (file != NULL) {
        mask = adx_cd_lock();
        if (adx_cd_stop_read(file->id) == 1) {
            i = 0;
            do {
                status = adx_cd_get_stat(&fad);
                if (adx_cd_get_stat(NULL) != 3) {
                    break;
                }
                adx_cd_wait_ms(1);
                i++;
            } while (i < 20000);
            if (status == 1) {
                file->position = fad - file->start_fad;
                file->read_end = file->position;
                file->read_count = 0;
                file->read_offset = 0;
            }
        }
        adx_cd_unlock(mask);
    }
}

Sint32 adx_file_read_sectors(AdxCdHandle *file, Sint32 sectors, void *buf, Sint32 size)
{
    Sint32 offset = file->buffer_pos;
    Sint32 consumed, mask, status, i, available, bytes, words, tail, transferred;
    Uint32 *dst, last;
    volatile Uint8 *end;
    CdcDataPort *port;

    if (!file || g_adx_cd_transfer_active == 1)
        return 0;
    mask = adx_cd_lock();
    g_adx_cd_transfer_active = 1;
    adx_cd_unlock(mask);
    available = adx_file_sector_count(file) - offset;
    if (sectors > available)
        sectors = available;
    bytes = 0;
    if (sectors > 0) {
        for (i = 0; i < 10; i++) {
            if (file->mode == 0)
                status = CDC_GetDeleteSectorData(file->filter, offset, sectors);
            else
                status = CDC_GetSectorData(file->filter, offset, sectors);
            if (status == 0)
                break;
            adx_cd_wait_ms(1);
        }
        if (i >= 10) {
            g_adx_cd_error = 0x1004;
        } else {
            for (i = 0; i < 10; i++) {
                if (CDC_WaitDataReady(0) == 0)
                    break;
                adx_cd_wait_ms(1);
            }
            if (i >= 10) {
                g_adx_cd_error = 0x1005;
            } else {
                port = CDC_GetDataPort();
                dst = buf;
                bytes = sectors * 2048;
                if (bytes > size)
                    bytes = size;
                tail = bytes & 3;
                words = (Uint32)bytes >> 2;
                /* The data port supplies whole words, most significant byte first. */
                if (dst != NULL) {
                    for (i = 0; i < words; i++)
                        *dst++ = *port;
                    if (tail > 0) {
                        last = *port;
                        end = (Uint8 *)dst;
                        for (i = 0; i < tail; i++)
                            *end++ = last >> (24 - i * 8);
                    }
                }

                CDC_EndTransfer(&transferred);
                consumed = (Uint32)(bytes + 2047) >> 11;
                file->read_offset += sectors;
                if (file->mode)
                    file->buffer_pos += consumed;
                if (!adx_cd_wait_hirq(128))
                    bytes = 0;
            }
        }
    }
    mask = adx_cd_lock();
    g_adx_cd_transfer_active = 0;
    file->transfer_work[0] += bytes;
    adx_cd_unlock(mask);
    return bytes;
}

Sint32 adx_file_seek(AdxCdHandle *file, Sint32 offset, Sint32 origin)
{
    Sint32 position = 0;

    if (!file) {
        return 0;
    }
    if (origin == 0) {
        position = offset;
    } else if (origin == 1) {
        position = file->position + offset;
    } else if (origin == 2) {
        position = file->sector_count + offset;
    }
    position = position < 0 ? 0 : position;
    position = file->sector_count <= position ? file->sector_count : position;
    file->position = position;
    return position;
}

Sint32 adx_file_position(AdxCdHandle *file)
{
    if (file == NULL) {
        return 0;
    }
    return file->position;
}

Sint32 adx_file_check_drive(Sint32 enabled)
{
    Sint32 status;

    if (enabled) {
        status = adx_cd_get_stat(NULL);
        if (status == -1 || (Uint32)status - 1U > 1U) {
            return 0;
        }
        return 1;
    }
    return 1;
}

Sint32 adx_file_reset_selector(AdxCdHandle *file)
{
    Sint32 filter = file->filter;
    Sint32 mask, result;

    if (!file) {
        return 1;
    }
    mask = adx_cd_lock();
    CDC_ResetSelector(0, filter);
    if (adx_cd_wait_hirq(64) == 0) {
        result = 0;
    } else {
        result = 1;
    }
    adx_cd_unlock(mask);
    return result;
}

Sint32 adx_file_seek_transfer(AdxCdHandle *file, Sint32 offset, Sint32 origin)
{
    Sint32 pos = 0;

    if (!file)
        return 0;
    if (origin == 0)
        pos = offset;
    else if (origin == 1)
        pos = file->buffer_pos + offset;
    else if (origin == 2)
        pos = adx_file_sector_count(file) + offset;
    pos = pos < 0 ? 0 : pos;
    file->buffer_pos = pos;
    return pos;
}

void adx_file_set_transfer_work(AdxCdHandle *file, Sint32 value)
{
    if (file != NULL)
        file->transfer_work[0] = value;
}

Sint32 adx_file_get_transfer_work(const AdxCdHandle *file)
{
    if (file == NULL)
        return 0;
    return file->transfer_work[0];
}

Sint32 adx_file_seek_relative(AdxCdHandle *file, Sint32 offset, Sint32 origin)
{
    Sint32 pos = 0;

    if (!file)
        return 0;
    if (origin == 0)
        pos = offset;
    else if (origin == 1)
        pos = file->transfer_pos + offset;
    else if (origin == 2)
        pos = file->sector_count + offset;
    pos = pos < 0 ? 0 : pos;
    pos = file->sector_count < pos ? file->sector_count : pos;
    file->transfer_pos = pos;
    return pos;
}

Sint32 adx_file_get_transfer_pos(const AdxCdHandle *file)
{
    if (file == NULL)
        return 0;
    return file->transfer_pos;
}

Sint32 adx_file_find_sector(AdxCdHandle *file, Sint32 offset)
{
    CdcSectorInfo info;
    Sint32 mask, status, i;
    Sint32 pos = -1;

    if (adx_file_sector_count(file) > 0) {
        for (i = 0; i < 10; i++) {
            mask = adx_cd_lock();
            status = CDC_GetSectorInfo(file->filter, offset, &info);
            adx_cd_unlock(mask);
            if (status == 0) {
                pos = info.fad - file->start_fad;
                break;
            }
            adx_cd_wait_ms(1);
        }
    }
    return pos;
}

Sint32 GFS_Fread(AdxCdHandle *file, Sint32 sectors, void *buf, Sint32 size)
{
    Sint32 available, needed, skip, bytes, retry, pos, status, count, total, delta;
    Uint8 *dst = buf;

    if (!file)
        return 0;
    available = file->file_size - file->transfer_pos * 2048;
    if (size > available)
        size = available;
    if (size < 0)
        size = 0;
    if (size > sectors * 2048)
        size = sectors * 2048;
    total = (size + 2047) / 2048;
    needed = sectors;
    if (needed > total)
        needed = total;
    skip = sectors - needed;
    bytes = 0;

    for (retry = 0; retry < 20000; retry++) {
        pos = adx_file_find_sector(file, 0);
        if (pos < 0) {
            status = adx_cd_get_stat(NULL);
            if (status == 1 || status == 2) {
                adx_file_seek(file, file->transfer_pos, 0);
                if (adx_file_request_sectors(file, needed) > 0)
                    retry = 0;
            }
        } else if (pos == file->transfer_pos) {
            if (dst == NULL)
                count = adx_file_read_sectors(file, 1, NULL, size - bytes);
            else
                count = adx_file_read_sectors(file, 1, dst + bytes, size - bytes);
            if (count > 0) {
                bytes += count;
                delta = (count + 2047) / 2048;
                needed -= delta;
                file->transfer_pos += delta;
                retry = 0;
            }
            if (bytes >= size)
                break;
        } else {
            adx_file_reset_selector(file);
            retry = 0;
        }
        adx_cd_wait_ms(1);
    }
    file->transfer_pos += skip;
    file->transfer_work[1] = 0;
    return bytes;
}
