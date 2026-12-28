#include "baroque/brq_internal.h"
#include "baroque/brq_save.h"
#include "baroque/sys.h"

/* 0605855c */
void brq_load_player_state(void)
{
    Uint16 i;

    for (i = 0; i < sizeof(BrqPlayerWork); i++)
        ((Uint8 *)g_brq_player_work)[i] = 0;
    g_brq_floor_state = brq_load_player(BRQ_PLAYER);
    if (g_brq_floor_state == 0x800) {
        brq_reset_player_state(0x800);
        brq_reset_save_records(BRQ_PLAYER);
        brq_snapshot_records();
    } else if (g_brq_floor_state == 0x100 || g_brq_floor_state == 0x200) {
        brq_reset_player_state(0x100);
        brq_reset_save_records(BRQ_PLAYER);
    } else if (g_brq_floor_state == 0x40 || !BRQ_PLAYER->hp) {
        brq_reset_player_state(0);
        brq_snapshot_records();
    }
}

/* 060585fc */
void brq_snapshot_records(void)
{
    Uint8 i, j;
    Uint8 *src, *dst;

    for (i = 0; i < 28; i++) {
        src = g_brq_record_data[i].data;
        dst = src + 32;
        j = 0;
        do {
            *dst++ = *src++;
        } while (++j < 32);
    }
}

/* 0605863c */
void brq_reset_player_state(Uint16 mode)
{
    BrqSaveWork *save = BRQ_SAVE;
    Uint16 i;

    if (mode == 0x800) {
        if (!BRQ_PLAYER->run_count)
            BRQ_PLAYER->flags |= 0x400000;
    } else if (mode == 0x100) {
        BRQ_PLAYER->run_count = 0;
        BRQ_PLAYER->flags |= 0x400000;
    } else if (++g_brq_run_count > 999) {
        g_brq_run_count = 999;
    }
    BRQ_PLAYER->analog_dead_zone = 0x200000;
    BRQ_PLAYER->play_time = 0;
    BRQ_PLAYER->floor = 0;
    for (i = 0; i < 48; i++)
        g_brq_load_state[i] = g_brq_initial_load_state[i];

    if (mode == 0x800) {
        BRQ_PLAYER->max_hp = save->data.initial_max_hp;
    } else {
        /* Vary starting HP by the difference of two two-bit rolls. */
        i = brq_rng_next();
        i = ((i >> 12) & 3) - ((i & 0x30) >> 4);
        BRQ_PLAYER->max_hp += i;
    }
    BRQ_PLAYER->hp = BRQ_PLAYER->max_hp;

    BRQ_PLAYER->seen_messages = 0;
    for (i = 0; i < 8; i++)
        BRQ_PLAYER->attribute_header[i] = 0;
    BRQ_PLAYER->status_time[0] = 0;
    BRQ_PLAYER->status_time[1] = 0;
    BRQ_PLAYER->status_time[2] = 0;
    BRQ_PLAYER->status_time[3] = 0;
    BRQ_PLAYER->status_time[4] = 0;
    BRQ_PLAYER->status_time[5] = 0;
    BRQ_PLAYER->element_resist_timer = 0;
    BRQ_PLAYER->exp_boost_timer = 0;
    BRQ_PLAYER->status_guard_timer = 0;
    BRQ_PLAYER->silence_timer = 0;
    BRQ_PLAYER->flags &= ~0x800000;
    BRQ_PLAYER->saved_floor = 0;
    BRQ_PLAYER->progress_flags &= ~0xe8000;

    brq_reset_inventory();
    brq_refresh_equipment();
}
