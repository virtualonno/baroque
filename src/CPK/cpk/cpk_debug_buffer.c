#include "saturn/cpk.h"

void cpk_debug_set_buffer(Uint8 *start, Uint8 *end)
{
    Uint32 *p;
    CpkDbgSys *dbg = &g_cpk_dbg_sys;

    /* The log header precedes the first payload word. */
    dbg->buf_start = start;
    dbg->buf_end = end;
    dbg->write_ptr = start + 16;
    dbg->wrap_cnt = 0;
    if (dbg->mode) {
        for (p = (Uint32 *)start; p < (Uint32 *)end; p++) {
            *p = 0;
        }
    }
}
