#include "saturn/types.h"
#include "baroque/sys.h"
#include "baroque/render.h"
#include "baroque/audio.h"
#include "saturn/per.h"
#include "saturn/snd.h"
#include "saturn/gfs.h"
#include "audio_banks.inc"
#include "audio_scenes.inc"

/* Resident audio state is grouped by the original SH-2 alignment boundaries. */
const SoundPcmEntry *g_aaa_bank_pcm_entries[6] __attribute__((section(".xbss"))) = { 0 };
Uint16 g_aaa_debug_audio_state __attribute__((section(".xbss"))) = 0;
Uint8 g_aaa_bgm_enabled __attribute__((section(".xbss"))) = 0;

Uint16 g_aaa_debug_bank_state[6] __attribute__((section(".b1"))) = { 0 };

Uint8 g_aaa_directory_entries[0x1800] __attribute__((section(".b2"))) = { 0 };
Uint8 g_aaa_bgm_volume __attribute__((section(".b2"))) = 0;

GfsHandle *g_aaa_bank_files[6] __attribute__((section(".b3"))) = { 0 };

GfsDirectory g_aaa_root_directory __attribute__((section(".b4"))) = { 0 };
const SoundBankLoadEntry *g_aaa_bank_load_cursor __attribute__((section(".b4"))) = 0;

GfsWork g_aaa_gfs_work __attribute__((section(".b5"))) = { 0 };
Uint16 g_aaa_bank_id_prefixes[6] __attribute__((section(".b5"))) = { 0 };
Uint16 g_aaa_debug_sequence_state __attribute__((section(".b5"))) = 0;
Uint8 *g_aaa_sound_table_aux __attribute__((section(".b5"))) = 0;
Uint8 g_aaa_pcm_volume __attribute__((section(".b5"))) = 0;
Sint16 g_aaa_heartbeat_timer __attribute__((section(".b5"))) = 0;

static __inline__ Uint8 aaa_add_octant(Uint16 angle, Uint16 step)
{
    return (Uint8)(angle + step);
}

/* Fold the listener-relative vector into one octant, then look up its
 * slope in the 32-step angle table. One full turn is 256 units. */
Uint32 aaa_calc_sound_angle(Fixed32 x, Fixed32 z)
{
    const SoundEntity *listener = g_aaa_sound_work;
    struct { Sint16 value; } dx, dz;
    Uint32 ax, az;
    Sint32 xdiff, zdiff;
    Sint32 slope;
    Uint16 i;
    Uint16 angle = 64;

    xdiff = (x >> 16) - (listener->x >> 16);
    dx.value = xdiff;
    if (dx.value < 0) {
        dx.value = -xdiff;
        angle = 128;
    }
    zdiff = (listener->z >> 16) - (z >> 16);
    dz.value = zdiff;
    if (dz.value < 0) {
        dz.value = -zdiff;
        angle ^= 64;
    }
    if (!(angle & 64)) {
        zdiff = (Uint16)dx.value;
        dx.value = dz.value;
        dz.value = zdiff;
    }
    if (dz.value >= dx.value) {
        angle |= 32;
        if (dx.value == dz.value)
            return angle;
        zdiff = (Uint16)dx.value;
        dx.value = dz.value;
        dz.value = zdiff;
    }
    while ((Sint8)((dx.value >> 8) | (dz.value >> 8))) {
        ax = dx.value;
        dx.value = ax >> 1;
        az = dz.value;
        dz.value = az >> 1;
    }
    slope = (dz.value << 8) / dx.value;
    i = 0;
    while ((Sint16)slope >= g_aaa_sound_angle_slopes[i]) {
        if (++i > 31) {
            if (angle & 32)
                return angle;
            return aaa_add_octant(angle, i);
        }
    }
    if (angle & 32)
        i = (i ^ 31) + 1;
    return aaa_add_octant(angle, i);
}

Uint32 aaa_calc_sound_rel_angle(Fixed32 x, Fixed32 z)
{
    Uint16 angle;
    const SoundEntity *state;

    angle = (Uint16)aaa_calc_sound_angle(x, z);
    state = (const SoundEntity *)g_aaa_sound_work;
    return (Uint8)(angle - (state->yaw >> 16));
}

Uint32 aaa_calc_sound_distance(Fixed32 x, Fixed32 z)
{
    Fixed32 origin[3];
    Fixed32 target[3];
    const SoundEntity *state;

    origin[1] = target[1] = 0;
    state = (const SoundEntity *)g_aaa_sound_work;
    origin[0] = state->x;
    origin[2] = state->z;
    target[0] = x;
    target[2] = z;
    return (Uint32)MTH_Distance((const Vec3Fx *)origin, (const Vec3Fx *)target);
}

Uint32 aaa_get_sound_room_flag(const SoundEntity *entity)
{
    Uint16 gx;
    Uint16 gz;

    gx = (Uint16)((entity->x >> 26) + 4);
    gz = (Uint16)(-(entity->z >> 26) + 3);
    return ((const Uint8 *)g_aaa_sound_table_aux)[(gz << 3) + gx];
}

SoundTableEntry *aaa_get_sound_entry(Uint16 index)
{
    return &(*g_aaa_sound_table)[index];
}

void aaa_set_sound_tables(SoundTableEntry **primary, Uint8 *aux)
{
    g_aaa_sound_table = primary;
    g_aaa_sound_table_aux = aux;
}

void aaa_set_sound_work(void *work)
{
    g_aaa_sound_work = work;
}

void aaa_set_sound_work_aux1(BrqPlayerWork *work)
{
    g_aaa_sound_map_work = work;
}

void aaa_set_sound_work_aux2(void *work)
{
    g_aaa_sound_aux_work = work;
}

void aaa_sound_init_work(Sint32 mode)
{
    aaa_sound_cmd(AAA_SOUND_CMD_INIT, (Uint16)mode, 0UL);
}

Uint32 aaa_sound_reload_driver(Uint16 sound_id)
{
    return aaa_sound_cmd(AAA_SOUND_CMD_RELOAD_DRIVER, sound_id, 0UL);
}

void aaa_sound_stop_all_streams(void)
{
    aaa_sound_cmd(AAA_SOUND_CMD_STOP_ALL, 0U, 0UL);
}

void aaa_sound_close_all_banks(void)
{
    aaa_sound_cmd(AAA_SOUND_CMD_OPEN_BANK, 0U, 0UL);
}

void aaa_sound_open_bank_cmd(Uint16 sound_id)
{
    aaa_sound_cmd(AAA_SOUND_CMD_OPEN_BANK, sound_id, 0UL);
}

