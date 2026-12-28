#include "saturn/cpk.h"

void CPK_CompleteDisp(CpkHn hn)
{
    Sint32 i;

    if (hn == NULL) {
        for (i = 0; i < CPK_HANDLE_MAX; i++) {
            hn = cpk_mng_handle_at(i);
            if (hn != NULL) {
                cpk_mng_complete_disp(hn);
            }
        }
    } else {
        cpk_mng_complete_disp(hn);
    }
}
