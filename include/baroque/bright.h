#if !defined(BAROQUE_BRIGHT_H)
#define BAROQUE_BRIGHT_H

#include "saturn/types.h"
#include "baroque/sys.h"

/*
 * Monitor brightness calibration overlay shared types and cross-unit declarations.
 */

#define BRIGHT_MAX_TASKS          8U
#define BRIGHT_GLYPH_CACHE_SIZE   256U

/* Brightness fixed-point calibration range (23.0 .. 223.0, default midpoint 123.0) */
#define BRIGHT_VAL_MIN            0x00170000UL
#define BRIGHT_VAL_MAX            0x00DF0000UL
#define BRIGHT_VAL_DEFAULT        0x007B0000UL

/* Loaded sprite/palette/string pointers inside LWRAM asset buffer (0x00280000..) */
#define BRIGHT_ASSET_U8(off)      ((Uint8 *)(BAROQUE_LWRAM_BRIGHT_ASSETS + (off)))
#define BRIGHT_ASSET_CONST(off)   ((const Uint8 *)(BAROQUE_LWRAM_BRIGHT_ASSETS + (off)))
#define BRIGHT_ASSET_PAL(off)     ((const Rgb15 *)(BAROQUE_LWRAM_BRIGHT_ASSETS + (off)))

#define BRIGHT_STR_TITLE            BRIGHT_ASSET_U8(0x42E0UL)
#define BRIGHT_STR_OPT_MANUAL       BRIGHT_ASSET_U8(0x42EEUL)
#define BRIGHT_STR_OPT_AUTO         BRIGHT_ASSET_U8(0x42F8UL)
#define BRIGHT_STR_OPT_EXIT         BRIGHT_ASSET_U8(0x4302UL)
#define BRIGHT_STR_AUTO_LINE0       BRIGHT_ASSET_U8(0x4306UL)
#define BRIGHT_STR_AUTO_LINE1       BRIGHT_ASSET_U8(0x4320UL)
#define BRIGHT_STR_AUTO_LINE2       BRIGHT_ASSET_U8(0x433AUL)
#define BRIGHT_STR_AUTO_PROMPT      BRIGHT_ASSET_U8(0x4352UL)
#define BRIGHT_STR_MANUAL_PROMPT    BRIGHT_ASSET_U8(0x4364UL)
#define BRIGHT_STR_CONFIRM_PROMPT   BRIGHT_ASSET_U8(0x4388UL)
#define BRIGHT_STR_CONFIRM_YES      BRIGHT_ASSET_U8(0x4398UL)
#define BRIGHT_STR_CONFIRM_NO       BRIGHT_ASSET_U8(0x439CUL)
#define BRIGHT_STR_DESC_AUTO        BRIGHT_ASSET_U8(0x43A2UL)
#define BRIGHT_STR_DESC_MANUAL      BRIGHT_ASSET_U8(0x43D6UL)
#define BRIGHT_STR_DESC_EXIT        BRIGHT_ASSET_U8(0x440AUL)

/* Sprite vertex color / Gouraud entry passed to SPR_2DistSpr (8 bytes per corner) */
typedef struct BrightSprColor {
    Uint16 color;
    Uint16 reserved[3];
} BrightSprColor;

/* Sound effect IDs used in the brightness calibration UI */
#define BRIGHT_SFX_CONFIRM        0x0000AA05UL
#define BRIGHT_SFX_CANCEL         0x0000AA06UL
#define BRIGHT_SFX_CURSOR         0x0000AA09UL

/* Calibration menu and sub-step selector states */
enum {
    BRIGHT_MENU_AUTO   = 0U,
    BRIGHT_MENU_MANUAL = 1U,
    BRIGHT_MENU_EXIT   = 2U
};

enum {
    BRIGHT_SUB_ACCEPT   = 0U,
    BRIGHT_SUB_CONTINUE = 1U,
    BRIGHT_SUB_CANCEL   = 2U
};

enum {
    BRIGHT_CONFIRM_YES = 0U,
    BRIGHT_CONFIRM_NO  = 1U
};

/* Cooperative 8-slot per-frame task record (24 bytes, g_tasks[8]) */
typedef struct BrightTask {
    void (*update)(struct BrightTask *task); /* +0x00 Task update callback (NULL = free slot) */
    Sint16 param;                            /* +0x04 Side index / task parameter */
    Sint16 fade_level;                       /* +0x06 Current VDP2 color offset (-256..0) */
    Sint32 work[4];                          /* +0x08 Auxiliary task state */
} BrightTask;

