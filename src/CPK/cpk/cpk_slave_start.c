#include "saturn/cpk.h"
#include "saturn/hw.h"

void cpk_start_slave(void)
{
    volatile Uint16 i[1];
    Sint32 *flag;

    g_cpk_slv_func = NULL;
    g_cpk_slv_flag_38 = FALSE;
    g_cpk_slv_flag_34 = FALSE;
    g_cpk_slv_vbr = SATURN_SLAVE_VBR_ADDR;
    g_cpk_slv_smpc_cmd = &SMPC_COMREG;
    g_cpk_slv_smpc_oreg = &SMPC_OREG(31);
    g_cpk_slv_smpc_sf = &SMPC_SF;

    /* Publish the initial flag again after setting the SMPC ports. */
    flag = &g_cpk_slv_flag_38;
    *flag = g_cpk_slv_flag_38;
    while (*g_cpk_slv_smpc_sf & 1) {
    }
    *g_cpk_slv_smpc_sf = 1;
    *g_cpk_slv_smpc_cmd = g_cpk_slave_commands[1];
    while (*g_cpk_slv_smpc_sf & 1) {
    }

    /* Allow the slave to stop before installing its startup vector. */
    for (i[0] = 0; i[0] < 1000; i[0]++) {
    }
    SYS_SETUINT_VEC(0x94, cpk_slave_main);
    *g_cpk_slv_smpc_sf = 1;
    *g_cpk_slv_smpc_cmd = g_cpk_slave_commands[0];
    while (*g_cpk_slv_smpc_sf & 1) {
    }
}
