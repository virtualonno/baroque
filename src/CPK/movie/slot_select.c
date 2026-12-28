#include "baroque/cpk_movie.h"

/* Bit one selects the device. Try the same slot on the other device
 * before falling back to its neighbour. */
#define INTERNAL_SLOT (g_cpk_save_slot & 1)
#define CARTRIDGE_SLOT (g_cpk_save_slot | 2)

/* Choose a writable slot for a new save. */
void cpk_slot_select_task(CpkTaskSlot *task)
{
    Uint16 i, available, color;
    Uint32 label;
    Sint16 dx;
    Uint8 *str;

    if (!(task->state & 1)) {
        task->state = 1;
        task->work.bytes[0] = 0;
        task->work.bytes[1] = 0;
        cpk_vdp2_fade_colormix(4, -4);
        cpk_vram_fill_rect8(0, 0, 352, 512, 0);
        g_cpk_menu_scroll_y = 0;
        cpk_text_print_vram(0x24e, 136, 16, 20, 0, 0, 0);
        cpk_draw_record_frame(32, 50, 14, 9);
        cpk_draw_record_frame(208, 50, 14, 9);
        cpk_draw_frame_side((Uint32 *)(VDP2_VRAM_BASE + 0x744c), 0);
        cpk_draw_frame_side((Uint32 *)(VDP2_VRAM_BASE + 0x74fc), 1);
        if (!(g_cpk_backup_flags & 0x80000000UL))
            cpk_text_print_vram(0x3f6, 240, 88, 20, 0, 0, 2);
        available = 0;
        for (i = 0; i < 4; i++) {
            dx = 0;
            if (!(g_cpk_backup_flags & 0x80000000UL) && i > 1)
                continue;
            cpk_text_set_box(g_cpk_slot_positions[i * 2], g_cpk_slot_positions[i * 2 + 1], 6, 0, 0);
            if (g_cpk_slot_present[i]) {
                cpk_backup_copy_bytes(g_cpk_save_name, CPK_FIRST_SAVE_NAME + i * 4380, 6);
                str = g_cpk_save_name;
                do {
                    str = cpk_text_step_vram(g_cpk_text_font, str, 3);
                } while (str);
                continue;
            }
            if (!(i & 2)) {
                if (!g_cpk_backup_capacity[1]) {
                    label = 0x3fe;
                    color = 3;
                    dx = -8;
                } else {
                    label = 0x3ec;
                    color = 0;
                    available++;
                }
            } else {
                if (!g_cpk_backup_capacity[4]) {
                    label = 0x3fe;
                    color = 3;
                    dx = -8;
                } else {
                    label = 0x3ec;
                    color = 0;
                    available++;
                }
            }
            if (available == 1) {
                color = 1;
                g_cpk_save_slot = i;
            }
            cpk_text_print_vram(label, g_cpk_slot_positions[i * 2] + dx, g_cpk_slot_positions[i * 2 + 1], 20, 0, 0,
                                color);
        }
        cpk_text_print_vram(0x40a, 88, 160, 20, 0, 0, 0);
        cpk_vdp2_fade_colormix(4, 4);
        return;
    }
    available = g_cpk_save_slot;
    if (g_cpk_pad_pressed & 0x1000) {
        if ((g_cpk_save_slot & 1) && !g_cpk_slot_enabled[g_cpk_save_slot - 1])
            g_cpk_save_slot--;
    } else if (g_cpk_pad_pressed & 0x2000) {
        if (!(g_cpk_save_slot & 1) && !g_cpk_slot_enabled[g_cpk_save_slot + 1])
            g_cpk_save_slot++;
    }
    if (!(g_cpk_backup_flags & 0x6000) && (g_cpk_pad_pressed & 0x4000) && (g_cpk_save_slot & 2)) {
        if (!g_cpk_slot_enabled[INTERNAL_SLOT])
            g_cpk_save_slot = INTERNAL_SLOT;
        else if (!g_cpk_slot_enabled[INTERNAL_SLOT ^ 1])
            g_cpk_save_slot = INTERNAL_SLOT ^ 1;
    }
    if ((g_cpk_backup_flags & 0x80008000UL) == 0x80000000UL && (g_cpk_pad_pressed & 0x8000) && !(g_cpk_save_slot & 2)) {
        if (!g_cpk_slot_enabled[CARTRIDGE_SLOT])
            g_cpk_save_slot = CARTRIDGE_SLOT;
        else if (!g_cpk_slot_enabled[CARTRIDGE_SLOT ^ 1])
            g_cpk_save_slot = CARTRIDGE_SLOT ^ 1;
    }

    if (available != g_cpk_save_slot) {
        aaa_play_sfx(0xaa09, 0, NULL);
        label = 0x3ec;
        cpk_text_print_vram(label, g_cpk_slot_positions[available * 2], g_cpk_slot_positions[available * 2 + 1], 20, 0,
                            0, 0);
        cpk_text_print_vram(label, g_cpk_slot_positions[g_cpk_save_slot * 2], g_cpk_slot_positions[g_cpk_save_slot * 2 + 1], 20,
                            0, 0, 1);
    }
    if (g_cpk_pad_pressed & 0x100) {
        aaa_play_sfx(0xaa06, 0, NULL);
        task->state = 0;
        task->fn = cpk_main_menu_task;
        task->work.bytes[0] = 0xff;
    } else if (g_cpk_pad_pressed & 0xe00) {
        aaa_play_sfx(0xaa05, 0, NULL);
        task->fn = cpk_name_entry;
        task->state = 0;
    }
}

#undef INTERNAL_SLOT
#undef CARTRIDGE_SLOT
