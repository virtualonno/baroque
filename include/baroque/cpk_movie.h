#if !defined(BAROQUE_CPK_MOVIE_H)
#define BAROQUE_CPK_MOVIE_H

#include "saturn/types.h"
#include "saturn/sh2.h"
#include "saturn/vdp1.h"
#include "saturn/vdp2.h"
#include "saturn/cpk.h"
#include "saturn/gfs.h"
#include "saturn/per.h"
#include "saturn/snd.h"
#include "saturn/int.h"
#include "baroque/sys.h"

#define CPK_WORK_RAM          ((CpkWorkRam *)BAROQUE_WORK_RAM_ADDR)
#define CPK_WORK_RAM_FLAGS    (*(Uint16 *)BAROQUE_WORK_RAM_ADDR)
#define CPK_WORK_RAM_SETTINGS ((Uint16 *)(BAROQUE_WORK_RAM_ADDR + 0x34UL))

/* Name-entry art schemas: one 16x16 indexed cursor, three 16x2-word
 * glyph bitmaps, and four 16-color RGB15 palette banks. */
#define CPK_NAME_ART_ROWS             16
#define CPK_NAME_ART_WORDS_PER_ROW   2
#define CPK_MENU_PALETTE_BANK_COUNT  4
#define CPK_MENU_PALETTE_COLORS      16

/*
 * Baroque title and movie overlay:
 * Title screen, Cinepak movie playback, company logos, VBlank/DMA queue,
 * 256-color bitmap display, Backup RAM save management, and menu screens.
 */

/* Title/movie menu and framebuffer selectors. */
enum {
    CPK_AUDIO_MONO = 1,
    CPK_AUDIO_STEREO = 2,
    CPK_BATCH_LINEAR = 0,
    CPK_BATCH_STRIDED = 1,
    CPK_BITS_PER_PIXEL_4 = 4,
    CPK_BITS_PER_PIXEL_8 = 8,
    CPK_FRAME_MODE_AUTO = 0,
    CPK_FRAME_MODE_FIXED = 1,

    CPK_TITLE_BUTTON_Z = PAD_Z,
    CPK_TITLE_BUTTON_Y = PAD_Y,
    CPK_TITLE_BUTTON_X = PAD_X,
    CPK_TITLE_BUTTON_B = PAD_B,
    CPK_TITLE_BUTTON_C = PAD_C,
    CPK_TITLE_BUTTON_A = PAD_A,

    CPK_MENU_OPTION_SYSTEM = 0,
    CPK_MENU_OPTION_SOUND = 1,
    CPK_MENU_OPTION_BGM_VOLUME = 2,
    CPK_MENU_OPTION_EFFECT_VOLUME = 3,
    CPK_MENU_OPTION_BRIGHTNESS = 4,
    CPK_MENU_OPTION_BUTTON_LAYOUT = 5,

    CPK_SLOT_CURSOR_SAVE = 1,
    CPK_SLOT_CURSOR_RETURN = 2,

    CPK_BACKUP_PROMPT_CAPACITY = 1,
    CPK_BACKUP_PROMPT_WARNING = 2,
    CPK_BACKUP_PROMPT_DELETE = 8,

    CPK_MENU_RESULT_NONE = 0,
    CPK_MENU_RESULT_SAVE = 1,
    CPK_MENU_RESULT_LOAD = 2,
    CPK_MENU_RESULT_CANCEL = 4,
    CPK_MENU_RESULT_EXIT = 8,
    CPK_MENU_RESULT_ERROR = 0xFF,

