/*
 * Sega Saturn Cinepak 1.20 — Error Reporting Module
 * Address range: 0x060631B8 .. 0x0606326C (4 functions, 180 bytes)
 */

#include "saturn/types.h"
#include "saturn/cpk.h"

/* 0x060631B8 */
void CPK_ERR_Init(void)
{
    g_cpk_err_code = CPK_ERR_OK;
    g_cpk_err_func = NULL;
    g_cpk_err_obj = NULL;
}

/* 0x060631DC */
void CPK_ERR_SetCode(CpkErrCode code)
{
    if (g_cpk_dbg_sys.mode != 0) {
        cpk_debug_log_word(0x45727220UL); /* 'Err ' */
        cpk_debug_log_word((Uint32)g_cpk_vbl_cnt & 0xFFFFUL);
        cpk_debug_log_word(0UL);
        cpk_debug_log_word((Uint32)code);
    }
    g_cpk_err_code = code;
    if (g_cpk_err_func != NULL) {
        g_cpk_err_func(g_cpk_err_obj, code);
    }
}

/* 0x06063244 */
CpkErrCode CPK_ERR_GetCode(void)
{
    return g_cpk_err_code;
}

/* 0x06063254 */
void CPK_ERR_SetFunc(CpkErrFunc func, void *obj)
{
    g_cpk_err_func = func;
    g_cpk_err_obj = obj;
}
