#if !defined(CPK_JOBS_H)
#define CPK_JOBS_H

#include "saturn/cpk.h"

typedef struct {
    Sint32 active;
    void *dst;
    const void *src;
    Sint32 bytes;
} CpkCopyJob;

typedef struct {
    Sint32 active;
    void (*run)(Uint32, Uint32, Uint32);
    Uint32 a, b, c;
} CpkJob3;

typedef struct {
    Sint32 active;
    void (*run)(Uint32, Uint32, Uint32, Uint32);
    Uint32 a, b, c, d;
} CpkJob4;

typedef struct {
    CpkJob3 first[2];
    CpkJob4 second[2];
    Sint32 active;
    void (*finish)(Uint32, Uint32, Uint32, Uint32, Uint32, Uint32, Uint32, Uint32);
    Uint32 args[8];
} CpkJobBatch;

typedef volatile Sint32 CpkSyncFlag;

extern CpkCopyJob g_cpk_copy_jobs[2];
extern CpkJobBatch g_cpk_job_batches[3];
extern CpkSyncFlag g_cpk_slave_busy;
extern void (*g_cpk_slave_job)(void);

extern void cpk_clear_jobs(void);
extern void cpk_run_serial_batches(Sint32 count);
extern void cpk_run_batches(Sint32 count);
extern void cpk_run_single_batch(void);
extern void cpk_run_master_jobs(void);
extern void cpk_run_three_batches(void);

extern void cpk_run_copy_job(CpkCopyJob *job);
extern void cpk_run_three_arg_jobs(CpkJobBatch *jobs);
extern void cpk_run_four_arg_jobs(CpkJobBatch *jobs);
extern void cpk_finish_job_batch(CpkJobBatch *jobs);

extern void cpk_slave_execute(void);

#endif
