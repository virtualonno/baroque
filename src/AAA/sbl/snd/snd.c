#include "saturn/snd_work.h"
#include "saturn/hw.h"
#include "cygnus/reent.h"

volatile Uint32 g_snd_lock __attribute__((section(".cbss"))) = 0;
Uint32 *g_snd_work __attribute__((section(".cbss"))) = 0;
volatile Uint8 *g_snd_command_base __attribute__((section(".cbss"))) = 0;
Uint32 *g_snd_area_map __attribute__((section(".cbss"))) = 0;
volatile Uint16 *g_snd_seq_status __attribute__((section(".cbss"))) = 0;
volatile Uint16 *g_snd_levels __attribute__((section(".cbss"))) = 0;
volatile Uint16 *g_snd_status_words __attribute__((section(".cbss"))) = 0;
volatile Uint16 *g_snd_pcm_status __attribute__((section(".cbss"))) = 0;
volatile Uint16 *g_snd_seq_pos __attribute__((section(".cbss"))) = 0;
volatile Uint8 *g_snd_command_ptr __attribute__((section(".cbss"))) = 0;
volatile Uint8 *g_aaa_scsp_output_mode __attribute__((section(".xbss"))) = 0;

#define COMMAND_SIZE 16
#define COMMAND_LAST (SND_CMD_BASE_MMIO + 7 * COMMAND_SIZE)
#define COMMAND_END  (SND_CMD_BASE_MMIO + 8 * COMMAND_SIZE)

#define SOUND_RAM SCSP_RAM_BASE
typedef volatile Uint16 SndMmioWord __attribute__((__may_alias__));
#define SND_LONG(offset) (*(volatile Uint32 *)(SOUND_RAM + (offset)))
#define SND_WORD(offset) (*(volatile Uint16 *)(SOUND_RAM + (offset)))
#define SND_STATUS(offset) ((volatile Uint16 *)(SND_CMD_BASE_MMIO + (offset)))

#define SMPC_RESERVE() do {              \
    while (SMPC_SF & 1) {                \
    }                                    \
    SMPC_SF = 1;                         \
} while (0)

#define SMPC_ISSUE(cmd) do {             \
    SMPC_COMREG = (cmd);                 \
    while (SMPC_SF & 1) {                \
    }                                    \
} while (0)

#define SND_SEND(cmd) do {               \
    SMPC_RESERVE();                      \
    SMPC_ISSUE(cmd);                     \
} while (0)

#define SND_OFF() do { SND_SEND(SMPC_CMD_SNDOFF); } while (0)
#define SND_ON()  do { SND_SEND(SMPC_CMD_SNDON); } while (0)

/* The 68000 consumes 16-byte command slots. Publish the command word
 * only after its arguments have been written. */
#define SND_REPLY    SCSP_HOST_REPLY
#define SND_ARG(n)   SND_CMD_PTR_MMIO[(n) + 2]
#define SND_COMMAND (*(SndMmioWord *)SND_CMD_PTR_MMIO)
#define SND_RESULT(result) do { SND_LOCK = 0; return (result); } while (0)
#define SND_RESERVE() if (!SND_FindCommand()) { SND_RESULT(SND_BUSY); }
#define SND_BEGIN()           \
    if (SND_LOCK) {           \
        return SND_BUSY;      \
    }                         \
    SND_LOCK = 1;             \
    SND_RESERVE()

Uint8 SND_StartPcmEx(const SndPcmStart *start, const SndPcmParams *params);
Uint8 SND_ChangePcmEx(const SndPcmParams *params);
void SND_ClearMemory(void *dst, Uint32 bytes);
void SND_FindArea(Uint8 **destination, Uint32 **size, Uint16 type, Uint16 bank);
Uint16 SND_EncodePan(Sint8 pan);
void SND_CopyMemory(void *dst, const void *src, Uint32 bytes);

