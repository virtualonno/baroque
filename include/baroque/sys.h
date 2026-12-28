#if !defined(BAROQUE_SYS_H)
#define BAROQUE_SYS_H

#include "saturn/types.h"
#include "saturn/sh2.h"
#include "saturn/vdp2.h"
#include "saturn/per.h"

struct BrqPlayerWork;

/*
 * Resident system interface and shared High-WRAM / Low-WRAM memory contracts.
 */

/* Persistent cross-overlay work RAM shared between the resident kernel and overlays */
#define BAROQUE_WORK_RAM_ADDR      0x06001000UL
#define BAROQUE_WORK_RAM_END       0x060037FFUL
#define BAROQUE_OVERLAY_SEL_ADDR   0x06003FFEUL
#define BAROQUE_OVERLAY_SEL        (*(Uint16 *)BAROQUE_OVERLAY_SEL_ADDR)
#define BAROQUE_OVERLAY_BASE       0x06058000UL
#define BAROQUE_OVERLAY_END        0x060F0000UL

/* Stage work begins at the fixed high-WRAM link address shared by floor loads. */
#define BAROQUE_STAGE_BASE         0x060B8000UL
#define BAROQUE_FLOOR_WORK_ADDR    BAROQUE_STAGE_BASE
/* Movie rotation fallback is a fixed link-address contract, not relocatable work RAM. */
#define BAROQUE_MOVIE_ALT_WORK_ADDR 0x060FFE1CUL

/* Overlay selector values written to *(Uint16 *)0x06003FFE before returning to kernel */
#define BAROQUE_OVERLAY_BRQ        0U
#define BAROQUE_OVERLAY_BRIGHT     1U
#define BAROQUE_OVERLAY_CPK        2U

/* Numeric GFS root directory file IDs used by the resident overlay loader */
#define BAROQUE_FID_BRIGHT         59U
#define BAROQUE_FID_BRQ            60U
#define BAROQUE_FID_CPK            69U

/* Low Work RAM staging buffers used across overlays */
#define BAROQUE_LWRAM_PALETTE           0x00203C00UL
#define BAROQUE_LWRAM_FONT_2BPP         0x00220000UL
#define BAROQUE_LWRAM_TEXT_SUBMAP       0x00240400UL
#define BAROQUE_LWRAM_TEXT_SUBMAP_NEXT  0x00240500UL
#define BAROQUE_LWRAM_TEXT_MAP          0x00242000UL
#define BAROQUE_LWRAM_TEXT_CELLS        0x00244000UL
#define BAROQUE_LWRAM_MSG_CELLS         0x00249400UL
#define BAROQUE_LWRAM_UNPACK_BUF        0x0025B000UL
#define BAROQUE_LWRAM_BRIGHT_ASSETS     0x00280000UL
#define BAROQUE_LWRAM_AUDIO_STAGE_ADDR  0x00280000UL
#define BAROQUE_LWRAM_AUDIO_MAP_ADDR    0x00286000UL

#define BAROQUE_LWRAM_TEXT_SUBMAP_U16      ((Uint16 *)BAROQUE_LWRAM_TEXT_SUBMAP)
#define BAROQUE_LWRAM_TEXT_SUBMAP_U32      ((const Uint32 *)BAROQUE_LWRAM_TEXT_SUBMAP)
#define BAROQUE_LWRAM_TEXT_SUBMAP_NEXT_U16 ((Uint16 *)BAROQUE_LWRAM_TEXT_SUBMAP_NEXT)
#define BAROQUE_LWRAM_TEXT_MAP_U16         ((Uint16 *)BAROQUE_LWRAM_TEXT_MAP)
#define BAROQUE_LWRAM_MSG_CELLS_U32        ((const Uint32 *)BAROQUE_LWRAM_MSG_CELLS)
#define BAROQUE_LWRAM_UNPACK_U8            ((Uint8 *)BAROQUE_LWRAM_UNPACK_BUF)
#define BAROQUE_LWRAM_UNPACK_CONST_U8      ((const Uint8 *)BAROQUE_LWRAM_UNPACK_BUF)
#define BAROQUE_LWRAM_AUDIO_STAGE          ((Uint8 *)BAROQUE_LWRAM_AUDIO_STAGE_ADDR)
#define BAROQUE_LWRAM_AUDIO_MAP            ((Uint8 *)BAROQUE_LWRAM_AUDIO_MAP_ADDR)

