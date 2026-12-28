#include "backup.h"

void cpk_backup_copy_bytes(unsigned char *destination, const unsigned char *source, unsigned short count) {
    while (count != 0) {
        *destination++ = *source++;
        count--;
    }
}

void cpk_init_system_save(void)
{
    CpkBackup *ram;
    CpkSystemData *data;
    CpkBupDir *dir;

    cpk_init_records();
    ram = CPK_BACKUP;
    data = &ram->system;
    dir = &ram->system_dir;
    g_cpk_backup_filename[10] = '9';
    cpk_backup_copy_bytes(dir->filename, g_cpk_backup_filename, 12);
    cpk_backup_copy_bytes(dir->comment, g_cpk_system_save_comment, 9);
    dir->size = sizeof(*data);
    dir->language = 0;
    data->version = 0x323;
    data->flags = 0;
    data->sound = g_aaa_mono_bgm;
    data->music = 6;
    data->effects = 6;
    data->reserved = 0;
    data->option = 0;
    data->checksum = cpk_backup_checksum((Uint8 *)data, sizeof(*data));
}

void cpk_write_backup_mask(Uint16 mask)
{
    CpkBackup *ram = CPK_BACKUP;
    Uint8 *save = ram->save.bytes;
    CpkSystemData *data = &ram->system;
    CpkBupDir *dir;
    CpkBupDir *slot;

    if (mask & 2) {
        dir = &ram->system_dir;
        if (g_cpk_backup_flags & 0x200)
            cpk_backup_copy_bytes((Uint8 *)dir, g_cpk_system_directory, sizeof(*dir));
        data->checksum = cpk_backup_checksum((Uint8 *)data, sizeof(*data));
        BUP_RESET_CMD(SMPC_CMD_RESDISA);
        ((BupWriteFn)BUP_LIB_VEC[4])(0, dir, data, 0);
        BUP_RESET_CMD(SMPC_CMD_RESENAB);
    }
    if (mask & 1) {
        slot = &ram->save_dir;
        *(SaturnUint32Alias *)save = cpk_backup_checksum(save, sizeof(ram->save));
        BUP_RESET_CMD(SMPC_CMD_RESDISA);
        ((BupWriteFn)BUP_LIB_VEC[4])(0, slot, save, 0);
        BUP_RESET_CMD(SMPC_CMD_RESENAB);
    }
}

void cpk_prepare_game_save(void)
{
    CpkBackup *ram = CPK_BACKUP;
    CpkSaveHeader *save = &ram->save.header;
    CpkSystemData *data = &ram->system;
    CpkBupDir *slot = &ram->save_dir;
    CpkBupDir *dir = &ram->system_dir;
    Uint16 *level;

    cpk_clear_work_buf((Uint8 *)save);
    slot->date = bup_set_date_from_rtc();
    if (!(ram->save_flags & 0x200)) {
        if (g_cpk_save_slot & 1)
            g_cpk_save_digit = 2;
        else
            g_cpk_save_digit = 1;
        g_cpk_backup_filename[10] = '0' + (Uint8)g_cpk_save_digit;
        cpk_backup_copy_bytes(slot->filename, g_cpk_backup_filename, 12);
        cpk_backup_copy_bytes(slot->comment, g_cpk_game_save_comment, 9);
        slot->size = sizeof(g_cpk_backup_image);
        slot->language = 0;
        cpk_backup_copy_bytes(save->name, g_cpk_save_name, 6);
        save->version = 0x323;
    }
    level = save->player;
    *level = level[6] = level[7] = level[8] = level[9] = 0;
    save->length = sizeof(ram->save);
    save->time = 0;
    save->brightness = ram->brightness;
    save->run_count = 0;
    save->checksum = cpk_backup_checksum((Uint8 *)save, sizeof(ram->save));
    if (g_cpk_save_slot & 2)
        ram->save_flags = 0x101;
    else
        ram->save_flags = 0x100;
    ram->slot = '1' + (g_cpk_save_slot & 1);
    if (g_cpk_backup_flags & 0x200) {
        dir = &ram->system_dir;
        cpk_backup_copy_bytes((Uint8 *)dir, g_cpk_system_directory, sizeof(*dir));
    }
    if (!(ram->save_flags & 0x200)) {
        data->checksum = cpk_backup_checksum((Uint8 *)data, sizeof(*data));
        BUP_RESET_CMD(SMPC_CMD_RESDISA);
        ((BupWriteFn)BUP_LIB_VEC[4])(0, dir, data, 0);
        BUP_RESET_CMD(SMPC_CMD_RESENAB);
    }
}

