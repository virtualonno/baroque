#include "saturn/types.h"
#include "cpk_jobs.h"

Uint32 g_cpk_clamp5_low[32] __attribute__((section(".cbss"))) = { 0 };
Uint32 g_cpk_clamp5_mid[32] __attribute__((section(".cbss"))) = { 0 };
Uint32 g_cpk_clamp5_high[32] __attribute__((section(".cbss"))) = { 0 };
CpkCopyJob g_cpk_copy_jobs[2] __attribute__((section(".cbss"))) = { 0 };
Uint32 g_cpk_clamp8_low[256] __attribute__((section(".cbss"))) = { 0 };
Uint32 g_cpk_clamp8_mid[256] __attribute__((section(".cbss"))) = { 0 };
Uint32 g_cpk_clamp8_high[256] __attribute__((section(".cbss"))) = { 0 };
CpkJobBatch g_cpk_job_batches[3] __attribute__((section(".cbss"))) = { 0 };

/* Clamp tables for 5-bit and 8-bit components: below range, in range, above. */
void cpk_init_clamp_tables(void)
{
    Uint32 i, max;
    Uint32 *lo, *mid, *hi;

    i = 0;
    max = 31;
    hi = g_cpk_clamp5_high;
    mid = g_cpk_clamp5_mid;
    lo = g_cpk_clamp5_low;
    for (; i <= max; i++) {
        *lo = 0;
        *mid = i;
        *hi = max;
        hi++;
        mid++;
        lo++;
    }

    i = 0;
    max = 255;
    hi = g_cpk_clamp8_high;
    mid = g_cpk_clamp8_mid;
    lo = g_cpk_clamp8_low;
    for (; i <= max; i++) {
        *lo = 0;
        *mid = i;
        *hi = max;
        hi++;
        mid++;
        lo++;
    }
}
