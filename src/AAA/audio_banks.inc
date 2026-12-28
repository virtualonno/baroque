/* Resident sound driver loads, PCM banks and channel setup. */
#include "baroque/audio.h"

/* The two driver modes select separate, identical transfer lists. */
static SoundBankLoadEntry driver_loads[2][6] = {
    {
        { 140, 0, 0, 0 },
        { 141, 0, 1, 0 },
        {  55, 1, 0, 0 },
        { 142, 1, 1, 0 },
        { 143, 1, 2, 0 },
        { 100, 2, 0, 0xFF }
    },
    {
        { 140, 0, 0, 0 },
        { 141, 0, 1, 0 },
        {  55, 1, 0, 0 },
        { 142, 1, 1, 0 },
        { 143, 1, 2, 0 },
        { 100, 2, 0, 0xFF }
    }
};
const SoundBankLoadEntry *g_aaa_bank_load_lists[2] = { driver_loads[0], driver_loads[1] };

/* Each file has its own sub-ID space. The last field packs a high byte
 * and the duration minus one; aaa_audio_queue_pcm reads the low byte. */
static SoundPcmEntry pcm_90[] = {
    { 2, 0, 0,  5 }, { 2, 0, 0,  6 }, { 2, 0, 0,  3 },
    { 2, 0, 0,  5 }, { 1, 0, 0,  4 }, { 2, 0, 0,  7 },
    { 2, 0, 0, 10 }, { 2, 0, 0,  7 }, { 2, 0, 0,  7 },
    { 2, 0, 0,  7 }, { 2, 0, 0,  9 }, { 2, 0, 0,  8 },
    { 2, 0, 0,  6 }, { 2, 0, 0,  6 }, { 2, 0, 0,  4 },
    { 2, 0, 0,  5 }, { 2, 1, 0, 15 }, { 3, 0, 0,  7 },
    { 1, 0, 0,  4 }, { 1, 0, 0,  7 }, { 1, 3, 0, 23 },
    { 1, 0, 0, 21 }, { 1, 1, 0, 23 }, { 1, 0, 0, 10 },
    { 2, 3, 0, 22 }, { 2, 1, 0, 30 }, { 2, 0, 0,  5 },
    { 1, 0, 0, 20 }, { 1, 0, 0, 13 }, { 1, 0, 0, 15 },
    { 2, 0, 0,  7 }, { 2, 0, 0,  5 }, { 3, 1, 0, 19 },
    { 2, 0, 0,  8 }, { 2, 0, 0,  8 }, { 2, 0, 0,  5 },
    { 2, 0, 0,  6 }, { 2, 0, 0,  4 }, { 1, 0, 0, 23 },
    { 1, 0, 0, 13 }, { 5, 0, 0, 19 }, { 0, 0, 0, 30 },
    { 0, 0, 0, 22 }, { 0, 1, 0, 22 }, { 5, 1, 0,  6 },
    { 3, 1, 0, 10 }, { 3, 1, 0,  6 }, { 3, 1, 0,  3 },
    { 5, 1, 0,  6 }, { 2, 1, 0, 19 }, { 1, 0, 0, 0xFF14 }
};

static SoundPcmEntry pcm_9f[] = {
    { 7, 1, 0, 11 }, { 7, 1, 0, 11 }, { 7, 1, 0, 11 },
    { 7, 1, 0, 0xFF0B }
};

static SoundPcmEntry pcm_91[] = {
    { 7, 1, 0,  2 }, { 7, 1, 0,  2 }, { 7, 1, 0,  2 },
    { 7, 1, 0, 0xFF02 }
};

static SoundPcmEntry pcm_92[] = {
    { 7, 1, 0, 11 }, { 7, 1, 0, 11 }, { 7, 1, 0, 11 },
    { 7, 1, 0, 0xFF0B }
};

static SoundPcmEntry pcm_93[] = {
    { 7, 1, 0, 11 }, { 7, 1, 0, 11 }, { 7, 1, 0, 11 },
    { 7, 1, 0, 11 }, { 1, 1, 0,  2 }, { 2, 1, 0, 11 },
    { 2, 1, 0, 0xFF0C }
};

static SoundPcmEntry pcm_94[] = {
    { 7, 1, 0, 11 }, { 7, 1, 0, 11 }, { 7, 1, 0, 11 },
    { 7, 1, 0, 0xFF0B }
};

static SoundPcmEntry pcm_95[] = {
    { 7, 1, 0, 11 }, { 7, 1, 0, 11 }, { 7, 1, 0, 11 },
    { 7, 1, 0, 0xFF0B }
};

static SoundPcmEntry pcm_96[] = {
    { 7, 1, 0, 11 }, { 7, 1, 0, 11 }, { 7, 1, 0, 11 },
    { 7, 1, 0, 11 }, { 1, 1, 0, 0xFF0D }
};

static SoundPcmEntry pcm_97[] = {
    { 7, 1, 0, 11 }, { 7, 1, 0, 11 }, { 7, 1, 0, 11 },
    { 7, 1, 0, 11 }, { 7, 1, 0,  1 }, { 7, 1, 0,  1 },
    { 1, 1, 0, 13 }, { 4, 1, 0, 0xFF15 }
};

