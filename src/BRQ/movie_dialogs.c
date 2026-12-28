#include "baroque/brq_dialogs.h"
#include "baroque/brq.h"

/* 0x0605a6c0 */
void brq_draw_movie_choice_dialog(void)
{
    Uint16 attr_a;
    Uint16 attr_b;

    text_clear_rect(23, 14, 40, 21);
    text_reset_glyph_cursor(0);
    attr_a = attr_b = 0;
    switch (g_brq_movie_choice) {
    case BRQ_MOVIE_CHOICE_TOP:
        attr_a = 0x1000;
        break;
    case BRQ_MOVIE_CHOICE_BOTTOM:
        attr_b = 0x1000;
        break;
    }
    text_draw_string(g_brq_movie_choice_title, 23, 14, 0, 0);
    text_draw_string(g_brq_movie_choice_top, 26, 16, attr_a, 0);
    text_draw_string(g_brq_movie_choice_bottom, 26, 18, attr_b, 0);
    text_flush_vram();
}

/* 0x0605a760 */
void brq_draw_movie_confirm_dialog(void)
{
    text_clear_rect(23, 14, 40, 21);
    text_reset_glyph_cursor(0);
    text_draw_string(g_brq_movie_confirm_title, 23, 14, 0, 0);
    text_draw_string(g_brq_movie_confirm_text, 25, 16, 0x1000, 0);
    text_flush_vram();
}

/* 0x0605a7c4 */
void brq_draw_movie_notice_a(void)
{
    text_clear_rect(23, 14, 40, 21);
    text_reset_glyph_cursor(0);
    text_draw_string(g_brq_movie_notice_a, 23, 14, 0, 0);
    text_flush_vram();
}

/* 0x0605a810 */
void brq_draw_movie_notice_b(void)
{
    text_clear_rect(23, 14, 40, 21);
    text_reset_glyph_cursor(0);
    text_draw_string(g_brq_movie_notice_b, 25, 14, 0, 0);
    text_flush_vram();
    g_brq_movie_delay = 10;
}

/* 0x0605a864 */
void brq_draw_movie_notice_c(void)
{
    text_clear_rect(23, 14, 40, 21);
    text_reset_glyph_cursor(0);
    text_draw_string(g_brq_movie_notice_c, 27, 14, 0, 0);
    text_flush_vram();
}
