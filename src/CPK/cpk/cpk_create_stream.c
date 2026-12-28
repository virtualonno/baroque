#include "saturn/cpk.h"

#include "saturn/gfs.h"

CpkHn cpk_create_stream_core(CpkCreatePara *para, GfsFile *stm)
{
    CpkHn hn;
    Sint32 size, sectors, tail;

    if (!stm || !para || !para->work_addr || !para->work_size || !para->buf_addr ||
        !para->buf_size || !para->pcm_addr || !para->pcm_size) {
        CPK_ERR_SetCode(CPK_ERR_ILL_PARA);
        return NULL;
    }
    hn = cpk_alloc_stream(stm, para->work_addr, para->work_size, para->buf_addr,
                          para->buf_size, para->pcm_addr, para->pcm_size);
    if (hn) {
        (*hn)->id = CPK_TAG_GFS;
        (*hn)->fn_start = cpk_stream_start;
        (*hn)->fn_task = cpk_stream_task;
        (*hn)->fn_preload = cpk_gfs_preload;
        (*hn)->fn_set_load_num = cpk_stm_set_load_num;
        (*hn)->fn_set_tr_mode = cpk_stream_set_tr_mode;
        (*hn)->fn_get_stock_size = cpk_stream_get_stock_size;
        (*hn)->fn_get_stock_time = cpk_stream_get_stock_time;
        GFS_GetSectorSizes(stm, &size, &sectors, &tail);
        (*hn)->file_sectors = sectors;
        (*hn)->prefetch_started = FALSE;
        (*hn)->read_pending = FALSE;
        (*hn)->preloaded_sectors = 0;
        (*hn)->stream_hn = stm;
        (*hn)->load_sct = 20;
        GFS_SetTransferLimit((*hn)->stream_hn, (*hn)->load_sct);
        (*hn)->gfs_transfer_mode = 2;
        GFS_SetTransfer((*hn)->stream_hn, (*hn)->gfs_transfer_mode);
    }
    return hn;
}
