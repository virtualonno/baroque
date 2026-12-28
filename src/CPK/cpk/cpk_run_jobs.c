#include "cpk_jobs.h"

void cpk_clear_jobs(void)
{
    Sint32 i;
    CpkJobBatch *batch;

    for (i = 0; i < 3; i++) {
        batch = &g_cpk_job_batches[i];
        batch->first[0].active = FALSE;
        batch->first[1].active = FALSE;
        batch->second[0].active = FALSE;
        batch->second[1].active = FALSE;
        batch->active = FALSE;
    }
    for (i = 0; i < 2; i++) {
        g_cpk_copy_jobs[i].active = FALSE;
    }
}

void cpk_run_copy_job(CpkCopyJob *job)
{
    if (job->active) {
        cpk_copy_ring_words(job->dst, job->src, job->bytes >> 2);
        job->active = FALSE;
    }
}

void cpk_run_three_arg_jobs(CpkJobBatch *jobs)
{
    if (jobs->first[0].active) {
        jobs->first[0].run(jobs->first[0].a, jobs->first[0].b, jobs->first[0].c);
        jobs->first[0].active = FALSE;
    }
    if (jobs->first[1].active) {
        jobs->first[1].run(jobs->first[1].a, jobs->first[1].b, jobs->first[1].c);
        jobs->first[1].active = FALSE;
    }
}

void cpk_run_four_arg_jobs(CpkJobBatch *jobs)
{
    if (jobs->second[0].active) {
        jobs->second[0].run(jobs->second[0].a, jobs->second[0].b,
                            jobs->second[0].c, jobs->second[0].d);
        jobs->second[0].active = FALSE;
    }
    if (jobs->second[1].active) {
        jobs->second[1].run(jobs->second[1].a, jobs->second[1].b,
                            jobs->second[1].c, jobs->second[1].d);
        jobs->second[1].active = FALSE;
    }
}