    CPK_TITLE_STATE_MOVIE = 0,
    CPK_TITLE_STATE_MENU = 1,
    CPK_TITLE_STATE_BACKUP = 8,
    CPK_WORK_STATUS_BOOT = 0,
    CPK_WORK_STATUS_MENU = 1,
    CPK_WORK_STATUS_BRIGHT_RETRY = 2,
    CPK_WORK_STATUS_BRIGHT_DONE = 4,
    CPK_WORK_STATUS_ENTER_GAME = 8,
    CPK_WORK_STATUS_PLAY_OPENING = 16,
    CPK_WORK_STATUS_PLAY_EVENT = 32,
    CPK_WORK_STATUS_RETURN_GAME = 64,
    CPK_MOVIE_ID_TITLE = 0,
    CPK_MOVIE_ID_LOGO = 1,
    CPK_MOVIE_ID_GAME = 2,
    CPK_MOVIE_ID_MULTILG = 3,
    CPK_MOVIE_ID_END01A = 4,
    CPK_MOVIE_ID_END01B = 5,
    CPK_MOVIE_ID_END02B1 = 6,
    CPK_MOVIE_ID_END02B2 = 7,
    CPK_MOVIE_ID_END03A = 8,
    CPK_MOVIE_ID_END03B = 9,
    CPK_MOVIE_ID_END04 = 10,
    CPK_MOVIE_ID_END = 11,
    CPK_MOVIE_ID_ENDING = 12,
    CPK_MOVIE_REQ_END01A = 0x0001,
    CPK_MOVIE_REQ_END01B = 0x0002,
    CPK_MOVIE_REQ_END02B = 0x0004,
    CPK_MOVIE_REQ_END03A = 0x0008,
    CPK_MOVIE_REQ_END03B = 0x0010,
    CPK_MOVIE_REQ_END03A_ALT = 0x0020,
    CPK_MOVIE_REQ_END04 = 0x0040,
    CPK_MOVIE_REQ_END04_ALT = 0x0080,
    CPK_MOVIE_REQ_ENDING = 0x0200,
    CPK_MOVIE_REQ_NONE = 0x0000FFFF,
    CPK_PAD_ID_DIGITAL = 0,
    CPK_PAD_ID_ANALOG = 16,
    CPK_MOVIE_FRAME_INTERVAL_DEFAULT = 1,

    CPK_BITMAP_MODE_4BPP = 0,
    CPK_BITMAP_MODE_8BPP = 1,
    CPK_TITLE_SURFACE_NBG0 = 4,

    CPK_RECORD_STATE_EMPTY = 0,
    CPK_RECORD_STATE_VALID = 1,
    CPK_RECORD_STATE_REMOVED = 2,
    CPK_RECORD_STATE_DELETED = 0xFF,
    CPK_RECORD_NUMBER_ONES = 1,
    CPK_RECORD_NUMBER_TENS = 2,
    CPK_RECORD_NUMBER_HUNDREDS = 3,
    CPK_RECORD_NUMBER_THOUSANDS = 4,
    CPK_RECORD_NUMBER_CLOCK = 8,
    CPK_RECORD_FLOOR_NONE = 0,
    CPK_RECORD_FLOOR_FIRST = 0x100,
    CPK_RECORD_FLOOR_SECOND = 0x200,
    CPK_RECORD_FLOOR_THIRD = 0x300,

    CPK_COLOR_RAM_MODE_0 = 0,
    CPK_COLOR_RAM_MODE_1 = 1,
    CPK_COLOR_RAM_MODE_2 = 2,

    CPK_DISPLAY_VERTICAL_224 = 0,
    CPK_DISPLAY_VERTICAL_240 = 1,
    CPK_DISPLAY_VERTICAL_256 = 2,
    CPK_DISPLAY_INTERLACE_OFF = 0,
    CPK_DISPLAY_INTERLACE_DOUBLE = 2,
    CPK_DISPLAY_INTERLACE_QUAD = 3,
    CPK_DISPLAY_HORIZONTAL_320 = 0,
    CPK_DISPLAY_HORIZONTAL_352 = 1,
    CPK_DISPLAY_HORIZONTAL_640 = 2,
    CPK_DISPLAY_HORIZONTAL_704 = 3,
    CPK_DISPLAY_HORIZONTAL_320X480 = 4,
    CPK_DISPLAY_HORIZONTAL_352X480 = 5,
    CPK_DISPLAY_HORIZONTAL_640X480 = 6,
    CPK_DISPLAY_HORIZONTAL_704X480 = 7,

    CPK_DISPLAY_WINDOW_A = 0,
    CPK_DISPLAY_WINDOW_B = 1,

    CPK_DISPLAY_SURFACE_SPRITE_A = 0x100,
    CPK_DISPLAY_SURFACE_NBG0_ALT = 2,
    CPK_DISPLAY_SURFACE_NBG0_COLOR = 4,
    CPK_DISPLAY_SURFACE_NBG1_COLOR = 8,
    CPK_DISPLAY_SURFACE_RBG0_ALT = 0x80,
    CPK_DISPLAY_SURFACE_RBG0_COLOR = 0x10,
    CPK_DISPLAY_SURFACE_RBG1_COLOR = 0x20,
    CPK_DISPLAY_SURFACE_SPRITE_B = 1,
    CPK_DISPLAY_SURFACE_EXTRA = 0x40000,

    CPK_DISPLAY_SURFACE_ROTATION_A = 1,
    CPK_DISPLAY_SURFACE_ROTATION_B = 2,
    CPK_DISPLAY_SURFACE_NBG0 = 4,
    CPK_DISPLAY_SURFACE_NBG1 = 8,
    CPK_DISPLAY_SURFACE_RBG0 = 16,
    CPK_DISPLAY_SURFACE_RBG1 = 32
};

