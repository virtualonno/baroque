#include "../scl/video_data.h"
#include "saturn/per.h"
#include "saturn/spr.h"
#include "saturn/scl.h"
#include "saturn/cdc.h"
#include "saturn/hw.h"
#include "baroque/audio.h"
#include "baroque/sys.h"
#include "saturn/int.h"
#include "saturn/scu.h"
#include "saturn/vdp1.h"
#include "saturn/sh2.h"

volatile Uint16 g_per_frame_period __attribute__((section(".cbss"))) = 0;
volatile Uint16 g_per_frame_mode __attribute__((section(".cbss"))) = 0;
volatile Uint16 g_per_frame_auto __attribute__((section(".cbss"))) = 0;
volatile Uint16 g_per_frame_ticks __attribute__((section(".cbss"))) = 0;
volatile Uint16 g_per_frame_change __attribute__((section(".cbss"))) = 0;
volatile Uint16 g_per_frame_wait __attribute__((section(".cbss"))) = 0;
volatile Uint32 g_per_vblank_pending __attribute__((section(".cbss"))) = 0;
volatile Uint16 g_per_vblank_count __attribute__((section(".cbss"))) = 0;
volatile Uint16 g_per_vblank_last __attribute__((section(".cbss"))) = 0;
volatile Uint16 g_per_vblank_in_busy __attribute__((section(".cbss"))) = 0;
volatile Uint16 g_per_vblank_out_busy __attribute__((section(".cbss"))) = 0;
CdcStatus g_aaa_vblank_cd_status __attribute__((section(".cbss"))) = { 0 };
Uint8 g_aaa_per_enabled __attribute__((section(".xbss"))) = 0;
volatile Uint16 g_per_frame_delta __attribute__((section(".xbss"))) = 0;
Uint32 g_aaa_per_samples __attribute__((section(".xbss"))) = 0;

#define FRAME_INTERVAL  spr_frame_interval
#define FRAME_PERIOD    g_per_frame_period
#define FRAME_MODE      g_per_frame_mode
#define FRAME_AUTO      g_per_frame_auto
#define FRAME_TICKS     g_per_frame_ticks
#define FRAME_CHANGE    g_per_frame_change
#define FRAME_WAIT      g_per_frame_wait
#define VBLANK_PENDING  g_per_vblank_pending
#define VBLANK_COUNT    g_per_vblank_count
#define VBLANK_LAST     g_per_vblank_last
#define VBLANK_IN_BUSY  g_per_vblank_in_busy
#define VBLANK_OUT_BUSY g_per_vblank_out_busy
#define PER_ENABLED     g_aaa_per_enabled
#define FRAME_DELTA     g_per_frame_delta
#define SPR_TVMR        g_spr_vdp1_regs.tvmr
#define SPR_FBCR        g_spr_vdp1_regs.fbcr
#define VDP1_TVMR       VDP1_REG_TVMR
#define VDP1_FBCR       VDP1_REG_FBCR

/* This handler reads spr_display_enabled and spr_list_open together. */
#define FRAME_ENABLED   (*(SaturnUint32Alias *)&spr_display_enabled)
#define VDP1_EDSR       VDP1_REG_EDSR

#define BIOS_EXIT       SATURN_BIOS_EXIT

/* The overlays enable PCM ticks during VBlank through this flag. */
Uint16 g_aaa_vblank_flag __attribute__((section(".data"))) = 0;

void PER_IntInit(Uint32 value)
{
    Uint16 interval = value;

    FRAME_INTERVAL = interval;
    if (interval == 0 || interval == 1) {
        FRAME_MODE = 2;
        FRAME_AUTO = 0;
        FRAME_PERIOD = interval;
        VDP1_FBCR = SPR_FBCR;
    } else {
        if (interval == 0xFFFF) {
            FRAME_MODE = 0;
            FRAME_AUTO = 0;
            FRAME_PERIOD = interval;
        } else if (interval == 0xFFFE) {
            FRAME_MODE = 1;
            FRAME_AUTO = 0;
            FRAME_PERIOD = interval;
        } else {
            FRAME_MODE = 3;
            if (interval >> 15) {
                FRAME_AUTO = 0;
            } else {
                FRAME_AUTO = 1;
            }
            FRAME_PERIOD = interval & 0x7FFF;
            FRAME_TICKS = 0;
        }
        VDP1_FBCR = SPR_FBCR | 3;
    }
}

void PER_WaitVblank(void)
{
    if (FRAME_INTERVAL) {
        if (FRAME_INTERVAL & 0x8000) {
            FRAME_WAIT = 1;
            while (FRAME_WAIT) {
            }
            FRAME_DELTA = VBLANK_COUNT - VBLANK_LAST;
            VBLANK_LAST = VBLANK_COUNT;
        } else {
            do {
                FRAME_DELTA = VBLANK_COUNT - VBLANK_LAST;
            } while (FRAME_DELTA < FRAME_PERIOD);
            VBLANK_LAST = VBLANK_COUNT;
        }
    }
}

