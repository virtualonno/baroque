#include "saturn/cpk.h"

CpkHn cpk_alloc_stream(GfsFile *stream, CpkWork *work, Uint32 work_size,
                       Uint8 *buf, Sint32 size, Uint8 *pcm, Sint32 samples)
{
    CpkPara p;

    p.buf_addr = buf;
    p.pcm_addr = pcm;
    p.pcm_size = samples;
    p.buf_size = size;
    p.start_tr_size = 0;
    p.dec_addr = NULL;
    p.dec_line_size = 0;
    p.pcm_enable = TRUE;
    p.pcm_stream_no = 0;
    p.pcm_level = 0;
    p.pcm_pan = 0;
    p.pcm_vol = 7;
    return cpk_mng_create(work, work_size, &p);
}