/* Saturn BIOS and MMIO contracts are owned by the Saturn headers. */
#define SYS_EXECDMP_VEC   SATURN_BIOS_EXIT
#define SYS_SETSCUINT_VEC INT_SET_SCU_VECTOR
#define SYS_CHGSCUIM_VEC  INT_CHANGE_SCU_MASK
#define INT_ChgMsk(ena, dis) do { SYS_CHGSCUIM_VEC((ena), (dis)); } while (0)
#define SCU_T0C           SATURN_SCU_TIMER0
#define SCU_T1MD          SATURN_SCU_TIMER1_MODE
#define SCU_IST           SATURN_SCU_INTERRUPT_STATUS
#define VDP2_CYCA0_L      SATURN_VDP2_CYCLE_A0_LONG
#define VDP2_CYCB0_L      SATURN_VDP2_CYCLE_B0_LONG

/* SH-2 MAC register save/restore wrappers are centralized in saturn/sh2.h. */
#define cpk_get_macl() ({ Uint32 v; SH2_GET_MACL(v); v; })
#define cpk_get_mach() ({ Uint32 v; SH2_GET_MACH(v); v; })
#define cpk_set_mach(v) SH2_SET_MACH(v)
#define cpk_set_macl(v) SH2_SET_MACL(v)

typedef struct {
    Uint8 filename[12];
    Uint8 comment[11];
    Uint8 language;
    Uint32 date;
    Uint32 size;
    Uint16 blocks;
    Uint16 reserved;
} CpkBupDir;

extern CpkBupDir g_cpk_save_directory[4];
extern Uint8 g_cpk_save_records[4 * 4380];
#define CPK_FIRST_SAVE_NAME (g_cpk_save_records + 10)

/* Extended cross-overlay work RAM layout at 0x06001000 */
typedef struct CpkWorkRam {
    Uint16 flags;           /* Global system flags */
    Uint16 status;          /* Overlay status / request bits */
    Uint32 movie_req;       /* Requested movie bitmask */
    Uint32 brightness;
    Uint16 resume;
    Uint16 pad;
    CpkBupDir system_dir;
    Uint8  system_data[0x4D8];
    Uint16 save_flags;      /* Bit 0 retained on movie trigger */
    Uint16 save_slot;
    CpkBupDir save_dir;
    Uint8  save_header[0x1C];
    Uint32 seen_movies;     /* Seen movie bitmask */
} CpkWorkRam;

/* Each VBlank transfer occupies 20 bytes in the SCU DMA queue. */
typedef struct CpkDmaQueueEntry {
    Uint16 type;            /* 0=linear, 1=2D row stride 512 */
    Uint16 pad;
    Uint32 src;             /* Source address */
    Uint32 dst;             /* Destination address */
    Uint32 size;            /* Transfer byte count (type 0) */
    Uint16 width;           /* Row byte width (type 1) */
    Uint16 height;          /* Row count (type 1) */
} CpkDmaQueueEntry;

/* Dimensions, palette size and pixel offset from the image header. */
typedef struct CpkImgInfo {
    Uint16 colors;          /* Palette color count (0 = 256) */
    Uint16 width;           /* Image width in pixels */
    Uint16 height;          /* Image height in pixels */
    Uint16 pad;
    Uint16 data_off;        /* Pixel data byte offset */
} CpkImgInfo;

/* The display library reads SclConfig as a packed sequence of bytes. */
typedef struct CpkSclConfig {
    Uint8  dispenbl;
    Uint8  charsize;
    Uint8  pnamesize;
    Uint8  platesize;
    Uint8  bmpsize;
    Uint8  coltype;
    Uint8  datatype;
    Uint8  mapover;
    Uint8  flip;
    Uint8  reserved;
    Uint16 patnamecontrl;
    Uint32 plate_addr[32];  /* Two sets of 16 rotation planes */
} CpkSclConfig;

/* VDP1 sprite character entry in g_cpk_sprite_chars[] */
typedef struct CpkSprCharEntry {
    Uint16 srca;            /* +0x00 VDP1 character address >> 3 */
    Uint16 size;            /* +0x02 (width/8 << 8) | height */
} CpkSprCharEntry;

