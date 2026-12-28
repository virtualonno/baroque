#if !defined(BAROQUE_BRQ_VRAM_H)
#define BAROQUE_BRQ_VRAM_H

#include "saturn/types.h"
#include "saturn/vdp1.h"
#include "saturn/vdp2.h"

/*
 * Sprite texture pack loading, dynamic VDP1/VDP2 VRAM staging,
 * and fixed High/Low-WRAM asset scratch arenas for the dungeon overlay.
 */

/* High-WRAM scratch arenas above overlay BSS (0x060B0000..0x060FBBFF) */
extern Uint8 g_brq_texture_scratch[];
extern Uint8 g_brq_fixture_arena[];
extern Uint8 g_brq_bup_work_buf[];
extern Uint8 g_brq_work_area_last[];

#define BRQ_TEXTURE_SCRATCH_PTR ((const Uint8 *)g_brq_texture_scratch)
#define BRQ_FIXTURE_ARENA_PTR   ((BrqFixtureSet *)g_brq_fixture_arena)
#define BRQ_BUP_LIB_BUF         ((Uint8 *)g_brq_fixture_arena)
#define BRQ_BUP_WORK_BUF        ((Uint8 *)g_brq_bup_work_buf)
#define BRQ_WORK_AREA_START_U32 ((Uint32 *)g_brq_fixture_arena)
#define BRQ_WORK_AREA_LAST_U32  ((Uint32 *)g_brq_work_area_last)

/* Low-WRAM asset/UI staging buffers (0x00200000..0x00285000) */
#define BRQ_LWRAM_HUD_TILES_PTR         ((Uint8 *)0x00200000UL)
#define BRQ_LWRAM_GAUGE_EMPTY_PAT       ((Uint32 *)0x00200020UL)
#define BRQ_LWRAM_GAUGE_FILL_PAT        ((Uint32 *)0x00200200UL)
#define BRQ_LWRAM_GAUGE_DAMAGE_PAT      ((Uint32 *)0x00200220UL)
#define BRQ_LWRAM_HP_GAUGE_U32          ((Uint32 *)0x00203400UL)
#define BRQ_LWRAM_HP_GAUGE_PTR          ((Uint8 *)0x00203400UL)
#define BRQ_LWRAM_VT_GAUGE_U32          ((Uint32 *)0x00203800UL)
#define BRQ_LWRAM_VT_GAUGE_PTR          ((Uint8 *)0x00203800UL)
#define BRQ_LWRAM_HUD_PAL               ((Rgb15 *)0x00203C20UL)
#define BRQ_LWRAM_INV_PAL(off)          ((const Rgb15 *)(0x00203CC0UL + (off)))
#define BRQ_LWRAM_INV_TILES_A           ((const Uint32 *)0x00204000UL)
#define BRQ_LWRAM_INV_TILES_B           ((const Uint32 *)0x00205800UL)
#define BRQ_LWRAM_INV_MAP_U16           ((Uint16 *)0x00206A00UL)
#define BRQ_LWRAM_STATS_TILES_PTR       ((const Uint8 *)0x00208000UL)
#define BRQ_LWRAM_STATS_MAP_U16         ((Uint16 *)0x0020A600UL)
#define BRQ_LWRAM_MOVIE_PAL_PTR         ((const Rgb15 *)0x0020AFA0UL)
#define BRQ_LWRAM_ACTOR_SPRITES_AT(off) ((const Uint8 *)(0x0020E000UL + (off)))
#define BRQ_LWRAM_DIALOG_BASE           0x00210000UL
#define BRQ_LWRAM_DIALOG_STR_A          ((Uint8 *)0x00218C24UL)
#define BRQ_LWRAM_DIALOG_STR_B          ((Uint8 *)0x00218C4EUL)
#define BRQ_LWRAM_HUD_MAP_PTR           ((Uint16 *)0x00240000UL)
#define BRQ_LWRAM_HUD_MAP_U16           ((Uint16 *)0x00240000UL)
#define BRQ_LWRAM_HUD_MAP_AT_U16(off)   ((Uint16 *)(0x00240000UL + (off)))
#define BRQ_LWRAM_MAP_PIXELS_U32        ((Uint32 *)0x0024C000UL)
#define BRQ_LWRAM_ROOM_LIST_PTR         ((BrqRoomEntry *)0x00260000UL)
#define BRQ_LWRAM_SORT_BUFFER_PTR       ((BrqInventorySlot *)0x00262000UL)
#define BRQ_LWRAM_BASE_PACK_PTR         ((Uint8 *)0x00280000UL)
#define BRQ_LWRAM_EFFECT_PACK_PTR       ((Uint8 *)0x00285000UL)
#define BRQ_FLOOR_SOUND_COUNT           24

