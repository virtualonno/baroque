#include "saturn/cpk.h"

Bool CPK_IsDispFrame(CpkHn hn)
{
    if (hn == NULL) {
        CPK_ERR_SetCode(CPK_ERR_HNDL_NULL);
        return FALSE;
    }
    return cpk_mng_get_status(hn)->disp_frame_flag != 0;
}
