#if !defined(BAROQUE_BRQ_OBJECT_H)
#define BAROQUE_BRQ_OBJECT_H

#include "baroque/brq.h"

/* The 160-byte object pool is separate from the 64-byte actor ring.
 * Slot zero is the player. Only slots 1..64 have a parallel stats record. */
#define BRQ_OBJECT_COUNT 93
#define BRQ_RECORD_COUNT 32
#define BRQ_ACTOR_TYPE_TABLE_COUNT 27
#define BRQ_PAIRED_SLOT 0x8000U

typedef struct BrqBounds {
    Fixed32 radius, y0, y1;
} BrqBounds;

typedef struct BrqShape {
    Fixed32 radius;
    BrqBounds *bounds;
    unsigned char pad_0x08[12];
} BrqShape;

typedef struct BrqContact {
    Uint16 hit;
    Fixed32 x, z, distance;
} BrqContact;

extern BrqContact g_brq_contact;

typedef struct BrqObject {
    void (*update)(struct BrqObject *);
    Vec3Fx angles;
    Fixed32 x, y, z;
    Vec3Fx velocity;
    Uint32 flags;
    Fixed32 pitch;
    Fixed32 heading;
    Fixed32 movement_heading;
    BrqShape *shape;
    Fixed32 y0, y1;
    Fixed32 min_x, max_x, max_z, min_z;
    Uint16 id;
    Uint16 sub_state;
    Uint16 state;
    Fixed32 param;
    union {
        Uint32 word;
        Uint8 hit[4];
    } spread;                    /* Per-direction hits for spread attacks */
    Uint16 work_x, work_z;
    Uint32 work_word;
    Uint8 phase, delay;
    struct BrqObject *target;
    Uint16 effect_flags;
    Sint16 attack;
    Uint16 element_flags;
    Vec3Fx scale;
    unsigned char pad_0x88[12];
    Vec3Fx extra_offset;
} BrqObject;

typedef void (*BrqObjectFn)(BrqObject *);

typedef struct BrqAnimFrame {
    Uint16 duration;
    unsigned char pad_0x02[6];
    Uint32 image;
} BrqAnimFrame;

typedef union BrqScaleWord {
    Uint16 halves[2];
    Fixed32 scale;
} BrqScaleWord;

typedef struct BrqObjectStats {
    Uint16 type;                 /* High byte indexes the type table. */
    Uint32 sprite_addr;
    Uint16 anim_index, anim_timer, anim_flags;
    struct BrqAnimFrame *frame;
    Uint32 frame_image;
    Uint16 move_heading, scale_index, scale_timer;
    Uint16 state;
    Sint16 hp, base_param;
    Sint16 attack_mod, defense_mod;
    Uint16 contact_chance;
    Uint16 status_time[7];
    Uint16 resistance_timer;
    Uint16 timer;
    Uint32 flags;
    Uint16 item;
    Sint16 amount;
    unsigned char pad_0x44[16];
    Uint32 item_attributes;
    unsigned char pad_0x58[16];
} BrqObjectStats;

typedef struct BrqEntityRecord {
    void (*update)(struct BrqEntityRecord *);
    Vec3Fx angles;
    Fixed32 x, y, z;
    Vec3Fx origin;
    Uint32 draw_flags;
    Vec3Fx scale;
    Uint16 id;
    unsigned char pad_0x3a[34];
    BrqObject *owner;
    Sint32 param_a, param_b;
    Uint32 param_c;
    union {
        Sint32 value;
        Sint32 spark_dir;
    } param_d;
    Vec3Fx displacement;
    Uint32 param_e;
    Uint16 age;
    Uint16 flags;
} BrqEntityRecord;

typedef void (*BrqRecordFn)(BrqEntityRecord *);

/* One of the 27 actor-type records consumed by brq_init_object_stats and
 * brq_type_info: combat values, three weighted drops, then resistances. */
