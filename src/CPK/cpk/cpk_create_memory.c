#include "saturn/cpk.h"

CpkHn cpk_create_mem_core(CpkCreatePara *para)
{
    CpkPara p;
    CpkHn hn;

    if (!para || !para->work_addr || !para->work_size || !para->buf_addr ||
        !para->buf_size || !para->pcm_addr || !para->pcm_size) {
        CPK_ERR_SetCode(CPK_ERR_ILL_PARA);
        return NULL;
    }
    p.buf_addr = para->buf_addr;
    p.buf_size = para->buf_size;
    p.start_tr_size = 0;
    p.dec_addr = NULL;
    p.dec_line_size = 0;
    p.pcm_enable = TRUE;
    p.pcm_stream_no = 0;
    p.pcm_level = 0;
    p.pcm_addr = para->pcm_addr;
    p.pcm_size = para->pcm_size;
    p.pcm_pan = 0;
    p.pcm_vol = 7;
    hn = cpk_mng_create(para->work_addr, para->work_size, &p);
    (*hn)->id = CPK_TAG_MEM;
    (*hn)->fn_start = cpk_mng_start_header;
    (*hn)->fn_task = cpk_mng_task;
    (*hn)->fn_preload = cpk_mem_preload_noop;
    (*hn)->fn_set_load_num = cpk_mem_ignore_load_num;
    (*hn)->fn_set_tr_mode = cpk_mem_ignore_tr_mode;
    (*hn)->fn_get_stock_size = cpk_mem_get_stock_size;
    (*hn)->fn_get_stock_time = cpk_mem_get_stock_time;
    return hn;
}
