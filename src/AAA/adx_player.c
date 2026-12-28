#include "baroque/adx.h"
#include "baroque/audio.h"
#include "saturn/sh2.h"
#include "saturn/gfs.h"
#include "adx_player.h"

AdxPlayer g_adx_players[8] __attribute__((section(".cbss"))) = { 0 };

void adx_player_destroy(AdxPlayer *p);
void adx_player_stop(AdxPlayer *p);
void adxs_init(void);

void adx_player_noop(void)
{
}

void adx_player_reset_pool(void)
{
    adxs_init();
    memset(g_adx_players, 0, sizeof(g_adx_players));
}

void adx_player_init(void)
{
    adx_cd_init();
    adx_player_reset_pool();
}

void adx_player_init_dsp(void)
{
    adxs_init_dsp();
}

void adx_player_finish(void)
{
    Sint32 i;

    for (i = 0; i < 8; i++) {
        if (g_adx_players[i].used == 1) {
            adx_player_destroy(&g_adx_players[i]);
        }
    }
    adxs_finish_dsp();
}

void adx_player_set_command_mode(Sint32 mode)
{
    adxsnd_set_command_mode(mode);
}

AdxPlayer *adx_player_create(Uint8 *work, Sint32 sound_id, Sint32 channels, SoundPcmParam *prm)
{
    Sint32 i;
    AdxPlayer *p;
    AdxPlayerParams *params;

    for (i = 0; i < 8; i++) {
        if (!g_adx_players[i].used) {
            break;
        }
    }
    if (i == 8) {
        return NULL;
    }
    channels = channels > 2 ? 2 : channels;
    p = &g_adx_players[i];
    params = &p->params;
    params->buffer = NULL;
    params->size = 0;
    params->sectors = 0;
    params->channels = channels;
    params->work = work;
    params->samples = 8192;
    if (channels == 1) {
        params->stride = 0;
    } else {
        params->stride = 8224;
    }
    for (i = 0; i < channels; i++) {
        params->channel[i] = prm->data[i];
    }
    params->sound_id = sound_id;
    p->stream = NULL;
    p->work = NULL;
    p->file = NULL;
    p->mode = 1;
    p->started = 0;
    p->pan[0] = -128;
    p->pan[1] = -128;
    p->vsync_hz = 60;
    p->position = 0;
    p->rate = 75;
    p->threshold = 65;
    p->level = 0;
    p->error = 0;
    p->last_samples = 0;
    p->stalled_frames = 0;
    p->starved_frames = 0;
    p->enabled = 1;
    p->loop = 1;
    p->ended = 0;
    p->used = 1;
    return p;
}

void adx_player_destroy(AdxPlayer *p)
{
    if (p != NULL) {
        if (p->stream != NULL) {
            adxs_destroy(p->stream);
        }
        if (p->file != NULL) {
            GFS_Close(p->file);
        }
        memset(p, 0, sizeof(*p));
    }
}

void adx_player_set_buffer(AdxPlayer *p, Uint8 *buf, Sint32 size, Sint32 sectors)
{
    p->params.buffer = (Sint8 *)buf;
    p->params.size = size;
    p->params.sectors = sectors;
}

void adx_player_loop_memory(AdxPlayer *p)
{
    AdxStream *st = p->stream;
    Sint32 pos;

    if (p->loop && st != NULL) {
        pos = adxs_loop_start_sample(st);
        adxs_loop_end_sample(st);
        adxs_ring_buffer(st);
        adxs_seek_ring(st, pos);
        adxs_advance_write(st, p->params.size - pos);
    }
}