/* Persistent cross-overlay state header at 0x06001000 */
typedef struct BaroqueWorkRam {
    Uint16 flags;       /* +0x00 Global system flags */
    Uint16 status;      /* +0x02 Overlay exit status (1=saved, 2=reset, 4=active) */
    Uint32 exit_result; /* +0x04 Overlay exit result / mode */
    Fixed32 brightness; /* +0x08 Saved display brightness/gamma scalar */
} BaroqueWorkRam;

/* Disc load list entry processed by aaa_load_file_list */
typedef struct LoadListEntry {
    Uint16 file_id;    /* +0x00 Numeric GFS file ID (0xFFFF terminates list) */
    Uint16 compressed; /* +0x02 1 = LZSS-compressed via scratch buf, 0 = raw load */
    Uint8 *dest;       /* +0x04 Destination RAM address */
} LoadListEntry;

#define LOAD_LIST_END  0xFFFFU

/* Decoded Saturn controller state filled by PER_DecodePad */
typedef struct PadState {
    Uint16 held;            /* +0x00 Currently held buttons (active-high) */
    Uint16 trigger;         /* +0x02 Newly pressed buttons this frame */
    Uint16 release;         /* +0x04 Newly released buttons this frame */
    Uint8  analog_axes[4];  /* +0x06 3D pad analog axes (X, Y, R, L) */
    Uint8  analog_dir_held; /* +0x0A 3D pad analog stick direction (held) */
    Uint8  analog_dir_trig; /* +0x0B 3D pad analog stick direction (trigger) */
    Uint8  analog_dir_rel;  /* +0x0C 3D pad analog stick direction (release) */
    Uint8  pad_id;          /* +0x0D Peripheral ID (PER_ID_DIGITAL / PER_ID_ANALOG) */
} PadState;

/* CRI ADX / GFS CD-block file handle (68 bytes, 16-slot pool at g_adx_cd_files) */
typedef struct GfsHandle {
    Sint8 used, filter, mode;
    unsigned char pad_0x03;
    Sint32 id;           /* +0x04 Unique stream ID */
    Sint32 start_fad;    /* +0x08 File start FAD on disc */
    Sint32 file_size;    /* +0x0C Byte length of open file */
    Sint32 sector_count; /* +0x10 Sector count of open file */
    Sint32 position;
    Sint32 read_start, read_end, read_count, read_offset;
    Sint32 buffer_pos, transfer_pos;
    Sint32 transfer_work[5];
} GfsHandle;

/* Sound / channel table record accessed by aaa_get_sound_entry */
typedef struct SoundTableEntry {
    Sint32 words[9];
} SoundTableEntry;

/* System BIOS clock-change vector slot (Saturn BIOS work area) */
typedef void (*SysClockChangeFn)(Sint32 mode);
#define SYS_CHGSYSCK_VEC ((SysClockChangeFn *)0x06000320UL)

/* Resident globals shared with overlays */
extern Uint8  *g_aaa_bss_start;
extern Uint8  *g_aaa_bss_end;
extern Uint16  g_aaa_vblank_flag;
extern volatile Uint16 g_aaa_scl_process; /* SBL SclProcess flag */
extern Sint16  g_aaa_gfs_busy;
extern void   *g_aaa_sound_work;
extern Fixed32 g_aaa_light_z;
extern Fixed32 g_aaa_cam_ry;
extern Fixed32 g_aaa_light_x;
extern Fixed32 g_aaa_light_y;
extern Fixed32 g_aaa_cam_rz;
extern Fixed32 g_aaa_cam_rx;
extern SoundTableEntry **g_aaa_sound_table;
extern Uint8  *g_aaa_sound_table_aux;
extern Uint16  g_aaa_pad_work[];
extern Vdp2Regs g_scl_vdp2_regs;          /* SBL VDP2 register shadow */
extern Uint32  g_dma_cpu_last_size;
extern Uint8  *g_dma_cpu_last_dst;
extern Uint8  *g_smpc_rtc_ptr;

/* Resident bootstrap & overlay dispatch routines */
extern void   aaa_clear_bss(void);
extern void   aaa_clear_overlay(void);
extern Sint32 aaa_get_file_count(void);
extern SoundTableEntry *aaa_get_sound_entry(Uint16 index);
extern void   aaa_set_sound_tables(SoundTableEntry **primary, Uint8 *aux);
extern void   aaa_set_sound_work(void *work);

