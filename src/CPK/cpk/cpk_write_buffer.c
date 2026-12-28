#include "saturn/cpk.h"

CpkErrCode CPK_GetErr(void)
{
    return CPK_ERR_GetCode();
}

void CPK_SetErrFunc(CpkErrFunc func, void *obj)
{
    CPK_ERR_SetFunc(func, obj);
}

void CPK_SetCpu(CpkCpu cpu)
{
    cpk_mng_set_cpu(cpu);
}

Uint8 *CPK_GetWriteBuf(CpkHn hn, Sint32 *free_size, Sint32 *total_size)
{
    Uint8 *buf;

    if (hn == NULL) {
        CPK_ERR_SetCode(CPK_ERR_HNDL_NULL);
        return NULL;
    }
    cpk_mng_get_write_buf(hn, &buf, free_size, total_size);
    return buf;
}

void CPK_NotifyWriteSize(CpkHn hn, Sint32 write_size)
{
    if (hn == NULL) {
        CPK_ERR_SetCode(CPK_ERR_HNDL_NULL);
        return;
    }
    if (write_size < 0) {
        CPK_ERR_SetCode(CPK_ERR_ILL_PARA);
        return;
    }
    cpk_mng_notify_write(hn, write_size);
}

Sint32 CPK_PreloadMovie(CpkHn hn, Sint32 size)
{
    if (hn == NULL) {
        CPK_ERR_SetCode(CPK_ERR_HNDL_NULL);
        return 0;
    }
    if (size <= 0) {
        CPK_ERR_SetCode(CPK_ERR_ILL_PARA);
        return 0;
    }
    return (*hn)->fn_preload(hn, size);
}