void SND_WaitCommand(void)
{
    if (SCSP_CMD_FLAG & 0x80) {
        SCSP_CMD_REQUEST = 0x80;
    } else {
        while (*(SndMmioWord *)SND_CMD_PTR_MMIO) {
        }
    }
}

void SND_Initial(const SndInit *init)
{
    SND_OFF();
    SCSP_MASTER_CTRL = 0x200;
    SND_ClearMemory(SCSP_RAM_PTR, 0xB000);
    SND_CopyMemory(SCSP_RAM_PTR, init->driver, init->driver_size);

    /* Work and command areas are offsets supplied by the loaded driver. */
    SND_WORK = (Uint32 *)(SOUND_RAM + SND_LONG(0x400));
    SND_CMD_BASE_MMIO = (volatile Uint8 *)(SOUND_RAM + SND_LONG(0x404));
    SND_DRIVER_DATA = (volatile Uint8 *)(SOUND_RAM + (((Uint32)SND_WORD(0x412) << 16) | SND_WORD(0x414)));
    SND_CMD_PTR_MMIO = SND_CMD_BASE_MMIO;
    SND_AREA_MAP = (Uint32 *)(SOUND_RAM + SND_LONG(0x408));
    SND_SEQ_STATUS = SND_STATUS(0x80);
    SND_PCM_STATUS = SND_STATUS(0xA0);
    SND_SEQ_POS = SND_STATUS(0xB0);
    SND_LEVELS = SND_STATUS(0x90);
    SND_STATUS_WORDS = SND_STATUS(0x94);
    SND_CopyMemory((void *)(SOUND_RAM + SND_WORK[2]), init->map,
                   (init->map_words * 2) + (4 - ((init->map_words * 2) % 4)));
    SND_ON();
    SND_LOCK = 0;
}

void SND_LoadArea(const void *src, Uint32 bytes, Uint16 type, Uint16 bank)
{
    Uint8 *destination;
    Uint32 *size;

    SND_FindArea(&destination, &size, type, bank);
    SND_CopyMemory(destination, src, bytes);
    *size |= 0x80000000UL;
}

Uint8 SND_ChangeMap(Uint8 map)
{
    SND_BEGIN();
    SND_ARG(0) = map;
    SND_COMMAND = 0x0800;
    SND_WaitCommand();
    SND_RESERVE();
    SND_ARG(0) = map;
    SND_COMMAND = 0x0800;
    SND_WaitCommand();
    SND_RESULT(SND_OK);
}

Uint8 SND_SetMasterVolume(Uint8 volume)
{
    SND_BEGIN();
    SND_ARG(0) = volume;
    SND_COMMAND = 0x8200;
    SND_RESULT(SND_OK);
}

Uint8 SND_SetEffect(Uint8 effect)
{
    SND_BEGIN();
    SND_ARG(0) = effect;
    SND_COMMAND = 0x8300;
    SND_RESULT(SND_OK);
}

Uint8 SND_SetMixer(Uint8 bank, Uint8 mixer)
{
    SND_BEGIN();
    SND_ARG(0) = bank;
    SND_ARG(1) = mixer;
    SND_COMMAND = 0x8700;
    SND_RESULT(SND_OK);
}

Uint8 SND_SetMixChannel(Uint8 channel, Uint8 level, Sint8 pan)
{
    SND_BEGIN();
    SND_ARG(0) = channel;
    SND_ARG(1) = SND_EncodePan(pan) | (level << 5);
    SND_COMMAND = 0x8800;
    SND_RESULT(SND_OK);
}

Uint8 SND_ReadSoundWord(Uint16 *value, Uint8 index)
{
    SND_BEGIN();
    SND_REPLY = 0;
    SND_ARG(0) = index;
    SND_COMMAND = 0x8900;
    while ((*value = SND_REPLY) == 0) {
    }
    SND_RESULT(SND_OK);
}

Uint8 SND_StopAllSequences(void)
{
    SND_BEGIN();
    SND_ARG(0) = 0;
    SND_ARG(1) = 0;
    SND_ARG(2) = 0;
    SND_ARG(3) = 1;
    SND_ARG(4) = 0;
    SND_COMMAND = 0x1000;
    SND_RESULT(SND_OK);
}

