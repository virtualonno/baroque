#include "backup.h"
#include "saturn/hw.h"

Uint8 g_cpk_backup_lib_buffer[0x4000] __attribute__((section(".cbss"))) = { 0 };
Uint8 g_cpk_backup_work_buffer[0x2078] __attribute__((section(".cbss"))) = { 0 };
Uint8 g_cpk_backup_config[4] __attribute__((section(".cbss"))) = { 0 };
Uint16 g_cpk_backup_device_count __attribute__((section(".cbss"))) = 0;
static Uint16 g_cpk_backup_config_tail[4] __attribute__((section(".cbss"))) = { 0 };
CpkBupDir g_cpk_save_directory[4] __attribute__((section(".cbss"))) = { 0 };
Uint8 g_cpk_system_directory[0x28] __attribute__((section(".cbss"))) = { 0 };
CpkBupStat g_cpk_internal_stat __attribute__((section(".cbss"))) = { 0 };
CpkBupStat g_cpk_cartridge_stat __attribute__((section(".cbss"))) = { 0 };
Uint16 g_cpk_backup_capacity[6] __attribute__((section(".cbss"))) = { 0 };
Uint16 g_cpk_device_save_counts[2] __attribute__((section(".cbss"))) = { 0 };
Uint16 g_cpk_slot_present[4] __attribute__((section(".cbss"))) = { 0 };
Uint16 g_cpk_slot_enabled[4] __attribute__((section(".cbss"))) = { 0 };
Uint16 g_cpk_save_digit __attribute__((section(".cbss"))) = 0;
static Uint32 g_cpk_save_digit_reserved __attribute__((section(".cbss"))) = 0;
Uint16 g_cpk_menu_enabled[7] __attribute__((section(".cbss"))) = { 0 };
Uint16 g_cpk_menu_result __attribute__((section(".cbss"))) = 0;
Uint8 *g_cpk_menu_label_selected __attribute__((section(".cbss"))) = 0;
Uint8 *g_cpk_menu_label_normal __attribute__((section(".cbss"))) = 0;
Uint8 *g_cpk_name_highlight_buffer __attribute__((section(".cbss"))) = 0;
Uint8 *g_cpk_name_normal_buffer __attribute__((section(".cbss"))) = 0;
Uint8 *g_cpk_name_page_buffer __attribute__((section(".cbss"))) = 0;
Uint8 *g_cpk_option_glyph_normal __attribute__((section(".cbss"))) = 0;
Uint8 *g_cpk_option_glyph_selected __attribute__((section(".cbss"))) = 0;
Uint8 *g_cpk_name_grid_buffer __attribute__((section(".cbss"))) = 0;
Uint8 *g_cpk_slot_text_buffer __attribute__((section(".cbss"))) = 0;
Uint8 *g_cpk_confirmation_buffer __attribute__((section(".cbss"))) = 0;
Uint8 *g_cpk_option_label_normal __attribute__((section(".cbss"))) = 0;
Uint8 *g_cpk_option_label_selected __attribute__((section(".cbss"))) = 0;
Uint8 *g_cpk_option_value_buffer __attribute__((section(".cbss"))) = 0;
static Uint8 *g_cpk_option_aux_buffer __attribute__((section(".cbss"))) = 0;
Uint8 g_cpk_save_records[4 * 4380] __attribute__((section(".cbss"))) = { 0 };
Uint8 g_cpk_backup_image[6848] __attribute__((section(".cbss"))) = { 0 };
Uint16 g_cpk_name_cursor __attribute__((section(".cbss"))) = 0;
Uint8 g_cpk_name_char_first __attribute__((section(".cbss"))) = 0;
Uint8 g_cpk_name_char_second __attribute__((section(".cbss"))) = 0;
Uint8 *g_cpk_button_label_normal __attribute__((section(".cbss"))) = 0;
Uint8 *g_cpk_button_label_selected __attribute__((section(".cbss"))) = 0;
Uint8 *g_cpk_button_glyph_buffer __attribute__((section(".cbss"))) = 0;

