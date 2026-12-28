#include "baroque/brq_internal.h"
#include "baroque/brq_save.h"

Uint16 brq_floor_result(void)
{
    Uint16 *music;

    /* Exit codes: 0x100 reset to movie/title overlay, 0x2xx ending trigger, 0x400 next floor, 0x800 death restart. */
    if (BRQ_PLAYER->flags & 0x8000)
        return 0x100;
    music = &g_brq_floor_music;
    /* Death (bit 13): first-run death returns 0x202 for the intro movie; later deaths save and reset. */
    if (BRQ_PLAYER->flags & 0x2000) {
        BRQ_PLAYER->hp = BRQ_PLAYER->max_hp = BRQ_PLAYER->vitality = BRQ_PLAYER->max_vitality = 0;
        if (BRQ_PLAYER->run_count || (BRQ_PLAYER->progress_flags & 2)) {
            *music = 0;
            aaa_play_sfx(0, 0, NULL);
            g_aaa_vblank_flag = 0;
            g_brq_equipment_effect_flags &= ~3;
            if (g_brq_floor_state != 0x200) {
                g_aaa_per_enabled = 0;
                brq_save_options(BRQ_PLAYER);
                brq_reset_save_records(BRQ_PLAYER);
                brq_save_player(BRQ_PLAYER);
                g_aaa_per_enabled = 1;
            }
            brq_reset_player_state(0);
            brq_snapshot_records();
            return 0x800;
        }
        BRQ_PLAYER->progress_flags |= 2;
        return 0x202;
    }
    if (BRQ_PLAYER->flags & 0x20000000)
        return 0x400;
    /* Advance stage group: 0x000 surface, 0x100 Neuro Tower, 0x200 training/side branch, 0x300 return. */
    switch (BRQ_PLAYER->floor & 0xff00) {
    case BRQ_STAGE_SURFACE:
        if (BRQ_PLAYER->flags & 0x100)
            BRQ_PLAYER->floor = 0x100;
        else if (BRQ_PLAYER->flags & 0x200)
            BRQ_PLAYER->floor = 0x201;
        else if (BRQ_PLAYER->flags & 0x400)
            BRQ_PLAYER->floor = 0x300;
        break;
    case BRQ_STAGE_TOWER:
        /* Tower floors arm flag 0x20000 -> 0x40000 before boss/ending floors (0x107, 0x10E, 0x111..0x112, 0x116). */
        BRQ_PLAYER->floor++;
        if (BRQ_PLAYER->progress_flags & 0x40000) {
            BRQ_PLAYER->progress_flags &= ~0x40000;
            BRQ_PLAYER->progress_flags &= ~0x10000;
            BRQ_PLAYER->previous_run_count = BRQ_PLAYER->run_count;
            BRQ_PLAYER->floor--;
            switch (BRQ_PLAYER->floor) {
            case BRQ_FLOOR_INTRO:
                BRQ_PLAYER->progress_flags |= 1;
                return 0x201;
            case BRQ_FLOOR_BOSS:
                if (!BRQ_PLAYER->records[17].data[1]) {
                    BRQ_PLAYER->progress_flags ^= 0x100;
                    BRQ_PLAYER->progress_flags |= 4;
                    return 0x204;
                }
                BRQ_PLAYER->progress_flags |= 8;
                return 0x208;
            case BRQ_FLOOR_ENDING_A:
            case BRQ_FLOOR_ENDING_B:
                BRQ_PLAYER->records[27].data[2] = 0;
                if (!BRQ_PLAYER->records[17].data[1]) {
                    BRQ_PLAYER->progress_flags |= 16;
                    return 0x210;
                }
                BRQ_PLAYER->progress_flags |= 32;
                return 0x220;
            case BRQ_FLOOR_ENDING_D:
                if (!BRQ_PLAYER->records[17].data[1]) {
                    BRQ_PLAYER->progress_flags |= 64;
                    return 0x240;
                }
                BRQ_PLAYER->progress_flags |= 128;
                return 0x280;
            }
        } else if (BRQ_PLAYER->progress_flags & 0x20000) {
            BRQ_PLAYER->progress_flags &= ~0x20000;
            if (BRQ_PLAYER->progress_flags & 0xc0) {
                BRQ_PLAYER->progress_flags &= ~0x10000;
                BRQ_PLAYER->previous_run_count = BRQ_PLAYER->run_count;
                BRQ_PLAYER->floor--;
                return 0x2ff;
            }
            BRQ_PLAYER->progress_flags |= 0x40000;
        } else if (!BRQ_PLAYER->run_count) {
            if (BRQ_PLAYER->floor == 0x107)
                BRQ_PLAYER->progress_flags |= 0x40000;
        } else {
            switch (BRQ_PLAYER->floor) {
            case BRQ_FLOOR_ROUTE_A:
                if (!(BRQ_PLAYER->records[0].data[2] & 0x80))
                    BRQ_PLAYER->progress_flags |= 0x20000;
                break;
            case BRQ_FLOOR_ROUTE_B:
                if (!(BRQ_PLAYER->records[27].data[7] & 1))
                    BRQ_PLAYER->progress_flags |= 0x20000;
                break;
            case BRQ_FLOOR_ENDING_A:
                if (!(BRQ_PLAYER->records[1].data[3] & 2))
                    BRQ_PLAYER->progress_flags |= 0x20000;
                break;
            case BRQ_FLOOR_ENDING_C:
                BRQ_PLAYER->progress_flags |= 0x20000;
                break;
            }
        }
        break;
    case BRQ_STAGE_SIDE:
        if (BRQ_PLAYER->progress_flags & 0x80000) {
            BRQ_PLAYER->progress_flags &= ~0x80000;
            BRQ_PLAYER->flags |= 0x40000000;
            BRQ_PLAYER->floor = 0;
            BRQ_PLAYER->route++;
        } else {
            BRQ_PLAYER->floor++;
            return 0;
        }
        break;
    case BRQ_STAGE_RETURN:
        BRQ_PLAYER->flags |= 0x40000000;
        BRQ_PLAYER->floor = 0;
        break;
    }
    return 0x400;
}
