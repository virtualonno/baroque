#include "cpk_jobs.h"

void cpk_run_batches(Sint32 count)
{
    switch (count) {
    case CPK_BATCH_COUNT_SINGLE:
        cpk_run_single_batch();
        return;
    case CPK_BATCH_COUNT_DUAL:
        cpk_run_master_jobs();
        return;
    case CPK_BATCH_COUNT_TRIPLE:
        cpk_run_three_batches();
        return;
    }
}
