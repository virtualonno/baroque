#if !defined(SATURN_SCL_H)
#define SATURN_SCL_H

#include "saturn/vdp2.h"

/* SBL accesses aligned pairs of shadow registers with one longword move.
 * These are WRAM fields, not longword accesses to the VDP2 I/O bus. */
typedef struct SclWindowMap {
    Uint16 regs[0xD8 / 2];
    Uint32 line0, line1;
} SclWindowMap;

/* The resident SCL shadow stops at the 0x100-byte priority-register
 * boundary; the hardware VDP2 map continues with color-calculation
 * registers after that boundary. */
typedef struct SclShadowRegs {
    Uint16 tvmd, exten, tvstat, vrsize, hcnt, vcnt, pad_0x0c, ramctl;
    Uint16 cyca0l, cyca0u, cyca1l, cyca1u, cycb0l, cycb0u, cycb1l, cycb1u;
    Uint16 bgon, mzctl, sfsel, sfcode, chctla, chctlb, bmpna, bmpnb;
    Uint16 pncn0, pncn1, pncn2, pncn3, pncr, plsz, mpofn, mpofr;
    Uint16 mpabn0, mpcdn0, mpabn1, mpcdn1, mpabn2, mpcdn2, mpabn3, mpcdn3;
    Uint16 mpabra, mpcdra, mpefra, mpghra, mpijra, mpklra, mpmnra, mpopra;
    Uint16 mpabrb, mpcdrb, mpefrb, mpghrb, mpijrb, mpklrb, mpmnrb, mpoprb;
    Uint16 scxin0, scxdn0, scyin0, scydn0, zmxin0, zmxdn0, zmyin0, zmydn0;
    Uint16 scxin1, scxdn1, scyin1, scydn1, zmxin1, zmxdn1, zmyin1, zmydn1;
    Uint16 scxn2, scyn2, scxn3, scyn3, zmctl, scrctl, vcstau, vcstal;
    Uint16 lsta0u, lsta0l, lsta1u, lsta1l, lctau, lctal, bktau, bktal;
    Uint16 rpmd, rprctl, ktctl, ktaof, ovpnra, ovpnrb, rptau, rptal;
    Uint16 wpsx0, wpsy0, wpex0, wpey0, wpsx1, wpsy1, wpex1, wpey1;
    Uint16 wctla, wctlb, wctlc, wctld;
    Uint32 lwta0, lwta1;
    Uint16 spctl, sdctl, craofa, craofb, lnclen, sfprmd, ccctl, sfccmd;
    Uint16 prisa, prisb, prisc, prisd, prina, prinb, prir, pad_0xfe;
} SclShadowRegs;

typedef union SclShadow {
    SclShadowRegs regs;
    SclWindowMap window;
    struct {
        Uint16 screen[0x70 / 2];
        Fixed32 x0, y0, zoom_x0, zoom_y0;
        Fixed32 x1, y1, zoom_x1, zoom_y1;
        Uint16 x2, y2, x3, y3;
        Uint16 zoom_ctrl, scroll_ctrl;
        Uint32 cell_table;
        Uint32 line_table0, line_table1;
        Uint32 line_color, back_screen;
        Uint16 rotation[6];
        Uint32 rotation_table;
    } pairs;
} SclShadow;

extern SclShadow g_scl_scroll_shadow;
extern Uint16 g_scl_ccrsa_shadow[16];
extern Uint8 g_scl_rot_table_a[96];
extern Uint8 g_scl_rot_table_b[96];
extern Uint32 g_scl_color_buffer[1024];
/* The color-calculation tail is the adjacent g_scl_ccrsa_shadow block;
 * this view spans both resident shadow objects without enlarging the first. */
#define SCL_REGS  (*(Vdp2Regs *)&g_scl_scroll_shadow.regs)
#define SCL_PAIRS g_scl_scroll_shadow.pairs