void adx_player_create_stream(AdxPlayer *p)
{
    Sint32 i;

    if (p->stream != NULL) {
        return;
    }
    p->stream = adxs_create(&p->params);
    if (p->stream == NULL) {
        return;
    }
    for (i = 0; i < 2; i++) {
        adxs_set_pan(p->stream, i, p->pan[i]);
    }
    adxs_set_vsync_hz(p->stream, p->vsync_hz);
    adxs_set_decoder_mode(p->stream, p->mode);
    p->position = 0;
    adxs_set_level(p->stream, p->level);
    adxs_start(p->stream);
    p->starved_frames = 0;
    p->stalled_frames = 0;
    adxs_enable_loop(p->stream, p->loop);
    p->ended = 0;
    p->byte_offset = 0;
}

void adx_player_start_file(AdxPlayer *p, GfsHandle *file)
{
    if (p->params.buffer != NULL) {
        adx_player_stop(p);
        p->file = file;
        adx_player_create_stream(p);
        p->state = ADX_PLAYER_STATE_PREFETCH;
        p->byte_offset = adx_file_position(file) * 2048;
        p->started = 1;
    }
}

void adx_player_start_sector(AdxPlayer *p, GfsHandle *file, Sint32 sector)
{
    if (p->params.buffer != NULL) {
        adx_player_stop(p);
        adx_file_stop_read(file);
        adx_file_reset_selector(file);
        if (sector < GFS_GetFileSectors(file)) {
            adx_file_seek(file, sector, 0);
            adx_player_start_file(p, file);
        }
    }
}

GfsHandle *adx_player_open_file(Sint32 file_id)
{
    GfsHandle *file = GFS_Open(file_id);
    Sint32 sectors, i, j;

    if (file == NULL) {
        return NULL;
    }
    adx_file_set_mode(file, 1);
    sectors = GFS_GetFileSectors(file);
    for (i = 0; i < 10000; i++) {
        if (adx_file_request_sectors(file, sectors) > 0) {
            break;
        }
        for (j = 0; j < 28000; j++) {
        }
    }
    adx_file_seek_transfer(file, 0, 0);
    return file;
}

GfsHandle *adx_player_open_name(const char *name)
{
    return adx_player_open_file(GFS_NameToId(name));
}

void adx_player_start_bank_entry(AdxPlayer *p, GfsHandle *file, Sint32 index)
{
    Sint32 header[512];
    Sint32 offset = 0;

    adx_file_seek_transfer(file, 0, 0);
    if (adx_file_read_sectors(file, 1, header, sizeof(header)) <= 0) {
        return;
    }
    /* Word 1 counts the (byte offset, size) pairs after the header. */
    if (index < header[1]) {
        offset = header[(index + 1) << 1];
    }
    adx_file_seek_transfer(file, offset / 2048, 0);
    if (p->params.buffer != NULL) {
        adx_player_stop(p);
        p->file = file;
        adx_player_create_stream(p);
        p->byte_offset = offset;
        p->state = ADX_PLAYER_STATE_FILE;
        p->started = 1;
    }
}

void adx_player_wrap_position(AdxPlayer *p)
{
    Sint32 pos;

    if (p->file != NULL && p->stream != NULL && adxs_loop_flag(p->stream) > 0 &&
        p->loop && adxs_status(p->stream) > 1) {
        pos = adxs_loop_start_sample(p->stream);
        if (p->position >= adxs_loop_end_sample(p->stream)) {
            p->position = pos;
        }
    }
}

void adx_player_prefetch(AdxPlayer *p)
{
    Sint32 count, start, end, remaining, sector, state;

    if (!p->file || !p->stream || adx_file_sector_count(p->file) >= p->threshold)
        return;
    state = adxs_status(p->stream);
    count = p->rate;
    if (state <= 1) {
        count = 25;
    } else if (adxs_loop_flag(p->stream) > 0 && p->loop) {
        start = (adxs_loop_start_sample(p->stream) + 2047) / 2048;
        end = (adxs_loop_end_sample(p->stream) + 2047) / 2048;
        remaining = end - adx_file_position(p->file);
        sector = p->byte_offset / 2048;
        remaining += sector;
        start += sector;
        count = remaining < count ? remaining : count;
        if (count == 0)
            adx_file_seek(p->file, start, 0);
    }
    adx_file_request_below_threshold(p->file, count, p->rate, p->threshold);
}

