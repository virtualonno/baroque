#include "cpk_jobs.h"

/* The shared mailbox and the FRT trigger must be written in that order. */
void cpk_dispatch_slave(void (*run)(void))
{
    Sint32 *busy;
    void (**entry)(void);
    Sint16 *signal;

    busy = (Sint32 *)&g_cpk_slave_busy;
    *busy = 1;
    g_cpk_slave_job = run;
    entry = &g_cpk_slv_func;
    *entry = cpk_slave_execute;
    signal = (Sint16 *)SH2_SLAVE_FRT_TRIG;
    *signal = -1;
}

/* Poll the slave's busy flag through the cache-through address space. */
void cpk_wait_slave(void)
{
    volatile Sint32 *busy;
    Uint32 addr;

    addr = (Uint32)&g_cpk_slave_busy;
    busy = (Sint32 *)SATURN_UNCACHED_MASK;
    busy = (Sint32 *)(addr | (Uint32)busy);
    while (*busy) {
    }
}

void cpk_run_slave_jobs(void)
{
    cpk_run_copy_job(&g_cpk_copy_jobs[0]);
    cpk_run_three_arg_jobs(&g_cpk_job_batches[1]);
    cpk_run_four_arg_jobs(&g_cpk_job_batches[1]);
    cpk_finish_job_batch(&g_cpk_job_batches[1]);
}

void cpk_run_master_jobs(void)
{
    cpk_run_three_arg_jobs(&g_cpk_job_batches[0]);
    cpk_run_four_arg_jobs(&g_cpk_job_batches[0]);
    cpk_dispatch_slave(cpk_run_slave_jobs);
    cpk_finish_job_batch(&g_cpk_job_batches[0]);
    cpk_wait_slave();
}

void cpk_run_two_slave_batches(void)
{
    cpk_run_copy_job(&g_cpk_copy_jobs[0]);
    cpk_run_three_arg_jobs(&g_cpk_job_batches[1]);
    cpk_run_four_arg_jobs(&g_cpk_job_batches[1]);
    cpk_run_copy_job(&g_cpk_copy_jobs[1]);
    cpk_run_three_arg_jobs(&g_cpk_job_batches[2]);
    cpk_run_four_arg_jobs(&g_cpk_job_batches[2]);
    cpk_finish_job_batch(&g_cpk_job_batches[2]);
}

void cpk_run_three_batches(void)
{
    cpk_run_three_arg_jobs(&g_cpk_job_batches[0]);
    cpk_run_four_arg_jobs(&g_cpk_job_batches[0]);
    cpk_dispatch_slave(cpk_run_two_slave_batches);
    cpk_finish_job_batch(&g_cpk_job_batches[0]);
    cpk_finish_job_batch(&g_cpk_job_batches[1]);
    cpk_wait_slave();
}