/* Script VM bytecode word union (4 bytes) */
typedef union ScriptWord {
    Uint32           opcode;   /* VM opcode (0=call, 1=jump, 2=branch, 3=call_wait, 4=end) */
    void           (*fn)(void);/* Callback function pointer for opcode 0 / 3 */
    Uint16          *selector; /* Branch selector variable pointer for opcode 2 */
    union ScriptWord *target;  /* Jump/branch target address */
} ScriptWord;

typedef void (*ScriptOpHandler)(void);

/* 3D Polygon primitive (20 bytes) */
typedef struct BrightPolygon {
    Vec3Fx normal;    /* +0x00 Face normal (16.16 fixed-point) */
    Uint16 vidx[4];   /* +0x0C Quad vertex indices */
} BrightPolygon;

/* 3D Polygon draw attribute (8 bytes) */
typedef struct BrightPolyAttr {
    Uint16 flag;      /* +0x00 Sort / culling flags */
    Uint16 mode;      /* +0x02 VDP1 draw mode word */
    Uint16 tex_no;    /* +0x04 Texture index */
    Uint16 pal_no;    /* +0x06 Palette index */
} BrightPolyAttr;

/* 3D Single-quad calibration target mesh (28 bytes) */
typedef struct BrightTargetMesh {
    Fixed32              radius;      /* +0x00 Bounding radius */
    const Vec3Fx        *points;      /* +0x04 Vertex array */
    Uint16               point_count; /* +0x08 Vertex count */
    const BrightPolygon *polygons;    /* +0x0C Polygon array */
    Uint16               faces;       /* +0x10 Polygon count */
    const BrightPolyAttr *attrs;      /* +0x14 Attribute array */
    const GouraudQuad  **gourauds;    /* +0x18 Gouraud shading pointer array */
} BrightTargetMesh;

/* 3D Hidden calibration test object descriptor (24 bytes) */
typedef struct BrightHiddenObj {
    Uint16                  flags;    /* +0x00 Object flags */
    const struct BrightTargetTexEntry *tex_info; /* +0x04 Texture descriptor pointer */
    const BrightTargetMesh *mesh;     /* +0x08 Mesh pointer */
    Sint32                  color;    /* +0x0C Base color / alpha */
    Sint32                  reserved[2];
} BrightHiddenObj;

/* 3D Corridor mesh (36 bytes) */
typedef struct BrightCorridorMesh {
    Fixed32              radius;      /* +0x00 Bounding radius */
    const Vec3Fx        *points;      /* +0x04 Vertex array */
    Uint16               point_count; /* +0x08 Vertex count */
    const BrightPolygon *polygons;    /* +0x0C Polygon array */
    Uint16               faces;       /* +0x10 Polygon count */
    const BrightPolyAttr *attrs;      /* +0x14 Attribute array */
    const GouraudQuad  **gourauds;    /* +0x18 Gouraud pointer array */
    Uint32               reserved[2]; /* +0x1C Reserved */
} BrightCorridorMesh;

/* 3D Corridor scene node (28 bytes, 5 nodes) */
typedef struct BrightSceneNode {
    const BrightCorridorMesh *mesh;  /* +0x00 Mesh pointer */
    Vec3Fx                    pos;   /* +0x04 Local translation */
    Vec3Fx                    rot;   /* +0x10 Local orientation/offset */
} BrightSceneNode;

/* 3D Corridor scene container (8 bytes) */
typedef struct BrightScene {
    const BrightSceneNode *nodes;   /* +0x00 Node array */
    Uint8                  count;   /* +0x04 Node count */
} BrightScene;

/* Texture sheet entry (8 bytes, 25 entries) */
typedef struct BrightTexEntry {
    Uint32 offset;  /* +0x00 Byte offset within unpack buffer (0x0025B000) */
    Uint16 width;   /* +0x04 Texture width in pixels */
    Uint16 height;  /* +0x06 Texture height in pixels */
} BrightTexEntry;

/* Single-quad target texture header & entry */
typedef struct BrightTargetTexHeader {
    Uint32 palette_offset;          /* +0x00 Palette offset */
    Uint16 palette_count;           /* +0x04 Palette count */
} BrightTargetTexHeader;

