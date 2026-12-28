#include "baroque/brq_internal.h"
#include "baroque/brq_save.h"
#include "baroque/brq_vram.h"
#include "save_slots.inc"

Uint8 g_brq_backup_config[12] __attribute__((section(".b0"))) = { 0 };
Uint32 g_brq_elapsed_play_time __attribute__((section(".xbss"))) = 0;

/* Slot and low flags byte are addressed within the first aligned work page. */
#define SAVE_SLOT(work)   (*(Uint8 *)((Uint32)(work) | 0x50f))
#define SAVE_DEVICE(work) (*(Uint8 *)((Uint32)(work) | 0x50d) & 1)

/* 06087d68 */
Uint16 brq_save_player(BrqPlayerWork *player)
{
    BrqSaveWork *work;
    BrqSaveData *save;
    BrqBupDirectory *dir;
    Uint8 *src, *dst;
    Uint16 count, device, result;

    g_aaa_per_enabled = 0;
    BRQ_SMPC_RESET(SMPC_CMD_RESDISA);
    BRQ_BUP_INIT(BRQ_BUP_LIB_BUF, BRQ_BUP_WORK_BUF, g_brq_backup_config);
    BRQ_SMPC_RESET(SMPC_CMD_RESENAB);
    work = BRQ_SAVE;
    src = (Uint8 *)player;
    dst = (Uint8 *)&work->data.player;
    if (work->flags & 0x200) {
        return 0x200;
    }
    g_brq_save_filename[10] = SAVE_SLOT(work);
    dir = &work->save_file;
    brq_copy_save_bytes(dir->filename, g_brq_save_filename, 12);
    brq_copy_save_bytes(dir->comment, g_brq_game_save_comment, 9);
    /* The on-disc allocation exceeds the checksummed player data. */
    dir->size = 0x1ac0;
    dir->language = 0;
    /* BAROQUE___9 is reserved for the system file. */
    g_brq_save_filename[10] = '9';
    dir = &work->options_file;
    brq_copy_save_bytes(dir->filename, g_brq_save_filename, 12);
    brq_copy_save_bytes(dir->comment, g_brq_system_save_comment, 9);
    dir->size = sizeof(BrqOptions);
    dir->language = 0;
    g_brq_elapsed_play_time = g_aaa_per_samples;
    player->play_time += g_brq_elapsed_play_time;
    if (player->play_time > BRQ_MAX_TIME) {
        player->play_time = BRQ_MAX_TIME;
    }
    count = sizeof(*player);
    do {
        *dst++ = *src++;
    } while (--count);
    save = &work->data;
    save->play_time += g_brq_elapsed_play_time;
    if (save->play_time > BRQ_MAX_TIME) {
        save->play_time = BRQ_MAX_TIME;
    }
    g_aaa_per_samples = 0;
    dir = &work->save_file;
    dir->date = bup_set_date_from_rtc();
    work->data.checksum = brq_save_checksum((Uint8 *)save, sizeof(*save));
    device = SAVE_DEVICE(work);
    BRQ_SMPC_RESET(SMPC_CMD_RESDISA);
    result = BRQ_BUP_WRITE(device, dir, save, 0);
    BRQ_SMPC_RESET(SMPC_CMD_RESENAB);
    return result;
}