/* 0x0605BE9C */
void cpk_clear_work_buf(Uint8 *dst)
{
    Uint16 i;

    for (i = 0; i < 4380; i++) {
        *dst++ = 0;
    }
}

/* Display backup capacity, device, and corrupt-save warnings. */
void cpk_show_backup_prompt(Sint32 mode)
{
    Uint8 *font, *text;
    Uint32 flags;
    Uint16 y, done, mask, i;

    if (CPK_WORK_RAM_FLAGS)
        return;
    cpk_pal_clear();
    cpk_vdp2_setup_nbg0(1);
    cpk_vram_fill_rect8(0, 0, 400, 512, 0);
    font = g_cpk_text_font;
    text = g_cpk_menu_text;
    g_cpk_text_font = cpk_gfs_load_file(88);
    g_cpk_menu_text = cpk_gfs_load_file(58);
    cpk_pal_load_banks(g_cpk_menu_palette, 0, 3);
    switch (mode) {
    case CPK_BACKUP_PROMPT_WARNING:
        if ((g_cpk_backup_flags & 0x1800) != 0x1800) {
            if (g_cpk_backup_flags & 0x800)
                cpk_text_print_vram(0xf2, 16, 16, 20, 0, 0, 0);
            else
                cpk_text_print_vram(0xfc, 16, 16, 20, 0, 0, 0);
        }
        cpk_text_print_vram(0x108, 16, 32, 20, 0, 0, 0);
        break;
    case CPK_BACKUP_PROMPT_CAPACITY:
        cpk_text_print_vram(0x24, 40, 16, 20, 0, 0, 0);
        flags = g_cpk_backup_flags;
        if ((flags & 15) || ((g_cpk_backup_flags & 0x80000000UL) && !(flags & 0x8000)))
            flags &= ~0xc000UL;
        switch (flags & 0xe000) {
        case CPK_BACKUP_STATUS_INTERNAL_FULL:
        case CPK_BACKUP_STATUS_BOTH_FULL:
            cpk_text_print_vram(0x50, 48, 56, 20, 0, 0, 0);
            cpk_text_print_vram(0xea, 48, 72, 20, 0, 0, 1);
            cpk_text_print_vram(0x78, 48, 96, 20, 0, 0, 0);
            cpk_text_print_vram(0xee, 48, 112, 20, 0, 0, 1);
            break;
        case CPK_BACKUP_STATUS_CARTRIDGE_EMPTY:
        case CPK_BACKUP_STATUS_CARTRIDGE_FULL:
            cpk_text_print_vram(0x50, 48, 80, 20, 0, 0, 0);
            cpk_text_print_vram(0xea, 48, 96, 20, 0, 0, 1);
            break;
        case CPK_BACKUP_STATUS_INTERNAL_EMPTY:
        case CPK_BACKUP_STATUS_SYSTEM_FULL:
        case CPK_BACKUP_STATUS_ALL_EMPTY:
            cpk_text_print_vram(0x78, 48, 80, 20, 0, 0, 0);
            cpk_text_print_vram(0xee, 48, 96, 20, 0, 0, 1);
            break;
        }
        cpk_text_print_vram(0xa0, 16, 136, 20, 0, 0, 0);
        cpk_text_print_vram(0xd4, 32, 188, 20, 0, 0, 0);
        break;
    case CPK_BACKUP_PROMPT_DELETE:
        y = 16;
        if (g_cpk_backup_flags & 0x130) {
            cpk_text_print_vram(0x1be, 40, y, 20, 0, 0, 0);
            y += 16;
            if (g_cpk_backup_flags & 0x100) {
                g_cpk_menu_text[0x1dd] = 0xab;
                cpk_text_print_vram(0x1d0, 136, y, 20, 0, 0, 2);
                y += 16;
            }
            if (g_cpk_backup_flags & 16) {
                g_cpk_menu_text[0x1dd] = 0xa3;
                cpk_text_print_vram(0x1d0, 136, y, 20, 0, 0, 2);
                y += 16;
            }
            if (g_cpk_backup_flags & 32) {
                g_cpk_menu_text[0x1dd] = 0xa4;
                cpk_text_print_vram(0x1d0, 136, y, 20, 0, 0, 2);
                y += 16;
            }
        }
        if (g_cpk_backup_flags & 0xc0) {
            cpk_text_print_vram(0x1c6, 40, y, 20, 0, 0, 0);
            y += 16;
            if (g_cpk_backup_flags & 64) {
                g_cpk_menu_text[0x1dd] = 0xa3;
                cpk_text_print_vram(0x1d0, 136, y, 20, 0, 0, 2);
                y += 16;
            }
            if (g_cpk_backup_flags & 128) {
                g_cpk_menu_text[0x1dd] = 0xa4;
                cpk_text_print_vram(0x1d0, 136, y, 20, 0, 0, 2);
            }
        }
        cpk_text_print_vram(0x1e0, 16, 144, 20, 0, 0, 0);
        cpk_text_print_vram(0x212, 16, 176, 20, 0, 0, 1);
        break;
    }
    cpk_vdp2_fade(0, 4, 255);
    done = 0;
    do {
        switch (mode) {
        case CPK_BACKUP_PROMPT_WARNING:
            if (g_cpk_pad_pressed & 0x800)
                SYS_EXECDMP_VEC();
            break;
        case CPK_BACKUP_PROMPT_CAPACITY:
        case CPK_BACKUP_PROMPT_DELETE:
            if (g_cpk_pad_pressed & 0x800)
                done++;
            break;
        }
        if (cpk_wait_vblank())
            SYS_EXECDMP_VEC();
    } while (!done);
    cpk_vdp2_fade(0, 4, -32);
    if (mode == CPK_BACKUP_PROMPT_DELETE) {
        mask = 16;
        for (i = 0; i < 6; i++) {
            if (g_cpk_backup_flags & mask)
                cpk_delete_save(g_cpk_backup_flags & mask);
            mask <<= 1;
        }
    }
    cpk_mem_free((Uint8 **)&g_cpk_text_font);
    cpk_mem_free((Uint8 **)&g_cpk_menu_text);
    g_cpk_text_font = font;
    g_cpk_menu_text = text;
}

