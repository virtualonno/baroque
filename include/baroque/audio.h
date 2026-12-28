#if !defined(BAROQUE_AUDIO_H)
#define BAROQUE_AUDIO_H

#include "saturn/types.h"
#include "saturn/per.h"
#include "saturn/gfs.h"
#include "baroque/sys.h"
#include "baroque/brq_player.h"

/*
 * Resident Sting spatial audio, sound table, and Sega PCM/SCSP sound driver
 * interface.
 */

/* Commands sent to the resident sound-bank and stream controller. */
enum {
    BRQ_SFX_NONE = 0x0000,
    BRQ_SFX_MENU_CONFIRM = 0xAA05,
    BRQ_SFX_MENU_CANCEL = 0xAA06,
    BRQ_SFX_MENU_CURSOR = 0xAA09
};

enum {
    AAA_SOUND_CMD_INIT = 1U,
    AAA_SOUND_CMD_QUEUE_BANK = 2U,
    AAA_SOUND_CMD_STOP_ALL = 3U,
    AAA_SOUND_CMD_OPEN_BANK = 4U,
    AAA_SOUND_CMD_COMMIT_STREAMS = 5U,
    AAA_SOUND_CMD_SYNC_BANKS = 0x00FFU,
    AAA_SOUND_CMD_STOP_SOUND = 0x0100U,
    AAA_SOUND_CMD_RELOAD_DRIVER = 0x8001U,
    AAA_DEBUG_PAN_DOWN = 1,
    AAA_DEBUG_PAN_UP = 2
};

/* Spatial entity/listener transform header referenced by Sting audio (at g_aaa_sound_work) */
typedef struct SoundEntity {
    unsigned char pad_0x00[16]; /* +0x00 Unaccessed by spatial audio helpers */
    Fixed32 x;          /* +0x10 World X position (16.16 fixed-point) */
    Fixed32 y;          /* +0x14 World Y position */
    Fixed32 z;          /* +0x18 World Z position */
    unsigned char pad_0x1c[20]; /* +0x1C Unaccessed */
    Fixed32 yaw;        /* +0x30 Listener heading angle (high 16 bits = 0..255) */
} SoundEntity;

/* Sound bank transfer table entry (8 bytes, pointed to by g_aaa_bank_load_lists[0..1]) */
typedef struct SoundBankLoadEntry {
    Uint16 file_id;  /* +0x00 GFS file ID */
    Uint16 data_id;  /* +0x02 Sound RAM data type */
    Uint16 bank_no;  /* +0x04 Sound RAM bank number */
    Uint16 end_flag; /* +0x06 0x00FF terminates list */
} SoundBankLoadEntry;

/* Per-SFX PCM playback descriptor (8 bytes) */
typedef struct SoundPcmEntry {
    Uint16 priority; /* +0x00 Priority value */
    Uint16 channel;  /* +0x02 Target PCM channel (0..3) */
    Uint16 mode;     /* +0x04 Channel mode flags */
    Uint16 frames;   /* +0x06 Duration / frame count (- 1) */
} SoundPcmEntry;

/* Streamed PCM bank descriptor entry (8 bytes, table at g_aaa_stream_banks) */
typedef struct SoundStreamBank {
    Uint16              file_id; /* +0x00 GFS file ID */
    Uint16              flags;   /* +0x02 Channel/stream flags */
    const SoundPcmEntry *entries; /* +0x04 Pointer to SoundPcmEntry array */
} SoundStreamBank;

/* Active audio channel record (28 bytes; 0..3 PCM SFX, 4..6 seq SFX, 7..8 ambient seq) */
typedef struct SoundChannelState {
    Uint16             sound_id;  /* +0x00 Active sound ID */
    const SoundEntity *entity;    /* +0x04 Attached 3D emitter entity (or NULL) */
    Uint16             flags;     /* +0x08 Playback flags (0x01=stop, 0x20=init, 0x80=pending) */
    Fixed32            x;         /* +0x0C Emitter world X */
    Fixed32            z;         /* +0x10 Emitter world Z */
    Uint16             pan;       /* +0x14 Seq pan (0..127, low byte at +0x15) */
    Uint16             volume;    /* +0x16 Seq volume (0..127, low byte at +0x17) */
    Uint16             frames;    /* +0x18 Remaining frames (255 = looping) */
} SoundChannelState;

