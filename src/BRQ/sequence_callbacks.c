#include "baroque/brq_internal.h"
#include "baroque/brq_save.h"
#include "baroque/brq_dialogs.h"
#include "baroque/bright.h"
#include "baroque/brq_movie.h"
void brq_load_sequence_step(void);
void brq_update_sequence(void);
void brq_chain_sequence(void);

#define BRQ_LOAD_SCRATCH BAROQUE_LWRAM_UNPACK_U8

/* 0605ae4c */
void brq_start_sequence_a(void)
{
    g_brq_sequence_cursor = g_brq_sequence_a;
    g_brq_sequence_phase = BRQ_SEQUENCE_PHASE_OPEN;
    g_brq_sequence_callback = brq_update_sequence;
}

/* 0605ae7c */
void brq_start_sequence_b(void)
{
    g_brq_sequence_cursor = g_brq_sequence_b;
    g_brq_sequence_phase = BRQ_SEQUENCE_PHASE_OPEN;
    g_brq_sequence_callback = brq_update_sequence;
}

/* 0605aeac */
void brq_start_selected_sequence(void)
{
    g_brq_sequence_cursor = (LoadListEntry *)g_brq_selected_sequence;
    g_brq_sequence_phase = BRQ_SEQUENCE_PHASE_OPEN;
    g_brq_sequence_callback = brq_update_sequence;
}

/* 0605aedc */
void brq_start_sequence_chain(void)
{
    g_brq_sequence_cursor = g_brq_sequence_b;
    g_brq_sequence_phase = BRQ_SEQUENCE_PHASE_OPEN;
    g_brq_sequence_callback = brq_chain_sequence;
}

/* 0605af0c */
void brq_update_sequence(void)
{
    brq_load_sequence_step();
    if (g_brq_sequence_cursor->file_id == 0xffff)
        g_brq_sequence_callback = 0;
}

/* 0605af44 */
void brq_chain_sequence(void)
{
    brq_load_sequence_step();
    if (g_brq_sequence_cursor->file_id == 0xffff) {
        if (!g_brq_sequence_started) {
            brq_load_initial_sprites();
            g_brq_sequence_started = 1;
        }
        g_brq_sequence_cursor = (LoadListEntry *)g_brq_selected_sequence;
        g_brq_sequence_callback = brq_update_sequence;
    }
}

/* 0605afac */
void brq_load_sequence_step(void)
{
    Sint32 sectors, bytes;

    switch (g_brq_sequence_phase) {
    case BRQ_SEQUENCE_PHASE_OPEN:
        g_brq_movie_file = GFS_Open(g_brq_sequence_cursor->file_id);
        g_brq_sequence_file_size = GFS_GetFileSize(g_brq_movie_file);
        g_brq_sequence_bytes_read = 0;
        g_brq_sequence_phase = BRQ_SEQUENCE_PHASE_REQUEST;
        g_brq_movie_file_open = 1;
        if (g_brq_sequence_cursor->compressed != BRQ_SEQUENCE_COMPRESSED)
            g_brq_sequence_destination = g_brq_sequence_cursor->dest;
        else
            g_brq_sequence_destination = BRQ_LOAD_SCRATCH;
        break;
    case BRQ_SEQUENCE_PHASE_REQUEST:
        if (adx_file_request_sectors(g_brq_movie_file, GFS_GetFileSectors(g_brq_movie_file)) > 0)
            g_brq_sequence_phase = BRQ_SEQUENCE_PHASE_READ;
        break;
    case BRQ_SEQUENCE_PHASE_READ:
        if (g_brq_sequence_bytes_read < g_brq_sequence_file_size) {
            sectors = adx_file_sector_count(g_brq_movie_file);
            bytes = adx_file_read_sectors(g_brq_movie_file, sectors, g_brq_sequence_destination, g_brq_sequence_file_size - g_brq_sequence_bytes_read);
            g_brq_sequence_destination += bytes;
            g_brq_sequence_bytes_read += bytes;
        } else {
            GFS_Close(g_brq_movie_file);
            g_brq_movie_file_open = 0;
            if (g_brq_sequence_cursor->compressed == BRQ_SEQUENCE_COMPRESSED)
                aaa_unpack_lzss(BRQ_LOAD_SCRATCH, g_brq_sequence_cursor->dest);
            g_brq_sequence_cursor++;
            g_brq_sequence_phase = BRQ_SEQUENCE_PHASE_OPEN;
        }
        break;
    }
}

/* 0605b0fc */
void brq_script_brighten(void)
{
    if (g_brq_movie_fade_offset < 0) {
        g_brq_movie_fade_offset += 16;
        SCL_SetColOffsetA(g_brq_movie_fade_offset, g_brq_movie_fade_offset, g_brq_movie_fade_offset);
    } else {
        g_brq_movie_wait_flag = 0;
    }
}

/* 0605b138 */
void brq_script_darken(void)
{
    if (g_brq_movie_fade_offset > -256) {
        g_brq_movie_fade_offset -= 16;
        SCL_SetColOffsetA(g_brq_movie_fade_offset, g_brq_movie_fade_offset, g_brq_movie_fade_offset);
    } else {
        g_brq_movie_wait_flag = 0;
    }
}

/* 0605b178 */
void brq_update_movie_choice(void)
{
    if ((g_brq_pad_trigger & 0x1000) && g_brq_movie_choice) {
        g_brq_movie_choice--;
        brq_draw_movie_choice_dialog();
        aaa_play_sfx(0xaa09, 0, NULL);
    }
    if ((g_brq_pad_trigger & 0x2000) && !g_brq_movie_choice) {
        g_brq_movie_choice++;
        brq_draw_movie_choice_dialog();
        aaa_play_sfx(0xaa09, 0, NULL);
    }
    if (g_brq_pad_trigger & (BRQ_PLAYER->buttons[1] | BRQ_PLAYER->buttons[0] | 0x800)) {
        if (!g_brq_movie_choice) {
            if (g_brq_sequence_cursor->file_id != 0xffff && g_brq_sequence_cursor[1].file_id != 0xffff)
                brq_draw_movie_notice_c();
        } else if (BRQ_SAVE->flags == 0x200) {
            brq_draw_movie_notice_a();
            g_brq_movie_delay = 60;
            g_brq_movie_choice = BRQ_MOVIE_CHOICE_CONFIRM;
        } else {
            brq_draw_movie_confirm_dialog();
            if (g_brq_movie_file_open)
                GFS_Close(g_brq_movie_file);
            while (g_brq_sequence_cursor->file_id != 0xffff)
                g_brq_sequence_cursor++;
            g_brq_sequence_callback = NULL;
            g_brq_movie_delay = 60;
        }
        g_brq_movie_wait_flag = 0;
        aaa_play_sfx(0xaa05, 0, NULL);
    } else if (g_brq_pad_trigger & BRQ_PLAYER->buttons[2]) {
        aaa_play_sfx(0xaa06, 0, NULL);
    }
}