/* 32-byte VDP1 command table entry in g_cpk_sprite_commands[32] */
typedef struct CpkVdp1Cmd {
    Uint16 ctrl;            /* +0x00 CMDCTRL */
    Uint16 link;            /* +0x02 CMDLINK */
    Uint16 pmod;            /* +0x04 CMDPMOD */
    Uint16 colr;            /* +0x06 CMDCOLR */
    Uint16 srca;            /* +0x08 CMDSRCA */
    Uint16 size;            /* +0x0A CMDSIZE */
    Uint16 xa;              /* +0x0C CMDXA */
    Uint16 ya;              /* +0x0E CMDYA */
    Uint16 xb;              /* +0x10 CMDXB */
    Uint16 yb;              /* +0x12 CMDYB */
    Uint16 xc;              /* +0x14 CMDXC */
    Uint16 yc;              /* +0x16 CMDYC */
    Uint16 xd;              /* +0x18 CMDXD */
    Uint16 yd;              /* +0x1A CMDYD */
    Uint16 grda;            /* +0x1C CMDGRDA */
    Uint16 dummy;           /* +0x1E padding */
} CpkVdp1Cmd;

/* Embedded 12-byte sprite display descriptor inside CpkTaskSlot */
typedef struct CpkSprDisp {
    Uint16 ctrl;            /* +0x00 VDP1 CMDCTRL */
    Uint16 char_id;         /* +0x02 Index into g_cpk_sprite_chars[] */
    Uint16 colr;            /* +0x04 VDP1 CMDCOLR */
    Uint16 pmod;            /* +0x06 VDP1 CMDPMOD */
    Uint16 scale;           /* +0x08 Scale percentage (100 = 1.0x) */
    Uint16 flags;           /* +0x0A Origin/alignment/quad flags */
} CpkSprDisp;

/* Each of the eight sprite and menu tasks owns a 96-byte slot. */
typedef struct CpkTaskSlot {
    void (*fn)(struct CpkTaskSlot *self); /* +0x00 Update callback */
    Uint16    *quad_pts;    /* +0x04 Explicit quad vertices (when flags & 0x10) */
    CpkSprDisp spr;         /* +0x08..+0x13 Sprite display parameters */
    Uint32     x0;          /* +0x14 Polyline/rect X0 (16.16 fixed) */
    Uint32     y0;          /* +0x18 Polyline/rect Y0 (16.16 fixed) */
    Uint32     x1;          /* +0x1C Polyline/rect X1 (16.16 fixed) */
    Uint32     y1;          /* +0x20 Polyline/rect Y1 (16.16 fixed) */
    Uint16     state;       /* Task state */
    Uint16     pad;
    Uint32     v_28;        /* Screen X (16.16 fixed) */
    Uint32     v_2c;        /* Screen Y (16.16 fixed) */
    Uint32     v_30;
    Uint32     v_34;
    Uint32     v_38;
    Uint32     v_3c;
    union {                 /* +0x40..+0x5F Task-specific scratch space */
        Uint32 words[8];
        Uint16 halves[16];
        Uint8 bytes[32];
    } work;
} CpkTaskSlot;

/* Raw peripheral port record returned by PER_GetPer. */
typedef struct CpkPerPort {
    Uint8  id;              /* +0x00 0x00=digital, 0x10=3D analog */
    Uint8  size;            /* +0x01 Data byte count */
    Uint16 buttons;         /* +0x02 Active-low button bits */
    Uint8  axis_x;          /* +0x04 Analog X axis */
    Uint8  axis_y;          /* +0x05 Analog Y axis */
} CpkPerPort;

extern Uint8 g_cpk_record_glyph_rects[39 * 4];
extern Uint8 g_cpk_record_frame_tiles[32 * 48];

/* Movie overlay work globals */
extern CpkWorkRam  *g_cpk_work_ram;
extern Uint16       g_cpk_vblank_phase;
extern CpkWorkRam  *g_cpk_title_work;
extern const char  *g_cpk_movie_names[13];
extern Sint32       g_cpk_pan_index;
extern Sint32       g_cpk_pan_levels[32];
extern Fixed32      g_cpk_sprite_angle;
extern Uint16       g_cpk_sprite_phase;
extern Uint16       g_cpk_pad_sample;
extern Uint16       g_cpk_pad_held;
extern Uint16       g_cpk_pad_pressed;
extern Uint16       g_cpk_pad_aux_first;
extern Uint16       g_cpk_pad_aux_second;
extern Uint32       g_cpk_texture_cursor;
extern Uint16       g_cpk_sprite_char_index;
extern Uint16       g_cpk_command_count;
extern Uint16       g_cpk_cycle_pattern[8];
extern Uint16       g_cpk_overlay_reset_flags;
extern volatile Sint32 g_cpk_vblank_in_flag;
extern volatile Sint32 g_cpk_vblank_out_flag;
extern void       (*g_cpk_task_callback)(CpkTaskSlot *);
extern Uint16       g_cpk_task_index;
extern Uint32       g_cpk_glyph_palette;
typedef union CpkGfsWork {
    GfsWork work;
    Uint32 words[0x12F0 / sizeof(Uint32)];
} CpkGfsWork;