/* Sequence SFX descriptor table entry (4 bytes, at g_aaa_sequence_sfx[]) */
typedef struct SoundSeqEntry {
    Uint8 channel;  /* +0x00 Sequence slot (0..4, maps to channel + 4) */
    Uint8 bank;     /* +0x01 Sound bank number */
    Uint8 song;     /* +0x02 Sequence number */
    Uint8 priority; /* +0x03 Priority level */
} SoundSeqEntry;

/* Room ambient emitter bounding-box descriptor (14 bytes, at g_aaa_ambient_descriptors[]) */
typedef struct SoundAmbientDesc {
    Sint16 x0;        /* +0x00 Box min X offset */
    Sint16 z0;        /* +0x02 Box min Z offset */
    Sint16 x1;        /* +0x04 Box max X offset */
    Sint16 z1;        /* +0x06 Box max Z offset */
    Uint16 sound_id;  /* +0x08 Ambient sound ID */
    Uint16 atten_div; /* +0x0A Distance attenuation divisor */
    Uint16 cond_flag; /* +0x0C Conditional event flag */
} SoundAmbientDesc;

/* PCM channel initialization parameter (8 bytes, at g_aaa_pcm_params[0..4]) */
typedef struct SoundPcmParam {
    Uint32 data[2];
} SoundPcmParam;

/* Resident Sting audio & GFS/PCM globals */
extern const SoundBankLoadEntry *g_aaa_bank_load_lists[2];
extern SoundStreamBank           g_aaa_stream_banks[];
extern Uint8                    *g_aaa_pcm_work_0;
extern Uint8                    *g_aaa_pcm_work_1;
extern Uint8                    *g_aaa_pcm_work_2;
extern Uint8                    *g_aaa_pcm_work_3;
extern Uint8                    *g_aaa_bgm_work;
extern SoundPcmParam             g_aaa_pcm_params[5];
extern Uint16                    g_aaa_debug_bank_commands[];
extern SoundSeqEntry             g_aaa_sequence_sfx[];
extern Uint8                     g_aaa_sequence_durations[];
extern Uint16                    g_aaa_ambient_group;     /* Active ambient room group */
extern Uint16                    g_aaa_ambient_ids[2];     /* Active ambient sound IDs (2 slots) */
extern Uint8                   (*g_aaa_ambient_room_maps[])[32];   /* Stage room maps */
extern Uint8                     g_aaa_ambient_emitters[][2]; /* Group -> two emitter IDs */
extern SoundAmbientDesc          g_aaa_ambient_descriptors[];   /* Ambient emitter descriptors */
extern Uint16                  (*g_aaa_stage_pcm_banks[])[4]; /* Stage PCM bank load lists */
extern Sint16                    g_aaa_sound_angle_slopes[32];
extern Uint32                    g_aaa_sequence_volume_curve[8];  /* 8-step attenuation table */
extern Uint32                    g_aaa_pcm_volume_curve[8];  /* 8-step PCM attenuation table */
extern Uint32                    g_aaa_music_volume_curve[8];  /* 8-step BGM attenuation table */

struct AdxPlayer;
extern struct AdxPlayer         *g_aaa_pcm_handles[5];     /* Active PCM handles (0..3 SFX, 4 BGM) */
extern Uint8                     g_aaa_pcm_ring_0[];   /* PCM ring buffer 0 (0x1028 B) */
extern Uint8                     g_aaa_pcm_ring_1[];   /* PCM ring buffer 1 (0x1028 B) */
extern Uint8                     g_aaa_pcm_ring_2[];   /* PCM ring buffer 2 (0x1028 B) */
extern Uint8                     g_aaa_pcm_ring_3[];   /* PCM ring buffer 3 (0x1028 B) */
extern Uint8                     g_aaa_bgm_ring[];   /* PCM ring buffer 4 (0x1028 B) */

