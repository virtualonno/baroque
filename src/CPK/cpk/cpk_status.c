#include "saturn/cpk.h"

/* 0x06065F40 */
CpkPlayStatus cpk_get_play_status_core(CpkHn hn)
{
    if (hn == NULL) {
        CPK_ERR_SetCode(CPK_ERR_HNDL_NULL);
        return CPK_STAT_PLAY_ERR_STOP;
    }
    return (CpkPlayStatus)cpk_mng_get_status(hn)->play_status;
}

/* 0x06065F70 */
CpkHeader *CPK_GetHeader(CpkHn hn)
{
    if (hn == NULL) {
        CPK_ERR_SetCode(CPK_ERR_HNDL_NULL);
        return NULL;
    }
    return cpk_mng_get_header(hn);
}
