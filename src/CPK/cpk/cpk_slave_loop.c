#include "saturn/cpk.h"

void cpk_slave_main(void)
{
    volatile Uint8 *status;

    cpk_set_imask(15);
    SH2_INTC_IPRA = 0;
    SH2_INTC_VCRA = 0;
    SH2_FRT->tier = 1;
    status = &SH2_FRT->ftcsr;

    /* An FRT input capture signals a new job in the uncached mailbox. */
    for (;;) {
        while ((*status & 0x80) == 0) {
        }
        *status = 0;
        g_cpk_slv_func_uc();
        g_cpk_slv_func = NULL;
    }
}
