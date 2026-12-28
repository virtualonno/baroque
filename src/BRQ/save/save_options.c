#include "baroque/brq_internal.h"
#include "baroque/brq_save.h"
#include "baroque/brq_vram.h"

Uint16 g_brq_save_rank __attribute__((section(".b0"))) = 0;

/* Slot and low flags byte are addressed within the first aligned work page. */
Uint16 brq_save_options(BrqPlayerWork *player)
{
    BrqSaveWork *work;
    BrqOptions *options;
    BrqSaveData *save;
    Sint16 hp;
    BrqBupDirectory *dir;
    Uint8 *src, *dst;
    Uint16 count, result = 0;

    g_aaa_per_enabled = 0;
    BRQ_SMPC_RESET(SMPC_CMD_RESDISA);
    BRQ_BUP_INIT(BRQ_BUP_LIB_BUF, BRQ_BUP_WORK_BUF, g_brq_backup_config);
    BRQ_SMPC_RESET(SMPC_CMD_RESENAB);
    work = BRQ_SAVE;
    if (work->system.status & 32) {
        work->data.restart = 1;
    }
    dst = (Uint8 *)&work->data.player;
    src = (Uint8 *)player;
    count = sizeof(*player);
    do {
        *dst++ = *src++;
    } while (--count);
    options = &work->options;
    g_brq_elapsed_play_time = g_aaa_per_samples;
    dir = &work->options_file;
    dir->date = bup_set_date_from_rtc();
    if (!(work->flags & 0x200)) {
        g_brq_save_rank = brq_find_rank(player);
        if (g_brq_save_rank) {
            brq_insert_rank(g_brq_save_rank - 1, player);
            work->options.rank = g_brq_save_rank;
            hp = player->hp;
            save = &work->data;
            if (hp) {
                if (work->system.status & 32) {
                    save->rank = 0;
                } else {
                    save->rank = g_brq_save_rank;
                }
            } else {
                save->rank = 0;
            }
        } else {
            work->options.rank = 0;
        }
    }
    switch (work->system.exit_result) {
    case BRQ_SAVE_EXIT_OPTION_1:
    case BRQ_SAVE_EXIT_OPTION_1_ALT:
        options->mode = 1;
        break;
    case BRQ_SAVE_EXIT_OPTION_2:
    case BRQ_SAVE_EXIT_OPTION_2_ALT:
        options->mode = 2;
        break;
    case BRQ_SAVE_EXIT_OPTION_3:
    case BRQ_SAVE_EXIT_OPTION_3_ALT:
        options->mode = 3;
        break;
    }
    if (!(work->flags & 0x200)) {
        options->checksum = brq_save_checksum((Uint8 *)options, sizeof(*options));
        BRQ_SMPC_RESET(SMPC_CMD_RESDISA);
        result = BRQ_BUP_WRITE(0, dir, options, 0);
        BRQ_SMPC_RESET(SMPC_CMD_RESENAB);
    }
    return result;
}