/* VDP2 VRAM plane destinations (0x25E05400..0x25E48400) */
#define BRQ_VRAM_MSG_CELLS_U32          ((Uint32 *)(VDP2_VRAM_BASE + 0x05400UL))
#define BRQ_VRAM_HUD_TILES_PTR          ((Uint8 *)(VDP2_VRAM_BASE + 0x08000UL))
#define BRQ_VRAM_HUD_TILES_U32          ((Uint32 *)(VDP2_VRAM_BASE + 0x08000UL))
#define BRQ_VRAM_INV_TILES_U32          ((Uint32 *)(VDP2_VRAM_BASE + 0x0A000UL))
#define BRQ_VRAM_HP_GAUGE_PTR           ((Uint8 *)(VDP2_VRAM_BASE + 0x0B400UL))
#define BRQ_VRAM_VT_GAUGE_PTR           ((Uint8 *)(VDP2_VRAM_BASE + 0x0B800UL))
#define BRQ_VRAM_MAP_CELLS_PTR          ((Uint16 *)(VDP2_VRAM_BASE + 0x0C000UL))
#define BRQ_VRAM_HUD_MAP_PTR            ((Uint16 *)(VDP2_VRAM_BASE + 0x48000UL))
#define BRQ_VRAM_HUD_MAP_U16            ((Uint16 *)(VDP2_VRAM_BASE + 0x48000UL))
#define BRQ_VRAM_MSG_MAP_U32            ((Uint32 *)(VDP2_VRAM_BASE + 0x48400UL))

typedef struct BrqSpriteRegion {
    Uint32 start, end;
    Uint16 type;
} BrqSpriteRegion;

extern BrqSpriteRegion g_brq_sprite_regions[8];
extern void brq_reserve_sprite_region(Uint16 type, Uint32 size);

/* One packed VDP1 character: byte offset in the source pack, then pixel size. */
typedef struct BrqSpriteChar {
    Uint32 offset;       /* Byte offset from the pack base. */
    Uint16 width;        /* Width in pixels. */
    Uint16 height;       /* Height in pixels. */
} BrqSpriteChar;

/* Sprite-pack header: palette byte offset/count, character table, entry count. */
typedef struct BrqSpritePack {
    Uint32 pal_offset;   /* Byte offset from the pack base. */
    Uint16 pal_count;    /* Number of 16-color palette banks. */
    const BrqSpriteChar *chars;
    Uint16 count;        /* Number of BrqSpriteChar entries. */
} BrqSpritePack;

typedef struct BrqSprCharTbl {
    Uint16 mode;
    Uint16 addr;
    Uint16 xy_size;
} BrqSprCharTbl;

typedef struct BrqSpritePart {
    Uint32 offset;
    Uint16 width, height, palette;
} BrqSpritePart;

typedef struct BrqSpriteImage {
    Uint32 palette_offset;
    const BrqSpritePart *parts;
} BrqSpriteImage;

typedef struct BrqBufferEntry {
    Uint8 *data;
    Uint16 count;
} BrqBufferEntry;

extern Rgb15 g_spr_palette_banks[][16];

/* Resident sprite and DMA helpers */
extern void SPR_2FillPalette(Uint16 pal_id, Rgb15 color, Uint16 count);
extern void DMA_ScuCopy(void *dst, const void *src, Uint32 size);

/* Resident VDP1 character table */
extern BrqSprCharTbl g_spr_characters[];
extern BrqSprCharTbl g_spr_staging_chars;

/* Dynamic VRAM pointers and scratch staging */
extern Uint32 g_brq_dynamic_sprite_base;
extern Uint32 g_brq_dynamic_sprite_cursor;
extern Uint32 g_brq_tile_sprite_base;

/* Sprite VRAM initialization helper */
extern void brq_init_dynamic_char(Uint32 vram_addr);

#endif /* BAROQUE_BRQ_VRAM_H */
