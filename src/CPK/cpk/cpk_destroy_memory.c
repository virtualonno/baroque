#include "saturn/cpk.h"

void cpk_destroy_mem_core(CpkHn hn)
{
    Uint32 expected;

    if (hn == NULL) {
        CPK_ERR_SetCode(CPK_ERR_HNDL_NULL);
        return;
    }
    expected = CPK_TAG_MEM;
    if ((*hn)->id != expected) {
        CPK_ERR_SetCode(CPK_ERR_ILL_CREATE_MODE);
    }
    cpk_mng_destroy(hn);
}