Uint32 aaa_sound_commit_streams(void)
{
    return aaa_sound_cmd(AAA_SOUND_CMD_COMMIT_STREAMS, 0U, 0UL);
}

Uint32 aaa_sound_cmd(Uint16 cmd, Uint16 param, Uint32 unused)
{
    Uint16 i;

    if (cmd == AAA_SOUND_CMD_RELOAD_DRIVER) {
        g_aaa_gfs_busy = 0;
        aaa_audio_load_driver(cmd);
    }

    if (cmd == AAA_SOUND_CMD_INIT) {
        g_aaa_gfs_busy = (Sint16)param;
        if (g_aaa_gfs_busy == 0) {
            aaa_init_disc_dir();
            aaa_audio_load_driver(cmd);
        }
    }

    if (g_aaa_gfs_busy != 0) {
        return 0UL;
    }

    switch (cmd) {
    case AAA_SOUND_CMD_COMMIT_STREAMS:
        for (i = 0U; i <= 3U; i++) {
            if (g_aaa_channel_status[i] & 4U) {
                adx_player_start_bank_entry(g_aaa_pcm_handles[i], g_aaa_bank_files[g_aaa_channel_bank_slots[i]], g_aaa_pending_pcm_ids[i]);
                g_aaa_channel_status[i] = (Uint16)((g_aaa_channel_status[i] ^ 4U) | 1U);
            }
        }
        if (g_aaa_bgm_status & 4U) {
            adx_player_play_file(g_aaa_pcm_handles[4], g_aaa_pending_bgm_file);
            g_aaa_bgm_status = (Uint16)((g_aaa_bgm_status ^ 4U) | 1U);
        }
        break;
    case AAA_SOUND_CMD_OPEN_BANK:
        aaa_audio_open_bank(param, 1U);
        return 0UL;
    case AAA_SOUND_CMD_STOP_ALL:
        for (i = 0U; i <= 4U; i++) {
            if (g_aaa_channel_status[i] & 1U) {
                adx_player_stop(g_aaa_pcm_handles[i]);
                g_aaa_channel_status[i] = 0U;
            }
        }
        break;
    default:
        break;
    }

    return 0UL;
}

void aaa_init_disc_dir(void)
{
    Sint32 count;

    g_aaa_root_directory.named = 0;
    g_aaa_root_directory.entries = g_aaa_directory_entries;
    g_aaa_root_directory.capacity = 512;
    count = GFS_Init(8, &g_aaa_gfs_work, &g_aaa_root_directory);
    while (count <= 2) {
    }
}

void aaa_audio_load_driver(Uint16 mode)
{
    SndInit init;
    Uint16 fid;
    Sint32 size;
    Uint16 i;
    Uint16 wait;

    fid = (Uint16)aaa_get_file_count();
    size = aaa_load_disc_file(fid, BAROQUE_LWRAM_AUDIO_STAGE);
    init.driver = BAROQUE_LWRAM_AUDIO_STAGE;
    init.driver_size = (Uint16)size;

    fid = (Uint16)aaa_get_render_version();
    size = aaa_load_disc_file(fid, BAROQUE_LWRAM_AUDIO_MAP);
    init.map = BAROQUE_LWRAM_AUDIO_MAP;
    init.map_words = (Uint16)size;

    SND_Initial(&init);
    SND_ChangeMap(0);

    if (mode == 0x8001U) {
        g_aaa_bank_load_cursor = g_aaa_bank_load_lists[1];
    } else {
        g_aaa_bank_load_cursor = g_aaa_bank_load_lists[0];
    }

    for (;;) {
        size = aaa_load_disc_file(g_aaa_bank_load_cursor->file_id, BAROQUE_LWRAM_AUDIO_STAGE);
        SND_LoadArea(BAROQUE_LWRAM_AUDIO_STAGE, size, g_aaa_bank_load_cursor->data_id, g_aaa_bank_load_cursor->bank_no);
        if (g_aaa_bank_load_cursor->end_flag == 255U) {
            break;
        }
        g_aaa_bank_load_cursor++;
    }

    while (SND_SetMasterVolume(15) == 1U) {
        for (wait = 0U; wait <= 3999U; wait++) {
        }
    }

    while (SND_SetEffect(0) == 1U) {
        for (wait = 0U; wait <= 3999U; wait++) {
        }
    }

    while (SND_SetMixer(0, 1) == 1U) {
        for (wait = 0U; wait <= 3999U; wait++) {
        }
    }

    for (wait = 0U; wait <= 3999U; wait++) {
    }

    SND_SetMixChannel(0, 7, 0);

    for (i = 0U; i <= 2U; i++) {
        while (SND_SetSequenceVolume((Uint8)i, 127, 0) == 1U) {
            for (wait = 0U; wait <= 3999U; wait++) {
            }
        }
    }

    for (i = 3U; i <= 4U; i++) {
        while (SND_SetSequenceVolume((Uint8)i, 1, 0) == 1U) {
            for (wait = 0U; wait <= 3999U; wait++) {
            }
        }
    }
}

void aaa_audio_queue_pcm(Uint16 sound_id, Uint16 flags, const SoundEntity *entity)
{
    Uint16 ch;
    Uint16 sub_id;
    Uint16 slot;
    const SoundPcmEntry *entry;

    ch = (Uint16)(sound_id & 0xFF00U);
    sub_id = (Uint16)(sound_id & 0x00FFU);
    if (ch != 0U) {
        if (sub_id == 0x00CDU) {
            if (g_aaa_bgm_enabled != 0U) {
                aaa_audio_open_bank(sound_id, 1U);
            }
            return;
        }

        for (slot = 0U; slot <= 5U; slot++) {
            if (g_aaa_bank_id_prefixes[slot] == ch) {
                break;
            }
        }

        if (slot == 6U) {
            return;
        }

        entry = &g_aaa_bank_pcm_entries[slot][sub_id];
        ch = entry->channel;

        if ((g_aaa_channel_status[ch] & 1U) != 0U) {
            if (g_aaa_channel_priorities[ch] < entry->priority) {
                return;
            }
        }

        g_aaa_pending_pcm_ids[ch] = sub_id;
        g_aaa_channel_priorities[ch] = entry->priority;
        g_aaa_channel_status[ch] = (Uint16)(entry->mode | 1U);
        g_aaa_sound_channels[ch].frames = (Uint16)((entry->frames & 0x00FFU) + 1U);
        g_aaa_channel_bank_slots[ch] = slot;
        g_aaa_sound_channels[ch].entity = entity;
        g_aaa_sound_channels[ch].sound_id = sound_id;

        if (flags == 0x0800U) {
            g_aaa_sound_channels[ch].x = (Fixed32)0xF9000000L;
            g_aaa_sound_channels[ch].z = (Fixed32)0x10400000L;
        } else if (entity != NULL) {
            g_aaa_sound_channels[ch].x = entity->x;
            g_aaa_sound_channels[ch].z = entity->z;
        }

        g_aaa_sound_channels[ch].flags = (Uint16)(flags | 0x0080U);
    }
}