static SoundPcmEntry pcm_98[] = {
    { 7, 1, 0, 11 }, { 7, 1, 0, 11 }, { 7, 1, 0, 11 },
    { 7, 1, 0, 11 }, { 7, 1, 0,  1 }, { 7, 1, 0,  1 },
    { 4, 1, 0, 0xFF0B }
};

static SoundPcmEntry pcm_99[] = {
    { 7, 1, 0, 11 }, { 7, 1, 0, 11 }, { 7, 1, 0, 11 },
    { 7, 1, 0, 11 }, { 7, 1, 0,  1 }, { 7, 1, 0,  1 },
    { 4, 1, 0, 0xFF15 }
};

static SoundPcmEntry pcm_9a[] = {
    { 7, 1, 0, 11 }, { 7, 1, 0, 11 }, { 7, 1, 0, 11 },
    { 7, 1, 0, 11 }, { 4, 1, 0, 0xFF15 }
};

static SoundPcmEntry pcm_9b[] = {
    { 7, 1, 0, 11 }, { 7, 1, 0, 11 }, { 7, 1, 0, 11 },
    { 7, 1, 0, 11 }, { 1, 1, 0, 0xFF16 }
};

static SoundPcmEntry pcm_9c[] = {
    { 7, 1, 0, 11 }, { 7, 1, 0, 11 }, { 7, 1, 0, 11 },
    { 7, 1, 0, 11 }, { 7, 1, 0,  1 }, { 7, 1, 0,  1 },
    { 1, 1, 0, 0xFF04 }
};

static SoundPcmEntry pcm_9d[] = {
    { 7, 1, 0, 11 }, { 7, 1, 0, 11 }, { 7, 1, 0, 11 },
    { 7, 1, 0, 11 }, { 1, 1, 0, 0xFF18 }
};

static SoundPcmEntry pcm_9e[] = {
    { 7, 1, 0, 11 }, { 7, 1, 0, 11 }, { 7, 1, 0, 11 },
    { 7, 1, 0, 0xFF0B }
};

static SoundPcmEntry pcm_a0[] = {
    { 0, 2, 0, 10 }, { 0, 2, 0,  4 }, { 0, 2, 0,  8 },
    { 0, 2, 0, 0xFF12 }
};

static SoundPcmEntry pcm_a1[] = {
    { 0, 2, 0,  6 }, { 0, 2, 0, 0xFF13 }
};

static SoundPcmEntry pcm_a2[] = {
    { 0, 2, 0, 46 }, { 0, 2, 0,  4 }, { 0, 2, 0, 0xFF14 }
};

static SoundPcmEntry pcm_a3[] = {
    { 0, 2, 0, 11 }, { 0, 2, 0,  4 }, { 0, 2, 0, 22 },
    { 0, 2, 0, 0xFF04 }
};

static SoundPcmEntry pcm_a4[] = {
    { 0, 2, 0,  7 }, { 0, 2, 0, 21 }, { 0, 2, 0, 0xFF14 }
};

static SoundPcmEntry pcm_a5[] = {
    { 0, 2, 0, 0xFF16 }
};

static SoundPcmEntry pcm_a6[] = {
    { 0, 2, 0, 18 }, { 0, 2, 0, 38 }, { 0, 2, 0, 0xFF09 }
};

static SoundPcmEntry pcm_a7[] = {
    { 0, 2, 0, 20 }, { 0, 2, 0,  8 }, { 0, 2, 0, 0xFF13 }
};

static SoundPcmEntry pcm_a8[] = {
    { 0, 2, 0, 13 }, { 0, 2, 0, 0xFF18 }
};

static SoundPcmEntry pcm_a9[] = {
    { 0, 2, 0, 27 }, { 0, 2, 0, 14 }, { 0, 2, 0,  4 },
    { 0, 2, 0, 0xFF07 }
};

static SoundPcmEntry pcm_aa[] = {
    { 0, 2, 0,  5 }, { 0, 2, 0,  7 }, { 0, 2, 0,  8 },
    { 0, 2, 0, 20 }, { 0, 2, 0, 0xFF04 }
};

static SoundPcmEntry pcm_ab[] = {
    { 0, 2, 0,  4 }, { 0, 2, 0,  5 }, { 0, 2, 0, 18 },
    { 0, 2, 0, 0xFF0C }
};

static SoundPcmEntry pcm_ac[] = {
    { 0, 2, 0, 23 }, { 0, 2, 0, 10 }, { 0, 2, 0,  4 },
    { 0, 2, 0, 0xFF0F }
};

static SoundPcmEntry pcm_ad[] = {
    { 0, 2, 0, 16 }, { 0, 2, 0,  6 }, { 0, 2, 0, 0xFF13 }
};

static SoundPcmEntry pcm_ae[] = {
    { 0, 2, 0, 0xFF18 }
};

static SoundPcmEntry pcm_af[] = {
    { 0, 2, 0, 23 }, { 0, 2, 0,  4 }, { 0, 2, 0, 0xFF08 }
};

