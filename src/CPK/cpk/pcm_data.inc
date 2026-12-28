/* Cinepak PCM bridge: work area, mixer channels and streaming defaults. */
#include "saturn/cpk.h"

Uint8 *g_cpk_pcm_work_addr = NULL;
Sint32 g_cpk_pcm_work_size = 0x9000;
Sint32 g_cpk_pcm_hdr_size = 36;
Sint32 g_cpk_pcm_level = 7;
Sint32 g_cpk_pcm_nch = 2;
Sint32 g_cpk_pcm_ch_tbl[2] = { 14, 15 };
Uint8 *g_cpk_pcm_ring_addr = NULL;
Sint32 g_cpk_pcm_ring_size = 0x2000;
Sint32 g_cpk_pcm_buf_size = 0x2020;
Sint32 g_cpk_pcm_load_num = 0;
Sint32 g_cpk_pcm_start_tr = 60;
Sint32 g_cpk_pcm_pan_tbl[2] = { -128, -128 };
Sint32 g_cpk_pcm_entry_cnt = 0;
