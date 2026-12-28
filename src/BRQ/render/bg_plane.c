#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "baroque/bright.h"

/* 06062648 */
void brq_configure_bg_plane(void)
{
    SclConfig cfg;
    Uint16 i;

    SCL_InitConfigTb(&cfg);
    cfg.dispenbl = 1;
    cfg.bmpsize = 1;
    cfg.coltype = 1;
    cfg.datatype = 4;
    cfg.mapover = 3;
    for (i = 0; i < 4; i++)
        cfg.plate_addr[i] = 0x25e60000;
    SCL_SetConfig(2, &cfg);
    SCL_SetReduction(2, 1);
    SCL_SetPosition(2, 0, 0);
    SCL_SetPriority(2, 5);
    SCL_SetCycleTable();
}
