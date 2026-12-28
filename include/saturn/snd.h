#if !defined(SATURN_SND_H)
#define SATURN_SND_H

#include "saturn/types.h"

#define SND_OK   0
#define SND_BUSY 1

typedef struct SndPcmStart {
    Uint8 mode;
    Uint16 address;
    Uint16 size;
} SndPcmStart;

typedef struct SndPcmParams {
    Uint8 channel;
    Uint8 level;
    Sint8 pan;
    Uint16 pitch;
    Uint8 effect_input;
    Uint8 effect_level;
    Uint8 lfo_rate;
    Uint8 lfo_depth;
    Uint8 flags;
} SndPcmParams;

typedef struct SndSeqStatus {
    Uint16 state;
    Uint8 volume;
} SndSeqStatus;

typedef struct SndPcmStatus {
    Uint8 state;
    Uint8 position;
} SndPcmStatus;

typedef struct SndDriverStatus {
    Uint16 status_words[6];
} SndDriverStatus;

typedef struct SndInit {
    const void *driver;
    Uint16 driver_size;
    const Uint8 *map;
    Uint16 map_words;
} SndInit;

void SND_Initial(const SndInit *init);

void SND_WaitCommand(void);
void SND_GetSeqStatus(SndSeqStatus *status, Uint8 sequence);
void SND_GetSeqPosition(Uint16 *position, Uint8 sequence);
void SND_GetPcmStatus(SndPcmStatus *status, Uint8 channel);
void SND_GetLevels(Uint16 *left, Uint16 *right);
void SND_GetStatusWords(SndDriverStatus *status);
void SND_ClearMemory(void *dst, Uint32 bytes);
Uint16 SND_EncodePan(Sint8 pan);
void SND_CopyMemory(void *dst, const void *src, Uint32 bytes);
Uint8 SND_FindCommand(void);
void SND_FindArea(Uint8 **destination, Uint32 **size, Uint16 type, Uint16 bank);
void SND_LoadArea(const void *src, Uint32 bytes, Uint16 type, Uint16 bank);

Uint8 SND_ChangeMap(Uint8 map);
Uint8 SND_SetMasterVolume(Uint8 volume);
Uint8 SND_SetEffect(Uint8 effect);
Uint8 SND_SetMixer(Uint8 bank, Uint8 mixer);
Uint8 SND_SetMixChannel(Uint8 channel, Uint8 level, Sint8 pan);
Uint8 SND_ReadSoundWord(Uint16 *value, Uint8 index);
Uint8 SND_StopAllSequences(void);
Uint8 SND_StopAllPcm(void);
Uint8 SND_StartSequence(Uint8 sequence, Uint8 bank, Uint8 song, Uint8 priority);
Uint8 SND_StopSequence(Uint8 sequence);
Uint8 SND_PauseSequence(Uint8 sequence);
Uint8 SND_ResumeSequence(Uint8 sequence);
Uint8 SND_SetSequenceVolume(Uint8 sequence, Uint8 volume, Uint8 fade);
Uint8 SND_SetTempo(Uint8 sequence, Sint16 tempo);
Uint8 SND_SetChannel(Uint8 port, Uint8 sequence, Uint8 channel, Uint8 control, Uint8 value, Uint8 time);
Uint8 SND_SetSequencePan(Uint8 sequence, Uint8 mode, Uint8 pan);
Uint8 SND_StartPcm(const SndPcmStart *start, SndPcmParams *params);
Uint8 SND_StartPcmEx(const SndPcmStart *start, const SndPcmParams *params);
Uint8 SND_StopPcm(Uint8 channel);
Uint8 SND_ChangePcm(SndPcmParams *params);
Uint8 SND_ChangePcmEx(const SndPcmParams *params);
Uint8 SND_PausePcm(const SndPcmParams *params);
Uint8 SND_ResumePcm(const SndPcmParams *params);
Uint8 SND_MidiOn(void);
Uint8 SND_MidiOff(void);
Uint8 SND_SetCdLevel(Uint8 left, Uint8 right);
Uint8 SND_SetCdPan(Sint8 left, Sint8 right);
Uint8 SND_SetOutput(Uint8 mode, Uint8 level);
Uint8 SND_SetSoundControl(Uint8 mode, Uint8 source, Uint8 level);
Uint8 SND_ResetSound(void);
Uint8 SND_StopChannels(Uint8 pcm, Uint8 effect, Uint8 mixer, Uint8 sequence, Uint8 port);
Uint8 SND_SetPort(Uint8 port, Uint8 value);
Uint8 SND_SetPortLevel(Uint8 port, Uint8 level);

#endif