void adx_player_play_file(AdxPlayer *p, Sint32 file_id)
{
    Uint32 mask, sr;

    if (p->params.buffer != NULL) {
        adx_player_stop(p);
        mask = (sh2_get_sr() & 0xf0) >> 4;
        sh2_set_imask(15);
        p->file_id = file_id;
        p->file = GFS_Open(file_id);
        if (p->file == NULL) {
            return;
        }
        adx_player_prefetch(p);
        sr = sh2_get_sr();
        sr &= ~0xf0UL;
        sr |= mask << 4;
        sh2_set_sr(sr);
        adx_player_create_stream(p);
        p->state = ADX_PLAYER_STATE_STOP;
        p->started = 1;
    }
}

void adx_player_play_name(AdxPlayer *p, const char *name)
{
    Sint32 id = GFS_NameToId(name);

    if (id >= 0) {
        adx_player_play_file(p, id);
    }
}

/* Memory archives start with a magic and count, followed by offset/size pairs. */
void adx_player_play_memory_entry(AdxPlayer *p, Sint32 *archive, Sint32 index)
{
    Sint32 size, offset;
    Uint8 *data;

    if (index >= archive[1])
        return;
    adx_player_stop(p);
    offset = archive[2 + index * 2];
    size = archive[3 + index * 2];
    data = (Uint8 *)archive + offset;
    size = (size + 2047) / 2048 * 2048;
    p->params.buffer = (Sint8 *)data;
    p->params.size = size;
    p->params.sectors = 0;
    adx_player_create_stream(p);
    if (p->stream != NULL) {
        adxs_set_sector_size(p->stream, 1);
        adxs_advance_write(p->stream, size);
        adxs_set_loop_callback(p->stream, adx_player_loop_memory, p);
    }
    p->state = ADX_PLAYER_STATE_MEMORY;
    p->started = 1;
}

void adx_player_stop(AdxPlayer *p)
{
    p->started = 0;
    if (p->stream != NULL) {
        adxs_stop(p->stream);
        adxs_destroy(p->stream);
        p->stream = NULL;
    }
    if (p->state == ADX_PLAYER_STATE_STOP && p->file != NULL) {
        GFS_Close(p->file);
        p->file = NULL;
    }
    if (p->state == ADX_PLAYER_STATE_MEMORY) {
        p->params.buffer = NULL;
    }
    p->ended = 0;
}

void adx_player_toggle_pause(AdxPlayer *p)
{
    if (p->stream != NULL) {
        adxs_toggle_pause(p->stream);
    }
}

Sint32 adx_player_status(AdxPlayer *p)
{
    if (p->stream != NULL) {
        return adxs_status(p->stream);
    }
    if (p->ended == 1) {
        return 5;
    }
    return 0;
}

void adx_player_get_time(AdxPlayer *p, Sint32 *time, Sint32 *scale)
{
    if (p->stream != NULL) {
        adxs_get_time(p->stream, time, scale);
    } else {
        *time = 0;
        *scale = 1;
    }
}

Sint32 adx_player_total_samples(AdxPlayer *p)
{
    return p->stream ? adxs_get_total_smpl(p->stream) : 0;
}

Sint32 adx_player_sample_rate(AdxPlayer *p)
{
    return p->stream ? adxs_get_sfreq(p->stream) : 0;
}

Sint32 adx_player_is_ready(AdxPlayer *p)
{
    return p->stream ? adxs_is_ready(p->stream) : 0;
}

Sint32 adx_player_has_ended(AdxPlayer *p)
{
    if (adx_player_status(p) == 5) {
        return 1;
    }
    return 0;
}