Uint8 SND_StopAllPcm(void)
{
    SND_BEGIN();
    SND_ARG(0) = 1;
    SND_ARG(1) = 0;
    SND_ARG(2) = 0;
    SND_ARG(3) = 0;
    SND_ARG(4) = 0;
    SND_COMMAND = 0x1000;
    SND_RESULT(SND_OK);
}

Uint8 SND_StartSequence(Uint8 sequence, Uint8 bank, Uint8 song, Uint8 priority)
{
    SND_BEGIN();
    SND_ARG(0) = sequence;
    SND_ARG(1) = bank;
    SND_ARG(2) = song;
    SND_ARG(3) = priority;
    SND_COMMAND = 0x0100;
    SND_RESULT(SND_OK);
}

Uint8 SND_StopSequence(Uint8 sequence)
{
    SND_BEGIN();
    SND_ARG(0) = sequence;
    SND_COMMAND = 0x0200;
    SND_RESULT(SND_OK);
}

Uint8 SND_PauseSequence(Uint8 sequence)
{
    SND_BEGIN();
    SND_ARG(0) = sequence;
    SND_COMMAND = 0x0300;
    SND_RESULT(SND_OK);
}

Uint8 SND_ResumeSequence(Uint8 sequence)
{
    SND_BEGIN();
    SND_ARG(0) = sequence;
    SND_COMMAND = 0x0400;
    SND_RESULT(SND_OK);
}

Uint8 SND_SetSequenceVolume(Uint8 sequence, Uint8 volume, Uint8 fade)
{
    SND_BEGIN();
    SND_ARG(0) = sequence;
    SND_ARG(1) = volume;
    SND_ARG(2) = fade;
    SND_COMMAND = 0x0500;
    SND_RESULT(SND_OK);
}

Uint8 SND_SetTempo(Uint8 sequence, Sint16 tempo)
{
    SND_BEGIN();
    SND_ARG(0) = sequence;
    SND_ARG(2) = tempo >> 8;
    SND_ARG(3) = tempo;
    SND_COMMAND = 0x0700;
    SND_RESULT(SND_OK);
}

Uint8 SND_SetChannel(Uint8 port, Uint8 sequence, Uint8 channel, Uint8 control, Uint8 value, Uint8 time)
{
    SND_BEGIN();
    SND_ARG(0) = (sequence << 3) | channel;
    SND_ARG(1) = (port << 5) | control;
    SND_ARG(2) = value;
    SND_ARG(3) = time;
    SND_COMMAND = 0x0900;
    SND_RESULT(SND_OK);
}

Uint8 SND_SetSequencePan(Uint8 sequence, Uint8 mode, Uint8 pan)
{
    SND_BEGIN();
    SND_ARG(0) = sequence;
    SND_ARG(1) = mode | pan;
    SND_COMMAND = 0x0E00;
    SND_RESULT(SND_OK);
}

Uint8 SND_StartPcm(const SndPcmStart *start, SndPcmParams *params)
{
    params->flags = 0;
    return SND_StartPcmEx(start, params);
}

Uint8 SND_StartPcmEx(const SndPcmStart *start, const SndPcmParams *params)
{
    SND_BEGIN();
    SND_ARG(0) = start->mode | params->channel;
    SND_ARG(1) = (params->level << 5) | SND_EncodePan(params->pan);
    SND_ARG(2) = start->address >> 8;
    SND_ARG(3) = start->address;
    SND_ARG(4) = start->size >> 8;
    SND_ARG(5) = start->size;
    SND_ARG(6) = params->pitch >> 8;
    SND_ARG(7) = params->pitch;
    SND_ARG(8) = (params->effect_input << 3) | params->effect_level;
    SND_ARG(9) = (params->lfo_rate << 3) | params->lfo_depth;
    SND_ARG(10) = params->flags;
    SND_ARG(11) = 0;
    SND_COMMAND = 0x8500;
    SND_RESULT(SND_OK);
}

