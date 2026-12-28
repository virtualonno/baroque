#include "cpk_jobs.h"

void cpk_run_single_batch(void)
{
    cpk_run_three_arg_jobs(&g_cpk_job_batches[0]);
    cpk_run_four_arg_jobs(&g_cpk_job_batches[0]);
    cpk_finish_job_batch(&g_cpk_job_batches[0]);
}
