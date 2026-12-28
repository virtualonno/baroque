#include "saturn/cpk.h"

/* The slave startup sequence issues SSHOFF, installs the vector, then SSHON. */
const Uint8 g_cpk_slave_commands[2] = { SMPC_CMD_SSHON, SMPC_CMD_SSHOFF };
