#include "baroque/adx.h"
#include "saturn/cdc.h"
#include "saturn/gfs.h"

AdxCdHandle *GFS_Open(Sint32 id)
{
    AdxCdHandle *file = NULL;
    GfsFileInfo info;
    GfsFileInfo *entry = &info;
    Sint32 j, mask, i;

    if (id < 0)
        return NULL;
    mask = adx_cd_lock();
    for (i = 0; i < 16; i++) {
        if (!g_adx_cd_files[i].used)
            break;
    }
    if (i < 16 && GFS_GetFileInfo(id, &info) >= 0) {
        file = &g_adx_cd_files[i];
        file->id = adx_cd_alloc_id();
        file->start_fad = entry->fad;
        file->file_size = entry->size;
        file->sector_count = (file->file_size + 2047) / 2048;
        file->filter = i;
        file->position = 0;
        file->buffer_pos = 0;
        file->mode = 0;
        file->read_end = 0;
        file->read_count = 0;
        file->read_offset = 0;
        file->transfer_pos = 0;
        file->transfer_work[0] = 0;
        file->transfer_work[1] = 0;
        file->transfer_work[2] = 0;
        file->transfer_work[3] = 0;
        file->transfer_work[4] = 0;
        if (adx_cd_check_stop(file->filter, file->start_fad, file->sector_count) == 1) {
            for (j = 0; j < 20000; j++) {
                if (adx_cd_get_stat(NULL) != 3)
                    break;
                adx_cd_wait_ms(1);
            }
            if (j >= 20000) {
                g_adx_cd_error = 0x1001;
                memset(file, 0, sizeof(*file));
                file = NULL;
                goto done;
            }
        }
        if (!adx_cd_set_filter(file->id, file->filter, file->start_fad, file->sector_count)) {
            g_adx_cd_error = 0x1002;
            memset(file, 0, sizeof(*file));
            file = NULL;
        } else {
            adx_file_reset_selector(file);
            file->used = 1;
        }
    }
done:
    adx_cd_unlock(mask);
    return file;
}

void GFS_Close(AdxCdHandle *file)
{
    Sint32 mask;

    if (file != NULL) {
        mask = adx_cd_lock();
        adx_cd_stop_read(file->id);
        if (!adx_cd_reset_filter(file->id, file->filter)) {
            g_adx_cd_error = 0x1003;
        }
        memset(file, 0, sizeof(*file));
        file->used = 0;
        adx_cd_unlock(mask);
    }
}
