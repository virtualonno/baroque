#if !defined(BAROQUE_BRQ_H)
#define BAROQUE_BRQ_H

#include "saturn/types.h"

/*
 * Core gameplay overlay shared entity, actor physics, and inventory structures.
 */

#define BRQ_MAX_ACTORS       16U
#define BRQ_MAX_ENTITIES     30U
#define BRQ_INVENTORY_SLOTS  20U
#define BRQ_DECIMAL_DIGIT_COUNT 10

enum {
    BRQ_OBJECT_POOL_PLAYER = 0,
    BRQ_OBJECT_POOL_ACTORS = 1,
    BRQ_OBJECT_POOL_ITEMS = 15,
    BRQ_OBJECT_POOL_EFFECTS = 65,
    BRQ_OBJECT_POOL_LINKED_SPRITES = 73
};

enum {
    BRQ_EXIT_NORTH = 0x0000,
    BRQ_EXIT_EAST = 0x0100,
    BRQ_EXIT_SOUTH = 0x0200,
    BRQ_EXIT_WEST = 0x0300
};

enum {
    BRQ_FIXTURE_NORTH = 0x0000,
    BRQ_FIXTURE_EAST = 0x4000,
    BRQ_FIXTURE_SOUTH = 0x8000,
    BRQ_FIXTURE_WEST = 0xc000
};

enum {
    BRQ_TILE_EMPTY = 0xff,
    BRQ_TILE_STRAIGHT_NORTH_SOUTH = 0xec,
    BRQ_TILE_STRAIGHT_EAST_WEST = 0xed,
    BRQ_TILE_CORNER_A = 0xee,
    BRQ_TILE_CORNER_B = 0xef,
    BRQ_TILE_CORNER_C = 0xf0,
    BRQ_TILE_CORNER_D = 0xf1,
    BRQ_TILE_CROSSROAD = 0xf2,
    BRQ_TILE_T_JUNCTION_A = 0xf7,
    BRQ_TILE_T_JUNCTION_B = 0xf8,
    BRQ_TILE_T_JUNCTION_C = 0xf9,
    BRQ_TILE_T_JUNCTION_D = 0xfa,
    BRQ_TILE_DOOR_NORTH = 0xfb,
    BRQ_TILE_DOOR_EAST = 0xfc,
    BRQ_TILE_DOOR_SOUTH = 0xfd,
    BRQ_TILE_DOOR_WEST = 0xfe
};

enum {
    BRQ_STAGE_SURFACE = 0x000,
    BRQ_STAGE_TOWER = 0x100,
    BRQ_STAGE_SIDE = 0x200,
    BRQ_STAGE_RETURN = 0x300,
    BRQ_STAGE_TOWER_ALT = 0xf00
};

enum {
    BRQ_FLOOR_INTRO = 0x107,
    BRQ_FLOOR_FLARE_A = 0x10a,
    BRQ_FLOOR_FLARE_B = 0x10b,
    BRQ_FLOOR_FLARE_C = 0x10c,
    BRQ_FLOOR_BOSS = 0x10e,
    BRQ_FLOOR_ROUTE_A = 0x10d,
    BRQ_FLOOR_ROUTE_B = 0x110,
    BRQ_FLOOR_ENDING_A = 0x111,
    BRQ_FLOOR_ENDING_B = 0x112,
    BRQ_FLOOR_ENDING_C = 0x115,
    BRQ_FLOOR_ENDING_D = 0x116
};

enum {
    BRQ_ITEM_CLASS_WEAPON = 0x100,
    BRQ_ITEM_CLASS_SHIELD = 0x200,
    BRQ_ITEM_CLASS_ARMOR = 0x300,
    BRQ_ITEM_CLASS_ACCESSORY = 0x400,
    BRQ_ITEM_CLASS_CONSUMABLE = 0x500,
    BRQ_ITEM_CLASS_STATUS = 0x600,
    BRQ_ITEM_CLASS_SCRIPT = 0x700,
    BRQ_ITEM_CLASS_ATTRIBUTE = 0xd00,
    BRQ_ITEM_CLASS_IDENTIFIED = 0xe00
};