void PER_InitPeripherals(void)
{
    FRAME_MODE = 2;
    FRAME_AUTO = 0;
    FRAME_PERIOD = 0;
    FRAME_TICKS = 0;
    FRAME_WAIT = 0;
    FRAME_CHANGE = 0;
    VBLANK_COUNT = 0;
    VBLANK_LAST = 0;
    PER_ENABLED = 0;
    VBLANK_IN_BUSY = 0;
    VBLANK_OUT_BUSY = 0;

    INT_CHANGE_SCU_MASK(~0UL, SCU_INT_VBLANK_OUT);
    INT_SET_SCU_VECTOR(0x41, PER_VblankReady);
    INT_CHANGE_SCU_MASK(~SCU_INT_VBLANK_OUT, 0);
    VBLANK_PENDING = 1;
    while (VBLANK_PENDING) {
    }
    INT_CHANGE_SCU_MASK(~0UL, SCU_INT_VBLANK_IN | SCU_INT_VBLANK_OUT);
    INT_SET_SCU_VECTOR(0x40, PER_VBlankIn);
    INT_SET_SCU_VECTOR(0x41, PER_VBlankOut);
    INT_CHANGE_SCU_MASK(~(SCU_INT_VBLANK_IN | SCU_INT_VBLANK_OUT), 0);
    PER_IntInit(1);
    do {
        PER_WaitVblank();
        PER_WaitVblank();
    } while (PER_InitPads());
    PER_WaitVblank();
    PER_WaitVblank();
    PER_ENABLED = 1;
}

void PER_VblankReady(void)
{
    VBLANK_PENDING = 0;
}

void PER_ApplyFrameChange(void)
{
    if (FRAME_CHANGE) {
        if (FRAME_CHANGE == 1 || FRAME_CHANGE == 2) {
            VDP1_FBCR = SPR_FBCR | 3;
        } else if (FRAME_CHANGE == 3) {
            VDP1_TVMR = SPR_TVMR;
        }
        FRAME_WAIT = 0;
        FRAME_CHANGE = 0;
        FRAME_TICKS = 0;
    }
}

void PER_VBlankIn(void)
{
    Uint32 low, high;

    SH2_GET_MACL(low);
    SH2_GET_MACH(high);
    VBLANK_COUNT++;
    if (!VBLANK_IN_BUSY) {
        VBLANK_IN_BUSY++;
        if (FRAME_MODE == 1) {
            if (FRAME_WAIT && FRAME_ENABLED) {
                VDP1_FBCR = g_spr_vdp1_regs.fbcr | 3;
                VDP1_TVMR = g_spr_vdp1_regs.tvmr | 8;
                FRAME_CHANGE = 3;
                PER_ApplyFrameChange();
                SCL_FlushUpdates();
            }
        } else if (FRAME_MODE == 0) {
            if (FRAME_WAIT && FRAME_ENABLED && (VDP1_EDSR & 2)) {
                FRAME_CHANGE = 2;
                PER_ApplyFrameChange();
                SCL_FlushUpdates();
            }
        } else if (FRAME_MODE == 3) {
            FRAME_TICKS++;
            if (FRAME_AUTO == 1) {
                if (FRAME_TICKS >= FRAME_PERIOD - 1 && FRAME_ENABLED) {
                    if (FRAME_TICKS >= FRAME_PERIOD) {
                        FRAME_CHANGE = 1;
                        PER_ApplyFrameChange();
                        SCL_FlushUpdates();
                    } else {
                        VDP1_FBCR = SPR_FBCR | 2;
                    }
                }
            } else if (FRAME_WAIT && FRAME_ENABLED && FRAME_TICKS >= FRAME_PERIOD && (VDP1_EDSR & 2)) {
                FRAME_CHANGE = 1;
                PER_ApplyFrameChange();
                SCL_FlushUpdates();
            }
        } else if (FRAME_ENABLED) {
            FRAME_CHANGE = 4;
            PER_ApplyFrameChange();
            SCL_FlushUpdates();
        }
        VBLANK_IN_BUSY = 0;
    }
    SH2_SET_MACH(high);
    SH2_SET_MACL(low);
}

void PER_VBlankOut(void)
{
    Uint32 low, high;

    SH2_GET_MACL(low);
    SH2_GET_MACH(high);
    if (!VBLANK_OUT_BUSY) {
        VBLANK_OUT_BUSY = 1;
        if (PER_ENABLED) {
            volatile Uint32 *samples;
            PER_UpdatePorts();
            samples = &g_aaa_per_samples;
            (*samples)++;
        }
        if (g_aaa_vblank_flag) {
            aaa_audio_tick_pcm(1);
        }
        aaa_audio_tick_sequences();
        VBLANK_OUT_BUSY = 0;
    }
    CDC_GetStatus(&g_aaa_vblank_cd_status);
    if (g_aaa_vblank_cd_status.status == 6) {
        BIOS_EXIT();
    }
    SH2_SET_MACH(high);
    SH2_SET_MACL(low);
}

void PER_WaitNextFrame(void)
{
    do {
        FRAME_DELTA = VBLANK_COUNT - VBLANK_LAST;
    } while (!FRAME_DELTA);
    VBLANK_LAST = VBLANK_COUNT;
}

void aaa_reset_hardware_state(void)
{
    VBLANK_COUNT = 0;
    VBLANK_LAST = 0;
    INT_CHANGE_SCU_MASK(~0UL, SCU_INT_VBLANK_IN | SCU_INT_VBLANK_OUT);
    INT_SET_SCU_VECTOR(0x40, PER_PollCdVBlank);
    INT_SET_SCU_VECTOR(0x41, PER_VblankOutNop);
    INT_CHANGE_SCU_MASK(~(SCU_INT_VBLANK_IN | SCU_INT_VBLANK_OUT), 0);
}

void PER_PollCdVBlank(void)
{
    Uint32 low, high;

    SH2_GET_MACL(low);
    SH2_GET_MACH(high);
    VBLANK_COUNT++;
    CDC_GetStatus(&g_aaa_vblank_cd_status);
    if (g_aaa_vblank_cd_status.status == 6) {
        BIOS_EXIT();
    }
    SH2_SET_MACH(high);
    SH2_SET_MACL(low);
}

void PER_VblankOutNop(void)
{
}

__asm__(".balignw 4, 0");