void aaa_audio_tick_pcm(Uint16 mode)
{
    Uint16 i;
    Sint32 st;

    if (g_aaa_gfs_busy != 0) {
        return;
    }

    if (mode == 0U) {
        adx_player_init();
        g_aaa_bank_files[0] = NULL;
        g_aaa_bank_files[1] = NULL;
        g_aaa_bank_files[2] = NULL;
        g_aaa_bank_files[3] = NULL;
        g_aaa_bank_files[4] = NULL;
        g_aaa_bank_files[5] = NULL;

        g_aaa_pcm_handles[0] = adx_player_create(g_aaa_pcm_work_0, 7, 1, &g_aaa_pcm_params[0]);
        adx_player_set_mode(g_aaa_pcm_handles[0], 0);
        adx_player_set_buffer(g_aaa_pcm_handles[0], g_aaa_pcm_ring_0, 4096, 36);
        adx_player_set_pan(g_aaa_pcm_handles[0], 0, -128);

        g_aaa_pcm_handles[1] = adx_player_create(g_aaa_pcm_work_1, 6, 1, &g_aaa_pcm_params[1]);
        adx_player_set_mode(g_aaa_pcm_handles[1], 0);
        adx_player_set_buffer(g_aaa_pcm_handles[1], g_aaa_pcm_ring_1, 4096, 36);
        adx_player_set_pan(g_aaa_pcm_handles[1], 0, -128);

        g_aaa_pcm_handles[2] = adx_player_create(g_aaa_pcm_work_2, 5, 1, &g_aaa_pcm_params[2]);
        adx_player_set_mode(g_aaa_pcm_handles[2], 0);
        adx_player_set_buffer(g_aaa_pcm_handles[2], g_aaa_pcm_ring_2, 4096, 36);
        adx_player_set_pan(g_aaa_pcm_handles[2], 0, -128);

        g_aaa_pcm_handles[3] = adx_player_create(g_aaa_pcm_work_3, 4, 1, &g_aaa_pcm_params[3]);
        adx_player_set_mode(g_aaa_pcm_handles[3], 0);
        adx_player_set_buffer(g_aaa_pcm_handles[3], g_aaa_pcm_ring_3, 4096, 36);
        adx_player_set_pan(g_aaa_pcm_handles[3], 0, -128);

        if (g_aaa_mono_bgm == 0U) {
            g_aaa_pcm_handles[4] = adx_player_create(g_aaa_bgm_work, 3, 2, &g_aaa_pcm_params[4]);
            adx_player_set_mode(g_aaa_pcm_handles[4], 0);
            adx_player_set_buffer(g_aaa_pcm_handles[4], g_aaa_bgm_ring, 4096, 36);
            adx_player_set_pan(g_aaa_pcm_handles[4], 0, -128);
        } else {
            g_aaa_pcm_handles[4] = adx_player_create(g_aaa_bgm_work, 3, 1, &g_aaa_pcm_params[4]);
            adx_player_set_mode(g_aaa_pcm_handles[4], 0);
            adx_player_set_buffer(g_aaa_pcm_handles[4], g_aaa_bgm_ring, 4096, 36);
            adx_player_set_pan(g_aaa_pcm_handles[4], 0, 0);
        }

        adx_player_set_levels(g_aaa_pcm_handles[4], 38, 33);
        aaa_play_sfx(0U, 1U, NULL);
        aaa_audio_open_bank(0x0100U, 0U);
        adx_player_set_enabled(g_aaa_pcm_handles[4], 2U);
    } else {
        adx_player_update_all();
        for (i = 0U; i <= 3U; i++) {
            if ((g_aaa_channel_status[i] & 1U) != 0U) {
                if ((g_aaa_sound_channels[i].flags & 0x0080U) == 0U) {
                    st = adx_player_status(g_aaa_pcm_handles[i]);
                    if (st == 0 || st == 5) {
                        g_aaa_channel_status[i] ^= 1U;
                    }
                }
            }
        }
        if ((g_aaa_bgm_status & 1U) != 0U && (g_aaa_bgm_status & 2U) != 0U) {
            if (adx_player_status(g_aaa_pcm_handles[4]) == 5) {
                g_aaa_bgm_status ^= 1U;
            }
        }
    }
}

void aaa_audio_open_bank(Uint16 bank_id, Uint16 slot)
{
    Uint16 idx;
    const SoundStreamBank *desc;
    Uint16 i;

    if (bank_id != 0U) {
        idx = (Uint16)(bank_id >> 8);
        desc = &g_aaa_stream_banks[idx];

        if ((bank_id & 0x00FFU) == 0x00CDU) {
            adx_player_set_levels(g_aaa_pcm_handles[4], 38, 33);
            g_aaa_pending_bgm_file = desc->file_id;
            g_aaa_bgm_status = desc->flags;
            adx_player_play_file(g_aaa_pcm_handles[4], g_aaa_pending_bgm_file);
            g_aaa_bgm_status |= 1U;
            return;
        }

        if (slot != 0U) {
            for (i = 1U; i <= 5U; i++) {
                if (g_aaa_bank_files[i] == NULL) {
                    break;
                }
            }
            slot = i;
        }

        if (g_aaa_bank_files[slot] == NULL) {
            g_aaa_open_bank_ids[slot] = bank_id;
            g_aaa_bank_id_prefixes[slot] = (Uint16)(bank_id & 0xFF00U);
            g_aaa_bank_file_ids[slot] = desc->file_id;
            g_aaa_bank_pcm_entries[slot] = desc->entries;
            g_aaa_bank_files[slot] = adx_player_open_file(desc->file_id);
        }
    } else {
        if (slot != 0U) {
            slot = 1U;
        }
        for (i = slot; i <= 5U; i++) {
            if (g_aaa_bank_files[i] != NULL) {
                GFS_Close(g_aaa_bank_files[i]);
                g_aaa_bank_files[i] = NULL;
                g_aaa_open_bank_ids[slot] = 0U;
            }
        }
    }
}

/* The asset list, LZSS decoder and bank loader share the resident GFS state. */
void aaa_load_file_list(const LoadListEntry *list)
{
    while (list->file_id != LOAD_LIST_END) {
        if (list->compressed == 1U) {
            aaa_load_disc_file(list->file_id, BAROQUE_LWRAM_UNPACK_U8);
            aaa_unpack_lzss((const Uint8 *)BAROQUE_LWRAM_UNPACK_BUF, list->dest);
        } else {
            aaa_load_disc_file(list->file_id, list->dest);
        }
        list++;
    }
}

