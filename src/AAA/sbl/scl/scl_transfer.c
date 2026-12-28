#include "video_data.h"
#include "saturn/scl.h"
#include "saturn/dma.h"

volatile Vdp2Regs *g_scl_register_base __attribute__((section(".cbss"))) = 0;
volatile SclTransfer g_scl_copy_queue[8] __attribute__((section(".b0"))) = { 0 };

Uint8 g_scl_rot_table_b[96] __attribute__((section(".xbss"))) = { 0 };
Uint16 g_scl_nbg2_flip __attribute__((section(".xbss"))) = 0;
Uint16 g_scl_nbg0_flip __attribute__((section(".xbss"))) = 0;
SclTransfer *g_scl_dma_read __attribute__((section(".xbss"))) = 0;
Uint8 g_scl_rot_table_a[96] __attribute__((section(".b5"))) = { 0 };
Uint16 g_scl_nbg2_pattern_ctrl __attribute__((section(".b5"))) = 0;
Uint16 g_scl_nbg1_pattern_ctrl __attribute__((section(".b5"))) = 0;
SclShadow g_scl_scroll_shadow __attribute__((section(".b1"))) = { 0 };
Uint16 g_scl_ccrsa_shadow[16] __attribute__((section(".b1"))) = { 0 };
SclTransfer *g_scl_dma_tail __attribute__((section(".b1"))) = 0;
Uint16 g_scl_nbg1_flip __attribute__((section(".b1"))) = 0;
Uint16 g_scl_nbg0_pattern_ctrl __attribute__((section(".b1"))) = 0;
SclPlaneSet g_scl_normal_planes[4] __attribute__((section(".b2"))) = { 0 };
SclRotationSet g_scl_rotation_planes[2] __attribute__((section(".b2"))) = { 0 };
Uint16 g_scl_nbg3_flip __attribute__((section(".b2"))) = 0;

SclTransfer g_dma_queue[320] __attribute__((section(".b3"))) = { 0 };
Uint16 g_scl_nbg3_pattern_ctrl __attribute__((section(".b3"))) = 0;
Uint32 g_scl_color_buffer[1024] __attribute__((section(".b4"))) = { 0 };

void SCL_OpenColor(void)
{
    g_aaa_scl_process &= ~4U;
}

void SCL_CloseColor(void)
{
    g_aaa_scl_process |= 4;
}

void SCL_OpenGroup16(void)
{
    g_aaa_scl_process &= ~16U;
}

void SCL_CloseGroup16(void)
{
    g_aaa_scl_process |= 16;
}

void SCL_OpenCopy(void)
{
    g_aaa_scl_process &= ~2U;
}

void SCL_CloseCopy(void)
{
    g_aaa_scl_process |= 2;
}

#define COPY_COUNT scl_copy_count
#define COPY_QUEUE g_scl_copy_queue
#define DMA_QUEUE g_dma_queue
#define DMA_COUNT scl_dma_count
#define DMA_TAIL g_scl_dma_tail
#define DMA_DONE g_dma_master_done[1]

extern void SCL_ResetRegisters(void);

/* Pending copies of the same shadow block share the longest extent. */
Sint32 SCL_CopyReg(void *dst, const void *src, Sint32 bytes)
{
    Uint16 i;

    if (COPY_COUNT == 8) {
        return FALSE;
    }
    SCL_OpenCopy();
    bytes = (Uint32)bytes >> 2;
    if (!COPY_COUNT) {
        COPY_QUEUE[COPY_COUNT].dst = dst;
        COPY_QUEUE[COPY_COUNT].src = src;
        COPY_QUEUE[COPY_COUNT].words = bytes;
        COPY_COUNT++;
    } else {
        for (i = 0; i < COPY_COUNT; i++) {
            if (COPY_QUEUE[i].dst == dst && COPY_QUEUE[i].src == src) {
                if (COPY_QUEUE[i].words < (Uint32)bytes) {
                    COPY_QUEUE[i].words = bytes;
                }
                i = 0xFFFF;
                break;
            }
        }
        if (i != 0xFFFF) {
            COPY_QUEUE[COPY_COUNT].dst = dst;
            COPY_QUEUE[COPY_COUNT].src = src;
            COPY_QUEUE[COPY_COUNT].words = bytes;
            COPY_COUNT++;
        }
    }
    SCL_CloseCopy();
    return TRUE;
}

