#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "baroque/brq_save.h"

/* 0605b308 */
void brq_wait_script_frames(void)
{
    if (g_brq_movie_delay)
        g_brq_movie_delay--;
    else
        g_brq_movie_wait_flag = 0;
}

/* 0605b334 */
void brq_finish_save_script(void)
{
    if (!g_brq_initial_sequence && !(g_brq_floor_result & 0x800))
        brq_save_options(BRQ_PLAYER);
    brq_save_player(BRQ_PLAYER);
    g_aaa_per_enabled = 1;
    g_brq_movie_delay = 40;
    g_brq_movie_waiting = 1;
    g_brq_movie_wait_flag = 0;
}

/* 0605b3a8 */
void brq_wait_script_last_record(void)
{
    if (g_brq_sequence_cursor[0].file_id == 0xffff || g_brq_sequence_cursor[1].file_id == 0xffff)
        g_brq_movie_wait_flag = 0;
}

/* 0605b3dc */
void brq_wait_script_terminator(void)
{
    if (g_brq_sequence_cursor[0].file_id == 0xffff)
        g_brq_movie_wait_flag = 0;
}
