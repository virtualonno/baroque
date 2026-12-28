#include "saturn/cpk.h"

Sint32 CPK_AllocScuDma(void)
{
    return cpk_mng_alloc_scu_dma();
}

void CPK_FreeScuDma(void)
{
    cpk_mng_free_scu_dma();
}

void CPK_SetStartTriggerSize(CpkHn hn, Sint32 size)
{
    if (hn == NULL) {
        CPK_ERR_SetCode(CPK_ERR_HNDL_NULL);
        return;
    }
    cpk_mng_set_start_tr_size(hn, size);
}

/* 0x060663B8 */
void CPK_GetStockSize(CpkHn hn, Sint32 *size, Sint32 *total)
{
    if (hn == NULL) {
        CPK_ERR_SetCode(CPK_ERR_HNDL_NULL);
        return;
    }
    (*hn)->fn_get_stock_size(hn, size, total);
}

/* 0x060663E8 */
void cpk_mem_get_stock_size(CpkHn hn, Sint32 *size, Sint32 *total)
{
    if (size != NULL) {
        *size = cpk_mng_get_stock_size(hn);
    }
}

/* 0x0606640C */
void CPK_GetStockTime(CpkHn hn, Sint32 *time, Sint32 *total)
{
    if (hn == NULL) {
        CPK_ERR_SetCode(CPK_ERR_HNDL_NULL);
        return;
    }
    (*hn)->fn_get_stock_time(hn, time, total);
}

/* 0x0606643C */
void cpk_mem_get_stock_time(CpkHn hn, Sint32 *time, Sint32 *total)
{
    if (time != NULL) {
        *time = cpk_mng_get_stock_time(hn);
    }
}

/* 0x06066460 */
void CPK_DBG_SetMode(Sint32 mode)
{
    g_cpk_dbg_sys.mode = mode;
}
