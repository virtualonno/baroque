/* Sega SBL VDP2 scroll register update lock (SCL_Open / SCL_Close). */

#include "saturn/types.h"
#include "baroque/sys.h"

void SCL_Open(void)
{
    g_aaa_scl_process &= ~1U;
}

void SCL_Close(void)
{
    g_aaa_scl_process |= 1U;
}
