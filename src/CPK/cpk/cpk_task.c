#include "saturn/cpk.h"

/* A null handle services each open movie once. */
void CPK_Task(CpkHn hn)
{
    Sint32 i;

    if (hn == NULL) {
        for (i = 0; i < CPK_HANDLE_MAX; i++) {
            hn = cpk_mng_handle_at(i);
            if (hn != NULL) {
                (*hn)->fn_task(hn);
            }
        }
    } else {
        (*hn)->fn_task(hn);
    }
}