void SCL_QueueCopy(void *dst, const void *src, Uint32 bytes)
{
    Uint32 mask, sr;

    /* The original nonvolatile full-queue check spins without reloading. */
    while (DMA_COUNT == 320) {
    }
    bytes >>= 2;
    mask = (sh2_get_sr() & 0xF0UL) >> 4;
    sh2_set_imask(15);
    if (!DMA_DONE) {
        DMA_TAIL->dst = dst;
        DMA_TAIL->src = src;
        DMA_TAIL->words = bytes;
        DMA_TAIL++;
        DMA_COUNT++;
        if (DMA_TAIL >= DMA_QUEUE + 320) {
            DMA_TAIL = DMA_QUEUE;
        }
        sr = sh2_get_sr();
        sr &= ~0xF0UL;
        sr |= mask << 4;
        sh2_set_sr(sr);
    } else {
        sr = sh2_get_sr();
        sr &= ~0xF0UL;
        sr |= mask << 4;
        sh2_set_sr(sr);
        DMA_CpuCopyChannel1(dst, src, bytes);
    }
}

/* A table of one color is constant across the screen. Longer tables
 * advance once per display line. VRAM pointers are word addresses. */
void SCL_SetBackScreen(Uint16 *table, const Uint16 *colors, Uint16 count)
{
    SCL_Open();
    SCL_CopyWords(table, colors, count);
    SCL_PAIRS.back_screen = ((Uint32)table - VDP2_VRAM_BASE) >> 1;
    if (count == 1) {
        SCL_PAIRS.back_screen &= 0x7FFFFFFFUL;
    } else {
        SCL_PAIRS.back_screen |= 0x80000000UL;
    }
    SCL_Close();
}

void SCL_Vdp2Init(void)
{
    Uint16 black = 0;

    SCL_ResetRegisters();
    SCL_SetBackScreen((Uint16 *)(VDP2_VRAM_BASE + 0x7FFFE), &black, 1);
    g_scl_dma_tail = DMA_QUEUE;
    g_scl_dma_read = DMA_QUEUE;
    scl_dma_count = 0;
}

#define WINDOW_MAP (g_scl_scroll_shadow.window)

extern volatile Vdp2Regs *g_scl_register_base;