/* Resident 3D engine & display setup routines */
extern void aaa_init_3d_system(void);
extern void aaa_set_clip_x(Sint16 min_x, Sint16 max_x);
extern void aaa_set_clip_y(Sint16 min_y, Sint16 max_y);
extern void aaa_set_screen_center(Sint16 cx, Sint16 cy);
extern void aaa_set_proj_scale_x(Fixed32 min_sx, Fixed32 max_sx);
extern void aaa_set_proj_scale_y(Fixed32 min_sy, Fixed32 max_sy);
extern void aaa_set_camera_offset(Fixed32 x, Fixed32 y, Fixed32 z);
extern void aaa_set_light_pos(Fixed32 x, Fixed32 y, Fixed32 z);
extern void aaa_set_camera_rot(Fixed32 rx, Fixed32 ry, Fixed32 rz);
extern void aaa_set_shading_mode(Sint32 mode);
extern void aaa_set_z_range(Fixed32 near_z, Fixed32 far_z);
extern void aaa_set_camera_vectors(const void *parent_node, const Vec3Fx *rot, const Vec3Fx *pos);
extern void aaa_set_brightness_curve(Fixed32 r, Fixed32 g, Fixed32 b, Fixed32 scale,
                                     Sint32 flags, Sint32 min_luma, Fixed32 max_luma);
extern void aaa_set_fog_depth(Fixed32 depth, Sint32 shift);
extern void aaa_begin_3d_frame(void);
extern void aaa_end_3d_frame(void);
extern void *aaa_submit_model(const void *parent, const void *mesh, const Vec3Fx *rot,
                              const Vec3Fx *pos, const Vec3Fx *scale, Sint16 tex_base,
                              Sint16 pal_base, const void *gouraud, Uint16 draw_mode);
extern void *aaa_submit_scene(const void *parent, const void *scene, const Vec3Fx *rot,
                              const Vec3Fx *pos, const Vec3Fx *scale, Sint16 tex_base,
                              Sint16 pal_base, const void *const *gouraud_list);

/* Resident file, unpack, sound, and peripheral routines */
extern void   aaa_load_file_list(const LoadListEntry *list);
extern Sint32 aaa_unpack_lzss(const Uint8 *src, Uint8 *dst);
extern Sint32 aaa_load_disc_file(Uint16 file_id, Uint8 *dest);
extern void   aaa_play_sfx(Uint16 sound_id, Uint32 mode, const void *entity);
extern void   aaa_sound_update(Uint16 stage_id);
extern void   aaa_sound_init_work(Sint32 mode);
extern void   aaa_overlay_reset_audio(void);
extern void   aaa_system_boot_audio(void);

/* Resident Sega GFS (Game File System) routines */
extern GfsHandle *GFS_Open(Sint32 file_id);
extern void       GFS_Close(GfsHandle *hn);
extern Sint32     GFS_GetFileSize(GfsHandle *hn);
extern Sint32     GFS_GetFileSectors(GfsHandle *hn);
extern Sint32     GFS_Fread(GfsHandle *hn, Sint32 nsct, void *buf, Sint32 sbyte);

/* Resident interrupt / SMPC / VDP1 / VDP2 / SBL routines */
extern void   INT_SetScuFunc(void (*fn)(void), Sint32 arg, Sint32 vec);
extern void   SCL_VblankStart(void);
extern void   SPR_InitSlaveSH(void);
extern void   SPR_Initial(void);
extern void   PER_IntInit(Uint32 mask);
extern void   PER_WaitVblank(void);
extern void   PER_InitPeripherals(void);
extern void   aaa_reset_hardware_state(void);
extern PerRecord *PER_GetRawPad(void *work, Sint32 port);
extern void   PER_DecodePad(const PerRecord *raw, PadState *out);
extern void   SPR_2Initial(void);
extern void   SPR_2SetTvMode(Sint32 mode, Sint32 res, Sint32 interlace, Sint32 w, Sint32 h);
extern void   SPR_2SetPalette(Uint16 pal_id, const void *src, Uint16 count);
extern void   SPR_2SetChar(Uint16 char_id, const void *src, Uint16 color_mode,
                           Uint16 w, Uint16 h);
extern void   SPR_2OpenCommand(void);
extern void   SPR_2CloseCommand(void);
extern void   SPR_2SysClip(Sint32 prio, Sint32 max_x, Sint32 max_y);
extern void   SPR_2UserClip(Sint32 prio, Sint32 x0, Sint32 y0, Sint32 x1, Sint32 y1);
extern void   SPR_2LocalCoord(Sint32 prio, Sint32 x, Sint32 y);
extern void   SPR_2DistSpr(Sint32 prio, Sint32 draw_mode, Sint32 color, Sint32 pal_no,
                           Uint16 char_no, const Quad2S *quad, const void *grd);