extern Uint8        g_cpk_root_entries[];
extern CpkGfsWork   g_cpk_gfs_work;
extern Uint8        g_cpk_subdir_entries[];
extern GfsDirectory g_cpk_subdir;
extern GfsDirectory g_cpk_root_dir;
extern Uint32       g_cpk_lz_write_offset;
extern const Uint8 *g_cpk_lz_input;
extern Uint32       g_cpk_lz_byte_count;
extern Uint32       g_cpk_allocation_table[512];
extern Uint32       g_cpk_lz_read_offset;
extern Uint8        g_cpk_lz_window[];
extern Uint8       *g_cpk_lz_output;
extern Uint32       g_cpk_lz_output_size;
extern Uint16       g_cpk_button_selection;
extern Uint16       g_cpk_option_selection;
extern Uint8       *g_cpk_menu_text;
extern Uint8       *g_cpk_text_font;
extern Uint32       g_cpk_backup_flags;
extern Uint16       g_cpk_menu_selection;
extern Sint32       g_cpk_file_size;
extern Uint32       g_cpk_overlay_reset_state;
extern Uint32       g_cpk_playback_reset_state;
extern Uint16       g_cpk_line_gap;
extern Uint16       g_cpk_dma_queue_count;
extern Uint32       g_cpk_menu_scroll_x;
extern Uint16       g_cpk_movie_skip_pressed;
extern Uint16       g_cpk_palette_flush_enabled;
extern Uint8       *g_cpk_bitmap_source;
extern Uint16       g_cpk_text_left;
extern Uint8        g_cpk_peripheral_work[];
extern Uint8       *g_cpk_read_cursor;
extern GfsHandle   *g_cpk_preload_file;
extern Uint16       g_cpk_read_active;
extern Uint16       g_cpk_text_top;
extern CpkVdp1Cmd  *g_cpk_command_cursor;
extern Sint32       g_cpk_bytes_read;
extern GfsHandle   *g_cpk_read_file;
extern Sint16       g_cpk_char_spacing;
extern CpkSclConfig g_cpk_screen_config;
extern CpkTaskSlot  g_cpk_tasks[8];
extern Uint16       g_cpk_text_x;
extern CpkDmaQueueEntry g_cpk_dma_queue[8];
extern CpkSprCharEntry  g_cpk_sprite_chars[16];
extern Uint16       g_cpk_palette_shadow[512];
extern Uint16       g_cpk_text_width;
extern Uint16       g_cpk_movie_id;
extern Uint16       g_cpk_reset_requested;
extern Uint16       g_cpk_title_timer;
extern Uint32       g_cpk_palette_bytes;
extern Uint16       g_cpk_title_input_delay;
extern Uint32       g_cpk_movie_destination;
extern CpkImgInfo   g_cpk_bitmap_info;
extern Uint16       g_cpk_text_y;
extern Uint8       *g_cpk_image_buffer;
extern Uint32       g_cpk_playback_reset_aux;
extern Uint32       g_cpk_menu_scroll_y;
extern CpkVdp1Cmd   g_cpk_sprite_commands[32];

/* Resident sound, GFS, peripheral, SCU DMA, and cache helpers */
extern Uint8  g_aaa_mono_bgm;
extern Uint8  g_aaa_effects_volume;
extern Uint8  g_aaa_bgm_enabled;
extern void   aaa_audio_apply_volumes(Uint16 skip_bgm);
extern void   aaa_audio_tick_sequences(void);

extern void   DMA_ScuCopy(void *dst, const void *src, Uint32 size);
extern void   CSH_InitMode(Uint16 mode);

/* Movie overlay VDP1 and VDP2 display routines */
extern void   cpk_set_frame_interval(Uint16 interval);
extern void   cpk_wait_display_frame(void);
extern void   cpk_tick_frame_interval(void);
extern void   cpk_update_frame_buffer(void);
extern void   cpk_init_display_state(void);
extern void   cpk_open_surface(Uint32 surface);
extern void   cpk_close_surface(void);
extern void   cpk_set_scroll(Uint32 x, Uint32 y, Uint32 z);
extern void   cpk_set_color_ram_mode(Uint32 mode);
extern void   cpk_set_display_mode(Uint8 interlace, Uint8 vertical, Uint8 horizontal);
extern void   cpk_set_sprite_control(Uint8 type, Uint8 color, Uint8 window);
extern void   cpk_set_surface_priority(Uint32 surface, Uint8 prio);
extern void   cpk_set_cycle_pattern(const void *cycle_tbl);
extern void   cpk_set_back_screen(Uint32 vram_addr, Uint16 count, const Uint16 *color);
extern void   cpk_set_color_offset(Uint32 sel, Uint32 surface, Sint16 r, Sint16 g, Sint16 b);
extern void   cpk_set_surface_ratio(Uint32 surface, Uint8 mode);
extern void   cpk_set_window(Uint8 window, Uint32 logic, Uint32 layers, Uint32 area, Uint16 x0, Uint16 y0, Uint16 x1, Uint16 y1);
extern void   cpk_init_screen_config(CpkSclConfig *cfg);
extern void   cpk_configure_surface(Uint16 surface, CpkSclConfig *cfg);
extern void   cpk_write_color_ram(Uint32 surface, Uint32 offset, Uint32 count, const void *color);
extern void   cpk_init_vdp1_display(void *vram_info);
extern void   cpk_set_vdp1_mode(Uint16 mode, Uint16 size, Uint16 interlace);
extern void   cpk_set_erase_window(Uint16 color, Uint16 x, Uint16 y, Uint16 w, Uint16 h);

