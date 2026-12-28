#include "saturn/cpk.h"

Uint32 g_cpk_frt_upper __attribute__((section(".cbss"))) = 0;
Uint16 g_cpk_frt_prev __attribute__((section(".cbss"))) = 0;

/* Run the free-running timer at the internal clock divided by 128,
 * and reset the software extension used to track counter wraps. */
void cpk_init_frt(void)
{
    SH2_FRT->tcr = (SH2_FRT->tcr & 0xfc) | 2;
    g_cpk_frt_upper = 0;
    g_cpk_frt_prev = 0;
}
