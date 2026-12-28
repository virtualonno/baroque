#include "saturn/cpk.h"

/* NULL polls all live handles. Only an explicit TRUE counts in this mode;
 * a single-handle query passes through the manager flag unchanged. */
Bool CPK_IsDispTime(CpkHn hn)
{
    Sint32 i;

    if (hn == NULL) {
        i = 0;
        while (i < CPK_HANDLE_MAX) {
            hn = cpk_mng_handle_at(i);
            i++;
            if (hn != NULL) {
                Bool ready = cpk_mng_get_status(hn)->disp_flag;
                if (ready == TRUE) {
                    return ready == TRUE;
                }
            }
        }
        return FALSE;
    }
    return cpk_mng_get_status(hn)->disp_flag;
}