extern Uint16                    g_aaa_pending_pcm_ids[4];  /* Pending SFX sub-ID per channel */
extern Uint16                    g_aaa_pending_bgm_file;     /* Pending BGM file ID */
extern Uint16                    g_aaa_channel_priorities[8];  /* Active priority per channel */
extern Uint16                    g_aaa_channel_status[4];  /* Channel status bitmasks */
extern Uint16                    g_aaa_bgm_status;     /* Channel 4 (BGM) status bitmask */
extern Uint16                    g_aaa_channel_reservations[8];  /* Reserved channel array */
extern Uint16                    g_aaa_channel_bank_slots[8];  /* Bank slot index per channel */
extern Uint16                    g_aaa_open_bank_ids[8];  /* Open bank full ID per slot */
extern Uint16                    g_aaa_requested_bank_ids[6];  /* Requested bank IDs for stage load */
extern Uint16                    g_aaa_bgm_fade;           /* BGM fade countdown timer/flags */
extern Uint16                    g_aaa_queued_bgm;     /* Queued next BGM sound ID */
extern Uint16                    g_aaa_sequence_cursor;     /* Round-robin seq channel cursor (0..5) */
extern BrqPlayerWork            *g_aaa_sound_map_work;     /* Secondary sound work pointer */
extern void                     *g_aaa_sound_aux_work;     /* Tertiary sound work pointer (overlay state) */
extern Uint8                     g_aaa_mono_bgm;     /* Mono/stereo BGM mode flag (1 = mono) */

extern const SoundPcmEntry      *g_aaa_bank_pcm_entries[6];  /* Bank PCM entry table per slot */
extern Uint8                     g_aaa_bgm_enabled;     /* BGM stream enable flag */
extern Uint8                     g_aaa_sequence_volume;     /* Sequence SFX master volume (0..100) */
extern Uint8                     g_aaa_directory_entries[];   /* GFS directory entry table */
extern Uint8                     g_aaa_bgm_volume;     /* BGM master volume (0..100) */
extern GfsHandle                *g_aaa_bank_files[6];      /* Open bank GFS handles (0..5) */
extern GfsDirectory              g_aaa_root_directory;     /* GFS root directory header */
extern const SoundBankLoadEntry *g_aaa_bank_load_cursor;     /* Bank load table cursor */
extern GfsWork                   g_aaa_gfs_work;     /* GFS system work area */
extern Uint16                    g_aaa_bank_id_prefixes[6];  /* Open bank high-byte ID per slot */
extern Uint8                     g_aaa_pcm_volume;     /* PCM SFX master volume (0..100) */
extern Sint16                    g_aaa_heartbeat_timer;     /* Heartbeat SFX frame timer */
extern Uint16                    g_aaa_bank_file_ids[6];  /* Open bank file ID per slot */
extern SoundChannelState         g_aaa_sound_channels[9];  /* Spatial audio channel states (9 x 28 B) */

extern volatile Uint8            g_per_system_valid;     /* SMPC status ready flag */
extern PerSystemInfo             g_per_system;     /* SMPC system status block */
extern volatile Uint8           *g_aaa_scsp_output_mode;     /* SCSP stereo/mono config register pointer */

