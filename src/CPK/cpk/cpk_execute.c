#include "cpk_jobs.h"

#include "saturn/csh.h"

CpkSyncFlag g_cpk_slave_busy __attribute__((section(".cbss"))) = 0;
void (*g_cpk_slave_job)(void) __attribute__((section(".cbss"))) = 0;

void cpk_slave_execute(void)
{
    CSH_Purge(g_cpk_job_batches, sizeof(g_cpk_job_batches));
    CSH_Purge(g_cpk_copy_jobs, sizeof(g_cpk_copy_jobs));
    (*(void (**)(void))((Uint32)&g_cpk_slave_job | SATURN_UNCACHED_MASK))();
    g_cpk_slave_busy = FALSE;
}