void adx_player_set_pan(AdxPlayer *p, Sint32 ch, Sint32 pan)
{
    if (ch < 2) {
        if (p->stream != NULL) {
            adxs_set_pan(p->stream, ch, pan);
        }
        p->pan[ch] = pan;
    }
}

Sint32 adx_player_get_pan(AdxPlayer *p, Sint32 channel)
{
    return p->stream ? adxs_get_pan(p->stream, channel) : p->pan[channel];
}

void adx_player_set_level(AdxPlayer *p, Sint32 level)
{
    if (level > 0) {
        level = 0;
    } else if (level < -959) {
        level = -959;
    }
    if (p->stream != NULL) {
        adxs_set_level(p->stream, level);
    }
    p->level = level;
}

Sint32 adx_player_get_level(AdxPlayer *p)
{
    return p->level;
}

void adx_player_set_vsync_hz(AdxPlayer *p, Sint32 hz)
{
    p->vsync_hz = hz;
    if (p->stream != NULL) {
        adxs_set_vsync_hz(p->stream, hz);
    }
}

void adx_player_set_mode(AdxPlayer *p, Sint32 mode)
{
    p->mode = mode;
    if (p->stream != NULL) {
        adxs_set_decoder_mode(p->stream, mode);
    }
}

Sint32 adx_player_get_error(AdxPlayer *p)
{
    return p->error;
}

void adx_player_clear_error(AdxPlayer *p)
{
    p->error = 0;
}

void adx_player_restart_stream(AdxPlayer *p)
{
    Sint32 offset = p->byte_offset;
    Sint32 sector = offset / 2048;

    adxs_stop(p->stream);
    adxs_destroy(p->stream);
    p->stream = NULL;
    adx_file_stop_read(p->file);
    adx_file_seek(p->file, sector, 0);
    adx_player_create_stream(p);
    p->byte_offset = offset;
}

void adx_player_update(AdxPlayer *p)
{
    AdxStream *st;
    Sint32 state, samples, free_bytes, sectors, available;
    Sint32 start, end, size, bytes;
    Sint8 *buffer;

    if (p->started != 1)
        return;
    if (p->stream) {
        st = p->stream;
        state = adxs_status(st);
        if (state == 5 || state == 0) {
            adx_player_stop(p);
            if (state == 5)
                p->ended = 1;
            if (p->state == ADX_PLAYER_STATE_STREAM)
                GFS_SeekFile(p->work, 0, 0);
        }

        /* Time the decoder and the compressed input separately. */
        if (state == 3) {
            samples = adxs_decoded_samples(st);
            if (p->last_samples == samples) {
                p->stalled_frames++;
                if (p->stalled_frames > p->vsync_hz)
                    p->error = -2;
            } else {
                p->stalled_frames = 0;
            }
            p->last_samples = samples;
            if (p->error) {
                if (p->enabled == 1 || p->enabled == 2)
                    adx_player_stop(p);
                if (p->enabled) {
                    p->error = 0;
                    p->starved_frames = 0;
                }
            }
        } else {
            p->stalled_frames = 0;
        }
        if (state >= 1 && state <= 3 && adxs_ring_size(st) - adxs_write_space(st) < 64) {
            p->starved_frames++;
            if (state == 3) {
                if (p->starved_frames > p->vsync_hz)
                    p->error = -1;
            } else if (p->starved_frames > 5 * p->vsync_hz) {
                p->error = -1;
            }
            if (p->error) {
                if (p->enabled == 1)
                    adx_player_stop(p);
                else if (p->enabled == 2)
                    adx_player_restart_stream(p);
                if (p->enabled) {
                    p->error = 0;
                    p->starved_frames = 0;
                }
            }
        } else {
            p->starved_frames = 0;
        }
    }

    /* A timeout may have stopped the player or closed its file. */
    if (p->started != 1 || !p->file)
        return;
    if (p->state == ADX_PLAYER_STATE_FILE) {
        adx_player_wrap_position(p);
        adx_file_seek_transfer(p->file, (p->byte_offset + p->position) / 2048, 0);
    } else {
        adx_player_prefetch(p);
    }
    free_bytes = adxs_write_space(p->stream);
    sectors = adx_file_sector_count(p->file);
    if (free_bytes >= 2048 && sectors > 0) {
        end = adxs_loop_end_sample(p->stream);
        buffer = adxs_write_ptr(p->stream, &size);
        /* Only feed whole sectors that fit before the ring wraps. */
        available = size / 2048;
        if (sectors > available)
            sectors = available;
        bytes = adx_file_read_sectors(p->file, sectors, buffer, size);
        sectors = (bytes + 2047) / 2048;
        bytes = sectors * 2048;
        p->position += bytes;
        if (p->position >= end) {
            start = adxs_loop_start_sample(p->stream);
            p->position = start + (p->position - end) / 2048 * 2048;
        }
        adxs_advance_write(p->stream, bytes);
    }
}