Uint16 cpk_delete_save(Uint16 mask)
{
    Uint32 device;
    Uint8 *name;
    Uint16 result;

    switch (mask) {
    case CPK_BACKUP_MASK_INTERNAL_SLOT_1: device = 0; name = (Uint8 *)g_cpk_save_directory; break;
    case CPK_BACKUP_MASK_INTERNAL_SLOT_2: device = 0; name = CPK_INTERNAL_SLOT_2_NAME; break;
    case CPK_BACKUP_MASK_SYSTEM: device = 0; name = g_cpk_system_directory; break;
    case CPK_BACKUP_MASK_CARTRIDGE_SLOT_1: device = 1; name = CPK_CARTRIDGE_SLOT_1_NAME; break;
    case CPK_BACKUP_MASK_CARTRIDGE_SLOT_2: device = 1; name = CPK_CARTRIDGE_SLOT_2_NAME; break;
    default: return 1;
    }
    BUP_RESET_CMD(SMPC_CMD_RESDISA);
    result = ((BupDeleteFn)BUP_LIB_VEC[6])(device, name);
    BUP_RESET_CMD(SMPC_CMD_RESENAB);
    return result;
}

unsigned int cpk_backup_checksum(const unsigned char *data, unsigned int size) {
    unsigned int sum;

    data += 4;
    size -= 4;
    sum = 0;
    while (size != 0) {
        sum += *data++;
        size--;
    }
    return sum;
}

void cpk_load_selected_save(void)
{
    CpkBackup *ram = CPK_BACKUP;
    CpkSaveHeader *save = &ram->save.header;
    CpkBupDir *slot = &ram->save_dir;
    CpkBupDir *dir = &ram->system_dir;
    CpkSystemData *data;

    if (!(ram->save_flags & 0x200)) {
        cpk_backup_copy_bytes((Uint8 *)slot, (Uint8 *)g_cpk_save_directory + 36 * g_cpk_save_slot, 36);
        cpk_backup_copy_bytes((Uint8 *)save, g_cpk_save_records + 4380 * g_cpk_save_slot, 4380);
    }
    if (ram->resume) {
        save->brightness = ram->brightness;
        save->checksum = cpk_backup_checksum((Uint8 *)save, 4380);
    }
    if (save->rank) {
        cpk_remove_record(save->rank - 1);
        save->rank = 0;
        save->checksum = cpk_backup_checksum((Uint8 *)save, 4380);
    }
    if (g_cpk_backup_flags & 0x200)
        cpk_backup_copy_bytes((Uint8 *)dir, g_cpk_system_directory, 36);
    if (!(ram->save_flags & 0x200)) {
        data = &ram->system;
        data->checksum = cpk_backup_checksum((Uint8 *)data, sizeof(*data));
        BUP_RESET_CMD(SMPC_CMD_RESDISA);
        ((BupWriteFn)BUP_LIB_VEC[4])(0, dir, data, 0);
        BUP_RESET_CMD(SMPC_CMD_RESENAB);
    }
    if (save->restart) {
        save->restart = 0;
        ram->status = 64;
    }
    if (g_cpk_save_slot & 2)
        ram->save_flags = 1;
    else
        ram->save_flags = 0;
    ram->slot = '1' + (g_cpk_save_slot & 1);
}