Uint8 SND_StopPcm(Uint8 channel)
{
    SND_BEGIN();
    SND_ARG(0) = channel;
    SND_COMMAND = 0x8600;
    SND_RESULT(SND_OK);
}

Uint8 SND_ChangePcm(SndPcmParams *params)
{
    params->flags = 0;
    return SND_ChangePcmEx(params);
}

Uint8 SND_ChangePcmEx(const SndPcmParams *params)
{
    SND_BEGIN();
    SND_ARG(0) = params->channel;
    SND_ARG(1) = (params->level << 5) | SND_EncodePan(params->pan);
    SND_ARG(2) = params->pitch >> 8;
    SND_ARG(3) = params->pitch;
    SND_ARG(4) = (params->effect_input << 3) | params->effect_level;
    SND_ARG(5) = (params->lfo_rate << 3) | params->lfo_depth;
    SND_ARG(6) = params->flags;
    SND_COMMAND = 0x8A00;
    SND_RESULT(SND_OK);
}

Uint8 SND_PausePcm(const SndPcmParams *params)
{
    SND_BEGIN();
    SND_ARG(0) = params->channel;
    SND_COMMAND = 0x8B00;
    SND_RESULT(SND_OK);
}

Uint8 SND_ResumePcm(const SndPcmParams *params)
{
    SND_BEGIN();
    SND_ARG(0) = params->channel;
    SND_COMMAND = 0x8C00;
    SND_RESULT(SND_OK);
}

Uint8 SND_MidiOn(void)
{
    SND_BEGIN();
    SND_COMMAND = 0x0A00;
    SND_RESULT(SND_OK);
}

Uint8 SND_MidiOff(void)
{
    SND_BEGIN();
    SND_COMMAND = 0x0B00;
    SND_RESULT(SND_OK);
}

Uint8 SND_SetCdLevel(Uint8 left, Uint8 right)
{
    SND_BEGIN();
    SND_ARG(0) = (left * 2) << 4;
    SND_ARG(1) = (right * 2) << 4;
    SND_COMMAND = 0x8000;
    SND_RESULT(SND_OK);
}

Uint8 SND_SetCdPan(Sint8 left, Sint8 right)
{
    SND_BEGIN();
    SND_ARG(0) = SND_EncodePan(left);
    SND_ARG(1) = SND_EncodePan(right);
    SND_COMMAND = 0x8100;
    SND_RESULT(SND_OK);
}

void SND_GetSeqStatus(SndSeqStatus *status, Uint8 sequence)
{
    status->state = SND_SEQ_STATUS[sequence] & 0xFF00;
    status->volume = SND_SEQ_STATUS[sequence];
}

void SND_GetSeqPosition(Uint16 *position, Uint8 sequence)
{
    *position = SND_SEQ_POS[sequence];
}

void SND_GetPcmStatus(SndPcmStatus *status, Uint8 channel)
{
    status->state = SND_PCM_STATUS[channel] >> 8;
    status->position = SND_PCM_STATUS[channel];
}

void SND_GetLevels(Uint16 *left, Uint16 *right)
{
    *left = SND_LEVELS[0];
    *right = SND_LEVELS[1];
}

void SND_GetStatusWords(SndDriverStatus *status)
{
    status->status_words[0] = SND_STATUS_WORDS[0];
    status->status_words[1] = SND_STATUS_WORDS[1];
    status->status_words[2] = SND_STATUS_WORDS[2];
    status->status_words[3] = SND_STATUS_WORDS[3];
    status->status_words[4] = SND_STATUS_WORDS[4];
    status->status_words[5] = SND_STATUS_WORDS[5];
}

Uint8 SND_SetOutput(Uint8 mode, Uint8 level)
{
    SND_BEGIN();
    SND_ARG(0) = mode;
    SND_ARG(1) = level;
    SND_COMMAND = 0x1200;
    SND_RESULT(SND_OK);
}