Sint32 adx_player_mask_interrupts(void)
{
    Sint32 mask = (sh2_get_sr() & 0xf0) >> 4;

    sh2_set_sr(sh2_get_sr() | 0xf0);
    return mask;
}

void adx_player_restore_interrupts(Sint32 mask)
{
    Uint32 sr = sh2_get_sr();

    sr &= ~0xf0UL;
    sr |= (Uint32)mask << 4;
    sh2_set_sr(sr);
}

void adx_player_update_all(void)
{
    Sint32 i;
    Sint32 mask = adx_player_mask_interrupts();

    for (i = 0; i < 8; i++) {
        AdxPlayer *p = &g_adx_players[i];

        if (p->used == 1) {
            adx_player_update(p);
        }
    }
    adxs_exec_server();
    adx_player_restore_interrupts(mask);
    adx_file_recover_drive();
}

void adx_player_set_enabled(AdxPlayer *p, Uint8 enabled)
{
    p->enabled = enabled;
}

void adx_player_set_levels(AdxPlayer *p, Sint32 rate, Sint32 threshold)
{
    if (rate >= 1 && rate <= 200)
        p->rate = rate;
    if (threshold >= 1 && threshold <= 200)
        p->threshold = threshold;
}

void adx_player_get_levels(const AdxPlayer *p, Sint32 *rate, Sint32 *threshold)
{
    if (rate != NULL)
        *rate = p->rate;
    if (threshold != NULL)
        *threshold = p->threshold;
}

Sint32 adx_player_buffered_sectors(AdxPlayer *p)
{
    return p->file ? adx_file_sector_count(p->file) : 0;
}

Bool adx_player_has_enough_data(AdxPlayer *p)
{
    GfsHandle *file;
    Sint32 state;

    if (p == NULL) {
        return TRUE;
    }
    file = p->file;
    state = adx_player_status(p);
    if (state != 3 && state != 4) {
        return TRUE;
    }
    if (!adxs_loop_flag(p->stream) && file != NULL &&
        adx_file_position(file) >= GFS_GetFileSectors(file)) {
        return TRUE;
    }
    if (adx_player_buffered_sectors(p) >= p->threshold) {
        return TRUE;
    }
    return FALSE;
}

Sint32 adx_player_loop_count(AdxPlayer *p)
{
    return p->stream ? adxs_get_loop_count(p->stream) : 0;
}

void adx_player_set_loop(AdxPlayer *p, Sint32 loop)
{
    p->loop = loop;
    if (p->stream != NULL) {
        adxs_enable_loop(p->stream, loop);
    }
}

void adx_player_noop_callback(AdxPlayer *player)
{
}

void adxs_init(void)
{
    memset(g_adx_streams, 0, sizeof(g_adx_streams));
    adxb_init_pool();
    adxsnd_init();
    adx_ring_init();
    adx_scmd_init();
}
