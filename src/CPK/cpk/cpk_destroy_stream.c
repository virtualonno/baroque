#include "saturn/cpk.h"

void cpk_destroy_stream_core(CpkHn hn)
{
    Uint32 expected;

    if (hn == NULL) {
        CPK_ERR_SetCode(CPK_ERR_HNDL_NULL);
        return;
    }
    expected = CPK_TAG_GFS;
    if ((*hn)->id != expected) {
        CPK_ERR_SetCode(CPK_ERR_ILL_CREATE_MODE);
    }
    cpk_mng_destroy(hn);
}