/* The two halves of each VDP2 bank can serve different rotation data. */
typedef struct SclRotationConfig {
    Uint16 split_a;
    Uint16 split_b;
    Uint16 bank_a0;
    Uint16 bank_a1;
    Uint16 bank_b0;
    Uint16 bank_b1;
    Uint16 mode;
} SclRotationConfig;

void SCL_Open(void);
void SCL_Close(void);

void SCL_OpenColor(void);
void SCL_OpenGroup16(void);
void SCL_OpenCopy(void);
void SCL_DisplayFrame(void);
void SCL_SetFrameInterval(void);
void SCL_SetColRamMode(Sint32 mode);
void SCL_SetBankA(Uint16 split);
void SCL_SetBankB(Uint16 split);
void SCL_SetBack(Sint32 mode, Sint32 color);
Uint16 SCL_CycleMask(Uint16 bank);
Uint32 SCL_ReserveCycle(Uint32 *pattern);
Uint32 SCL_AssignCycle(Uint32 *pattern, Uint32 code, Uint32 excluded);
void SCL_CopyWords(Uint16 *dst, const Uint16 *src, Uint32 count);
void SCL_EnableDisplay(Uint16 surfaces);
void SCL_SetDisplay(Uint16 surfaces);
void SCL_DisableDisplay(Uint16 surfaces);
void SCL_InitConfigTb(SclConfig *cfg);

void SCL_SetRotationBanks(Uint16 bank_a0, Uint16 bank_a1, Uint16 bank_b0, Uint16 bank_b1);
void SCL_SetScreenOverPattern(Uint16 surfaces, Uint16 pattern);
void SCL_SetRotationMode(Uint16 mode);
void SCL_CopyRotationTable(Uint8 *table, Uint16 surface);
void SCL_InitRotationConfig(SclRotationConfig *cfg);
void SCL_SetRotationConfig(const SclRotationConfig *cfg);

void SCL_EnableVerticalCellScroll(Uint16 surfaces);
void SCL_DisableVerticalCellScroll(Uint16 surfaces);
Uint16 SCL_GetVerticalCellScroll(Uint16 surface);
void SCL_SetVerticalCellTable(Uint8 *table);
Uint8 *SCL_GetVerticalCellTable(void);
void SCL_SetPositionX(Uint16 surfaces, Uint16 x);
void SCL_SetPositionY(Uint16 surfaces, Uint16 y);
void SCL_SetPosition(Sint32 surface, Fixed32 x, Fixed32 y);
void SCL_SetScaleX(Uint16 surfaces, Fixed32 scale);
void SCL_SetScaleY(Uint16 surfaces, Fixed32 scale);
void SCL_SetWindowScale(Sint32 surface, Fixed32 sx, Fixed32 sy);
void SCL_SetReduction(Uint16 surfaces, Uint16 mode);
Uint16 SCL_GetReduction(Uint16 surface);
void SCL_SetLineScrollTable(Uint16 surfaces, Uint8 *table);
void SCL_SetWindowPos(Uint16 surfaces, Sint32 sx, Sint32 sy, Sint16 x, Sint16 y);

Sint32 SCL_CopyReg(void *dst, const void *src, Sint32 bytes);
void SCL_Vdp2Init(void);
void SCL_CopyVram(void *dst, const void *src, Uint32 bytes);
void SCL_CopyPlane(Uint16 surface, Uint16 plane, const void *src, Uint32 bytes);

void SCL_EnableAutoCopy(void);
void SCL_DisableAutoCopy(void);
void SCL_CloseColor(void);
void SCL_CloseGroup16(void);
void SCL_CloseCopy(void);
Uint16 SCL_GetColRamMode(void);
Uint16 SCL_GetBankA(void);
Uint16 SCL_GetBankB(void);
void SCL_SetBackScreen(Uint16 *table, const Uint16 *colors, Uint16 count);
void SCL_SetLineColor(Uint16 *table, const Uint16 *colors, Uint16 count);
void SCL_WriteRegisters(void);
void SCL_FlushUpdates(void);
void SCL_QueueCopy(void *dst, const void *src, Uint32 bytes);
void SCL_AssignVerticalCycle(Uint16 surface, Uint16 *pattern);