Sint32 aaa_unpack_lzss(const Uint8 *src, Uint8 *dst)
{
    Uint8 *start;
    Uint8 *back;
    Uint8 cmd;
    Uint8 len;

    start = dst;
    while ((cmd = *src) != 0U) {
        src++;
        if (cmd & 0x80U) {
            len = (Uint8)((cmd & 0x7FU) + 3U);
            back = dst - *src++ - 1;
            do {
                *dst++ = *back++;
            } while (--len != 0U);
        } else {
            len = (Uint8)(cmd & 0x7FU);
            do {
                *dst++ = *src++;
            } while (--len != 0U);
        }
    }
    return (Sint32)(dst - start);
}

Sint32 aaa_load_disc_file(Uint16 file_id, Uint8 *dest)
{
    GfsHandle *hn;
    Sint32 size;
    Sint32 sectors;

    if (g_aaa_gfs_busy != 0) {
        return 0;
    }

    do {
        hn = GFS_Open(file_id);
    } while (hn == NULL);

    size = GFS_GetFileSize(hn);
    sectors = (size + 2047) / 2048;

    while (size != GFS_Fread(hn, sectors, dest, size)) {
    }

    GFS_Close(hn);
    return size;
}

/* PCM and sequence channel updates. */
void aaa_audio_update_pcm_3d(Uint16 ch, Fixed32 x, Fixed32 z);
void aaa_audio_clear_channel(Uint16 ch);
void aaa_audio_update_seq_3d(Uint16 seq_ch, Fixed32 x, Fixed32 z, Uint16 div);
void aaa_audio_update_ambient(Uint16 stage_id);
void aaa_audio_update_bgm_fade(void);

void aaa_play_sfx(Uint16 sound_id, Uint32 mode_arg, const void *entity)
{
    Uint16 mode = (Uint16)mode_arg;
    Uint8 sub_id;
    Uint16 bank_hi;
    Uint8 keep[5];
    Uint8 i;
    Uint8 j;
    Uint8 close_flag;
    Uint16 fade;
    Uint8 seq_ch;

    sub_id = (Uint8)sound_id;
    bank_hi = (Uint16)(sound_id >> 8);

    /* Control modes: 1 clears requested stage banks, 2 queues one, 0xFF syncs
     * open GFS handles, 0x100 stops matching active channel, 4 starts BGM fade. */
    switch (mode) {
    case AAA_SOUND_CMD_INIT:
        for (i = 0U; i <= 5U; i++) {
            g_aaa_requested_bank_ids[i] = 0U;
        }
        return;

    case AAA_SOUND_CMD_QUEUE_BANK:
        for (i = 0U; i <= 5U; i++) {
            if (g_aaa_requested_bank_ids[i] == 0U) {
                g_aaa_requested_bank_ids[i] = sound_id;
                return;
            }
        }
        return;

    case AAA_SOUND_CMD_SYNC_BANKS:
        keep[0] = 0U;
        keep[1] = 0U;
        keep[2] = 0U;
        keep[3] = 0U;
        keep[4] = 0U;
        for (i = 0U; i <= 5U; i++) {
            if (g_aaa_open_bank_ids[i] != 0U && g_aaa_open_bank_ids[i] != 0x0100U) {
                close_flag = 1U;
                for (j = 0U; j <= 5U; j++) {
                    if (g_aaa_open_bank_ids[i] == g_aaa_requested_bank_ids[j]) {
                        close_flag = 0U;
                        keep[j] = 1U;
                    }
                }
                if (close_flag != 0U) {
                    GFS_Close(g_aaa_bank_files[i]);
                    g_aaa_bank_files[i] = NULL;
                    g_aaa_open_bank_ids[i] = 0U;
                }
            }
        }
        for (i = 0U; i <= 5U; i++) {
            if (g_aaa_requested_bank_ids[i] != 0U && keep[i] == 0U) {
                aaa_sound_open_bank_cmd(g_aaa_requested_bank_ids[i]);
            }
        }
        return;

    case AAA_SOUND_CMD_STOP_SOUND:
        for (i = 0U; i <= 8U; i++) {
            if (g_aaa_sound_channels[i].sound_id == sound_id) {
                if (i <= 3U) {
                    adx_player_stop(g_aaa_pcm_handles[i]);
                    g_aaa_channel_status[i] = 0U;
                    aaa_audio_clear_channel(i);
                } else {
                    g_aaa_sound_channels[i].flags = (Uint16)(mode | 0x0081U);
                }
                return;
            }
        }
        return;

    case AAA_SOUND_CMD_OPEN_BANK:
        if (entity != NULL) {
            fade = 0x0100U;
        } else {
            fade = 0U;
        }
        if (((const BrqPlayerWork *)g_aaa_sound_map_work)->silence_timer == 0U) {
            g_aaa_bgm_fade = (Uint16)(fade + 100U);
        } else {
            g_aaa_bgm_fade = (Uint16)(fade + 92U);
        }
        g_aaa_queued_bgm = sound_id;
        return;

    default:
        break;
    }

    /* sound_id 0 silences all PCM streams and waits until all 8 sequence slots stop. */
    if (sound_id == 0U) {
        aaa_sound_stop_all_streams();
        for (i = 0U; i <= 7U; i++) {
            while (SND_StopSequence(i) == 1U) {
                for (fade = 0U; fade <= 9999U; fade++) {
                }
            }
        }
        return;
    }

    /* Suppress non-BGM (0xCD) SFX during active silence status and cull emitters beyond 500 units. */
    if (BAROQUE_OVERLAY_SEL == 0U &&
        *(const SaturnUint32Alias *)g_aaa_sound_aux_work == 0UL &&
        ((const BrqPlayerWork *)g_aaa_sound_map_work)->silence_timer != 0U &&
        (Uint8)sound_id != 0xCDU) {
        return;
    }

    if (entity != NULL) {
        if ((Sint32)aaa_calc_sound_distance(((const SoundEntity *)entity)->x,
                                            ((const SoundEntity *)entity)->z) > 0x01F40000L) {
            return;
        }
    }

    /* Bank 0xAA routes to SBL sequence slots (channels 4..6); all other banks stream via ADX PCM. */
    if (bank_hi == 0x00AAU) {
        seq_ch = g_aaa_sequence_sfx[sub_id].channel;
        fade = g_aaa_sound_channels[seq_ch + 4].sound_id;
        if (fade != 0U && seq_ch <= 2U) {
            if (g_aaa_sequence_sfx[fade & 0x00FFU].priority <
                g_aaa_sequence_sfx[sub_id].priority) {
                return;
            }
        }

        g_aaa_sound_channels[g_aaa_sequence_sfx[sub_id].channel + 4].entity = (const SoundEntity *)entity;
        g_aaa_sound_channels[g_aaa_sequence_sfx[sub_id].channel + 4].sound_id = sound_id;
        g_aaa_sound_channels[g_aaa_sequence_sfx[sub_id].channel + 4].frames = g_aaa_sequence_durations[sub_id];

        if (mode == 0x0200U) {
            g_aaa_sound_channels[g_aaa_sequence_sfx[sub_id].channel + 4].x = ((const SoundEntity *)entity)->x;
            g_aaa_sound_channels[g_aaa_sequence_sfx[sub_id].channel + 4].z = ((const SoundEntity *)entity)->z;
        } else if (entity != NULL) {
            aaa_audio_update_seq_3d(g_aaa_sequence_sfx[sub_id].channel,
                                    ((const SoundEntity *)entity)->x,
                                    ((const SoundEntity *)entity)->z, 4U);
        }

        g_aaa_sound_channels[g_aaa_sequence_sfx[sub_id].channel + 4].flags = (Uint16)(mode | 0x00A0U);
    } else {
        aaa_audio_queue_pcm(sound_id, mode, (const SoundEntity *)entity);
    }
}

