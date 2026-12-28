#include "saturn/cpk.h"

CpkChangeStatus CPK_CheckChange(void)
{
    return cpk_mng_check_change();
}

void CPK_SetDecodeAddr(CpkHn hn, Uint8 *addr, Sint32 line_size)
{
    CpkPara *para;

    if (hn == NULL) {
        CPK_ERR_SetCode(CPK_ERR_HNDL_NULL);
        return;
    }
    if (line_size <= 0) {
        CPK_ERR_SetCode(CPK_ERR_ILL_PARA);
        return;
    }
    para = cpk_mng_get_para(hn);
    para->dec_addr = addr;
    para->dec_line_size = line_size;
}

void CPK_SetLoadNum(CpkHn hn, Sint32 load_sct)
{
    if (hn == NULL) {
        CPK_ERR_SetCode(CPK_ERR_HNDL_NULL);
        return;
    }
    if (load_sct <= 0) {
        CPK_ERR_SetCode(CPK_ERR_ILL_PARA);
        return;
    }
    (*hn)->fn_set_load_num(hn, load_sct);
}