void cpk_clear_backup_bytes(Uint8 *dst, Uint32 size)
{
    while (size != 0) {
        *dst++ = 0;
        size--;
    }
}

const CpkFilename g_cpk_slot_filename = { "BAROQUE___1" };

void cpk_scan_save_slots(void)
{
    CpkFilename name = g_cpk_slot_filename;
    Uint16 i;
    Uint8 *p;
    Uint8 *buf;

    g_cpk_device_save_counts[0] = g_cpk_device_save_counts[1] = 0;
    for (i = 0; i < 7; i++)
        g_cpk_menu_enabled[i] = 0;
    for (i = 0; i < 4; i++)
        g_cpk_slot_present[i] = g_cpk_slot_enabled[i] = 0;
    cpk_clear_backup_bytes((Uint8 *)g_cpk_save_directory, 4 * sizeof(CpkBupDir));
    cpk_clear_backup_bytes(g_cpk_system_directory, sizeof(CpkBupDir));
    p = (Uint8 *)g_cpk_save_directory;
    for (i = 0; i < 4; i++) {
        switch (i) {
        case 0: name.text[10] = '1'; break;
        case 2: name.text[10] = '1'; break;
        case 1: name.text[10] = '2'; break;
        case 3: name.text[10] = '2'; break;
        }
        cpk_backup_copy_bytes(p, name.text, 12);
        p += sizeof(CpkBupDir);
    }
    name.text[10] = '9';
    cpk_backup_copy_bytes(g_cpk_system_directory, name.text, 12);
    buf = g_cpk_save_records;
    for (i = 0; i < 4 * 4380; i++)
        *buf++ = 0;
    buf = g_cpk_backup_image;
    for (i = 0; i < sizeof(g_cpk_backup_image); i++)
        *buf++ = 0;
}

/* 0x0605C534 */
void cpk_bup_copy_work_buf(Uint8 *dst)
{
    Uint16 cnt;
    const Uint8 *src;

    cnt = 4380;
    src = g_cpk_backup_image;
    do {
        *dst++ = *src++;
        cnt--;
    } while (cnt != 0);
}