/* Resident Sega SBL Scroll (SCL), Math (MTH), DMA, and Cache routines */
extern void    SCL_Open(void);
extern void    SCL_Close(void);
extern Sint32  SCL_CopyReg(void *dst, const void *src, Sint32 bytes);
extern void    SCL_Vdp2Init(void);
extern void    SCL_SetDisplayMode(Uint16 interlace, Uint16 v_res, Uint16 h_res);
extern void    SCL_DisplayFrame(void);
extern void    SCL_SetFrameInterval(void);
extern void    SCL_SetColRamMode(Sint32 mode);
extern void    SCL_SetBack(Sint32 mode, Sint32 color);
extern void    SCL_SetCycleTable(void);
extern void    SCL_InitConfigTb(SclConfig *cfg);
extern void    SCL_SetConfig(Sint32 surface, const SclConfig *cfg);
extern void    SCL_SetPosition(Sint32 surface, Fixed32 x, Fixed32 y);
extern void    SCL_SetWindowScale(Sint32 surface, Fixed32 sx, Fixed32 sy);
extern void    SCL_SetWindowPos(Uint16 surfaces, Sint32 sx, Sint32 sy, Sint16 x, Sint16 y);
extern void    SCL_SetColRam(Uint16 index, const void *src, Uint16 count, Uint16 surface);

extern Fixed32 MTH_Mul(Fixed32 a, Fixed32 b);
extern Fixed32 MTH_Div(Fixed32 a, Fixed32 b);
extern Sint16  MTH_FixedToInt(Fixed32 x);
extern Fixed32 MTH_IntToFixed(Sint32 x);
extern Fixed32 MTH_Sin(Fixed32 deg);
extern Fixed32 MTH_Cos(Fixed32 deg);
extern Fixed32 MTH_Distance(const Vec3Fx *a, const Vec3Fx *b);
extern Fixed32 MTH_Normalize(const Vec3Fx *vector, Vec3Fx *unit);
extern Fixed32 MTH_Dot(const Vec3Fx *a, const Vec3Fx *b);
extern void    MTH_Cross(const Vec3Fx *a, const Vec3Fx *b, Vec3Fx *out);
extern Fixed32 FIX_Atan2(Fixed32 y, Fixed32 x);
extern int     abs(int value);
extern Uint8   g_aaa_per_enabled;
extern Uint32  g_aaa_per_samples;

extern void    INT_InitScu(void);
extern void    DMA_CpuAllCopy4(void *dst, const void *src, Uint32 count);
extern Uint32  DMA_CpuAllResult(void);
extern void    aaa_shutdown_overlay(void);
extern void    DMA_ScuInit(void);
extern void    DMA_CpuSetComPrm(const DmaCpuComPrm *prm);
extern void    DMA_CpuSetPrm(const DmaCpuPrm *prm, Uint32 ch);
extern void    DMA_CpuStart(Uint32 ch);
extern void    DMA_CpuStop(Uint32 ch);
extern void    DMA_CpuGetComStatus(DmaCpuComStatus *status);
extern Uint32  DMA_CpuGetStatus(Uint32 ch);
extern void    CSH_Init(void);
extern void    CSH_Purge(void *addr, Uint32 size);

typedef struct BupDate {
    Uint8 year;
    Uint8 month;
    Uint8 day;
    Uint8 time;
    Uint8 min;
    Uint8 week;
} BupDate;

typedef Uint32 (*BupSetDateFn)(BupDate *date);

#define BUP_LIB_VEC (*(Uint32 **)0x06000354UL)

static __inline__ Uint32 bup_set_date_from_rtc_impl(void)
{
    BupDate date;
    Uint8 *rtc;

    rtc = g_smpc_rtc_ptr;
    date.year = (Uint8)(((rtc[6] >> 4) * 1000 + (rtc[6] & 0x0FU) * 100 +
                         (rtc[5] >> 4) * 10 + (rtc[5] & 0x0FU)) - 1980);
    date.month = (Uint8)(rtc[4] & 0x0FU);
    date.day = (Uint8)(((rtc[3] >> 4) * 10) + (rtc[3] & 0x0FU));
    date.time = (Uint8)(((rtc[2] >> 4) * 10) + (rtc[2] & 0x0FU));
    date.min = (Uint8)(((rtc[1] >> 4) * 10) + (rtc[1] & 0x0FU));
    return ((BupSetDateFn)(BUP_LIB_VEC[10]))(&date);
}

#endif /* BAROQUE_SYS_H */
