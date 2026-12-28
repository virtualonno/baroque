#include "saturn/cpk.h"

void CPK_SetColorDepth(CpkHn hn, Sint32 depth)
{
    if (hn == NULL) {
        CPK_ERR_SetCode(CPK_ERR_HNDL_NULL);
        return;
    }
    cpk_mng_set_color_depth(hn, depth);
}

void CPK_SetPcmCmdBlockNo(CpkHn hn, Sint32 blk_no)
{
    if (hn == NULL) {
        CPK_ERR_SetCode(CPK_ERR_HNDL_NULL);
        return;
    }
    cpk_mng_set_pcm_cmd_blk_no(hn, blk_no);
}

void CPK_SetPcmStreamNo(CpkHn hn, Sint32 stm_no)
{
    if (hn == NULL) {
        CPK_ERR_SetCode(CPK_ERR_HNDL_NULL);
        return;
    }
    cpk_mng_set_pcm_stream_no(hn, stm_no);
}
