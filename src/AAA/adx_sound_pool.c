#include "baroque/adx.h"
#include "saturn/sh2.h"

AdxSnd g_adx_sound_pool[8] __attribute__((section(".xbss"))) = { 0 };

/* Bit length of the frequency divisor, used to select the SCSP octave. */
#define REPEAT_4(x) x, x, x, x
#define REPEAT_16(x) REPEAT_4(x), REPEAT_4(x), REPEAT_4(x), REPEAT_4(x)
#define REPEAT_64(x) REPEAT_16(x), REPEAT_16(x), REPEAT_16(x), REPEAT_16(x)

const Sint8 g_adx_pitch_octaves[256] = {
    0, 1, 2, 2, REPEAT_4(3), REPEAT_4(4), REPEAT_4(4),
    REPEAT_16(5), REPEAT_16(6), REPEAT_16(6),
    REPEAT_64(7), REPEAT_64(8), REPEAT_64(8)
};


Uint16 adxsnd_pitch(Sint32 sfreq)
{
    Sint32 octave = g_adx_pitch_octaves[44100 / (sfreq + 1)];
    Sint32 base = 44100 >> octave;
    Sint32 fine = (sfreq - base) * 1024 / base;

    return ((-octave & 15) << 11) | (fine & 1023);
}

Sint32 adxsnd_command_ready(void)
{
    if (g_adx_command_mode == 0) {
        if (*g_adx_command_status != 0x80)
            return 1;
        if (*g_adx_command_request == 0x80)
            return 0;
        return 1;
    } else if (g_adx_command_mode == 1) {
        if (*g_adx_command_request == 0x80)
            return 0;
        return 1;
    }
    return 1;
}

void adxsnd_request_command(void)
{
    if (g_adx_command_mode == 0) {
        if (*g_adx_command_status == 0x80)
            *g_adx_command_request = 0x80;
    } else if (g_adx_command_mode == 1) {
        *g_adx_command_request = 0x80;
    }
}

void adxsnd_set_command_mode(Sint32 mode)
{
    g_adx_command_mode = mode;
}

AdxSnd *adxsnd_alloc(void)
{
    Sint32 i;

    for (i = 0; i < 8; i++) {
        if (!g_adx_sound_pool[i].used) {
            break;
        }
    }
    if (i == 8) {
        return NULL;
    }
    g_adx_sound_pool[i].used = 1;
    return &g_adx_sound_pool[i];
}

void adxsnd_release(AdxSnd *snd)
{
    if (snd != NULL) {
        snd->used = 0;
        memset(snd, 0, sizeof(*snd));
    }
}
