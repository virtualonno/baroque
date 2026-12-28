#include "saturn/cpk.h"

/* The first word of the log records the start of the newest entry.
 * Text entries have no terminator and the next entry is word aligned. */
void cpk_debug_log_text(const char *text)
{
    Uint8 *dst;

    if (g_cpk_dbg_sys.mode) {
        *(SaturnUint32Alias *)g_cpk_dbg_sys.buf_start = (Uint32)g_cpk_dbg_sys.write_ptr;
        dst = g_cpk_dbg_sys.write_ptr;
        while (*text) {
            *dst++ = *text++;
        }
        g_cpk_dbg_sys.write_ptr = (Uint8 *)(((Uint32)dst + 3) & ~3UL);
        cpk_debug_check_wrap();
    }
}

void cpk_debug_log_word(Uint32 val)
{
    Uint8 *dst;

    if (g_cpk_dbg_sys.mode) {
        *(SaturnUint32Alias *)g_cpk_dbg_sys.buf_start = (Uint32)g_cpk_dbg_sys.write_ptr;
        dst = g_cpk_dbg_sys.write_ptr;
        g_cpk_dbg_sys.write_ptr = dst + 4;
        *(SaturnUint32Alias *)dst = val;
        cpk_debug_check_wrap();
    }
}
