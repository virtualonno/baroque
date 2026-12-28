#if !defined(BAROQUE_BRQ_DUNGEON_H)
#define BAROQUE_BRQ_DUNGEON_H

#include "baroque/brq_object.h"
#include "baroque/render.h"

#define BRQ_GRID_WIDTH 64
#define BRQ_SECTORS 8
#define BRQ_ROOM_PLACED 0x2000
#define BRQ_EXIT_LINKED 0x2000
#define BRQ_EXIT_DIRECTION 0x0300

enum {
    BRQ_PASSAGE_NORTH = 0,
    BRQ_PASSAGE_EAST = 1,
    BRQ_PASSAGE_SOUTH = 2,
    BRQ_PASSAGE_WEST = 3,
    BRQ_PASSAGE_CORNER_NORTHEAST = 4,
    BRQ_PASSAGE_CORNER_SOUTHEAST = 5,
    BRQ_PASSAGE_CORNER_SOUTHWEST = 6,
    BRQ_PASSAGE_CORNER_NORTHWEST = 7,
    BRQ_PASSAGE_CORNER_NORTHWEST_RETURN = 8,
    BRQ_PASSAGE_CORNER_NORTHEAST_RETURN = 9,
    BRQ_PASSAGE_CORNER_SOUTHEAST_RETURN = 10,
    BRQ_PASSAGE_CORNER_SOUTHWEST_RETURN = 11,
    BRQ_PASSAGE_DOOR_NORTH = 12,
    BRQ_PASSAGE_DOOR_EAST = 13,
    BRQ_PASSAGE_DOOR_SOUTH = 14,
    BRQ_PASSAGE_DOOR_WEST = 15
};

enum {
    BRQ_ROOM_ENTRY_LIGHTING = 0,
    BRQ_ROOM_ENTRY_BLEND_LIGHTING = 1,
    BRQ_ROOM_ENTRY_ACTOR = 2,
    BRQ_ROOM_ENTRY_FIXTURE = 3,
    BRQ_ROOM_ENTRY_DROP_GROUP = 4,
    BRQ_ROOM_ENTRY_WALLS = 5
};

/* The low byte pairs two exits until the connecting passage is drawn. */
typedef struct BrqExit {
    Uint16 flags;
    Uint8 x, z;
} BrqExit;

typedef struct BrqExitSearch {
    Sint8 x, z;
    Uint16 flags;
} BrqExitSearch;

typedef struct BrqSectorStep {
    Sint8 x, z;
} BrqSectorStep;

typedef struct BrqHitQueue BrqHitQueue;

typedef struct BrqRoomEntry {
    Uint16 id;
    void *data;
} BrqRoomEntry;

typedef struct BrqRoom {
    Uint16 flags;
    Uint8 *tiles;
    Uint8 *rotations;
    BrqExit *exits;
    Uint16 exit_count;
    Uint8 *sectors;             /* Packed sector indices: z * 8 + x. */
    Uint16 sector_count;
    BrqRoomEntry *entries;
    Uint16 entry_count;
} BrqRoom;

/* The shade table mirrors the model hierarchy. A face points to four
 * packed colors, and each part supplies a list of these faces. */
typedef GouraudQuad **BrqPartShades;
typedef BrqPartShades *BrqModelShades;

typedef struct BrqDungeon {
    BrqRoom *rooms;
    Uint16 count;
    BrqModelShades *target_shades;
    BrqModelShades *active_shades;
} BrqDungeon;

extern BrqDungeon *g_brq_dungeon;
extern Uint32 g_brq_floor_grid[BRQ_GRID_WIDTH * BRQ_GRID_WIDTH];
extern Uint8 g_brq_sector_rooms[BRQ_SECTORS * BRQ_SECTORS];
extern void brq_set_tile(Uint16 x, Uint16 z, Uint16 tile);
extern BrqRoom *brq_room(Uint16 index);
extern Uint16 brq_room_count(void);
extern void brq_place_room(BrqRoom *room, Uint16 x, Uint16 z);
extern void brq_link_rooms(void);
extern Uint16 brq_room_allowed(BrqObject *object, Uint16 flags, BrqRoom *room);
extern Uint16 brq_pick_spawn_room(BrqObject *object, Uint16 flags);
extern Uint16 brq_place_in_room(BrqObject *object, Uint16 room);


