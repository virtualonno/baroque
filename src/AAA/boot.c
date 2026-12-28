/*
 * Resident kernel C bootstrap, BSS clear, main overlay dispatcher, overlay
 * arena clear, and disc file count query.
 */

#include "saturn/types.h"
#include "saturn/sh2.h"
#include "saturn/scl.h"
#include "baroque/sys.h"
#include "sys/impure.inc"

Uint8 g_aaa_mono_bgm __attribute__((section(".cbss"))) = 0;
Fixed32 g_aaa_proj_max_y __attribute__((section(".b0"))) = 0;

extern int main(void);

void aaa_entry(void)
{
    aaa_clear_bss();
    ((void (*)(void))main)();
    for (;;) {
    }
}

void aaa_clear_bss(void)
{
    Uint8 *p;

    for (p = g_aaa_bss_start; p < g_aaa_bss_end; p++) {
        *p = 0U;
    }
}

int main(void)
{
    Uint32 *work;

    sh2_set_imask(0);
    (*SYS_CHGSYSCK_VEC)(1);
    DMA_ScuInit();
    aaa_reset_hardware_state();
    SCL_Vdp2Init();
    SCL_SetDisplayMode(SCL_NON_INTER, SCL_224LINE, SCL_NORMAL_B);
    SCL_SetColRamMode(0);
    SPR_2Initial();
    aaa_sound_init_work(0);
    aaa_system_boot_audio();

    for (work = (Uint32 *)BAROQUE_WORK_RAM_ADDR;
         work <= (Uint32 *)BAROQUE_WORK_RAM_END;
         work++) {
        *work = 0UL;
    }

    *(Uint16 *)BAROQUE_OVERLAY_SEL_ADDR = BAROQUE_OVERLAY_CPK;

    for (;;) {
        sh2_set_imask(0);
        aaa_clear_overlay();
        aaa_overlay_reset_audio();

        switch (*(Uint16 *)BAROQUE_OVERLAY_SEL_ADDR) {
        case BAROQUE_OVERLAY_BRQ:
            aaa_load_disc_file(BAROQUE_FID_BRQ, (Uint8 *)BAROQUE_OVERLAY_BASE);
            CSH_Init();
            ((void (*)(void))BAROQUE_OVERLAY_BASE)();
            break;
        case BAROQUE_OVERLAY_BRIGHT:
            aaa_load_disc_file(BAROQUE_FID_BRIGHT, (Uint8 *)BAROQUE_OVERLAY_BASE);
            CSH_Init();
            ((void (*)(void))BAROQUE_OVERLAY_BASE)();
            break;
        default:
            aaa_load_disc_file(BAROQUE_FID_CPK, (Uint8 *)BAROQUE_OVERLAY_BASE);
            CSH_Init();
            ((void (*)(void))BAROQUE_OVERLAY_BASE)();
            break;
        }

        aaa_reset_hardware_state();
    }
}

void aaa_clear_overlay(void)
{
    Uint8 *p;

    for (p = (Uint8 *)BAROQUE_OVERLAY_BASE; p != (Uint8 *)BAROQUE_OVERLAY_END; p++) {
        *p = 0U;
    }
}

Sint32 aaa_get_file_count(void)
{
    return 139;
}