typedef struct BrqTypeInfo {
    Uint16 hp;                    /* Initial hit points. */
    Sint16 defense;               /* Base defense. */
    Sint16 base_param;            /* Type-specific base parameter. */
    Uint16 crit_chance, experience;
    Uint16 drop_keys[3];          /* Item keys for the three drop slots. */
    Uint16 drop_flags[3];         /* Per-drop eligibility/condition flags. */
    Uint16 drop_weights[3];       /* Relative weights for those slots. */
    unsigned char pad_0x1c[2];    /* ABI-preserved gap before byte tables. */
    Uint8 damage_resistance[3];   /* Element damage resistance bytes. */
    Uint8 resistance[7];          /* Status resistance bytes. */
} BrqTypeInfo;

extern BrqTypeInfo *brq_type_info(BrqObject *object);
extern BrqEntityRecord *brq_attach_record(BrqObject *owner, BrqRecordFn update);
extern void brq_clear_record(BrqEntityRecord *record);
extern BrqEntityRecord g_brq_effect_records[BRQ_RECORD_COUNT];
extern Uint16 g_brq_dispatch_count;
extern BrqObject g_brq_objects[BRQ_OBJECT_COUNT];
extern BrqObject *g_brq_contact_item;
extern Uint16 brq_object_has_shape(BrqObject *object);
extern Uint16 brq_object_type(BrqObject *object);
extern BrqObjectStats *brq_object_stats(BrqObject *object);
extern Uint16 brq_object_index(BrqObject *object);
extern void brq_update_object(BrqObject *object);
extern void brq_update_bounds(BrqObject *object);
extern BrqObject *brq_trace_actors(BrqObject *object, BrqObject *first, Uint16 mode);
extern void brq_advance_object_id(void);
extern void brq_clear_object(BrqObject *object);
extern void brq_release_object(BrqObject *object);
extern BrqObject *brq_create_object(BrqObjectFn update, Uint16 first, Uint16 flags);
extern Uint32 brq_rng_next(void);
extern BrqEntitySlot *brq_create_entity(void (*handler)(BrqEntitySlot *));
extern void brq_set_velocity(Fixed32 speed, Fixed32 pitch, Fixed32 heading, BrqObject *object);
extern Uint32 brq_object_tile(BrqObject *object);
extern Uint16 brq_object_sector_room(BrqObject *object);
extern Uint16 brq_object_room(BrqObject *object);
extern Uint16 brq_shared_room(BrqObject *a, BrqObject *b);
extern Fixed32 brq_ground_distance(BrqObject *a, BrqObject *b);
extern Fixed32 brq_target_distance(BrqObject *a, BrqObject *b, Fixed32 limit);
extern Uint16 brq_target_heading(BrqObject *a, BrqObject *b, Uint16 arc);
extern Fixed32 brq_check_object_pair(BrqObject *a, BrqObject *b, Fixed32 radius, Uint16 arc);
extern BrqObject *brq_nearest_in_arc(BrqObject *object, Fixed32 radius, Uint16 arc, Fixed32 unused);
extern Uint16 brq_trace_world(BrqObject *object);
extern Sint32 brq_draw_visible_actor(BrqObject *object, Sint32 slot, const struct BrqMesh *model,
                                     Vec3Fx *angles, Vec3Fx *pos, Vec3Fx *scale,
                                     Sint16 texture, Sint16 frame, GouraudQuad **gouraud, Uint16 flags);
extern void brq_show_status_guard(BrqObject *object);
extern void brq_spawn_status_marker(BrqObject *object, Uint16 mode);
extern void brq_update_enemy_spawns(void);
extern Uint16 brq_in_view(BrqObject *object);
extern Uint16 brq_probe_vertical(BrqObject *object);
extern Uint32 brq_random_range(Uint32 first, Uint32 last);
extern BrqActor *brq_spawn_actor(BrqObject *object);
extern void brq_set_object_effect(BrqObject *object, Uint16 value, Uint16 flags);
extern BrqEntityRecord *brq_spawn_effect(BrqObject *owner, BrqRecordFn update);
extern void brq_spawn_effect_pair(BrqObject *owner);

#endif /* BAROQUE_BRQ_OBJECT_H */
