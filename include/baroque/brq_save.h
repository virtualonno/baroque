#if !defined(BAROQUE_BRQ_SAVE_H)
#define BAROQUE_BRQ_SAVE_H

#include "baroque/sys.h"
#include "baroque/brq_player.h"
#include "saturn/hw.h"

/* Disable the reset button for the duration of a BIOS backup operation. */
#define BRQ_BUP_INIT  SATURN_BUP_INIT_VEC
#define BRQ_BUP_WRITE ((*(BupWriteFn **)SATURN_BUP_LIB_VEC_ADDR)[4])
#define BRQ_SMPC_RESET(command) \
    do { \
        while (SMPC_SF & 1) {} \
        SMPC_SF = 1; \
        SMPC_COMREG = (command); \
        while (SMPC_SF & 1) {} \
    } while (0)

#define BRQ_RANKS 50
#define BRQ_MAX_TIME 0x014996ffUL

enum {
    BRQ_SAVE_EXIT_OPTION_1 = 4,
    BRQ_SAVE_EXIT_OPTION_1_ALT = 8,
    BRQ_SAVE_EXIT_OPTION_2 = 16,
    BRQ_SAVE_EXIT_OPTION_2_ALT = 32,
    BRQ_SAVE_EXIT_OPTION_3 = 64,
    BRQ_SAVE_EXIT_OPTION_3_ALT = 128
};

typedef struct BrqRanking {
    Uint8 name[6];
    Uint16 level;
    Uint32 score;
    Uint16 floor;
    Uint32 play_time;
    Uint16 run_count, result;
} BrqRanking;

typedef struct BrqBupDirectory {
    Uint8 filename[12];
    Uint8 comment[11];
    Uint8 language;
    Uint32 date;
    Uint32 size;
    Uint16 blocks;
} BrqBupDirectory;

typedef struct BrqOptions {
    Uint32 checksum;
    Uint16 option_flags, cursor_mode;
    unsigned char pad_0x08;
    Uint8 mono_bgm;
    unsigned char pad_0x0a;
    Uint8 bgm_enabled;
    unsigned char pad_0x0c;
    Uint8 effects_volume;
    Uint16 wide_screen;
    Uint16 mode;
    unsigned char pad_0x12[2];
    Uint16 buttons[5];
    unsigned char pad_0x1e[6];
    Uint16 rank;
    BrqRanking rankings[BRQ_RANKS];
} BrqOptions;

typedef struct BrqSaveData {
    Uint32 checksum;
    Uint16 resume_mode;
    unsigned char pad_0x06[4];
    Uint8 name[6];
    Uint32 play_time;
    Fixed32 brightness;
    Uint16 restart, rank;
    unsigned char pad_0x1c[4];
    Uint16 initial_max_hp;
    BrqPlayerWork player;
} BrqSaveData;

/* Shared work area also read by the title overlay. */
typedef struct BrqSaveWork {
    BaroqueWorkRam system;
    unsigned char pad_0x0c[4];
    BrqBupDirectory options_file;
    BrqOptions options;              /* +0034 */
    Uint16 flags;                    /* +050c */
    unsigned char pad_0x50e;
    Uint8 slot;
    BrqBupDirectory save_file;
    BrqSaveData data;                /* +0534 */
} BrqSaveWork;

#define BRQ_SAVE ((BrqSaveWork *)BAROQUE_WORK_RAM_ADDR)

typedef struct BrqRecordPair {
    Uint8 data[64];
    unsigned char pad_40[4];
} BrqRecordPair;

typedef void (*BupInitFn)(Uint8 *library, Uint8 *work, Uint8 *devices);
typedef Uint32 (*BupWriteFn)(Uint32 device, BrqBupDirectory *dir, void *data, Uint32 mode);

extern Uint32 g_brq_elapsed_play_time;
extern Uint16 brq_find_rank(BrqPlayerWork *player);
extern void brq_insert_rank(Uint16 index, BrqPlayerWork *player);
extern void brq_copy_save_bytes(Uint8 *dst, const Uint8 *src, Uint16 count);
extern Uint32 bup_set_date_from_rtc(void);
extern unsigned int brq_save_checksum(const Uint8 *data, unsigned int size);


extern BrqRecordPair g_brq_record_data[28];
extern Uint16 brq_load_player(BrqPlayerWork *player);
extern Uint16 g_brq_floor_state;
extern Uint16 g_brq_save_rank;
extern Uint8 *g_brq_record_reset_flags[];
extern Uint8 g_brq_backup_config[];
extern Uint8 g_brq_game_save_comment[];
extern Uint8 g_brq_initial_load_state[];
extern Uint8 g_brq_load_state[];
extern Uint8 g_brq_save_filename[12];
extern Uint8 g_brq_system_save_comment[];
extern void brq_reset_inventory(void);
extern void brq_reset_player_state(Uint16 mode);
extern void brq_reset_save_records(BrqPlayerWork *player);
extern void brq_snapshot_records(void);

#endif /* BAROQUE_BRQ_SAVE_H */
