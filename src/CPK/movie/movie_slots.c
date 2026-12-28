/* Backup menu: save slot list and detail panel. */
#include "backup.h"

void cpk_blit_name_glyph(const Uint32 *src, Uint8 *dst, Uint16 x, Uint16 y, Uint16 stride)
{
    Uint16 row, col;
    Uint32 *out;

    dst += y * stride + x;
    out = (Uint32 *)dst;
    for (row = 0; row < 16; row++) {
        for (col = 0; col < 2; col++) {
            *out++ = *src++;
        }
        dst += stride;
        out = (Uint32 *)dst;
    }
}

/* Render the highlighted save's name, stats, location, play time and date. */
void cpk_draw_save_slot(Uint16 slot)
{
    Uint8 pair[3] = {0, 0, 0xff};
    Uint8 number[4] = {0, 0, 0, 0};
    BupDate date;
    CpkSaveInfo *save;
    Sint16 *player;
    Uint16 *data;
    Uint8 *label;

    number[3] = 0xff;
    save = (CpkSaveInfo *)(g_cpk_save_records + slot * 4380);
    cpk_backup_copy_bytes(g_cpk_save_name, save->name, 6);
    cpk_text_print_buf(g_cpk_save_name, g_cpk_slot_text_buffer, 272, 0, 0, 0, 0);
    cpk_text_print_buf(g_cpk_menu_text + 0x424, g_cpk_slot_text_buffer, 272, 108, 0, 0, 0);
    player = save->player;
    if (save->mode & 0x800)
        cpk_format_number(pair, 1, 2);
    else
        cpk_format_number(pair, (Uint16)player[0], 2);
    cpk_text_print_buf(pair, g_cpk_slot_text_buffer, 272, 148, 0, -4, 0);
    cpk_text_print_buf(g_cpk_menu_text + 0x428, g_cpk_slot_text_buffer, 272, 0, 16, 0, 0);
    if (save->mode & 0x800)
        cpk_format_number(number, save->initial_max_hp, 3);
    else
        cpk_format_number(number, player[6], 3);
    cpk_text_print_buf(number, g_cpk_slot_text_buffer, 272, 40, 16, -4, 0);
    cpk_blit_name_glyph(g_cpk_name_glyph_left, g_cpk_slot_text_buffer, 76, 16, 272);
    if (save->mode & 0x800)
        cpk_format_number(number, save->initial_max_hp, 3);
    else
        cpk_format_number(number, save->max_hp, 3);
    cpk_text_print_buf(number, g_cpk_slot_text_buffer, 272, 84, 16, -4, 0);
    if (save->mode & 0x800)
        cpk_format_number(number, 99, 3);
    else
        cpk_format_number(number, player[8], 3);
    cpk_text_print_buf(number, g_cpk_slot_text_buffer, 272, 40, 32, -4, 0);
    cpk_blit_name_glyph(g_cpk_name_glyph_left, g_cpk_slot_text_buffer, 76, 32, 272);
    if (save->mode & 0x800)
        cpk_format_number(number, 99, 3);
    else
        cpk_format_number(number, save->max_vit, 3);
    cpk_text_print_buf(number, g_cpk_slot_text_buffer, 272, 84, 32, -4, 0);
    data = save->data;
    if (save->mode & 0x800) {
        label = g_cpk_menu_text + 0x42e;
    } else {
        switch (data[8] & 0xf00) {
        case CPK_RECORD_FLOOR_NONE:
            label = g_cpk_menu_text + 0x42e;
            break;
        case CPK_RECORD_FLOOR_FIRST:
            if (data[8] & 255) {
                label = g_cpk_menu_text + 0x43c;
                cpk_format_number(label + 2, data[8] & 255, 2);
            } else {
                label = g_cpk_menu_text + 0x436;
            }
            break;
        case CPK_RECORD_FLOOR_SECOND:
            label = g_cpk_menu_text + 0x442;
            cpk_format_number(label + 3, data[8] & 15, 1);
            break;
        case CPK_RECORD_FLOOR_THIRD:
            label = g_cpk_menu_text + 0x448;
            break;
        default:
            label = g_cpk_menu_text;
            break;
        }
    }
    cpk_text_print_buf(label, g_cpk_slot_text_buffer, 272, 208, 0, 0, 0);
    cpk_format_number(pair, (Uint8)(save->time / 216000), 0x82);
    cpk_text_print_buf(pair, g_cpk_slot_text_buffer, 272, 140, 16, -4, 0);
    cpk_blit_name_glyph(g_cpk_name_glyph_right, g_cpk_slot_text_buffer, 164, 16, 272);
    cpk_format_number(pair, (Uint8)(save->time / 3600 % 60), 0x82);
    cpk_text_print_buf(pair, g_cpk_slot_text_buffer, 272, 172, 16, -4, 0);
    cpk_format_number(g_cpk_menu_text + 0x44e, data[14] - 1, 3);
    cpk_text_print_buf(g_cpk_menu_text + 0x44e, g_cpk_slot_text_buffer, 272, 220, 16, -4, 0);
    ((CpkGetDate)BUP_LIB_VEC[9])(g_cpk_save_directory[slot].date, &date);
    cpk_format_number(pair, date.year + 80, 0x82);
    cpk_text_print_buf(pair, g_cpk_slot_text_buffer, 272, 140, 32, -4, 0);
    cpk_blit_name_glyph(g_cpk_name_glyph_alt, g_cpk_slot_text_buffer, 164, 32, 272);
    cpk_format_number(pair, date.month, 0x82);
    cpk_text_print_buf(pair, g_cpk_slot_text_buffer, 272, 172, 32, -4, 0);
    cpk_blit_name_glyph(g_cpk_name_glyph_alt, g_cpk_slot_text_buffer, 196, 32, 272);
    cpk_format_number(pair, date.day, 0x82);
    cpk_text_print_buf(pair, g_cpk_slot_text_buffer, 272, 204, 32, -4, 0);
}