enum {
    BRQ_ACCESSORY_ATTACK = 2,
    BRQ_ACCESSORY_ARMOR = 3,
    BRQ_ACCESSORY_LUCK = 4,
    BRQ_ACCESSORY_ALL_STATS = 5,
    BRQ_ACCESSORY_DAMAGE_DOUBLE = 12,
    BRQ_ACCESSORY_MAXIMUM = 14
};

enum {
    BRQ_ARMOR_BONUS_HP = 7,
    BRQ_ARMOR_BONUS_VITALITY = 8,
    BRQ_ARMOR_BONUS_ATTACK = 9,
    BRQ_ARMOR_BONUS_LUCK = 10,
    BRQ_ARMOR_SPECIAL_CONTACT = 11,
    BRQ_ARMOR_SPECIAL = 19
};

enum {
    BRQ_WEAPON_BONUS_HP = 8,
    BRQ_WEAPON_BONUS_VITALITY = 9,
    BRQ_WEAPON_BONUS_ARMOR = 10,
    BRQ_WEAPON_BONUS_LUCK = 11,
    BRQ_WEAPON_LOW_HEALTH = 20,
    BRQ_WEAPON_RANDOM_FLAG = 27,
    BRQ_WEAPON_POWER_QUADRUPLE = 28,
    BRQ_WEAPON_SPECIAL = 29
};

enum {
    BRQ_ATTRIBUTE_HP = 5,
    BRQ_ATTRIBUTE_VITALITY = 6,
    BRQ_ATTRIBUTE_ATTACK = 7,
    BRQ_ATTRIBUTE_DEFENSE = 8,
    BRQ_ATTRIBUTE_LUCK = 9,
    BRQ_ATTRIBUTE_STORED = 24
};

enum {
    BRQ_SCRIPT_ITEM_TIMER_A = 21,
    BRQ_SCRIPT_ITEM_TIMER_B = 22,
    BRQ_SCRIPT_ITEM_TIMER_C = 23
};

enum {
    BRQ_OBJECT_EFFECT_UNARMED = 0,
    BRQ_OBJECT_EFFECT_IMPACT = 0x201,
    BRQ_EQUIPPED_EFFECT_FIRE = 13,
    BRQ_EQUIPPED_EFFECT_STAFF = 15,
    BRQ_EQUIPPED_EFFECT_WAVE = 17,
    BRQ_EQUIPPED_EFFECT_BLADE = 21,
    BRQ_EQUIPPED_EFFECT_GUN = 16
};

enum {
    BRQ_CONDITION_RECOVERY = 1,
    BRQ_CONDITION_ITEM_LOCK = 3,
    BRQ_CONDITION_FIRE = 13,
    BRQ_CONDITION_ICE = 14,
    BRQ_CONDITION_POISON = 15,
    BRQ_CONDITION_CURSE = 16,
    BRQ_CONDITION_SPECIAL = 20,
    BRQ_CONDITION_PROTECTED = 21
};

enum {
    BRQ_DISPLAY_NON_INTERLACE = 0,
    BRQ_DISPLAY_224_LINES = 0,
    BRQ_DISPLAY_352_PIXELS = 1
};

enum {
    BRQ_MOVIE_CHOICE_TOP = 0,
    BRQ_MOVIE_CHOICE_BOTTOM = 1,
    BRQ_MOVIE_CHOICE_CONFIRM = 2
};

enum {
    BRQ_SEQUENCE_PHASE_OPEN = 0,
    BRQ_SEQUENCE_PHASE_REQUEST = 1,
    BRQ_SEQUENCE_PHASE_READ = 2
};

enum {
    BRQ_PAD_ID_NONE = 0,
    BRQ_PAD_ID_DIGITAL = 2,
    BRQ_PAD_ID_ANALOG = 22
};

enum {
    BRQ_SEQUENCE_UNCOMPRESSED = 0,
    BRQ_SEQUENCE_COMPRESSED = 1
};

