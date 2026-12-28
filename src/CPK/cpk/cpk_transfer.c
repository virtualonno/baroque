#include "saturn/cpk.h"

/* 0x060662C0 */
void CPK_SetTrModePcm(CpkHn hn, Sint32 mode)
{
    if (hn == NULL) {
        CPK_ERR_SetCode(CPK_ERR_HNDL_NULL);
        return;
    }
    if (mode == 2) {
        CPK_ERR_SetCode(CPK_ERR_NOT_SUPPORTED);
    }
    cpk_mng_set_tr_mode(hn, mode);
}

/* 0x0606630C */
void CPK_SetTrMode(CpkHn hn, Sint32 mode)
{
    if (hn == NULL) {
        CPK_ERR_SetCode(CPK_ERR_HNDL_NULL);
        return;
    }
    if (mode == 3) {
        CPK_ERR_SetCode(CPK_ERR_NOT_SUPPORTED);
        return;
    }
    (*hn)->fn_set_tr_mode(hn, mode);
}

/* 0x0606634C */
void cpk_mem_ignore_tr_mode(CpkHn hn, Sint32 mode)
{
}