void SCL_SetCharacter(Uint16 surfaces, Uint16 color, Uint16 bitmap, Uint16 size);
Uint16 SCL_GetColorMode(Uint16 surface);
Uint16 SCL_GetBitmapMode(Uint16 surface);
Uint16 SCL_GetCharSize(Uint16 surface);
void SCL_SetPatternSize(Uint16 surfaces, Uint16 value);
Uint16 SCL_GetPatternSize(Uint16 surface);
void SCL_SetPatternControl(Uint16 surfaces, Uint16 flip, Uint16 priority,
                           Uint16 color, Uint16 palette, Uint16 character);
Uint16 SCL_GetFlipMode(Uint16 surface);
void SCL_SetCharacterBase(Uint16 surfaces, Uint16 value);
Uint16 SCL_GetCharacterBase(Uint16 surface);
void SCL_SetPlaneSize(Uint16 surfaces, Uint16 value);
Uint16 SCL_GetPlaneSize(Uint16 surface);
void SCL_SetScreenOver(Uint16 surfaces, Uint16 value);
Uint16 SCL_PageBytes(Uint16 surface);
Uint16 SCL_PageNumber(Uint16 surface, const void *address);
Uint16 SCL_GetMapOffset(Uint16 surface);

void SCL_SetMapOffset(Uint16 surfaces, Uint16 page);
void SCL_SetPlanePage(Uint16 surface, Uint16 plane, Uint16 page);
Uint16 SCL_GetPlanePage(Uint16 surface, Uint16 plane);
void SCL_SetMap(Uint16 surface, const void *address);
Uint8 *SCL_GetPageAddress(Uint16 surface, Uint16 plane);
Uint16 SCL_PlaneIndex(Uint16 plane);
Uint8 *SCL_GetPlaneAddress(Uint16 surface, Uint16 plane);
Uint8 *SCL_GetSecondPlane(Uint16 surface, Uint16 plane);

void SCL_EnableLineColor(Uint16 surfaces);
void SCL_DisableLineColor(Uint16 surfaces);
void SCL_SetColorOffset(Uint16 surface, Uint16 offset);
Uint16 SCL_GetColorOffset(Uint16 surface);
Uint8 *SCL_ColorAddress(Uint16 surface);
void SCL_SetColorBuffer(Uint16 index, const void *colors, Uint16 count, Uint16 surface);
void SCL_FillColorBuffer(Uint16 index, Rgb15 color, Uint16 count, Uint16 surface);
void SCL_SetColRam(Uint16 index, const void *src, Uint16 count, Uint16 surface);
void SCL_FillColRam(Uint16 index, Rgb15 color, Uint16 count, Uint16 surface);

extern Uint32 g_scl_line_window_0, g_scl_line_window_1;
extern Uint16 g_scl_nbg0_flip, g_scl_nbg1_flip, g_scl_nbg2_flip, g_scl_nbg3_flip;
extern Uint16 g_scl_nbg0_pattern_ctrl, g_scl_nbg1_pattern_ctrl;
extern Uint16 g_scl_nbg2_pattern_ctrl, g_scl_nbg3_pattern_ctrl;
void SCL_SetWindow(Uint16 window, Uint16 left, Uint16 top, Uint16 right, Uint16 bottom);
void SCL_SetWindowX(Uint16 window, Uint16 start, Uint16 end);
void SCL_SetWindowY(Uint16 window, Uint16 start, Uint16 end);
void SCL_EnableWindow(Uint16 surfaces, Uint16 windows);
void SCL_DisableWindow(Uint16 surfaces, Uint16 windows);
void SCL_SetWindowMode(Uint16 surfaces, Uint16 windows, Uint16 logic, Uint16 area);
void SCL_SetLineWindowTable(Uint16 windows, Uint32 address);
void SCL_EnableLineWindow(Uint16 windows);
void SCL_DisableLineWindow(Uint16 windows);
void SCL_EnableColMix(Uint16 surfaces);
void SCL_DisableColMix(Uint16 surfaces);
void SCL_SetColMixMode(Uint16 ccmd, Uint16 exccen, Uint16 ccrtmd);
void SCL_SetColMixRate(Uint16 surfaces, Uint16 rate);