/* Movie and backup menu internal helpers and shared globals */
extern Uint16 g_cpk_menu_result;
extern Uint16 g_cpk_save_slot;
extern Uint16 g_cpk_previous_slot;
extern Uint16 g_cpk_name_cursor;
extern Uint16 g_cpk_menu_archive_index;
extern Sint32 g_cpk_menu_archives[];
extern Uint16 g_cpk_menu_palette[];
extern Uint16 g_cpk_slot_positions[];
extern Uint16 g_cpk_prompt_positions[];
extern Uint16 g_cpk_name_page_offsets[];
extern Uint16 g_cpk_option_labels[];
extern Uint16 g_cpk_option_values[];
extern Uint16 g_cpk_button_label_offsets[];
extern Uint16 g_cpk_button_preset_a[];
extern Uint16 g_cpk_custom_buttons[];
extern Uint16 g_cpk_button_masks[];
extern Uint16 *g_cpk_button_layouts[];
extern Uint8  g_cpk_save_name[];
extern Uint8  g_cpk_previous_name[];
extern Uint8  g_cpk_menu_tile[];
extern Uint8  g_cpk_name_char_first;
extern Uint8  g_cpk_name_char_second;
extern Uint8  g_cpk_option_glyph[];
extern Uint8  g_cpk_button_glyphs[];
extern Uint32 g_cpk_name_glyph_left[];
extern Uint32 g_cpk_name_glyph_right[];
extern Uint32 g_cpk_name_glyph_alt[];
extern Uint8 *g_cpk_menu_label_selected;
extern Uint8 *g_cpk_menu_label_normal;
extern Uint8 *g_cpk_name_highlight_buffer;
extern Uint8 *g_cpk_name_normal_buffer;
extern Uint8 *g_cpk_name_page_buffer;
extern Uint8 *g_cpk_option_glyph_normal;
extern Uint8 *g_cpk_option_glyph_selected;
extern Uint8 *g_cpk_name_grid_buffer;
extern Uint8 *g_cpk_slot_text_buffer;
extern Uint8 *g_cpk_confirmation_buffer;
extern Uint8 *g_cpk_option_label_normal;
extern Uint8 *g_cpk_option_label_selected;
extern Uint8 *g_cpk_option_value_buffer;
extern Uint8 *g_cpk_button_label_normal;
extern Uint8 *g_cpk_button_label_selected;
extern Uint8 *g_cpk_button_glyph_buffer;
extern Uint8 *g_cpk_record_font;
extern Uint8 *g_cpk_record_score_buffer;
extern Uint8 *g_cpk_record_time_buffer;
extern void (*g_cpk_menu_return_task)(CpkTaskSlot *);
extern void (*cpk_menu_actions[])(CpkTaskSlot *);
extern void   cpk_show_logo_bitmaps(void);
extern void   cpk_run_tasks(void);
extern void   cpk_name_entry(CpkTaskSlot *task);
extern void   cpk_menu_select_exit(CpkTaskSlot *task);
extern Uint8 *cpk_text_step_vram(const Uint8 *font, Uint8 *str, Uint8 attr);
extern Uint8 *cpk_text_step_buffer(const Uint8 *font, Uint8 *str, Uint8 *dst, Uint16 stride, Uint8 attr);
extern Uint16 cpk_submit_task_sprite(CpkTaskSlot *task);
extern void   cpk_read_backup_devices(Uint16 mode);
extern void   cpk_apply_system_options(void);
extern void   cpk_init_system_save(void);
extern void   cpk_write_backup_mask(Uint16 mask);
extern Uint16 cpk_run_title_menu(void);
extern void   cpk_resume_backup(void);
extern void   cpk_backup_copy_bytes(Uint8 *dst, const Uint8 *src, Uint16 count);
extern Uint16 cpk_delete_save(Uint16 mask);
extern void   cpk_prepare_game_save(void);
extern void   cpk_load_selected_save(void);
extern void   cpk_save_game_task(CpkTaskSlot *task);
extern void   cpk_menu_sprite_task(CpkTaskSlot *task);
extern void   cpk_main_menu_task(CpkTaskSlot *task);
extern void   cpk_menu_prompt_task(CpkTaskSlot *task);
extern void   cpk_draw_prompt_sprites(CpkTaskSlot *task);
extern void   cpk_options_task(CpkTaskSlot *task);
extern void   cpk_draw_options(Uint16 selection);
extern void   cpk_button_config_task(CpkTaskSlot *task);
extern void   cpk_draw_button_config(Uint16 selection);
extern void   cpk_refresh_save_slots(Uint16 keep);
extern Uint16 cpk_update_slot_cursor(void);
extern void   cpk_draw_name_options(CpkTaskSlot *task, Uint16 selected);
extern void   cpk_name_display_task(CpkTaskSlot *task);
extern Uint16 cpk_update_name_controls(CpkTaskSlot *task);
extern Uint16 cpk_confirm_name(void);
extern void   cpk_format_number(Uint8 *dst, Sint32 value, Uint16 format);
extern void   cpk_draw_record_frame(Uint16 x, Uint16 y, Uint16 width, Uint16 height);
extern void   cpk_draw_frame_side(Uint32 *dst, Uint16 side);
extern void   cpk_remove_record(Uint16 slot);

