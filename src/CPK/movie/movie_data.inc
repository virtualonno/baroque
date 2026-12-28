/* Shared work RAM, movie selection and playback defaults. */
#include "baroque/cpk_movie.h"

extern const char g_cpk_movie_title01_file[], g_cpk_movie_title02_file[], g_cpk_movie_op01_file[], g_cpk_movie_multilg_file[];
extern const char g_cpk_movie_end01a_file[], g_cpk_movie_end01b_file[], g_cpk_movie_end02b1_file[], g_cpk_movie_end02b2_file[];
extern const char g_cpk_movie_end03a_file[], g_cpk_movie_end03b_file[], g_cpk_movie_end04_file[], g_cpk_movie_end_file[], g_cpk_movie_demo_file[];

CpkWorkRam *g_cpk_work_ram = (CpkWorkRam *)0x06001000UL;
Uint16 g_cpk_vblank_phase = 0;
CpkWorkRam *g_cpk_title_work = (CpkWorkRam *)0x06001000UL;
const char *g_cpk_movie_names[13] = {
    g_cpk_movie_title01_file, g_cpk_movie_title02_file, g_cpk_movie_op01_file, g_cpk_movie_multilg_file,
    g_cpk_movie_end01a_file, g_cpk_movie_end01b_file, g_cpk_movie_end02b1_file, g_cpk_movie_end02b2_file,
    g_cpk_movie_end03a_file, g_cpk_movie_end03b_file, g_cpk_movie_end04_file, g_cpk_movie_end_file, g_cpk_movie_demo_file
};

Sint32 g_cpk_volume_levels[8] = { 0, 6, 9, 11, 12, 13, 14, 15 };
Sint32 g_cpk_pan_index = 16;
Sint32 g_cpk_pan_levels[32] = {
    31, 30, 29, 28, 27, 26, 25, 24, 23, 22, 21, 20, 19, 18, 17, 16,
     0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14, 15
};

Fixed32 g_cpk_sprite_angle = 0;
Uint16 g_cpk_sprite_phase = 1;