/* External SBL / PCM / Math routines called from Sting audio units */
extern void              adx_player_init(void);
extern void              adx_player_finish(void);
extern struct AdxPlayer *adx_player_create(Uint8 *work, Sint32 sound_id, Sint32 channels, SoundPcmParam *prm);
extern void              adx_player_set_buffer(struct AdxPlayer *p, Uint8 *buf, Sint32 size, Sint32 sectors);
extern GfsHandle        *adx_player_open_file(Sint32 file_id);
extern void              adx_player_start_bank_entry(struct AdxPlayer *p, GfsHandle *gfs, Sint32 sub_id);
extern void              adx_player_play_file(struct AdxPlayer *p, Sint32 file_id);
extern void              adx_player_stop(struct AdxPlayer *p);
extern Sint32            adx_player_status(struct AdxPlayer *p);
extern void              adx_player_set_pan(struct AdxPlayer *p, Sint32 ch, Sint32 pan);
extern void              adx_player_set_level(struct AdxPlayer *p, Sint32 level);
extern void              adx_player_set_mode(struct AdxPlayer *p, Sint32 mode);
extern void              adx_player_update_all(void);
extern void              adx_player_set_enabled(struct AdxPlayer *p, Uint8 val);
extern void              adx_player_destroy(struct AdxPlayer *p);
extern void              adx_player_set_levels(struct AdxPlayer *p, Sint32 a, Sint32 b);
extern Sint8      g_aaa_debug_pan;
extern Uint16     g_aaa_debug_audio_state;
extern Uint16     g_aaa_debug_bank_delays[5];
extern Uint16     g_aaa_debug_bank_state[6];
extern Uint16     g_aaa_debug_sequence_state;
extern Uint8      g_aaa_effects_volume;
extern void       aaa_audio_tick_sequences(void);
extern void       PER_WaitNextFrame(void);

/* Resident Sting audio/SFX engine routines */
extern void   aaa_audio_update_pcm_channels(void);
extern void   aaa_audio_update_pcm_3d(Uint16 ch, Fixed32 x, Fixed32 z);
extern void   aaa_audio_tick_heartbeat(Uint16 mode);
extern void   aaa_audio_clear_channel(Uint16 ch);
extern void   aaa_audio_update_seq_3d(Uint16 seq_ch, Fixed32 x, Fixed32 z, Uint16 div);
extern void   aaa_audio_update_ambient(Uint16 stage_id);
extern void   aaa_audio_update_bgm_fade(void);
extern void   aaa_audio_load_stage_banks(Uint16 stage_id);
extern void   aaa_audio_reset_all(void);
extern void   aaa_audio_vblank_irq(void);
extern void   aaa_audio_enter_stage(Uint16 stage_id);

/* Resident sound table & PCM bank manager routines */
extern Uint32 aaa_calc_sound_angle(Fixed32 x, Fixed32 z);
extern Uint32 aaa_calc_sound_rel_angle(Fixed32 x, Fixed32 z);
extern Uint32 aaa_calc_sound_distance(Fixed32 x, Fixed32 z);
extern Uint32 aaa_get_sound_room_flag(const SoundEntity *entity);
extern void   aaa_set_sound_work_aux1(BrqPlayerWork *work);
extern void   aaa_set_sound_work_aux2(void *work);
extern void   aaa_sound_stop_all_streams(void);
extern void   aaa_sound_close_all_banks(void);
extern void   aaa_sound_open_bank_cmd(Uint16 sound_id);
extern Uint32 aaa_sound_cmd(Uint16 cmd, Uint16 param, Uint32 unused);
extern void   aaa_init_disc_dir(void);
extern void   aaa_audio_load_driver(Uint16 mode);
extern void   aaa_audio_queue_pcm(Uint16 sound_id, Uint16 flags, const SoundEntity *entity);
extern void   aaa_audio_tick_pcm(Uint16 mode);
extern void   aaa_audio_open_bank(Uint16 bank_id, Uint16 slot);

/* Resident ADX BGM switcher & volume/debug routines */
extern void   aaa_audio_recreate_bgm_stream(void);
extern void   aaa_audio_apply_volumes(Uint16 skip_bgm);
extern void   aaa_audio_duck_bgm(void);
extern void   aaa_audio_restore_bgm(void);
extern void   aaa_audio_reset_debug_state(void);

#endif /* BAROQUE_AUDIO_H */