static SoundPcmEntry pcm_b0[] = {
    { 0, 2, 0, 18 }, { 0, 2, 0, 19 }, { 0, 2, 0, 0xFF0E }
};

static SoundPcmEntry pcm_b1[] = {
    { 0, 2, 0, 0xFF17 }
};

static SoundPcmEntry pcm_b2[] = {
    { 0, 2, 0, 0xFF16 }
};

static SoundPcmEntry pcm_b3[] = {
    { 0, 2, 0, 21 }, { 0, 2, 0, 13 }, { 0, 2, 0, 0xFF18 }
};

static SoundPcmEntry pcm_b4[] = {
    { 0, 2, 0, 0xFF14 }
};

static SoundPcmEntry pcm_b5[] = {
    { 0, 2, 0, 23 }, { 0, 2, 0, 17 }, { 0, 2, 0, 0xFF0D }
};

static SoundPcmEntry pcm_b6[] = {
    { 0, 2, 0, 0xFF44 }
};

/* Indexed by the sound ID's high byte. Music banks (low byte 0xCD)
 * stream the whole file and have no per-effect table. */
SoundStreamBank g_aaa_stream_banks[] = {
    {    0, 0, NULL   }, { 0x90, 0, pcm_90 }, { 0x92, 0, pcm_92 },
    { 0x93, 0, pcm_93 }, { 0x94, 0, pcm_94 }, { 0x95, 0, pcm_95 },
    { 0x96, 0, pcm_96 }, { 0x97, 0, pcm_97 }, { 0x98, 0, pcm_98 },
    { 0x99, 0, pcm_99 }, { 0x9A, 0, pcm_9a }, { 0x9B, 0, pcm_9b },
    { 0x9C, 0, pcm_9c }, { 0x9D, 0, pcm_9d }, { 0x9E, 0, pcm_9e },
    { 0xA0, 0, pcm_a0 }, { 0xA1, 0, pcm_a1 }, { 0xA2, 0, pcm_a2 },
    { 0xA3, 0, pcm_a3 }, { 0xA4, 0, pcm_a4 }, { 0xA5, 0, pcm_a5 },
    { 0xA6, 0, pcm_a6 }, { 0xA7, 0, pcm_a7 }, { 0xA8, 0, pcm_a8 },
    { 0xA9, 0, pcm_a9 }, { 0xAA, 0, pcm_aa }, { 0xAB, 0, pcm_ab },
    { 0xAC, 0, pcm_ac }, { 0xAD, 0, pcm_ad }, { 0xAE, 0, pcm_ae },
    { 0xAF, 0, pcm_af }, { 0xB0, 0, pcm_b0 }, { 0xB1, 0, pcm_b1 },
    { 0xB2, 0, pcm_b2 }, { 0xB3, 0, pcm_b3 }, { 0xB4, 0, pcm_b4 },
    { 0xB5, 0, pcm_b5 }, { 0xB6, 0, pcm_b6 }, { 0x9F, 0, pcm_9f },
    { 0x91, 0, pcm_91 }, { 0x38, 0, NULL   }, { 0x76, 0, NULL   },
    { 0x49, 0, NULL   }, { 0x4A, 0, NULL   }, { 0xB7, 0, NULL   },
    { 0xB8, 0, NULL   }, { 0x63, 0, NULL   }, { 0x5C, 0, NULL   },
    { 0x7F, 0, NULL   }, { 0xD0, 0, NULL   }
};

/* Four effects buffers followed by the BGM buffer in SCSP RAM. */
#define PCM_BUFFER(n) ((Uint8 *)(0x25A67E80UL + (n) * 0x4040UL))
Uint8 *g_aaa_pcm_work_0 = PCM_BUFFER(0);
Uint8 *g_aaa_pcm_work_1 = PCM_BUFFER(1);
Uint8 *g_aaa_pcm_work_2 = PCM_BUFFER(2);
Uint8 *g_aaa_pcm_work_3 = PCM_BUFFER(3);
Uint8 *g_aaa_bgm_work = PCM_BUFFER(4);

SoundPcmParam g_aaa_pcm_params[5] = {
    { { 10, 0 } }, { { 11, 0 } }, { { 12, 0 } }, { { 13, 0 } }, { { 14, 15 } }
};

/* Bank commands cycled by the debug sound test. */
Uint16 g_aaa_debug_bank_commands[] = {
    0x0100, 0x0200, 0x0300, 0x0400, 0x0500, 0x0600, 0x0700, 0x0800,
    0x0900, 0x0F00, 0x1000, 0x1100, 0x1200, 0x1300, 0x1400, 0x1500,
    0x1600, 0x1700, 0x1800, 0x1900, 0x1A00, 0x1B00, 0x1C00, 0x1D00,
    0x1E00, 0x1F00, 0x2000, 0x2100, 0x2200, 0x2300, 0x2400, 0x2500,
    0x28CD, 0x29CD, 0x2ACD, 0x2BCD, 0x2CCD, 0x2DCD, 0x2ECD, 0x2FCD,
    0x30CD, 0x31CD
};
