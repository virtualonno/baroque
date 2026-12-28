#include "baroque/brq_internal.h"
#include "baroque/brq_vram.h"
#include "baroque/brq_player.h"
#include "movie_tiles.inc"

/* 0605a8b0 */
void brq_draw_movie_stats(void)
{
    Uint16 x, area;

    DMA_CpuCopyHalfwords(BRQ_VRAM_HUD_TILES_PTR, BRQ_LWRAM_STATS_TILES_PTR, 0x1300);
    brq_blit_tile_rect(BRQ_LWRAM_STATS_MAP_U16, 0x1000, 44, 28, 0, 0);
    area = BRQ_PLAYER->floor & 0xff00;
    if (!area) {
        brq_blit_tile_rect(g_brq_result_small_panel, 0x1000, 7, 4, 28, 1);
    } else if (area == 0x300) {
        brq_blit_tile_rect(g_brq_result_wide_panel, 0x1000, 10, 5, 26, 1);
    } else if (BRQ_PLAYER->progress_flags & 0x40000) {
        brq_blit_tile_rect(g_brq_result_lower_panel, 0x1000, 10, 4, 26, 2);
    } else if (BRQ_PLAYER->floor & 255) {
        brq_blit_tile_rect(g_brq_result_left_tiles, 0x1000, 4, 3, 26, 2);
        brq_draw_tall_digits(BRQ_PLAYER->floor & 255, 31, 2);
    } else {
        brq_draw_tall_digits(1, 28, 2);
        brq_blit_tile_rect(g_brq_result_right_tiles, 0x1000, 2, 3, 31, 2);
    }
    brq_draw_square_digits(BRQ_PLAYER->level, 14, 8);
    x = brq_draw_eight_digits(BRQ_PLAYER->score, 10, 11);
    brq_blit_tile_rect(g_brq_result_number_suffix, 0x1000, 1, 1, x, 11);
    x++;
    brq_draw_eight_digits(BRQ_PLAYER->next_level_score, x, 11);
    brq_draw_three_digits(BRQ_PLAYER->hp, 10, 14);
    brq_draw_three_digits((Sint16)BRQ_PLAYER->hp_limit, 14, 14);
    brq_draw_three_digits(BRQ_PLAYER->vitality, 10, 16);
    brq_draw_three_digits((Sint16)BRQ_PLAYER->vitality_limit, 14, 16);
    brq_draw_three_digits(BRQ_PLAYER->strength, 10, 18);
    brq_draw_three_digits(BRQ_PLAYER->max_strength, 14, 18);
    if (BRQ_PLAYER->attack_bonus > 0) {
        brq_blit_tile_rect(g_brq_result_marker_a, 0x1000, 1, 1, 17, 18);
        brq_draw_eight_digits(BRQ_PLAYER->attack_bonus, 18, 18);
    } else if (BRQ_PLAYER->attack_bonus < 0) {
        brq_blit_tile_rect(g_brq_result_marker_b, 0x1000, 1, 1, 17, 18);
        brq_draw_eight_digits(-BRQ_PLAYER->attack_bonus, 18, 18);
    }
    brq_draw_three_digits(BRQ_PLAYER->endurance, 10, 20);
    brq_draw_three_digits(BRQ_PLAYER->max_endurance, 14, 20);
    if (BRQ_PLAYER->defense_bonus > 0) {
        brq_blit_tile_rect(g_brq_result_marker_a, 0x1000, 1, 1, 17, 20);
        brq_draw_eight_digits(BRQ_PLAYER->defense_bonus, 18, 20);
    } else if (BRQ_PLAYER->defense_bonus < 0) {
        brq_blit_tile_rect(g_brq_result_marker_b, 0x1000, 1, 1, 17, 20);
        brq_draw_eight_digits(-BRQ_PLAYER->defense_bonus, 18, 20);
    }
}