typedef struct BrightTargetTexEntry {
    Uint32 offset;                  /* +0x00 Byte offset in unpack buffer */
    Uint16 width;                   /* +0x04 Texture width */
    Uint16 height;                  /* +0x06 Texture height */
    Uint32 reserved[4];             /* +0x08..+0x17 Reserved */
} BrightTargetTexEntry;

/* Texture pack header */
typedef struct BrightTexHeader {
    Uint32 palette_offset;          /* +0x00 Palette offset in unpack buffer */
    Uint16 palette_count;           /* +0x04 Number of 16-color palettes */
    const BrightTexEntry *entries;  /* +0x08 Texture entry array */
    Uint16 tex_count;               /* +0x0C Number of textures */
    const Uint8 *unused_ptr;         /* +0x10 Unused */
    const BrightScene *scene;       /* +0x14 Corridor scene pointer */
    Uint32 reserved[12];            /* +0x18..+0x47 Zero padding */
} BrightTexHeader;

/* 3D model and texture pack data */
extern BrightTargetMesh g_bright_target_mesh_0;
extern BrightTargetMesh g_bright_target_mesh_1;
extern BrightTexHeader  g_bright_tex_header;
extern BrightTexEntry   g_bright_tex_entries[25];
extern BrightScene      g_bright_scene;

/* Text renderer */
extern void   text_init(void);
extern void   text_begin_box(Uint8 *str, Uint16 col, Uint16 row, Uint16 flags,
                             Uint32 win_rect, Uint16 speed, Uint16 param);
extern Uint16 text_get_flags(void);
extern void   text_set_speed(Uint16 speed);
extern void   text_set_param(Uint16 param);
extern void   text_clear_and_flush(Uint16 x0, Uint16 y0, Uint16 x1, Uint16 y1);
extern void   text_clear_rect(Uint16 x0, Uint16 y0, Uint16 x1, Uint16 y1);
extern void   text_flush_vram(void);
extern void   text_render_string(Uint16 use_cache);
extern Uint16 text_decode_next_char(Uint16 use_cache);
extern void   text_upload_glyph(Uint16 glyph_id);
extern void   text_unpack_2bpp_to_4bpp(Uint32 *dst, const Uint16 *src,
                                       Uint16 color_nibble, Uint16 tile_count);
extern void   text_reset_glyph_cursor(Uint16 slot);
extern Uint16 text_draw_string(Uint8 *str, Uint16 col, Uint16 row,
                               Uint16 attr, Uint16 use_cache);
extern void   text_blit_tilemap(Uint16 *dst, const Uint16 *src, Uint16 base_tile,
                                Uint16 x, Uint16 y, Uint16 w, Uint16 h);

/* SBL Scroll Color / Priority Control */
extern void SCL_SetSpecialPriorityMode(Uint16 surfaces, Uint16 mode);
extern void SCL_SetBlur(Uint16 surfaces);
extern void SCL_DisableBlur(void);
extern void SCL_SetColMixMode(Uint16 ccmd, Uint16 exccen, Uint16 ccrtmd);
extern void SCL_EnableColMix(Uint16 surfaces);
extern void SCL_DisableColMix(Uint16 surfaces);
extern void SCL_SetSpecialColMixMode(Uint16 surfaces, Uint16 mode);
extern void SCL_SetPriority(Uint16 surfaces, Uint16 priority);
extern void SCL_SetColMixRate(Uint16 surfaces, Uint16 rate);
extern void SCL_SetColOffset(Uint16 surfaces, Uint16 offset_sel);
extern void SCL_DisableColOffset(Uint16 surfaces);
extern void SCL_SetColOffsetA(Uint16 r, Uint16 g, Uint16 b);
extern void SCL_SetColOffsetB(Uint16 r, Uint16 g, Uint16 b);

/* SBL CPU DMA transfer helpers */
extern void   DMA_CpuMemCopy4(void *dst, const void *src, Uint32 count);
extern Uint32 DMA_CpuResult(void);

#if defined(BAROQUE_TEXT_BRQ)
#define BAROQUE_TEXT_FLAGS_MASK 0x3EU
extern Uint32 g_brq_text_command_address;
extern Uint32 g_brq_player_work[];
extern void text_clear_sub_window(void);
#else
#define BAROQUE_TEXT_FLAGS_MASK 0x1EU
#endif

#endif /* BAROQUE_BRIGHT_H */