#define SCL_EXPAND_COLOR(c) ((((c) & 0x7C00) << 9) | (((c) & 0x03E0) << 6) | \
                             (((c) & 0x001F) << 3) | (((c) & 0x8000UL) << 16))

/* VDP2 display mode, character color depth, and zoom reduction selectors. */
enum {
    SCL_INTERLACE_NONE = 0,
    SCL_INTERLACE_SINGLE = 1,
    SCL_INTERLACE_DOUBLE = 2,
    SCL_NON_INTER  = SCL_INTERLACE_NONE,
    SCL_224LINE    = 0,
    SCL_240LINE    = 1,
    SCL_256LINE    = 2,
    SCL_HORIZONTAL_NORMAL_A = 0,
    SCL_NORMAL_B   = 1,
    SCL_HORIZONTAL_HI_A = 2,
    SCL_HORIZONTAL_HI_B = 3,
    SCL_HORIZONTAL_WIDE_A = 4,
    SCL_HORIZONTAL_WIDE_B = 5,
    SCL_HORIZONTAL_EXWIDE_A = 6,
    SCL_HORIZONTAL_EXWIDE_B = 7,
    SCL_SURFACE_NONE = 0
};

enum {
    SCL_COL_TYPE_16      = 0,
    SCL_COL_TYPE_256     = 1,
    SCL_COL_TYPE_2048    = 2,
    SCL_COL_TYPE_32768   = 3,
    SCL_COL_TYPE_16777216 = 4
};

enum {
    SCL_REDUCE_NONE    = 0,
    SCL_REDUCE_HALF    = 1,
    SCL_REDUCE_QUARTER = 2
};

enum {
    SCL_CYCLE_NBG0 = 0,
    SCL_CYCLE_NBG1 = 1,
    SCL_CYCLE_NBG2 = 2,
    SCL_CYCLE_NBG3 = 3
};

/* SCL page-size selectors returned by SCL_GetPlaneSize. */
enum {
    SCL_PAGE_SIZE_1 = 0,
    SCL_PAGE_SIZE_2 = 1,
    SCL_PAGE_SIZE_4 = 2,
    SCL_PAGE_SIZE_8 = 3
};

/* Plane masks accepted by SCL_PlaneIndex and related map helpers. */
enum {
    SCL_PLANE_NBG0_A = 0x0001,
    SCL_PLANE_NBG1_A = 0x0002,
    SCL_PLANE_NBG2_A = 0x0004,
    SCL_PLANE_NBG3_A = 0x0008,
    SCL_PLANE_RBG0_A = 0x0010,
    SCL_PLANE_RBG1_A = 0x0020,
    SCL_PLANE_NBG0_B = 0x0040,
    SCL_PLANE_NBG1_B = 0x0080,
    SCL_PLANE_NBG2_B = 0x0100,
    SCL_PLANE_NBG3_B = 0x0200,
    SCL_PLANE_RBG0_B = 0x0400,
    SCL_PLANE_RBG1_B = 0x0800,
    SCL_PLANE_ROTATION_A = 0x1000,
    SCL_PLANE_ROTATION_B = 0x2000,
    SCL_PLANE_EXTENDED_A = 0x4000,
    SCL_PLANE_EXTENDED_B = 0x8000
};

#endif