Uint8 SND_SetSoundControl(Uint8 mode, Uint8 source, Uint8 level)
{
    SND_BEGIN();
    SND_ARG(0) = mode;
    SND_ARG(1) = source;
    SND_ARG(2) = level;
    SND_COMMAND = 0x1100;
    SND_RESULT(SND_OK);
}

Uint8 SND_ResetSound(void)
{
    SND_BEGIN();
    SND_COMMAND = 0x1300;
    SND_RESULT(SND_OK);
}

/* Unlike the individual stop calls, this writes the current slot directly. */
Uint8 SND_StopChannels(Uint8 pcm, Uint8 effect, Uint8 mixer, Uint8 sequence, Uint8 port)
{
    SND_ARG(0) = pcm;
    SND_ARG(1) = effect;
    SND_ARG(2) = mixer;
    SND_ARG(3) = sequence;
    SND_ARG(4) = port;
    SND_COMMAND = 0x1000;
    SND_RESULT(SND_OK);
}

Uint8 SND_SetPort(Uint8 port, Uint8 value)
{
    SND_BEGIN();
    SND_ARG(0) = port;
    SND_ARG(1) = value;
    SND_COMMAND = 0x1400;
    SND_RESULT(SND_OK);
}

Uint8 SND_SetPortLevel(Uint8 port, Uint8 level)
{
    SND_BEGIN();
    SND_ARG(0) = port;
    /* The driver expects a word even though this interface takes a byte. */
    SND_ARG(2) = level >> 8;
    SND_ARG(3) = level;
    SND_COMMAND = 0x1500;
    SND_RESULT(SND_OK);
}

void SND_ClearMemory(void *dst, Uint32 bytes)
{
    memset(dst, 0, bytes);
}

/* The top byte encodes the area class and bank. A map terminates at FF. */
void SND_FindArea(Uint8 **destination, Uint32 **size, Uint16 type, Uint16 bank)
{
    Sint32 i = 0;
    Uint32 entry = SND_AREA_MAP[0];

    for (i = 1; (entry & 0xFF000000UL) != 0xFF000000UL; i++) {
        if (((entry & 0x70000000UL) >> 28) == type &&
            ((entry & 0x0F000000UL) >> 24) == bank) {
            *destination = (Uint8 *)((entry & 0xFFFFFUL) + SOUND_RAM);
            *size = &SND_AREA_MAP[(i - 1) * 2] + 1;
            break;
        }
        entry = SND_AREA_MAP[i * 2];
    }
}

Uint16 SND_EncodePan(Sint8 pan)
{
    return pan >= 0 ? (Uint16)pan : (Uint16)(~pan + 17);
}

void SND_CopyMemory(void *dst, const void *src, Uint32 bytes)
{
    memcpy(dst, src, bytes);
}

/* Search only forward while a command is pending. Once it is consumed
 * the driver can accept commands starting from slot zero again. */
Uint8 SND_FindCommand(void)
{
    if (*SND_CMD_PTR_MMIO) {
        if (SND_CMD_PTR_MMIO >= COMMAND_LAST) {
            return FALSE;
        } else {
            SND_CMD_PTR_MMIO += COMMAND_SIZE;
            while (SND_CMD_PTR_MMIO < COMMAND_END) {
                if (*SND_CMD_PTR_MMIO) {
                    SND_CMD_PTR_MMIO += COMMAND_SIZE;
                } else {
                    return TRUE;
                }
            }
            SND_CMD_PTR_MMIO = COMMAND_LAST;
            return FALSE;
        }
    } else {
        SND_CMD_PTR_MMIO = SND_CMD_BASE_MMIO;
        while (SND_CMD_PTR_MMIO < COMMAND_END) {
            if (*SND_CMD_PTR_MMIO) {
                SND_CMD_PTR_MMIO += COMMAND_SIZE;
            } else {
                return TRUE;
            }
        }
        SND_CMD_PTR_MMIO = COMMAND_LAST;
        return FALSE;
    }
}