/* movie_main.c */
extern void   cpk_overlay_entry(void);
extern void   cpk_init_vdp_screen(void);
extern void   cpk_show_title_splash(void);
extern void   cpk_show_company_logos(void);
extern void   cpk_disable_interrupts(void);
extern Uint16 cpk_wait_vblank(void);
extern void   cpk_setup_interrupts(void);
extern void   cpk_vblank_in_isr(void);
extern void   cpk_vblank_out_isr(void);
extern void   cpk_timer0_isr(void);
extern Uint16 cpk_handle_movie_request(void);
extern Uint32 cpk_rand(void);
extern void   cpk_err_noop(void *obj, Sint32 err_code);
extern void   cpk_movie_init_cinepak(void);
extern CpkHn  cpk_movie_open_handle(GfsFile *stm);
extern void   cpk_blit_frame_2pass(Uint32 *src, Uint32 *dst, Sint32 w, Sint32 h);
extern void   cpk_blit_frame_1pass(Uint32 *src, Uint32 *dst, Sint32 w, Sint32 h);
extern void   cpk_blit_movie_frame(Uint32 *src, Uint32 *dst, Sint32 w, Sint32 h);
extern void   cpk_play_movie(Uint16 movie_id);
extern void   cpk_task_init(void);
extern void   cpk_pad_read(void);

/* movie_vdp.c */
extern void   cpk_pal_clear(void);
extern void   cpk_vdp2_reset_display(void);
extern void   cpk_vdp2_setup_nbg0(Uint8 coltype);
extern void   cpk_vram_fill_rect32(Uint16 x0, Uint16 y0, Uint16 x1, Uint16 y1, Uint32 color);
extern Uint32 cpk_vram_center_addr32(Uint16 w, Uint16 h, const CpkImgInfo *info);
extern void   cpk_bmp_parse_header(const Uint8 *src, CpkImgInfo *info);
extern void   cpk_bmp_unpack_24bpp_rows(const Uint8 *src, Uint8 *dst, const CpkImgInfo *info);
extern void   cpk_bmp_copy_32bpp_rows(const Uint32 *src, Uint32 *dst, const CpkImgInfo *info);
extern void   cpk_bmp_convert_pixels(const Uint8 *src, Uint8 *dst, const CpkImgInfo *info, Uint32 mode);
extern void   cpk_bmp_decode_with_pal(const Uint8 *src, Uint8 *dst, const CpkImgInfo *info, Uint32 mode);
extern void   cpk_vdp2_fade(Uint32 sel, Uint32 surface, Sint16 step);
extern void   cpk_wait_frames(Uint32 count);
extern void   cpk_bmp_convert_palette(const Uint8 *src, Uint16 *dst, Uint16 count, Uint16 mode);
extern void   cpk_pal_load_banks(const Uint16 *src, Uint16 bank, Uint16 count);
extern void   cpk_pal_flush_vblank(void);
extern void   cpk_text_set_box(Uint16 x, Uint16 y, Uint16 width, Uint16 spacing, Uint32 line_gap);
extern void   cpk_vram_fill_rect8(Uint16 x, Uint16 y, Uint16 width, Uint16 height, Uint32 pattern);
extern Uint16 cpk_pal_fade_step_down(Uint32 mode, Uint16 *pal, Uint16 count);
extern void   cpk_load_lz_bmp_8bpp(const Uint8 *lz_data);
extern void   cpk_load_lz_bmp_4bpp(const Uint8 *lz_data);
extern void   cpk_text_print_vram(Uint32 offset, Uint16 x, Uint16 y, Uint16 width, Uint16 spacing, Uint16 line_gap, Uint16 attr);
extern void   cpk_text_print_buf(Uint8 *str, Uint8 *dst, Uint16 stride, Uint16 x, Uint16 y, Uint16 spacing, Uint16 attr);

