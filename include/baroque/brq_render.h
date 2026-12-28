#if !defined(BAROQUE_BRQ_RENDER_H)
#define BAROQUE_BRQ_RENDER_H

#include "baroque/brq_dungeon.h"
#include "baroque/brq_vram.h"
#include "baroque/render.h"

enum {
    BRQ_TILE_ROTATION_NORTH = 0x0000,
    BRQ_TILE_ROTATION_EAST = 0x4000,
    BRQ_TILE_ROTATION_SOUTH = 0x8000,
    BRQ_TILE_ROTATION_WEST = 0xc000
};

enum {
    BRQ_WINDOW_TVMD_NORMAL = 0,
    BRQ_WINDOW_TVMD_DOUBLE = 1,
    BRQ_WINDOW_TVMD_320 = 2,
    BRQ_WINDOW_TVMD_352 = 3,
    BRQ_WINDOW_TVMD_640 = 4,
    BRQ_WINDOW_TVMD_704 = 5,
    BRQ_WINDOW_TVMD_INTERLACE = 6,
    BRQ_WINDOW_TVMD_INTERLACE_DOUBLE = 7
};

enum {
    BRQ_ACTOR_TYPE_COMPOSITE = 16,
    BRQ_ACTOR_TYPE_PLAYER = 19,
    BRQ_ACTOR_TYPE_EFFECT_LIMIT = 26
};

/* VDP1 effect-model data uses Saturn 16.16 coordinates and normals. */
typedef struct BrqPolygon {
    Vec3Fx normal;       /* Face normal, each component in 16.16 fixed-point. */
    Uint16 vertex[4];    /* Four indices into the mesh point array. */
} BrqPolygon;

/* Four VDP1 draw words: flags, draw mode, texture number, palette bank. */
typedef struct BrqMaterial {
    Uint16 flags, mode, texture, palette;
} BrqMaterial;

#define BRQ_RGB15_WHITE             0xffffU
#define BRQ_FACE_NORMAL_NEGATIVE_Z  (-FIXED_ONE)
#define BRQ_SPRITE_PACK_COUNT       2
#define BRQ_ACTOR_SCALE_COUNT       52
#define BRQ_TILE_PROBE_OFFSET_COUNT 16
#define BRQ_EFFECT_HEIGHT_COUNT     36
#define BRQ_RING_OFFSET_COUNT       12
#define BRQ_PARTICLE_FRAME_COUNT    10
#define BRQ_IMPACT_FRAME_COUNT      4

/* Mesh schema: radius, point pointer/count, polygon pointer/count,
 * material pointer, then optional per-polygon Gouraud shade pointers. */
typedef struct BrqMesh {
    Fixed32 radius;
    Vec3Fx *points;
    Uint16 point_count;
    BrqPolygon *polygons;
    Uint16 faces;
    BrqMaterial *materials;
    BrqPartShades shades;
} BrqMesh;

typedef BrqMesh BrqMeshData;

typedef struct BrqPart {
    BrqMesh *mesh;
    Vec3Fx pos;
    Vec3Fx rot;
} BrqPart;

typedef struct BrqModel {
    BrqPart *parts;
    Uint8 count;
} BrqModel;

typedef BrqObject *(*BrqCreateFn)(void);

typedef struct BrqSpawnEntry {
    Uint16 type;
    Uint32 *data;
    BrqCreateFn create;
    Uint16 flags;
} BrqSpawnEntry;

typedef struct BrqFixtureSet {
    BrqSpritePack sprite_pack;
    BrqModel *tiles;
    BrqModel *models;
    BrqMesh **tile_properties;
    BrqMesh **special_properties;
    BrqDungeon *lighting;
    void (*setup)(void);
    Uint16 *layouts;
    BrqEntitySlot *(**fixtures)(void);
    BrqSpawnEntry *spawns;
    Uint16 spawn_count;
    Uint16 *weights;
    Uint16 *enemy_counts;
    Uint16 *intervals;
    Uint16 *item_counts;
} BrqFixtureSet;

typedef struct BrqPaletteTask {
    void (*update)(struct BrqPaletteTask *);
    Uint32 target;          /* Solid color, tagged palette pointer or sequence */
    Uint16 bank;
    Uint16 range;           /* Bank count, rotation bounds or sequence index */
    Uint16 rate;            /* High byte: step/phase, low byte: frame period */
    Uint16 delay;
    Uint32 flags;
} BrqPaletteTask;

typedef struct BrqShadeCache {
    Uint32 complete, pending;
} BrqShadeCache;

extern BrqFixtureSet *g_brq_fixtures;
extern void brq_draw_tile_model(BrqModel *model, Vec3Fx *angles, Vec3Fx *position,
                                Uint32 rotation, BrqModelShades shades);