enum {
    BRQ_TEXT_COMMAND_RECORD_INC = 0x100,
    BRQ_TEXT_COMMAND_RECORD_SET = 0x200,
    BRQ_TEXT_COMMAND_INC_BYTE = 0x300,
    BRQ_TEXT_COMMAND_INC_WORD = 0x400,
    BRQ_TEXT_COMMAND_INC_LONG = 0x500,
    BRQ_TEXT_COMMAND_SET_BYTE = 0x600,
    BRQ_TEXT_COMMAND_SET_WORD = 0x700,
    BRQ_TEXT_COMMAND_SET_LONG = 0x800,
    BRQ_TEXT_COMMAND_COPY_BYTE = 0x900,
    BRQ_TEXT_COMMAND_COPY_WORD = 0xa00,
    BRQ_TEXT_COMMAND_COPY_LONG = 0xb00,
    BRQ_TEXT_COMMAND_OR_BYTE = 0xc00,
    BRQ_TEXT_COMMAND_OR_WORD = 0xd00,
    BRQ_TEXT_COMMAND_OR_LONG = 0xe00,
    BRQ_TEXT_COMMAND_AND_NOT_BYTE = 0xf00,
    BRQ_TEXT_COMMAND_AND_NOT_WORD = 0x1000,
    BRQ_TEXT_COMMAND_AND_NOT_LONG = 0x1100
};

/* 64-byte kinematic actor record (16-slot pool) */
typedef struct BrqActor {
    void (*update)(struct BrqActor *);
    Uint32  header[3];   /* Link/header metadata words */
    Fixed32 x;           /* World X position (16.16 fixed-point) */
    Fixed32 y;           /* World Y position (16.16 fixed-point) */
    Fixed32 z;           /* World Z position (16.16 fixed-point) */
    Fixed32 vx;          /* X velocity per frame */
    Fixed32 vy;          /* Y velocity per frame */
    Fixed32 vz;          /* Z velocity per frame */
    Uint32  flags;       /* State bitfield (bit 3 = motion locked) */
    Uint32  extra[4];    /* Type-specific actor parameters */
    Uint16  state;
    Uint16  type;
} BrqActor;

#define BRQ_ACTOR_FLAG_LOCKED  0x00000008UL

/* 56-byte entity slot (30-slot pool) */
typedef struct BrqEntitySlot {
    void (*handler)(struct BrqEntitySlot *); /* NULL = free slot */
    Vec3Fx angles;
    Vec3Fx position;
    struct BrqMesh *geometry;
    union {
        struct {
            unsigned char pad_0x20[2];
            Uint8 variant;
        } base;
        struct {
            Uint8 phase, timer, variant, hit_timer;
            Fixed32 spread;
            Uint8 flare_timer;
        } flare;
        struct {
            Uint8 initialized, phase, timer;
            Vec3Fx scale;
        } pulse;
        struct {
            Uint8 frame, phase, timer, shade;
            Fixed32 height;
        } marker;
        struct {
            Uint8 hits[4];
        } hit_rows[4];
    } work;
    Uint32 flags;        /* Bit 8 cleared after dispatch */
    Uint16 room_tag;     /* Fixture type or (0xff00 | room_index) for hit queues */
    Uint16 attack;
} BrqEntitySlot;

/* 44-byte inventory slot; flags precede each item key in the same entry. */
typedef struct BrqInventorySlot {
    Uint32 flags;
    Uint16 key;                  /* Zero marks an empty entry */
    Sint16 level;
    Uint16 progress;
    unsigned char pad_0x0a;
    Uint8  script_result;
    Uint32 saved_flags;
    Uint16 saved_key;
    Sint16 saved_level;
    Uint8  parasite;
    Uint8  attribute;
    Uint8  saved_parasite;
    Uint8  saved_attribute;
    Uint32 attributes;
    Uint8  tick_timer;
    unsigned char pad_0x1d[3];
    Uint16 hp_bonus;
    Uint16 vitality_bonus;
    Uint8  attack_bonus;
    Uint8  defense_bonus;
    Uint8  luck_bonus;
    Uint8  stored_attribute;
    Uint16 kill_count;
} BrqInventorySlot;

/* Gameplay overlay globals */
extern Uint32            g_brq_rng_seed;
extern BrqActor         *g_brq_actor_head;
extern BrqInventorySlot  g_brq_inventory_slots[BRQ_INVENTORY_SLOTS];
extern BrqActor          g_brq_actors[BRQ_MAX_ACTORS];
extern BrqEntitySlot     g_brq_entities[BRQ_MAX_ENTITIES];

#endif /* BAROQUE_BRQ_H */
