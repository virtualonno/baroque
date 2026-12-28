#if !defined(AAA_ADX_PLAYER_H)
#define AAA_ADX_PLAYER_H

#include "baroque/adx.h"

typedef struct AdxPlayer {
    Sint8 used, state, mode, started;
    AdxStream *stream;
    void *work;
    AdxCdHandle *file;
    Sint32 file_id;
    Sint16 pan[2];
    Sint32 vsync_hz, position, byte_offset;
    AdxPlayerParams params;
    Sint16 rate, threshold, level, error;
    Sint32 last_samples;
    Sint16 stalled_frames, starved_frames;
    Sint8 enabled, loop, ended, pad_0x63;
} AdxPlayer;

extern AdxPlayer g_adx_players[8];

#endif