/* movie_spr.c */
extern void   cpk_spr_vram_init(void);
extern Uint32 cpk_spr_load_archive(const Uint8 *src);
extern void   cpk_spr_upload_char8(const Uint8 *src, Uint16 width, Uint16 height);
extern Uint8 *cpk_spr_upload_char16(const Uint16 *src);
extern Uint16 cpk_spr_load_char16_file(Sint32 fid, Uint16 count);
extern void   cpk_spr_cmd_init(void);
extern void   cpk_spr_cmd_begin(void);
extern void   cpk_spr_cmd_flush(void);
extern Uint16 cpk_spr_cmd_push(Uint16 ctrl, Uint16 pmod, Uint16 colr, Uint16 srca, Uint16 size, Uint16 xa, Uint16 ya, Uint16 xb, Uint16 yb, Uint16 xd, Uint16 yd, Uint16 xc, Uint16 yc);
extern Uint16 cpk_scale_pct(Uint16 val, Uint16 pct);
extern Uint16 cpk_spr_draw_task_rot(CpkTaskSlot *task, Fixed32 angle);
extern void   cpk_spr_rot_test(Uint32 w, Uint32 h);
extern void   cpk_vec3_rotate(Fixed32 *out, Fixed32 x, Fixed32 y, Fixed32 z, Fixed32 rz, Fixed32 rx, Fixed32 ry);

/* movie_mem.c */
extern void   cpk_gfs_err_noop(void *context, Sint32 error);
extern void   cpk_gfs_init(void);
extern void   cpk_gfs_noop(void);
extern void   cpk_gfs_cd_chdir(const char *name);
extern GfsFile *cpk_gfs_open_name(const char *name);
extern void   cpk_gfs_close(GfsFile *gfs);
extern Uint32 cpk_gfs_read_retry(Sint32 fid, Uint8 *buf, Sint32 size);
extern Sint32 cpk_gfs_get_file_size(Sint32 fid);
extern Uint8 *cpk_gfs_load_file(Sint32 fid);
extern Uint8 *cpk_gfs_load_lz_file(Sint32 fid);
extern Uint8 *cpk_gfs_stream_open(Sint32 fid);
extern Uint16 cpk_gfs_stream_poll(void);
extern void   cpk_gfs_prefetch_font(void);
extern void   cpk_gfs_ensure_text_font(void);
extern void   cpk_mem_init(void);
extern Uint16 cpk_mem_blocks_for_size(Sint32 size);
extern Uint8 *cpk_mem_alloc(Sint32 size);
extern Uint8 *cpk_mem_calloc(Sint32 size);
extern Uint32 cpk_mem_free(Uint8 **handle);
extern void   cpk_vram_blit_2d(const Uint32 *src, Uint8 *dst, Uint16 w, Uint16 h, Uint32 bpp);
extern void   cpk_lz_decompress(Uint32 size, const Uint8 *src, Uint8 *dst);
extern Uint32 cpk_lz_get_size(const Uint8 *hdr);
extern void   cpk_vram_fill32(Uint32 *dst, Uint32 val, Uint32 count);
extern Uint16 cpk_dma_queue_push(Uint16 type, Uint32 src, Uint32 dst, Uint32 size, Uint16 width, Uint16 height);
extern void   cpk_vdp2_fade_colormix(Uint32 surface, Sint16 step);

/* movie_bup_util.c */
extern Uint16       g_cpk_backup_capacity[6];
extern Uint16       g_cpk_device_save_counts[2];
extern Uint16       g_cpk_slot_present[4];
extern Uint16       g_cpk_slot_enabled[4];
extern Uint16       g_cpk_menu_enabled[7];
extern Uint8        g_cpk_backup_image[6848];
extern void   cpk_clear_work_buf(Uint8 *dst);
extern void   cpk_bup_copy_work_buf(Uint8 *dst);
extern void   cpk_bup_update_menu_flags(void);
extern Uint16 cpk_menu_repeat_tick(CpkTaskSlot *task);

#endif /* BAROQUE_CPK_MOVIE_H */
