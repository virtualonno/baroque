#if !defined(CPK_BACKUP_H)
#define CPK_BACKUP_H

#include "baroque/cpk_movie.h"
#include "saturn/smpc.h"

typedef struct CpkSystemData {
    Uint32 checksum;
    Uint16 version, flags, sound, music, effects, reserved, option;
    Uint16 layout, buttons[5];
    Uint8 rest[0x4d8 - 30];
} CpkSystemData;

typedef struct CpkSaveHeader {
    Uint32 checksum;
    Uint16 mode, version, length;
    Uint8 name[6];
    Uint32 time, brightness;
    Uint16 restart, rank;
    unsigned char pad_0x1c[4];
    Uint16 initial_max_hp;
    unsigned char pad_0x22[30];
    Uint16 run_count;
    Uint8 body[0x7cc - 66];
    Uint16 player[10];
} CpkSaveHeader;

typedef struct CpkBackup {
    Uint16 flags, status;
    Uint32 movie, brightness;
    Uint16 resume, pad;
    CpkBupDir system_dir;
    CpkSystemData system;
    Uint16 save_flags, slot;
    CpkBupDir save_dir;
    union {
        Uint8 bytes[4380];
        CpkSaveHeader header;
    } save;
} CpkBackup;

typedef struct CpkFilename {
    Uint8 text[12];
} CpkFilename;

typedef struct CpkBupStat {
    Uint8 reserved[22];
    Uint16 free_count;
} CpkBupStat;

typedef struct CpkSavedGame {
    Uint32 checksum;
    Uint16 mode, version, length;
    Uint8 body[4370];
} CpkSavedGame;

typedef struct CpkSaveInfo {
    Uint32 checksum;
    Uint16 mode, version, length;
    Uint8 name[6];
    Uint32 time;
    Uint8 reserved[12];
    Sint16 initial_max_hp;
    Uint16 pad;
    Uint16 data[15];
    Uint8 body[0x7cc - 66];
    Sint16 player[10];
    Uint8 rest[0x10ea - 0x7e0];
    Sint16 max_hp, max_vit;
} CpkSaveInfo;

/* Backup-device selector masks passed to the BIOS directory helpers. */
enum {
    CPK_BACKUP_MASK_INTERNAL_SLOT_1 = 0x10,
    CPK_BACKUP_MASK_INTERNAL_SLOT_2 = 0x20,
    CPK_BACKUP_MASK_SYSTEM = 0x100,
    CPK_BACKUP_MASK_CARTRIDGE_SLOT_1 = 0x40,
    CPK_BACKUP_MASK_CARTRIDGE_SLOT_2 = 0x80,

    CPK_BACKUP_STATUS_INTERNAL_FULL = 0x6000,
    CPK_BACKUP_STATUS_BOTH_FULL = 0xE000,
    CPK_BACKUP_STATUS_CARTRIDGE_EMPTY = 0x2000,
    CPK_BACKUP_STATUS_CARTRIDGE_FULL = 0xA000,
    CPK_BACKUP_STATUS_INTERNAL_EMPTY = 0x4000,
    CPK_BACKUP_STATUS_SYSTEM_FULL = 0x8000,
    CPK_BACKUP_STATUS_ALL_EMPTY = 0xC000
};

#define CPK_BACKUP ((CpkBackup *)BAROQUE_WORK_RAM_ADDR)
#define CPK_INTERNAL_SLOT_2_NAME ((Uint8 *)&g_cpk_save_directory[1])
#define CPK_CARTRIDGE_SLOT_1_NAME ((Uint8 *)&g_cpk_save_directory[2])
#define CPK_CARTRIDGE_SLOT_2_NAME ((Uint8 *)&g_cpk_save_directory[3])
#define CPK_CARTRIDGE_SAVE_RECORDS (g_cpk_save_records + 2 * 4380)

typedef void (*BupInitFn)(void *, void *, void *);
typedef Sint32 (*BupStatFn)(Uint32, Uint32, CpkBupStat *);
typedef Sint32 (*BupDirFn)(Uint32, Uint8 *, Uint32, CpkBupDir *);
typedef Sint32 (*BupReadFn)(Uint32, Uint8 *, void *);
typedef Uint32 (*BupWriteFn)(Uint32, CpkBupDir *, void *, Uint32);
typedef Uint32 (*BupDeleteFn)(Uint32, Uint8 *);
typedef void (*CpkGetDate)(Uint32, BupDate *);

/* Disable the reset button for the duration of a BIOS backup write/delete. */
#define BUP_RESET_CMD(cmd) do { \
    while (SMPC_SF & 1) {} \
    SMPC_SF = 1; \
    SMPC_COMREG = (cmd); \
    while (SMPC_SF & 1) {} \
} while (0)

extern CpkBupStat g_cpk_internal_stat, g_cpk_cartridge_stat;
extern Uint8 g_cpk_backup_filename[], g_cpk_system_save_comment[];
extern Uint8 g_cpk_system_directory[];
extern Uint8 g_cpk_backup_lib_buffer[], g_cpk_backup_work_buffer[], g_cpk_backup_config[];
extern Uint16 g_cpk_backup_device_count, g_cpk_system_save_errors, g_cpk_backup_slot_flags[], *g_cpk_backup_flag_cursor;
extern Uint8 g_cpk_game_save_comment[];
extern Uint16 g_cpk_save_digit;
extern void cpk_init_records(void);
extern unsigned int cpk_backup_checksum(const Uint8 *data, unsigned int size);
extern Uint32 bup_set_date_from_rtc(void);

#endif
