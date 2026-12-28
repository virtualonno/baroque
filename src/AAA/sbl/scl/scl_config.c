#include "saturn/scl.h"

void SCL_InitConfigTb(SclConfig *cfg)
{
    Uint16 i;

    cfg->dispenbl = OFF;
    cfg->charsize = 0;
    cfg->pnamesize = 0;
    cfg->platesize = 0;
    cfg->bmpsize = 0;
    cfg->coltype = 0;
    cfg->datatype = 0;
    cfg->mapover = cfg->mapover_b = 0;
    cfg->flip = cfg->flip_b = 0;
    cfg->patnamecontrl = cfg->patnamecontrl_b = 0;
    for (i = 0; i < 16; i++) {
        cfg->plate_addr[i] = 0;
        cfg->plate_addr_b[i] = 0;
    }
}

void SCL_SetConfig(Sint32 screen, const SclConfig *cfg)
{
    Uint16 surface = screen;
    Uint16 i, page = 0;

    if (cfg->dispenbl)
        SCL_EnableDisplay(surface);
    else
        SCL_DisableDisplay(surface);
    SCL_SetCharacter(surface, cfg->charsize, cfg->pnamesize, cfg->platesize);
    SCL_SetPatternSize(surface, cfg->bmpsize);
    SCL_SetPatternControl(surface, cfg->coltype, (cfg->datatype & 0x200) >> 9,
                          (cfg->datatype & 0x100) >> 8, (cfg->datatype & 0xE0) >> 5,
                          cfg->datatype & 31);
    if (surface == SCL_RBG0 || surface == SCL_RBG1) {
        if (cfg->plate_addr[0]) {
            SCL_SetPlaneSize(SCL_RBG0, cfg->mapover);
            SCL_SetScreenOver(SCL_RBG0, cfg->flip);
            SCL_SetScreenOverPattern(SCL_RBG0, cfg->patnamecontrl);
            for (i = 0; i < 16; i++) {
                page = SCL_PageNumber(surface, (void *)cfg->plate_addr[i]);
                SCL_SetPlanePage(SCL_RBG0, i, page);
            }
            SCL_SetMapOffset(SCL_RBG0, page);
        }
        if (cfg->plate_addr_b[0]) {
            SCL_SetPlaneSize(SCL_RBG1, cfg->mapover_b);
            SCL_SetScreenOver(SCL_RBG1, cfg->flip_b);
            SCL_SetScreenOverPattern(SCL_RBG1, cfg->patnamecontrl_b);
            for (i = 0; i < 16; i++) {
                page = SCL_PageNumber(surface, (void *)cfg->plate_addr_b[i]);
                SCL_SetPlanePage(SCL_RBG1, i, page);
            }
            SCL_SetMapOffset(SCL_RBG1, page);
        }
    } else {
        switch (surface) {
        case SCL_NBG0:
            g_scl_nbg0_flip = cfg->flip;
            g_scl_nbg0_pattern_ctrl = cfg->patnamecontrl;
            break;
        case SCL_NBG1:
            g_scl_nbg1_flip = cfg->flip;
            g_scl_nbg1_pattern_ctrl = cfg->patnamecontrl;
            break;
        case SCL_NBG2:
            g_scl_nbg2_flip = cfg->flip;
            g_scl_nbg2_pattern_ctrl = cfg->patnamecontrl;
            break;
        case SCL_NBG3:
            g_scl_nbg3_flip = cfg->flip;
            g_scl_nbg3_pattern_ctrl = cfg->patnamecontrl;
            break;
        }
        SCL_SetPlaneSize(surface, cfg->mapover);
        for (i = 0; i < 4; i++) {
            page = SCL_PageNumber(surface, (void *)cfg->plate_addr[i]);
            SCL_SetPlanePage(surface, i, page);
        }
        SCL_SetMapOffset(surface, page);
    }
}