#define BUP_DIR ((BupDirFn)BUP_LIB_VEC[7])
#define BUP_STAT ((BupStatFn)BUP_LIB_VEC[3])
#define BUP_READ ((BupReadFn)BUP_LIB_VEC[5])

/* Scan the backup devices, validate saved data and offer to delete bad files. */
void cpk_read_backup_devices(Uint16 mode)
{
    CpkBackup *ram = CPK_BACKUP;
    CpkFilename name = g_cpk_slot_filename;
    Sint32 internal, external;
    Uint16 i, retry, result;
    Uint32 checksum;
    CpkBupDir *dir;
    CpkSavedGame *save;

    if (!mode) {
        BUP_RESET_CMD(SMPC_CMD_RESDISA);
        SATURN_BUP_INIT_VEC(g_cpk_backup_lib_buffer, g_cpk_backup_work_buffer, g_cpk_backup_config);
        BUP_RESET_CMD(SMPC_CMD_RESENAB);
    }
    if (ram->status & 32)
        return;
rescan:
    g_cpk_system_save_errors = g_cpk_backup_slot_flags[0] = g_cpk_backup_slot_flags[1] = g_cpk_backup_slot_flags[2] = g_cpk_backup_slot_flags[3] = 0;
    /* The cartridge status is cleared but only the internal result is updated. */
    internal = external = 0;
    cpk_scan_save_slots();
    if (!mode)
        g_cpk_backup_flags = 0;
    else
        g_cpk_backup_flags &= 0x80000600UL;
    if (g_cpk_backup_device_count == 2)
        g_cpk_backup_flags |= 0x80000000UL;
    if (g_cpk_backup_flags & 0x80000000UL) {
        name.text[10] = '1';
        if (BUP_DIR(1, name.text, 1, &g_cpk_save_directory[2])) {
            g_cpk_device_save_counts[1]++;
            g_cpk_backup_flags |= 4;
            g_cpk_slot_present[2] = 1;
        }
        name.text[10] = '2';
        if (BUP_DIR(1, name.text, 1, &g_cpk_save_directory[3])) {
            g_cpk_device_save_counts[1]++;
            g_cpk_backup_flags |= 8;
            g_cpk_slot_present[3] = 1;
        }
        BUP_STAT(1, 6848, &g_cpk_cartridge_stat);
        g_cpk_backup_capacity[4] = g_cpk_cartridge_stat.free_count;
        if (!g_cpk_backup_capacity[4] && !(g_cpk_backup_flags & 12))
            g_cpk_backup_flags |= 0x8000;
    }
    name.text[10] = '1';
    if (BUP_DIR(0, name.text, 1, &g_cpk_save_directory[0])) {
        g_cpk_device_save_counts[0]++;
        g_cpk_backup_flags |= 1;
        g_cpk_slot_present[0] = 1;
    }
    name.text[10] = '2';
    if (BUP_DIR(0, name.text, 1, &g_cpk_save_directory[1])) {
        g_cpk_device_save_counts[0]++;
        g_cpk_backup_flags |= 2;
        g_cpk_slot_present[1] = 1;
    }
    name.text[10] = '9';
    if (BUP_DIR(0, name.text, 1, (CpkBupDir *)g_cpk_system_directory))
        g_cpk_backup_flags |= 0x200;
    BUP_STAT(0, 6848, &g_cpk_internal_stat);
    g_cpk_backup_capacity[1] = g_cpk_internal_stat.free_count;
    if (!g_cpk_backup_capacity[1] && !(g_cpk_backup_flags & 3))
        g_cpk_backup_flags |= 0x4000;
    BUP_STAT(0, 1240, &g_cpk_internal_stat);
    g_cpk_backup_capacity[0] = g_cpk_internal_stat.free_count;
    internal = BUP_STAT(0, 8120, &g_cpk_internal_stat);
    g_cpk_backup_capacity[2] = g_cpk_internal_stat.free_count;
    if (!(g_cpk_backup_flags & 0x200) && !g_cpk_backup_capacity[2] && g_cpk_backup_capacity[0])
        g_cpk_backup_capacity[1] = 0;
    if (g_cpk_backup_flags & 0x80000000UL) {
        if (!(g_cpk_backup_flags & 0x200) && !g_cpk_backup_capacity[0]) {
            g_cpk_backup_flags |= 0x6000;
        } else if (!(g_cpk_backup_flags & 0x200) && !g_cpk_backup_capacity[2] && !g_cpk_backup_capacity[4]) {
            g_cpk_backup_flags |= 0x6000;
            g_cpk_backup_capacity[1] = 0;
        }
        if (!(g_cpk_backup_flags & 3) && !g_cpk_backup_capacity[1])
            g_cpk_backup_flags |= 0x4000;
        if (!(g_cpk_backup_flags & 12) && !g_cpk_backup_capacity[4])
            g_cpk_backup_flags |= 0x8000;
    } else {
        if (!(g_cpk_backup_flags & 0x203)) {
            if (!g_cpk_backup_capacity[2])
                g_cpk_backup_flags |= 0x6000;
        } else if (!(g_cpk_backup_flags & 0x200)) {
            if (!g_cpk_backup_capacity[0])
                g_cpk_backup_flags |= 0x2000;
        } else if (!(g_cpk_backup_flags & 3)) {
            if (!g_cpk_backup_capacity[1])
                g_cpk_backup_flags |= 0x4000;
        }
    }
    if (internal == 2)
        g_cpk_backup_flags |= 0x800;
    if (external == 2)
        g_cpk_backup_flags |= 0x1000;
    if (internal == 2 || external == 2) {
        cpk_show_backup_prompt(CPK_BACKUP_PROMPT_WARNING);
    } else if (g_cpk_backup_flags & 0x80000000UL) {
        if ((g_cpk_backup_flags & 0xc00f) == 0xc000 || (g_cpk_backup_flags & 0x2200) == 0x2000) {
            g_cpk_backup_flags |= 0x40000000UL;
            cpk_show_backup_prompt(CPK_BACKUP_PROMPT_CAPACITY);
        }
    } else {
        if ((g_cpk_backup_flags & 0x4003) == 0x4000 || (g_cpk_backup_flags & 0x2200) == 0x2000) {
            g_cpk_backup_flags |= 0x40000000UL;
            cpk_show_backup_prompt(CPK_BACKUP_PROMPT_CAPACITY);
        }
    }

    /* The system file is read only at startup. */
    if (!mode && (g_cpk_backup_flags & 0x200)) {
        dir = (CpkBupDir *)g_cpk_system_directory;
        retry = 10;
        do {
            result = BUP_READ(0, dir->filename, &ram->system);
            if (!result)
                break;
            if (result == 1 || result == 2 || result == 5)
                break;
            if (cpk_wait_vblank())
                SYS_EXECDMP_VEC();
            if (!--retry) {
                g_cpk_backup_flags |= 0x100;
                g_cpk_system_save_errors |= 16;
            }
        } while (retry);
        checksum = cpk_backup_checksum((Uint8 *)&ram->system, 1240);
        if (result == 8 || checksum != ram->system.checksum) {
            g_cpk_backup_flags |= 0x100;
            if (result == 8)
                g_cpk_system_save_errors |= 1;
            if (checksum != ram->system.checksum)
                g_cpk_system_save_errors |= 2;
        } else if (ram->system.version != 0x323 || dir->size != 1240) {
            g_cpk_backup_flags |= 0x100;
            if (ram->system.version != 0x323)
                g_cpk_system_save_errors |= 4;
            if (dir->size != 1240)
                g_cpk_system_save_errors |= 8;
        }
    }

    /* Check both internal saves, then the cartridge pair. */
    if (g_cpk_backup_flags & 3) {
        save = (CpkSavedGame *)g_cpk_save_records;
        dir = g_cpk_save_directory;
        g_cpk_backup_flag_cursor = &g_cpk_backup_slot_flags[0];
        for (i = 0; i < 2; i++) {
            retry = 10;
            do {
                result = BUP_READ(0, dir->filename, g_cpk_backup_image);
                if (!result)
                    break;
                if (result == 1 || result == 2 || result == 5)
                    break;
                if (cpk_wait_vblank())
                    SYS_EXECDMP_VEC();
                if (!--retry) {
                    if (!i)
                        g_cpk_backup_flags |= 16;
                    else
                        g_cpk_backup_flags |= 32;
                    *g_cpk_backup_flag_cursor |= 16;
                }
            } while (retry);
            if (result != 5) {
                cpk_bup_copy_work_buf((Uint8 *)save);
                checksum = cpk_backup_checksum((Uint8 *)save, 4380);
                if (result == 8 || checksum != save->checksum) {
                    if (!i)
                        g_cpk_backup_flags |= 16;
                    else
                        g_cpk_backup_flags |= 32;
                    if (result == 8)
                        *g_cpk_backup_flag_cursor |= 1;
                    if (checksum != save->checksum)
                        *g_cpk_backup_flag_cursor |= 2;
                } else {
                    if (save->version != 0x323 || save->length != 4380) {
                        if (!i)
                            g_cpk_backup_flags |= 16;
                        else
                            g_cpk_backup_flags |= 32;
                    }
                    if (save->version != 0x323)
                        *g_cpk_backup_flag_cursor |= 4;
                    if (save->length != 4380)
                        *g_cpk_backup_flag_cursor |= 8;
                }
            }
            save++;
            dir++;
            g_cpk_backup_flag_cursor++;
        }
    }
    if (g_cpk_backup_flags & 12) {
        save = (CpkSavedGame *)CPK_CARTRIDGE_SAVE_RECORDS;
        dir = (CpkBupDir *)CPK_CARTRIDGE_SLOT_1_NAME;
        g_cpk_backup_flag_cursor = &g_cpk_backup_slot_flags[2];
        for (i = 0; i < 2; i++) {
            retry = 10;
            do {
                result = BUP_READ(1, dir->filename, g_cpk_backup_image);
                if (!result)
                    break;
                if (result == 1 || result == 2 || result == 5)
                    break;
                if (cpk_wait_vblank())
                    SYS_EXECDMP_VEC();
                if (!--retry) {
                    if (!i)
                        g_cpk_backup_flags |= 64;
                    else
                        g_cpk_backup_flags |= 128;
                    *g_cpk_backup_flag_cursor |= 16;
                }
            } while (retry);
            if (result != 5) {
                cpk_bup_copy_work_buf((Uint8 *)save);
                checksum = cpk_backup_checksum((Uint8 *)save, 4380);
                if (result == 8 || checksum != save->checksum) {
                    if (!i)
                        g_cpk_backup_flags |= 64;
                    else
                        g_cpk_backup_flags |= 128;
                    if (result == 8)
                        *g_cpk_backup_flag_cursor |= 1;
                    if (checksum != save->checksum)
                        *g_cpk_backup_flag_cursor |= 2;
                } else if (save->version != 0x323 || save->length != 4380) {
                    if (!i)
                        g_cpk_backup_flags |= 64;
                    else
                        g_cpk_backup_flags |= 128;
                    if (save->version != 0x323)
                        *g_cpk_backup_flag_cursor |= 4;
                    if (save->length != 4380)
                        *g_cpk_backup_flag_cursor |= 8;
                }
            }
            save++;
            dir++;
            g_cpk_backup_flag_cursor++;
        }
    }

    if (g_cpk_system_save_errors || g_cpk_backup_slot_flags[0] || g_cpk_backup_slot_flags[1] || g_cpk_backup_slot_flags[2] || g_cpk_backup_slot_flags[3]) {
        cpk_show_backup_prompt(CPK_BACKUP_PROMPT_DELETE);
        goto rescan;
    }
    cpk_bup_update_menu_flags();
}