extern BrqEntitySlot *brq_find_geometry_contact(BrqObject *object);
extern BrqExit *brq_find_exit(BrqRoom *room, Uint16 direction);
extern BrqExitSearch g_brq_route_offsets[];
extern BrqRoom *brq_find_placed_room(void);
extern BrqRoom *brq_place_connecting_room(Uint16 direction, Uint16 x, Uint16 z, Uint16 link);
extern BrqSectorStep g_brq_exit_offsets[];
extern Fixed32 g_brq_tile_probe_offsets[];
extern Mat3x4Fx g_brq_contact_rotations[];
extern Uint16 brq_probe_heights(BrqObject *object);
extern Uint16 brq_probe_object_tiles(BrqObject *object, Uint16 special);
extern Uint16 brq_room_fits(BrqRoom *room, Uint16 x, Uint16 z, Uint16 max_x, Uint16 max_z);
extern Uint16 brq_room_index(BrqRoom *room);
extern Uint16 brq_trace_grid(BrqObject *object);
extern Uint16 g_brq_room_choice_flags;
extern GouraudQuad *g_brq_room_marker_shades[];
extern void brq_apply_queued_hits(BrqEntitySlot *queue);
extern void brq_apply_room_lighting(BrqRoom *room, BrqRoomEntry *entry, Uint32 target);
extern void brq_apply_room_walls(BrqRoom *room, BrqRoomEntry *entry);
extern void brq_build_room_chain(Uint16 floor);
extern void brq_check_grid_corners(Fixed32 x, Fixed32 z, BrqObject *object);
extern void brq_collect_nearby_item(BrqObject *object, Uint16 radius);
extern void brq_draw_fixture(BrqEntitySlot *slot);
extern void brq_draw_four_sides(BrqEntitySlot *slot);
extern void brq_emit_fixture_sparks(BrqEntitySlot *slot);
extern void brq_join_horizontal(BrqExit *start, BrqExit *end);
extern void brq_join_passage_tile(Uint16 direction, Uint16 x, Uint16 z);
extern void brq_join_vertical(BrqExit *start, BrqExit *end);
extern void brq_offset_cardinal(BrqEntityRecord *record, BrqObject *object);
extern void brq_pair_exit(BrqRoom *room, BrqExit *exit);
extern void brq_queue_wall_hit(BrqObject *object);
extern void brq_release_item_slot(BrqObject *object);
extern void brq_reset_layout(void);
extern void brq_resolve_grid_contact(Sint16 col, Sint16 row, BrqObject *context);
struct BrqMesh;
extern void brq_resolve_mesh_contact(Fixed32 x, Fixed32 y, Fixed32 z, Vec3Fx *velocity, Fixed32 radius, struct BrqMesh *geometry, BrqContact *contact);
extern void brq_route_passage(Uint16 path, Uint16 *x, Uint16 *z, Uint16 direction, BrqExit *end);
extern void brq_route_room_exit(BrqExit *exit, Uint16 direction);
extern void brq_seal_exit(BrqExit *exit);
extern void brq_update_fixture_flare(BrqEntityRecord *spark);
extern void brq_update_flare_trap(BrqEntitySlot *slot);
extern void brq_update_paired_turning_fixture(BrqEntitySlot *slot);
extern void brq_update_pulsing_fixture(BrqEntitySlot *slot);
extern void brq_update_quad_turning_fixture(BrqEntitySlot *slot);
extern void brq_update_triple_turning_fixture(BrqEntitySlot *slot);
extern void brq_update_turning_fixture(BrqEntitySlot *slot);

#endif /* BAROQUE_BRQ_DUNGEON_H */