void aaa_audio_update_pcm_channels(void)
{
    Uint16 i;
    const SoundEntity *ent;
    Sint32 st;

    aaa_audio_update_bgm_fade();

    for (i = 0U; i <= 3U; i++) {
        ent = g_aaa_sound_channels[i].entity;
        if ((g_aaa_sound_channels[i].flags & 0x0080U) != 0U) {
            adx_player_start_bank_entry(g_aaa_pcm_handles[i], g_aaa_bank_files[g_aaa_channel_bank_slots[i]], (Uint16)(g_aaa_sound_channels[i].sound_id & 0x00FFU));
            g_aaa_sound_channels[i].flags ^= 0x0080U;
            if (ent == NULL) {
                adx_player_set_pan(g_aaa_pcm_handles[i], 0, 0);
                adx_player_set_level(g_aaa_pcm_handles[i], ((Sint32)g_aaa_pcm_volume * 960) / 100 - 960);
            }
        }

        if (g_aaa_sound_channels[i].sound_id != 0U) {
            st = adx_player_status(g_aaa_pcm_handles[i]);
            if (st != 0 && st != 5) {
                if (ent != NULL) {
                    if ((g_aaa_sound_channels[i].flags & 0x0A00U) != 0U) {
                        aaa_audio_update_pcm_3d(i, g_aaa_sound_channels[i].x, g_aaa_sound_channels[i].z);
                    } else {
                        aaa_audio_update_pcm_3d(i, ent->x, ent->z);
                    }
                }
            } else {
                if (SND_StopPcm((Uint8)(7U ^ i)) == 1U) {
                    g_aaa_sound_channels[i].frames++;
                } else {
                    g_aaa_channel_status[i] = 0U;
                    aaa_audio_clear_channel(i);
                }
            }
        }
    }
}

void aaa_audio_update_pcm_3d(Uint16 ch, Fixed32 x, Fixed32 z)
{
    Sint16 val;
    Sint32 div;
    Sint8 pan;
    Uint8 upan;

    val = (Sint16)((Sint32)aaa_calc_sound_distance(x, z) >> 16);
    div = 2;
    if ((g_aaa_sound_channels[ch].flags & 0x0800U) != 0U) {
        div = 16;
    } else if (val > 530) {
        adx_player_stop(g_aaa_pcm_handles[ch]);
        g_aaa_channel_status[ch] &= (Uint16)~1U;
        aaa_audio_clear_channel(ch);
        return;
    }

    if (g_aaa_mono_bgm == 0U) {
        pan = (Sint8)(aaa_calc_sound_rel_angle(x, z) + 64U);
        if (pan == -128) {
            pan = 127;
        }
        if (pan < 0) {
            upan = (Uint8)pan;
            pan = (Sint8)(~upan + 1U);
        }
        pan = (Sint8)((pan / 4) - 16);
        if (pan <= -16) {
            pan = -15;
        }
        if (pan > 15) {
            pan = 15;
        }
        adx_player_set_pan(g_aaa_pcm_handles[ch], 0, pan);
    }

    val = (Sint16)(50 - val / div);
    val = (Sint16)(val + (((Sint32)g_aaa_pcm_volume * 96) / 10 - 960));
    if (val >= 0) {
        adx_player_set_level(g_aaa_pcm_handles[ch], 0);
    } else if (val < -960) {
        adx_player_set_level(g_aaa_pcm_handles[ch], -960);
    } else {
        adx_player_set_level(g_aaa_pcm_handles[ch], val);
    }
}

void aaa_audio_tick_heartbeat(Uint16 mode)
{
    if (mode == 0U) {
        g_aaa_heartbeat_timer--;
        if (g_aaa_heartbeat_timer <= 0) {
            g_aaa_heartbeat_timer = 200;
            aaa_play_sfx(0x2500U, 0x0800U, g_aaa_sound_work);
        }
    }
}

void aaa_audio_tick_sequences(void)
{
    Uint16 ch;
    const SoundEntity *entity;
    SoundSeqEntry *entry;

    if (++g_aaa_sequence_cursor > 5)
        g_aaa_sequence_cursor = 0;
    if (g_aaa_sequence_cursor == 3)
        return;
    if (g_aaa_sequence_cursor > 3)
        ch = g_aaa_sequence_cursor + 3;
    else
        ch = g_aaa_sequence_cursor + 4;

    /* Keep the stop check in a single-pass block: this also keeps the
     * channel record live across the pan and volume calls on 96Q3. */
    do {
        entity = g_aaa_sound_channels[ch].entity;
        if (g_aaa_sound_channels[ch].flags & 1) {
            if (SND_StopSequence(ch - 4) != SND_BUSY)
                aaa_audio_clear_channel(ch);
            return;
        }
    } while (0U);

    if (entity || (ch > 6 && g_aaa_ambient_ids[ch - 7])) {
        SND_SetSequencePan(ch - 4, 0, g_aaa_sound_channels[ch].pan);
        SND_SetSequenceVolume(ch - 4, g_aaa_sound_channels[ch].volume, 0);
    }
    if (g_aaa_sound_channels[ch].flags & 0x80) {
        entry = &g_aaa_sequence_sfx[g_aaa_sound_channels[ch].sound_id & 255];
        SND_StartSequence(entry->channel, entry->bank, entry->song, entry->priority);
        g_aaa_sound_channels[ch].flags ^= 0x80;
        if (!entity && ch != 4 && ch <= 6) {
            SND_SetSequencePan(ch - 4, 0, 64);
            SND_SetSequenceVolume(ch - 4, (Sint32)g_aaa_sequence_volume * 127 / 100, 0);
        }
    }
}

