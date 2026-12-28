#include "backup.h"
#include "records.h"

void cpk_save_game_task(CpkTaskSlot *task)
{
    CpkBackup *ram = CPK_BACKUP;
    CpkSaveHeader *save;
    CpkBupDir *dir;
    CpkSystemData *data;
    Uint16 i, changed;
    Uint32 device;

    task->state = 0;
    task->fn = cpk_menu_prompt_task;
    if (task->work.bytes[0] == 0xff)
        return;
    changed = 0;
    for (i = 0; i < 5; i++) {
        if (g_cpk_previous_name[i] != g_cpk_save_name[i])
            changed++;
    }
    if (!changed)
        return;
    BUP_RESET_CMD(SMPC_CMD_RESDISA);
    save = (CpkSaveHeader *)(g_cpk_save_records + 4380 * g_cpk_save_slot);
    if (save->rank && cpk_insert_record(save->rank - 1, (CpkSaveSlot *)save, g_cpk_save_name)) {
        dir = &ram->system_dir;
        cpk_backup_copy_bytes((Uint8 *)dir, g_cpk_system_directory, 36);
        data = &ram->system;
        data->checksum = cpk_backup_checksum((Uint8 *)data, sizeof(*data));
        ((BupWriteFn)BUP_LIB_VEC[4])(0, dir, data, 0);
    }
    cpk_backup_copy_bytes(save->name, g_cpk_save_name, 6);
    save->checksum = cpk_backup_checksum((Uint8 *)save, 4380);
    if (!(g_cpk_save_slot & 2))
        device = 0;
    else
        device = 1;
    ((BupWriteFn)BUP_LIB_VEC[4])(device, (CpkBupDir *)((Uint8 *)g_cpk_save_directory + g_cpk_save_slot * 36), save, 0);
    BUP_RESET_CMD(SMPC_CMD_RESENAB);
    cpk_read_backup_devices(1);
    task->work.bytes[0] = 0xff;
    task->state = 0;
    task->fn = cpk_main_menu_task;
    g_cpk_menu_selection = 4;
}