extern BrqBufferEntry g_brq_linked_image_cache[8];
extern BrqBufferEntry g_brq_linked_palette_cache[4];
extern BrqMesh g_brqHitBurstMeshes[4];
extern BrqMesh g_brqImpactMesh4[];
extern BrqMesh g_brqRoomMeshes[];
extern BrqModelShades brq_tile_shades(Uint32 *cell, Uint32 target);
extern BrqPaletteTask g_brq_palette_tasks[32];
extern BrqShadeCache g_brq_shade_cache[2];
extern BrqSpritePart g_brq_actor_sprite_parts[];
extern Uint32 g_brq_contact_msg_0[];
extern Uint32 g_brq_contact_msg_1[];
extern Uint32 g_brq_contact_msg_2[];
extern Uint32 g_brq_contact_msg_3[];
extern Uint32 g_brq_contact_msg_4[];
extern Uint32 g_brq_contact_msg_6[];
extern Uint32 g_brq_contact_msg_8[];
extern Uint32 g_brq_contact_msg_9[];
extern Uint32 g_brq_contact_msg_10[];
extern Uint32 g_brq_contact_msg_11[];
extern Uint32 g_brq_contact_msg_12[];
extern Uint32 g_brq_contact_msg_13[];
extern Uint32 g_brq_contact_msg_14[];
extern Uint32 g_brq_contact_msg_15[];
extern Uint32 g_brq_contact_msg_16[];
extern BrqPolygon g_brqBillboardFaces[];
extern BrqMaterial g_brqBillboardMaterials[];
extern Fixed32 g_brq_actor_scales[];
extern BrqMesh g_brq_drifting_mesh[];
extern Sint16 g_brq_item_palette_pairs[][2];
extern Sint32 brq_submit_actor(BrqObject *object, Sint32 slot, const BrqMesh *model, Vec3Fx *angles, Vec3Fx *pos, Vec3Fx *scale, Sint16 texture, Sint16 frame, GouraudQuad **gouraud, Uint16 flags);
extern Sint32 brq_submit_unhidden_actor(BrqObject *object, Sint32 slot, const BrqMesh *model, Vec3Fx *angles, Vec3Fx *pos, Vec3Fx *scale, Sint16 texture, Sint16 frame, GouraudQuad **gouraud, Uint16 flags);
extern Uint16 brq_blend_quad(Rgb15 *base, Rgb15 *target, Rgb15 *dest);
extern Uint16 brq_blend_tile_shades(Uint32 tile);
extern Uint16 brq_start_fade(BrqPaletteTask *params);
extern Uint16 g_brq_lighting_phase;
extern Uint16 g_brq_linked_char_index;
extern Uint16 g_brq_linked_palette_index;
extern Uint32 g_brq_actor_palette_offsets[];
extern Uint8 *g_brq_linked_sprite_base;
extern Uint8 *g_brq_linked_sprite_cursor;
extern Uint8 *g_brq_linked_sprite_limit;
extern BrqSpritePack g_brq_base_pack;
extern BrqSpritePack g_brq_effect_pack;
extern BrqMesh g_brq_floor_item_mesh[];
extern BrqMesh g_brq_item_meshes[];
extern Vec3Fx g_brq_actor_alt_angles;
extern Vec3Fx g_brq_actor_draw_angles;
extern Vec3Fx g_brq_item_model_scales;
extern Vec3Fx g_brq_tile_angles;
extern void brq_announce_nearby_item(BrqObject *item);
extern void brq_clear_palette_task(BrqPaletteTask *task);
extern void brq_copy_tile_shades(Uint32 tile, Uint32 target);
extern void brq_dispatch_frame(void);
extern void brq_fade_palette(BrqPaletteTask *task);
extern void brq_init_dynamic_vram(void);
extern void brq_init_hud(void);
extern void brq_load_sprite_pack(const BrqSpritePack *pack, const Uint8 *base,
                                 Uint16 char_id, Uint16 pal_id);
extern void brq_release_if_player_inactive(BrqObject *object);
extern void brq_reset_shade_cache(void);
extern void brq_rotate_palette(BrqPaletteTask *task);
extern void brq_stage_actor_image(BrqObject *object, const BrqSpriteImage *image);
extern void brq_stage_actor_sprites(BrqObject *object, Uint16 stage_only);
extern void brq_stage_sprite_pack(const BrqSpritePack *pack);
extern void brq_update_floor_item(BrqObject *object);
extern void brq_update_floor_trap(BrqObject *item);
extern void brq_update_palette_sequence(BrqPaletteTask *task);
extern void brq_update_visible_tiles(Vec3Fx *light, Vec3Fx *angles);

#endif /* BAROQUE_BRQ_RENDER_H */