void aaa_sound_update(Uint16 stage_id)
{
    Uint16 i;
    const SoundEntity *ent;

    for (i = 4U; i <= 6U; i++) {
        ent = g_aaa_sound_channels[i].entity;
        if (g_aaa_sound_channels[i].sound_id != 0U &&
            (g_aaa_sound_channels[i].flags & 0x0080U) == 0U &&
            g_aaa_sound_channels[i].frames != 0x00FFU) {
            g_aaa_sound_channels[i].frames--;
            if (g_aaa_sound_channels[i].frames == 0U) {
                aaa_play_sfx(g_aaa_sound_channels[i].sound_id, 0x0100U, NULL);
            } else if (ent != NULL) {
                if ((g_aaa_sound_channels[i].flags & 0x0020U) != 0U) {
                    g_aaa_sound_channels[i].flags ^= 0x0020U;
                } else if ((g_aaa_sound_channels[i].flags & 0x0080U) == 0U) {
                    if ((g_aaa_sound_channels[i].flags & 0xFF00U) == 0x0200U) {
                        aaa_audio_update_seq_3d((Uint16)(i - 4U), g_aaa_sound_channels[i].x, g_aaa_sound_channels[i].z, 4U);
                    } else {
                        aaa_audio_update_seq_3d((Uint16)(i - 4U), ent->x, ent->z, 4U);
                    }
                } else {
                    aaa_audio_clear_channel(i);
                }
            }
        }
    }

    if (stage_id != 0xFFFFU) {
        aaa_audio_update_ambient(stage_id);
    }
}

void aaa_audio_clear_channel(Uint16 ch)
{
    g_aaa_sound_channels[ch].entity = NULL;
    g_aaa_sound_channels[ch].sound_id = 0U;
    g_aaa_sound_channels[ch].flags = 0U;
    g_aaa_sound_channels[ch].frames = 0U;
}

void aaa_audio_update_seq_3d(Uint16 seq_ch, Fixed32 x, Fixed32 z, Uint16 div)
{
    Sint16 val;
    Sint32 ang;
    Uint8 pan;

    val = (Sint16)((Sint32)aaa_calc_sound_distance(x, z) >> 16);
    if (seq_ch <= 2U && val > 530) {
        g_aaa_sound_channels[seq_ch + 4].flags |= 0x0001U;
        return;
    }

    if (g_aaa_mono_bgm == 0U) {
        if (seq_ch <= 2U) {
            ang = (Sint32)aaa_calc_sound_rel_angle(x, z);
            pan = (Uint8)(ang + 64);
            if (pan > 127U) {
                pan = (Uint8)(~pan + 1U);
                if (pan == 128U) {
                    pan = 127U;
                }
            }
        } else {
            ang = (Sint32)aaa_calc_sound_rel_angle(x, z);
            pan = (Uint8)((Uint8)(ang + 64) >> 1);
            if (pan > 64U) {
                pan = (Uint8)((pan ^ 0x7FU) + 1U);
            }
            pan = (Uint8)(pan + 32U);
        }
        g_aaa_sound_channels[seq_ch + 4].pan = pan;
    } else {
        g_aaa_sound_channels[seq_ch + 4].pan = 64U;
    }

    val = (Sint16)(147 - val / div);
    val = (Sint16)(((Sint32)val * g_aaa_sequence_volume) / 100);
    if (val > 126) {
        val = 127;
    } else if (val < 0) {
        val = 1;
    }
    g_aaa_sound_channels[seq_ch + 4].volume = (Uint16)val;
}

void aaa_audio_update_ambient(Uint16 stage_id)
{
    const Uint8 *group;
    const SoundEntity *listener;
    const SoundAmbientDesc *desc;
    Uint16 room, i;
    Sint8 grid;
    Sint16 gx, gz;
    Sint16 x, z;
    Sint16 ox, oz, x0, x1, z0, z1;
    Sint16 px, pz;
    Sint32 emitter;
    Uint16 last;

    if (stage_id == 0x0F00)
        return;
    if (((const BrqPlayerWork *)g_aaa_sound_map_work)->silence_timer) {
        if (g_aaa_ambient_ids[0]) {
            aaa_play_sfx(g_aaa_ambient_ids[0], 0x100, NULL);
            g_aaa_ambient_ids[0] = 0;
        }
        if (g_aaa_ambient_ids[1]) {
            aaa_play_sfx(g_aaa_ambient_ids[1], 0x100, NULL);
            g_aaa_ambient_ids[1] = 0;
        }
        return;
    }

    room = aaa_get_sound_room_flag(g_aaa_sound_work);
    group = NULL;
    if (room != 255) {
        group = (const Uint8 *)g_aaa_ambient_room_maps[(stage_id & 0xFF00) >> 8];
        i = stage_id & 255;
        if ((stage_id & 0xFF00) == 0x100) {
            if (((const BrqPlayerWork *)g_aaa_sound_map_work)->progress_flags & 0x40000)
                i = 22;
            else if (((const BrqPlayerWork *)g_aaa_sound_map_work)->progress_flags & 0x20000)
                i = 21;
        }
        group += i * 32 + room;
    }

    if (!group || !*group) {
        if (g_aaa_ambient_group) {
            aaa_play_sfx(g_aaa_ambient_ids[0], 0x100, NULL);
            aaa_play_sfx(g_aaa_ambient_ids[1], 0x100, NULL);
            g_aaa_ambient_group = 0;
            g_aaa_ambient_ids[0] = 0;
            g_aaa_ambient_ids[1] = 0;
        }
        return;
    }

    /* The room grid packs the X and Z cells in one byte. */
    do {
        grid = *(const Sint8 *)aaa_get_sound_entry(room)->words[5];
        gx = grid & 7;
        gz = grid & 0xF8;
    } while (0U);
    ox = ((gx << 26) - 0x10000000) >> 16;
    oz = (0x10000000 - (gz << 23)) >> 16;
    listener = g_aaa_sound_work;
    x = listener->x >> 16;
    z = listener->z >> 16;

    for (i = 0, last = 1; i <= last; i++, last = 1) {
        emitter = g_aaa_ambient_emitters[*group - 1][i];
        if (!emitter)
            continue;

        /* IDs are one-based bytes. Including the slot limit in the mask
         * keeps it live across the lookup on sh-96q3 without changing the ID. */
        desc = &g_aaa_ambient_descriptors[(Uint16)((emitter & (last | 0xFF)) - 1)];

        emitter = 0;
        if (!desc->cond_flag ||
            (((const BrqPlayerWork *)g_aaa_sound_map_work)->flags & 0x400000))
            emitter = 1;
        if (emitter) {
            if (g_aaa_ambient_ids[i] != desc->sound_id) {
                aaa_play_sfx(desc->sound_id, 0, NULL);
                g_aaa_ambient_ids[i] = desc->sound_id;
                g_aaa_sound_channels[i + 7].flags ^= 0x20;
            } else {
                x0 = desc->x0 + ox;
                z0 = desc->z0 + oz;
                x1 = desc->x1 + ox;
                z1 = desc->z1 + oz;
                /* Project the listener onto the emitter's axis-aligned segment. */
                if (x0 == x1) {
                    px = x1;
                    if (z < z0)
                        pz = z0;
                    else if (z > z1)
                        pz = z1;
                    else
                        pz = z;
                } else {
                    pz = z0;
                    if (x < x0)
                        px = x0;
                    else if (x > x1)
                        px = x1;
                    else
                        px = x;
                }
                aaa_audio_update_seq_3d(i + 3, (Uint32)px << 16,
                                        (Uint32)pz << 16, desc->atten_div);
            }
        } else if (g_aaa_ambient_ids[i]) {
            aaa_play_sfx(g_aaa_ambient_ids[i], 0x100, NULL);
            g_aaa_ambient_ids[i] = 0;
        }
    }
    g_aaa_ambient_group = *group;
}

