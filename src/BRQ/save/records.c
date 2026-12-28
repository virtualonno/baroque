#include "baroque/brq_internal.h"
#include "baroque/brq_save.h"

typedef struct BrqPlayerStats {
    Uint16 level;
    Uint32 score;
    Uint32 next_level_score;
    Sint16 hp;
} BrqPlayerStats;

/* 060882f8 */
Uint16 brq_find_rank(BrqPlayerWork *player)
{
    Uint32 score = player->score;
    Uint16 i;
    BrqSaveWork *work = BRQ_SAVE;
    BrqRanking *entry = work->options.rankings;

    for (i = 0; i < BRQ_RANKS; entry++, i++) {
        if (score > entry->score) {
            return i + 1;
        }
        if (score == entry->score) {
            if (player->play_time + g_brq_elapsed_play_time < entry->play_time) {
                return i + 1;
            }
            if (player->play_time + g_brq_elapsed_play_time == entry->play_time) {
                if (player->run_count < entry->run_count) {
                    return i + 1;
                }
                if (player->run_count == entry->run_count) {
                    /* The floor tests never displace an existing tie. */
                    if (player->floor & 0x100) {
                        continue;
                    } else if (player->floor & 0x200) {
                        if (player->floor & 255) {
                            continue;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

/* 0608838c */
void brq_insert_rank(Uint16 index, BrqPlayerWork *player)
{
    BrqSaveWork *work = BRQ_SAVE;
    BrqSaveData *save = &work->data;
    BrqRanking *entry, *next;
    Uint8 *src, *dst;
    Uint16 i, n;
    BrqPlayerStats *stats;

    entry = work->options.rankings;
    next = entry;
    entry += BRQ_RANKS - 2;
    next += BRQ_RANKS - 1;
    i = BRQ_RANKS - 1 - index;
    if (i) {
        do {
            dst = (Uint8 *)next;
            src = (Uint8 *)entry;
            n = sizeof(*entry);
            do {
                *dst++ = *src++;
            } while (--n);
            i--;
            entry--;
            next--;
        } while (i);
    }
    entry = work->options.rankings;
    entry += index;
    stats = (BrqPlayerStats *)&player->level;
    for (i = 0; i < 6; i++) {
        entry->name[i] = save->name[i];
    }
    entry->level = stats->level;
    entry->score = stats->score;
    entry->floor = player->floor;
    entry->play_time = player->play_time + g_brq_elapsed_play_time;
    if (entry->play_time > BRQ_MAX_TIME) {
        entry->play_time = BRQ_MAX_TIME;
    }
    entry->run_count = player->run_count;
    if (stats->hp) {
        if (work->system.status & 32) {
            entry->result = 0;
        } else {
            entry->result = 2;
        }
    } else {
        entry->result = 1;
    }
}

/* 06088480 */
void brq_reset_save_records(BrqPlayerWork *player)
{
    Uint16 i;
    BrqPlayerRecord *records;

    for (i = 0; i < 23; i++) {
        *g_brq_record_reset_flags[i] = 0;
    }
    records = player->records;
    for (i = 0; i < 28; i++, records++) {
        records->state = 0;
        records->value = 0;
    }
}
