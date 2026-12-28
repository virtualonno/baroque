#if !defined(SATURN_SND_WORK_H)
#define SATURN_SND_WORK_H

#include "saturn/snd.h"

/* Pointers into the 68000 work area, set up by SND_Initial. */
extern volatile Uint32 g_snd_lock;
extern Uint32 *g_snd_work;
extern volatile Uint8 *g_snd_command_base;
extern Uint32 *g_snd_area_map;
extern volatile Uint16 *g_snd_seq_status;
extern volatile Uint16 *g_snd_levels;
extern volatile Uint16 *g_snd_status_words;
extern volatile Uint16 *g_snd_pcm_status;
extern volatile Uint16 *g_snd_seq_pos;
extern volatile Uint8 *g_snd_command_ptr;
extern volatile Uint8 *g_aaa_scsp_output_mode;

#define SND_LOCK          g_snd_lock
#define SND_WORK          g_snd_work
#define SND_CMD_BASE_MMIO g_snd_command_base
#define SND_AREA_MAP      g_snd_area_map
#define SND_SEQ_STATUS    g_snd_seq_status
#define SND_LEVELS        g_snd_levels
#define SND_STATUS_WORDS  g_snd_status_words
#define SND_PCM_STATUS    g_snd_pcm_status
#define SND_SEQ_POS       g_snd_seq_pos
#define SND_CMD_PTR_MMIO  g_snd_command_ptr
#define SND_DRIVER_DATA   g_aaa_scsp_output_mode

#endif
