#if !defined(BAROQUE_BRQ_PLAYER_H)
#define BAROQUE_BRQ_PLAYER_H

#include "baroque/brq_object.h"

#define BRQ_RESERVE_SLOTS 30U

enum {
    BRQ_FLOOR_EXIT_ASCENT = 0,
    BRQ_FLOOR_EXIT_SPIN = 1,
    BRQ_FLOOR_EXIT_DESCENT = 2
};

/* Persistent player condition bits, mirrored in BrqObject.flags. */
enum {
    BRQ_STATUS_EFFECT_01 = 0x01000000,
    BRQ_STATUS_EFFECT_02 = 0x02000000,
    BRQ_STATUS_EFFECT_04 = 0x04000000,
    BRQ_STATUS_EFFECT_08 = 0x08000000,
    BRQ_STATUS_EFFECT_10 = 0x10000000,
    BRQ_STATUS_EFFECT_20 = 0x20000000,
    BRQ_STATUS_EFFECT_40 = 0x40000000
};

/* Saturn 3D-pad identity and raw axis endpoints used by confusion handling. */
enum {
    BRQ_PAD_ID_ANALOG_3D = 22,
    BRQ_ANALOG_AXIS_MIN = 0,
    BRQ_ANALOG_AXIS_NEUTRAL = 128,
    BRQ_ANALOG_AXIS_MAX = 255
};

enum {
    BRQ_EQUIPPED_SPECIAL_WEAPON = 18,
    BRQ_EQUIPPED_SPECIAL_ACCESSORY = 24
};

typedef struct BrqPlayerRecord {
    Uint16 state, value;
    Uint8 data[64];                /* 32 live bytes followed by their snapshot */
} BrqPlayerRecord;

/* Player work also contains the inventory and the renderer's message flags. */
typedef struct BrqPlayerWork {
    Uint16 buttons[5];
    Uint32 analog_dead_zone;
    Uint16 floor;
    Uint32 floor_seed;
    Uint32 flags;
    Uint16 run_count;
    Uint16 exit_floor;
    Fixed32 exit_x, exit_z;
    Uint16 deepest_a, deepest_b;
    Uint16 route;
    Uint32 progress_flags;
    Uint16 saved_floor;
    Uint16 previous_run_count;
    BrqPlayerRecord records[28];
    Uint16 level;
    Uint32 score;
    Uint32 next_level_score;
    Sint16 hp;
    Uint16 max_hp;
    Sint16 vitality;
    Uint16 max_vitality;
    Sint16 strength;
    Uint16 max_strength;
    Uint16 extra_strength;
    Sint16 endurance;
    Uint16 max_endurance;
    Uint16 extra_endurance;
    Uint16 recovery_rate;
    Uint16 base_luck;
    Uint8 base_resist[10];
    BrqInventorySlot inventory[BRQ_INVENTORY_SLOTS];
    BrqInventorySlot pickup;        /* copy of the last collected item */
    BrqInventorySlot reserve[BRQ_RESERVE_SLOTS];
    Uint32 attribute_header[3];
    Uint8 condition;
    Uint8 attribute_id;
    Uint32 attributes;
    Uint32 extra_attributes;
    Uint16 attr_hp_bonus, attr_vitality_bonus;
    Uint8 attr_attack_bonus, attr_defense_bonus, attr_luck_bonus;
    Uint16 equipped;
    Uint16 armor;
    Uint16 accessory;
    Sint16 attack_bonus, defense_bonus;
    Uint16 hp_limit;
    Uint16 vitality_limit;
    Sint16 attack;
    Sint16 defense;
    Uint16 contact_status, contact_chance;
    Uint8 damage_resistance[3];
    Uint8 resistance[7];
    Uint16 status_time[6];          /* stat loss has no player timer */
    Uint16 element_resist_timer, exp_boost_timer, status_guard_timer, silence_timer;
    Uint32 seen_messages;
    Uint32 play_time;
} BrqPlayerWork __attribute__((__may_alias__));

extern Uint32 g_brq_player_work[];
#define BRQ_PLAYER ((BrqPlayerWork *)g_brq_player_work)

#define BRQ_HALVE_VALUE  0x8000U
#define BRQ_INVERT_VALUE 0x8001U

extern void brq_change_hp(BrqObject *object, Sint16 delta);
extern void brq_change_vitality(Sint16 delta);

#endif /* BAROQUE_BRQ_PLAYER_H */