#define BCD_HIGH(n) ((Uint8)((n) / 10U))
#define BCD_LOW(n) ((Uint8)((n) % 10U))

/* Select the newest slot unless returning from a submenu. */
void cpk_refresh_save_slots(Uint16 keep)
{
    BupDate dates[4], *entry;
    Uint16 i;
    Uint32 date, time, newest, latest;
    Uint8 *str;

    cpk_draw_record_frame(32, 50, 14, 9);
    cpk_draw_record_frame(208, 50, 14, 9);
    cpk_draw_frame_side((Uint32 *)(VDP2_VRAM_BASE + 0x744c), 0);
    cpk_draw_frame_side((Uint32 *)(VDP2_VRAM_BASE + 0x74fc), 1);
    if (!(g_cpk_backup_flags & 0x80000000UL))
        cpk_text_print_vram(0x3f6, 240, 88, 20, 0, 0, 2);
    cpk_draw_record_frame(24, 144, 38, 8);
    for (i = 0; i < 4; i++)
        ((CpkGetDate)BUP_LIB_VEC[9])(g_cpk_save_directory[i].date, &dates[i]);
    if (!keep) {
        g_cpk_save_slot = 0;
        entry = dates;
        newest = (BCD_HIGH(entry->year) << 20);
        newest = newest | (BCD_LOW(entry->year) << 16);
        newest = newest | (BCD_HIGH(entry->month) << 12);
        newest = newest | (BCD_LOW(entry->month) << 8);
        newest = newest | (BCD_HIGH(entry->day) << 4);
        newest = newest | BCD_LOW(entry->day);
        latest = (BCD_HIGH(entry->time) << 12);
        latest = latest | (BCD_LOW(entry->time) << 8);
        latest = latest | (BCD_HIGH(entry->min) << 4);
        latest = latest | BCD_LOW(entry->min);
        entry = dates + 1;
        for (i = 1; i < 4; i++) {
            date = (BCD_HIGH(entry->year) << 20);
            date |= (BCD_LOW(entry->year) << 16);
            date |= (BCD_HIGH(entry->month) << 12);
            date |= (BCD_LOW(entry->month) << 8);
            date |= (BCD_HIGH(entry->day) << 4);
            date |= BCD_LOW(entry->day);
            time = (BCD_HIGH(entry->time) << 12);
            time |= (BCD_LOW(entry->time) << 8);
            time |= (BCD_HIGH(entry->min) << 4);
            time |= BCD_LOW(entry->min);
            if (date > newest) {
                g_cpk_save_slot = i;
                newest = date;
                latest = time;
            } else if (date == newest) {
                if (time > latest) {
                    g_cpk_save_slot = i;
                    newest = date;
                    latest = time;
                }
            }
            entry++;
        }
    }

    for (i = 0; i < 4; i++) {
        if (!(g_cpk_backup_flags & 0x80000000UL) && i > 1)
            continue;
        cpk_text_set_box(g_cpk_slot_positions[i * 2], g_cpk_slot_positions[i * 2 + 1], 6, 0, 0);
        if (g_cpk_slot_present[i]) {
            cpk_backup_copy_bytes(g_cpk_save_name, CPK_FIRST_SAVE_NAME + i * 4380, 6);
            str = g_cpk_save_name;
            if (g_cpk_save_slot == i) {
                do {
                    str = cpk_text_step_vram(g_cpk_text_font, str, 1);
                } while (str);
            } else {
                do {
                    str = cpk_text_step_vram(g_cpk_text_font, str, 0);
                } while (str);
            }
        } else if (!(i & 2) && !g_cpk_backup_capacity[1]) {
            str = g_cpk_menu_text + 0x3fe;
            cpk_text_set_box(g_cpk_slot_positions[i * 2] - 8, g_cpk_slot_positions[i * 2 + 1], 6, 0, 0);
            do {
                str = cpk_text_step_vram(g_cpk_text_font, str, 3);
            } while (str);
        } else if ((i & 2) && !g_cpk_backup_capacity[4]) {
            str = g_cpk_menu_text + 0x3fe;
            cpk_text_set_box(g_cpk_slot_positions[i * 2] - 8, g_cpk_slot_positions[i * 2 + 1], 6, 0, 0);
            do {
                str = cpk_text_step_vram(g_cpk_text_font, str, 3);
            } while (str);
        } else {
            str = g_cpk_menu_text + 0x3ec;
            do {
                str = cpk_text_step_vram(g_cpk_text_font, str, 3);
            } while (str);
        }
    }
    cpk_draw_save_slot(g_cpk_save_slot);
    cpk_vram_blit_2d((Uint32 *)g_cpk_slot_text_buffer, (Uint8 *)(VDP2_VRAM_BASE + 0x13028), 272, 48, CPK_BITMAP_MODE_8BPP);
}

