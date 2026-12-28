#include "saturn/cpk.h"
#include "saturn/hw.h"

const char g_cpk_debug_start_tag[16] = "cpkd_sys_start";

void cpk_debug_init(void)
{
    strncpy(g_cpk_dbg_sys.tag, g_cpk_debug_start_tag, sizeof(g_cpk_dbg_sys.tag));
    CPK_DBG_SetMode(0);
    cpk_debug_set_buffer(SATURN_CART_DEBUG_START, SATURN_CART_DEBUG_END);
}

const char g_cpk_debug_wrap_tag[16] = "cnt_return_s";

/* The log cursor sits between the buffer bounds and the wrap counter
 * in CpkDbgSys. Reserve the first 16 bytes for the log header. */
void cpk_debug_check_wrap(void)
{
    Uint8 **cursor;
    Sint32 *wraps;

    cursor = &g_cpk_dbg_sys.write_ptr;
    if (cursor[0] >= cursor[-1]) {
        cursor[0] = cursor[-2] + 16;
        cursor++;
        wraps = (Sint32 *)cursor;
        (*wraps)++;
        cpk_debug_log_text(g_cpk_debug_wrap_tag);
        cpk_debug_log_word(*wraps);
    }
}
