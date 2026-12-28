#include "backup.h"

void cpk_resume_backup(void)
{
    CpkBackup *ram = CPK_BACKUP;
    CpkSaveHeader *save = &ram->save.header;
    CpkBupDir *slot = &ram->save_dir;
    Uint32 device;
    Uint16 value;

    if (ram->save_flags & 0x200)
        return;
    if (ram->status == 64)
        return;
    if (save->mode)
        return;
    save->mode = 0x800;
    g_cpk_backup_filename[10] = ram->slot;
    cpk_backup_copy_bytes(slot->filename, g_cpk_backup_filename, 12);
    cpk_backup_copy_bytes(slot->comment, g_cpk_game_save_comment, 9);
    slot->size = sizeof(g_cpk_backup_image);
    slot->language = 0;
    value = (cpk_rand() & 3) - (cpk_rand() & 3);
    save->initial_max_hp = value + 166;
    save->checksum = cpk_backup_checksum((Uint8 *)save, sizeof(ram->save));
    device = ram->save_flags & 1;
    BUP_RESET_CMD(SMPC_CMD_RESDISA);
    ((BupWriteFn)BUP_LIB_VEC[4])(device, slot, save, 0);
    BUP_RESET_CMD(SMPC_CMD_RESENAB);
    save->mode = 0;
}