void aaa_audio_update_bgm_fade(void)
{
    Uint16 vol;

    if (g_aaa_bgm_fade == 0U) {
        return;
    }

    g_aaa_bgm_fade--;
    if ((g_aaa_bgm_fade & 0x00FFU) <= 69U) {
        g_aaa_bgm_fade = 0U;
        if (g_aaa_queued_bgm != 0U) {
            aaa_play_sfx(g_aaa_queued_bgm, 0U, NULL);
            g_aaa_queued_bgm = 0U;
        } else {
            aaa_sound_stop_all_streams();
        }

        if (((const BrqPlayerWork *)g_aaa_sound_map_work)->silence_timer != 0U ||
            (*(const SaturnUint32Alias *)g_aaa_sound_aux_work != 0UL && (g_aaa_bgm_fade & 0xFF00U) == 0U)) {
            aaa_audio_duck_bgm();
            return;
        }
        adx_player_set_level(g_aaa_pcm_handles[4], ((Sint32)g_aaa_bgm_volume * 960) / 100 - 960);
    } else {
        vol = (Uint16)(((Sint32)g_aaa_bgm_volume * (Sint32)(g_aaa_bgm_fade & 0x00FF)) / 100);
        adx_player_set_level(g_aaa_pcm_handles[4], ((Sint32)vol * 960) / 100 - 960);
    }
}

void aaa_audio_load_stage_banks(Uint16 stage_id)
{
    Uint16 bank_hi;
    Uint16 floor_idx;
    Uint32 prog;
    Uint16 sub_id;
    const Uint16 *list;
    Uint16 i;

    bank_hi = (Uint16)(stage_id >> 8);
    floor_idx = (Uint8)stage_id;

    switch (bank_hi) {
    case AAA_SOUND_CMD_INIT:
        prog = ((const BrqPlayerWork *)g_aaa_sound_map_work)->progress_flags;
        if ((prog & 0x00040000UL) != 0UL) {
            floor_idx = 22U;
        } else if ((prog & 0x00020000UL) != 0UL) {
            sub_id = ((const BrqPlayerWork *)g_aaa_sound_map_work)->floor;
            if (sub_id == 0x010DU) {
                floor_idx = 23U;
            } else if (sub_id == 0x0115U) {
                floor_idx = 21U;
            } else {
                floor_idx = 24U;
            }
        }
        break;
    case 15U:
        bank_hi = 4U;
        break;
    default:
        break;
    }

    list = g_aaa_stage_pcm_banks[bank_hi][floor_idx];
    for (i = 0U; i <= 3U; i++) {
        if (list[i] == 0U) {
            break;
        }
        aaa_play_sfx(list[i], 2U, NULL);
    }
    aaa_play_sfx(0U, 0x00FFU, NULL);
}

void aaa_audio_reset_all(void)
{
    Uint16 i;

    for (i = 0U; i <= 4U; i++) {
        g_aaa_pcm_handles[i] = NULL;
    }
    for (i = 0U; i <= 5U; i++) {
        g_aaa_bank_pcm_entries[i] = NULL;
    }
    for (i = 0U; i <= 5U; i++) {
        g_aaa_bank_file_ids[i] = 0U;
    }
    for (i = 0U; i <= 5U; i++) {
        g_aaa_bank_id_prefixes[i] = 0U;
    }
    for (i = 0U; i <= 4U; i++) {
        g_aaa_pending_pcm_ids[i] = 0U;
    }
    for (i = 0U; i <= 4U; i++) {
        g_aaa_channel_priorities[i] = 0U;
    }
    for (i = 0U; i <= 4U; i++) {
        g_aaa_channel_status[i] = 0U;
    }
    for (i = 0U; i <= 4U; i++) {
        g_aaa_channel_reservations[i] = 0U;
    }
    for (i = 0U; i <= 4U; i++) {
        g_aaa_channel_bank_slots[i] = 0U;
    }
    for (i = 0U; i <= 5U; i++) {
        g_aaa_open_bank_ids[i] = 0U;
    }
    for (i = 0U; i <= 5U; i++) {
        g_aaa_requested_bank_ids[i] = 0U;
    }
    g_aaa_sequence_cursor = 0U;
    for (i = 0U; i <= 251U; i++) {
        ((Uint8 *)g_aaa_sound_channels)[i] = 0U;
    }
    g_aaa_bgm_fade = 0U;
    g_aaa_queued_bgm = 0U;
    g_aaa_heartbeat_timer = 0;

    aaa_audio_tick_pcm(0U);
    aaa_sound_stop_all_streams();
    aaa_sound_close_all_banks();
}

void aaa_audio_vblank_irq(void)
{
    adx_player_finish();
}

