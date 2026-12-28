#if !defined(CPK_RECORDS_H)
#define CPK_RECORDS_H

#include "baroque/cpk_movie.h"

typedef struct CpkRecord {
    Uint8 name[6];
    Uint16 level;
    Uint32 score;
    Uint16 floor;
    Uint16 reserved;
    Uint32 time;
    Uint16 flags;
    Uint16 state;
} CpkRecord;

typedef struct CpkRecordTable {
    Uint8 prefix[0x58];
    Uint16 selected;
    Uint16 reserved;
    CpkRecord entries[50];
} CpkRecordTable;

#define CPK_RECORD_TABLE ((CpkRecordTable *)BAROQUE_WORK_RAM_ADDR)

typedef struct CpkSaveStats {
    Uint8 prefix[0x7a8];
    Uint16 level;
    Uint16 reserved;
    Uint32 score;
    Uint8 body[0x944];
    Uint32 time;
} CpkSaveStats;

typedef struct CpkSaveSlot {
    Uint8 prefix[10];
    Uint8 name[6];
    Uint8 reserved[20];
    CpkSaveStats stats;
} CpkSaveSlot;

typedef struct CpkFrameTile {
    Uint16 x, y;
} CpkFrameTile;

typedef struct CpkFrameLayout {
    CpkFrameTile tiles[9];
} CpkFrameLayout;

extern void cpk_draw_record_page(Uint16 rank, Uint16 page);
extern Uint16 cpk_insert_record(Uint16 slot, CpkSaveSlot *save, Uint8 *name);

#endif
