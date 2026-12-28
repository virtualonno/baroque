#include "cpk_jobs.h"

void cpk_finish_job_batch(CpkJobBatch *jobs)
{
    if (jobs->active) {
        jobs->finish(jobs->args[0], jobs->args[1], jobs->args[2], jobs->args[3],
                     jobs->args[4], jobs->args[5], jobs->args[6], jobs->args[7]);
        jobs->active = FALSE;
    }
}

/* Copy the updated codebook between strips before running the drawing pass. */
void cpk_run_serial_batches(Sint32 count)
{
    Sint32 i;

    for (i = 0; ; i++) {
        cpk_run_three_arg_jobs(&g_cpk_job_batches[i]);
        cpk_run_four_arg_jobs(&g_cpk_job_batches[i]);
        if (i == count - 1) {
            break;
        }
        cpk_run_copy_job(g_cpk_copy_jobs + i);
    }
    for (i = 0; i < count; i++) {
        cpk_finish_job_batch(&g_cpk_job_batches[i]);
    }
}