/* Bit one selects the device. Try the same slot on the other device
 * before falling back to its neighbour. */
#define INTERNAL_SLOT (g_cpk_save_slot & 1)
#define CARTRIDGE_SLOT (g_cpk_save_slot | 2)

/* Move among occupied slots, refreshing the selection and detail panel. */
Uint16 cpk_update_slot_cursor(void)
{
    Uint16 previous;
    Uint8 *save;

    previous = g_cpk_save_slot;
    if (g_cpk_pad_pressed & 0x1000) {
        if ((g_cpk_save_slot & 1) && g_cpk_slot_present[g_cpk_save_slot - 1])
            g_cpk_save_slot--;
    } else if (g_cpk_pad_pressed & 0x2000) {
        if (!(g_cpk_save_slot & 1) && g_cpk_slot_present[g_cpk_save_slot + 1])
            g_cpk_save_slot++;
    }
    if (g_cpk_pad_pressed & 0x4000) {
        if (g_cpk_save_slot & 2) {
            if (g_cpk_slot_present[INTERNAL_SLOT])
                g_cpk_save_slot = INTERNAL_SLOT;
            else if (g_cpk_slot_present[INTERNAL_SLOT ^ 1])
                g_cpk_save_slot = INTERNAL_SLOT ^ 1;
        }
    } else if (g_cpk_pad_pressed & 0x8000) {
        if (!(g_cpk_save_slot & 2)) {
            if (g_cpk_slot_present[CARTRIDGE_SLOT])
                g_cpk_save_slot = CARTRIDGE_SLOT;
            else if (g_cpk_slot_present[CARTRIDGE_SLOT ^ 1])
                g_cpk_save_slot = CARTRIDGE_SLOT ^ 1;
        }
    }
    if (previous != g_cpk_save_slot) {
        g_cpk_previous_slot = previous;
        cpk_draw_save_slot(g_cpk_save_slot);
        save = g_cpk_save_records + g_cpk_save_slot * 4380;
        cpk_backup_copy_bytes(g_cpk_save_name, save + 10, 6);
        cpk_text_print_buf(g_cpk_save_name, g_cpk_name_highlight_buffer, 80, 0, 0, 0, 1);
        save = g_cpk_save_records + previous * 4380;
        cpk_backup_copy_bytes(g_cpk_save_name, save + 10, 6);
        cpk_text_print_buf(g_cpk_save_name, g_cpk_name_normal_buffer, 80, 0, 0, 0, 0);
        cpk_dma_queue_push(1, (Uint32)g_cpk_slot_text_buffer, VDP2_VRAM_BASE + 0x13028, 0, 272, 48);
        cpk_dma_queue_push(1, (Uint32)g_cpk_name_highlight_buffer,
                           g_cpk_slot_positions[g_cpk_save_slot * 2 + 1] * 512 + VDP2_VRAM_BASE +
                               g_cpk_slot_positions[g_cpk_save_slot * 2],
                           0, 80, 16);
        cpk_dma_queue_push(1, (Uint32)g_cpk_name_normal_buffer,
                           g_cpk_slot_positions[previous * 2 + 1] * 512 + VDP2_VRAM_BASE +
                               g_cpk_slot_positions[previous * 2],
                           0, 80, 16);
        aaa_play_sfx(0xaa09, 0, NULL);
    }
    if (g_cpk_pad_pressed & 0xe00) {
        aaa_play_sfx(0xaa05, 0, NULL);
        return 1;
    }
    if (g_cpk_pad_pressed & 0x100) {
        aaa_play_sfx(0xaa06, 0, NULL);
        return 2;
    }
    return 0;
}

#undef INTERNAL_SLOT
#undef CARTRIDGE_SLOT