void aaa_audio_enter_stage(Uint16 stage_id)
{
    Uint16 i;
    Uint16 wait;

    aaa_play_sfx(0U, 1U, NULL);
    aaa_audio_load_stage_banks(stage_id);

    for (i = 3U; i <= 4U; i++) {
        while (SND_SetSequenceVolume((Uint8)i, 1, 0) == 1U) {
            for (wait = 0U; wait <= 3999U; wait++) {
            }
        }
    }

    for (i = 0U; i <= 251U; i++) {
        ((Uint8 *)g_aaa_sound_channels)[i] = 0U;
    }
    g_aaa_sequence_cursor = 0U;
    g_aaa_heartbeat_timer = 0;
    g_aaa_ambient_group = 0U;
    g_aaa_ambient_ids[0] = 0U;
    g_aaa_ambient_ids[1] = 0U;
    g_aaa_bgm_fade = 0U;
    g_aaa_queued_bgm = 0U;
}

void aaa_overlay_reset_audio(void)
{
    aaa_init_disc_dir();
    aaa_audio_reset_debug_state();
}

void aaa_system_boot_audio(void)
{
    Uint8 work[52];
    PerSystemInfo *info;

    do {
        PER_WaitNextFrame();
    } while (PER_Init(0, 6, 2, work, 0));
    PER_WaitNextFrame();
    do {
        info = NULL;
        if (g_per_system_valid)
            info = &g_per_system;
    } while (!info);

    /* Apply the SMPC mono setting to the driver before releasing the
     * peripheral work buffer. */
    do {
        g_aaa_mono_bgm = (info->memory >> 9) & 1;
        g_aaa_scsp_output_mode[3] = g_aaa_mono_bgm << 7;
    } while (0U);
}

/* ADX BGM, volume, and debug controls. */

void aaa_audio_recreate_bgm_stream(void)
{
    adx_player_stop(g_aaa_pcm_handles[4]);
    adx_player_destroy(g_aaa_pcm_handles[4]);
    if (g_aaa_mono_bgm != 0U) {
        g_aaa_pcm_handles[4] = adx_player_create(g_aaa_bgm_work, 3, 1, &g_aaa_pcm_params[4]);
        adx_player_set_buffer(g_aaa_pcm_handles[4], g_aaa_bgm_ring, 4096, 36);
        adx_player_set_pan(g_aaa_pcm_handles[4], 0, 0);
    } else {
        g_aaa_pcm_handles[4] = adx_player_create(g_aaa_bgm_work, 3, 2, &g_aaa_pcm_params[4]);
        adx_player_set_buffer(g_aaa_pcm_handles[4], g_aaa_bgm_ring, 4096, 36);
        adx_player_set_pan(g_aaa_pcm_handles[4], 0, -128);
    }
}

void aaa_audio_apply_volumes(Uint16 skip_bgm)
{
    Uint8 idx;

    idx = g_aaa_effects_volume;
    g_aaa_sequence_volume = (Uint8)g_aaa_sequence_volume_curve[idx];
    g_aaa_pcm_volume = (Uint8)g_aaa_pcm_volume_curve[idx];
    g_aaa_bgm_volume = (Uint8)g_aaa_music_volume_curve[g_aaa_bgm_enabled];
    if (skip_bgm == 0U) {
        adx_player_set_level(g_aaa_pcm_handles[4], ((Sint32)g_aaa_bgm_volume * 960) / 100 - 960);
    }
    SND_SetSequenceVolume(0U, (Uint8)(((Sint32)g_aaa_sequence_volume * 127) / 100), 0);
}

void aaa_audio_duck_bgm(void)
{
    Sint32 vol;
    Sint32 base;

    if (g_aaa_bgm_fade != 0U) {
        return;
    }

    vol = ((Sint32)g_aaa_bgm_volume * -70) / 100;
    base = ((Sint32)g_aaa_bgm_volume * 960) / 100 - 960;
    vol += base;
    if (vol < -960) {
        vol = -960;
    }
    adx_player_set_level(g_aaa_pcm_handles[4], vol);
}

void aaa_audio_restore_bgm(void)
{
    if (g_aaa_bgm_fade != 0U) {
        return;
    }
    if (((const BrqPlayerWork *)g_aaa_sound_map_work)->silence_timer != 0U) {
        return;
    }
    adx_player_set_level(g_aaa_pcm_handles[4], ((Sint32)g_aaa_bgm_volume * 960) / 100 - 960);
}

void aaa_audio_reset_debug_state(void)
{
    Uint16 i;

    for (i = 0U; i <= 4U; i++) {
        g_aaa_debug_bank_delays[i] = 0U;
    }
    for (i = 0U; i <= 5U; i++) {
        g_aaa_debug_bank_state[i] = 0U;
    }
    g_aaa_debug_audio_state = 0U;
    g_aaa_debug_pan = 0;
    g_aaa_debug_sequence_state = 0U;
}

void aaa_audio_step_bank(Uint16 slot, Uint16 dir)
{
    if (dir == 0U) {
        if (g_aaa_debug_bank_delays[slot] == 0U) {
            return;
        }
        GFS_Close(g_aaa_bank_files[slot]);
        g_aaa_bank_files[slot] = NULL;
        g_aaa_debug_bank_delays[slot]--;
        aaa_sound_open_bank_cmd(g_aaa_debug_bank_commands[g_aaa_debug_bank_delays[slot]]);
    } else {
        if (g_aaa_debug_bank_delays[slot] == 31U) {
            return;
        }
        GFS_Close(g_aaa_bank_files[slot]);
        g_aaa_bank_files[slot] = NULL;
        g_aaa_debug_bank_delays[slot]++;
        aaa_sound_open_bank_cmd(g_aaa_debug_bank_commands[g_aaa_debug_bank_delays[slot]]);
    }
}

void aaa_audio_debug_command(Uint16 command)
{
    Uint16 i, delay;
    Uint8 pan;

    switch (command) {
    case AAA_DEBUG_PAN_DOWN:
        if (g_aaa_debug_pan > -15)
            g_aaa_debug_pan--;
        break;
    case AAA_DEBUG_PAN_UP:
        if (g_aaa_debug_pan < 15)
            g_aaa_debug_pan++;
        break;
    default:
        g_aaa_debug_pan = 0;
        break;
    }
    adx_player_set_pan(g_aaa_pcm_handles[0], 0, g_aaa_debug_pan);
    adx_player_set_pan(g_aaa_pcm_handles[1], 0, g_aaa_debug_pan);
    adx_player_set_pan(g_aaa_pcm_handles[2], 0, g_aaa_debug_pan);
    adx_player_set_pan(g_aaa_pcm_handles[3], 0, g_aaa_debug_pan);
    pan = ((Uint8)(g_aaa_debug_pan + 16) * 4) & 0xfc;
    for (i = 0; i < 5; i++) {
        SND_SetSequencePan(i, 0, pan);
        for (delay = 0; delay < 10000; delay++) {
        }
    }
}

void aaa_audio_nop(void)
{
}

__asm__(".balignw 4, 0");