/* 0x0605CF3C */
void cpk_bup_update_menu_flags(void)
{
    Uint16 i;

    for (i = 0; i < 4; i++) {
        g_cpk_slot_enabled[i] = g_cpk_slot_present[i];
    }
    if (g_cpk_backup_capacity[1] == 0) {
        g_cpk_slot_enabled[0] = g_cpk_slot_enabled[1] = 1;
    }
    if (g_cpk_backup_capacity[4] == 0) {
        g_cpk_slot_enabled[2] = g_cpk_slot_enabled[3] = 1;
    }
    if (g_cpk_backup_flags & 0x40000000UL) {
        g_cpk_menu_enabled[0] = 1;
        g_cpk_menu_enabled[5] = 1;
        g_cpk_menu_enabled[6] = 1;
        g_cpk_menu_selection = 0;
        return;
    }
    if (g_cpk_backup_flags & 0x0000000FUL) {
        g_cpk_menu_enabled[0] = 1;
        g_cpk_menu_enabled[2] = 1;
        g_cpk_menu_enabled[4] = 1;
        g_cpk_menu_selection = 0;
    } else if ((g_cpk_backup_flags & 0x0000C000UL) == 0x0000C000UL) {
        g_cpk_menu_selection = 0;
    } else {
        g_cpk_menu_selection = 1;
    }
    if (g_cpk_backup_flags & 0x0200UL) {
        g_cpk_menu_enabled[3] = 1;
    }
    g_cpk_menu_enabled[5] = 1;
    g_cpk_menu_enabled[6] = 1;
    if (g_cpk_device_save_counts[0] <= 1 && g_cpk_backup_capacity[1] != 0) {
        g_cpk_menu_enabled[1] = 1;
    }
    if ((g_cpk_backup_flags & 0x80000000UL) && g_cpk_device_save_counts[1] <= 1 && g_cpk_backup_capacity[4] != 0) {
        g_cpk_menu_enabled[1] = 1;
    }
}