void SCL_ResetRegisters(void)
{
    SCL_Open();
    g_scl_register_base = VDP2_REGS;
    SCL_REGS.tvmd = SCL_REGS.exten = SCL_REGS.vrsize = 0;
    SCL_REGS.ramctl = 0x2000;
    SCL_REGS.cyca0l = SCL_REGS.cyca0u = SCL_REGS.cyca1l = SCL_REGS.cyca1u =
        SCL_REGS.cycb0l = SCL_REGS.cycb0u = SCL_REGS.cycb1l = SCL_REGS.cycb1u = 0xffff;
    SCL_REGS.bgon = SCL_REGS.mzctl = SCL_REGS.sfsel = SCL_REGS.sfcode = 0;

    /* Character, pattern name and map settings for all six planes. */
    SCL_REGS.chctla = SCL_REGS.chctlb = SCL_REGS.bmpna = SCL_REGS.bmpnb =
        SCL_REGS.pncn0 = SCL_REGS.pncn1 = SCL_REGS.pncn2 = SCL_REGS.pncn3 =
        SCL_REGS.pncr = SCL_REGS.plsz = SCL_REGS.mpofn = SCL_REGS.mpofr =
        SCL_REGS.mpabn0 = SCL_REGS.mpcdn0 = SCL_REGS.mpabn1 = SCL_REGS.mpcdn1 =
        SCL_REGS.mpabn2 = SCL_REGS.mpcdn2 = SCL_REGS.mpabn3 = SCL_REGS.mpcdn3 =
        SCL_REGS.mpabra = SCL_REGS.mpcdra = SCL_REGS.mpefra = SCL_REGS.mpghra =
        SCL_REGS.mpijra = SCL_REGS.mpklra = SCL_REGS.mpmnra = SCL_REGS.mpopra =
        SCL_REGS.mpabrb = SCL_REGS.mpcdrb = SCL_REGS.mpefrb = SCL_REGS.mpghrb =
        SCL_REGS.mpijrb = SCL_REGS.mpklrb = SCL_REGS.mpmnrb = SCL_REGS.mpoprb = 0;

    SCL_PAIRS.x0 = SCL_PAIRS.y0 = 0;
    SCL_PAIRS.zoom_x0 = SCL_PAIRS.zoom_y0 = 0x10000;
    SCL_PAIRS.x1 = SCL_PAIRS.y1 = 0;
    SCL_PAIRS.zoom_x1 = SCL_PAIRS.zoom_y1 = 0x10000;
    SCL_REGS.scxn2 = SCL_REGS.scyn2 = SCL_REGS.scxn3 = SCL_REGS.scyn3 =
        SCL_REGS.zmctl = SCL_REGS.scrctl = 0;
    SCL_PAIRS.cell_table = SCL_PAIRS.line_table0 = SCL_PAIRS.line_table1 =
        SCL_PAIRS.line_color = SCL_PAIRS.back_screen = 0;
    SCL_REGS.rpmd = SCL_REGS.rprctl = SCL_REGS.ktctl = SCL_REGS.ktaof =
        SCL_REGS.ovpnra = SCL_REGS.ovpnrb = 0;
    SCL_PAIRS.rotation_table = 0;
    SCL_REGS.wpsx0 = SCL_REGS.wpsy0 = SCL_REGS.wpex0 = SCL_REGS.wpey0 =
        SCL_REGS.wpsx1 = SCL_REGS.wpsy1 = SCL_REGS.wpex1 = SCL_REGS.wpey1 =
        SCL_REGS.wctla = SCL_REGS.wctlb = SCL_REGS.wctlc = SCL_REGS.wctld = 0;
    WINDOW_MAP.line0 = WINDOW_MAP.line1 = 0;
    SCL_REGS.spctl = 0x20;
    SCL_REGS.sdctl = SCL_REGS.craofa = SCL_REGS.craofb = SCL_REGS.lnclen =
        SCL_REGS.sfprmd = SCL_REGS.ccctl = SCL_REGS.sfccmd = 0;
    SCL_REGS.prisa = 0x303;
    SCL_REGS.prisb = 0x303;
    SCL_REGS.prisc = 0x303;
    SCL_REGS.prisd = 0x303;
    SCL_REGS.prina = 0x303;
    SCL_REGS.prinb = 0x303;
    SCL_REGS.prir = 3;
    SCL_REGS.ccrsa = SCL_REGS.ccrsb = SCL_REGS.ccrsc = SCL_REGS.ccrsd =
        SCL_REGS.ccrna = SCL_REGS.ccrnb = SCL_REGS.ccrr = SCL_REGS.ccrlb =
        SCL_REGS.clofen = SCL_REGS.clofsl = SCL_REGS.coar = SCL_REGS.coag =
        SCL_REGS.coab = SCL_REGS.cobr = SCL_REGS.cobg = SCL_REGS.cobb = 0;
    SCL_Close();
}

#define SCL_PROCESS g_aaa_scl_process

void SCL_WriteRegisters(void)
{
    VDP2_REG_TVMD = SCL_REGS.tvmd;
    VDP2_REG_EXTEN = SCL_REGS.exten;
    VDP2_REG_VRSIZE = SCL_REGS.vrsize;
    DMA_CopyHalfwords(&VDP2_REGS->ramctl, &SCL_REGS.ramctl, 120);
    DMA_CopyHalfwords(VDP2_REG_CCRSA, g_scl_ccrsa_shadow, 16);
}

/* Flush pending register, color RAM and queued shadow copies in that order. */
void SCL_FlushUpdates(void)
{
    if (SCL_PROCESS & 0x8000)
        return;
    if (SCL_PROCESS & 1)
        SCL_WriteRegisters();
    if (SCL_PROCESS & 4) {
        if (SCL_GetColRamMode())
            scl_copy_longwords(VDP2_CRAM_U32, g_scl_color_buffer, 1024);
        else
            scl_copy_longwords(VDP2_CRAM_U32, g_scl_color_buffer, 512);
    }
    if (SCL_PROCESS & 2) {
        while (COPY_COUNT) {
            COPY_COUNT--;
            scl_copy_longwords(COPY_QUEUE[COPY_COUNT].dst, COPY_QUEUE[COPY_COUNT].src,
                                COPY_QUEUE[COPY_COUNT].words);
        }
    }
    SCL_PROCESS &= ~7U;
}