#define RESTORE_BUTTONS(data) { \
    g_cpk_button_selection = (data)->layout; \
    if (g_cpk_button_selection == 3) { \
        g_cpk_custom_buttons[0] = (data)->buttons[0]; \
        g_cpk_custom_buttons[1] = (data)->buttons[1]; \
        g_cpk_custom_buttons[2] = (data)->buttons[2]; \
        g_cpk_custom_buttons[3] = (data)->buttons[3]; \
        g_cpk_custom_buttons[4] = (data)->buttons[4]; \
    } \
}

void cpk_apply_system_options(void)
{
    CpkBackup *ram = CPK_BACKUP;
    CpkSystemData *data = &ram->system;

    if (ram->status) {
        g_aaa_mono_bgm = data->sound;
        g_aaa_effects_volume = data->effects;
        g_aaa_bgm_enabled = data->music;
        g_cpk_menu_archive_index = data->option;
        if (ram->status == 1)
            ram->resume = 1;
        else
            ram->resume = 0;
        aaa_audio_apply_volumes(1);
        RESTORE_BUTTONS(data);
    } else if ((g_cpk_backup_flags & 0x40000200) != 0x200) {
        data->sound = g_aaa_mono_bgm;
        data->effects = g_aaa_effects_volume = 6;
        data->music = g_aaa_bgm_enabled = 6;
        data->option = g_cpk_menu_archive_index = 0;
        ram->resume = 0;
        aaa_audio_apply_volumes(1);
        g_cpk_button_selection = 0;
        data->buttons[0] = g_cpk_button_preset_a[0];
        data->buttons[1] = g_cpk_button_preset_a[1];
        data->buttons[2] = g_cpk_button_preset_a[2];
        data->buttons[3] = g_cpk_button_preset_a[3];
        data->buttons[4] = g_cpk_button_preset_a[4];
        ram->brightness = 0x13ae1;
        ram->save.header.brightness = 0x13ae1;
    } else {
        g_aaa_mono_bgm = data->sound;
        g_aaa_effects_volume = data->effects;
        g_aaa_bgm_enabled = data->music;
        g_cpk_menu_archive_index = data->option;
        ram->resume = 0;
        aaa_audio_apply_volumes(1);
        ram->brightness = 0x13ae1;
        RESTORE_BUTTONS(data);
    }
}

#undef RESTORE_BUTTONS
