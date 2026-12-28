#if !defined(BAROQUE_ADX_H)
#define BAROQUE_ADX_H

#include "saturn/types.h"
#include "baroque/sys.h"

/* SCSP filter template used by the ADX sound output stage. */
typedef struct ScspDspFilterStep {
    Uint16 temp_slot;
    Uint16 coef;
    Uint16 mixs;
    Uint16 efreg;
} ScspDspFilterStep;

enum {
    SCSP_DSP_FILTER_STEPS = 6,
    SCSP_DSP_FILTER_WORDS = 4
};

/* ADX decoder and player state values carried in the middleware work blocks. */
enum {
    ADXB_STAT_STOP = 0,
    ADXB_STAT_START = 1,
    ADXB_STAT_BUSY = 2,
    ADXB_STAT_END = 3,
    ADXPD_STAT_STOP = 0,
    ADXPD_STAT_START = 1,
    ADXPD_STAT_BUSY = 2,
    ADXPD_STAT_END = 3,
    ADXPD_UNUSED = 0,
    ADXPD_USED = 1,
    ADXPD_MODE_DSP = 1,
    ADX_PLAYER_STATE_STREAM = 1,
    ADX_PLAYER_STATE_STOP = 0,
    ADX_PLAYER_STATE_MEMORY = 2,
    ADX_PLAYER_STATE_FILE = 3,
    ADX_PLAYER_STATE_PREFETCH = 4,
    ADX_PLAYER_STATUS_STOP = 0,
    ADX_PLAYER_STATUS_START = 1,
    ADX_PLAYER_STATUS_READY = 2,
    ADX_PLAYER_STATUS_PLAYING = 3,
    ADX_PLAYER_STATUS_END = 5
};

/*
 * CRI ADX sound middleware domain types and interfaces.
 */

/* Forward declarations for cross-referencing CRI ADX subsystems */
struct AdxPlayer;
struct AdxRingBuf;
struct AdxBasic;
struct AdxPd;
struct AdxDspSlot;
struct AdxSnd;
struct AdxDec;
struct AdxTalk;
struct AdxFile;

/* CRI ADX bitstream ring buffer (36 bytes, 16-slot pool) */
typedef struct AdxRingBuf {
    Sint32 used;     /* +0x00 Allocation flag (1 = active) */
    Sint32 ndata;    /* +0x04 Valid bytes currently stored */
    Sint32 wpos;     /* +0x08 Write cursor offset */
    Sint32 rpos;     /* +0x0C Read cursor offset */
    Sint8 *buf;      /* +0x10 Ring buffer base address */
    Sint32 bsize;    /* +0x14 Usable ring buffer size in bytes */
    Sint32 xsize;    /* +0x18 Trailing wrap-around mirror zone size */
    Sint32 mode;     /* +0x1C 0 = overwrite on overflow, 1 = clamp writes to free space */
    Sint32 overflow; /* +0x20 Non-zero if a write overflow occurred */
} AdxRingBuf;

/* Embedded ADXB decode/transfer parameter block (at AdxBasic + 0x50) */
typedef struct AdxBasicXfer {
    void   *in_buf;        /* +0x00 (+0x50) Input ADX bitstream pointer */
    Sint32  in_bytes;      /* +0x04 (+0x54) Input byte count (aligned) */
    Sint32  dec_nch;       /* +0x08 (+0x58) Channel count (1 = mono, 2 = stereo) */
    Sint32  blk_bytes;     /* +0x0C (+0x5C) Input bytes per ADX block */
    Sint32  blk_smpl;      /* +0x10 (+0x60) Output PCM samples per block */
    Sint16 *out_buf;       /* +0x14 (+0x64) Output PCM ring buffer pointer */
    Sint32  out_max_smpl;  /* +0x18 (+0x68) Output ring max samples */
    Sint32  out_dist;      /* +0x1C (+0x6C) Stereo right-channel sample stride */
    Sint32  out_wpos;      /* +0x20 (+0x70) Current output write sample index */
    Sint32  out_req_smpl;  /* +0x24 (+0x74) Requested samples to decode */
    Sint32  out_skip_smpl; /* +0x28 (+0x78) Leading/boundary samples to skip */
} AdxBasicXfer;

typedef void (*AdxBasicGetCb)(void *obj, Sint32 *wpos, Sint32 *req_smpl, Sint32 *skip_smpl);
typedef void (*AdxBasicDoneCb)(void *obj, Sint32 nbyte, Sint32 nsmpl);

/* CRI ADX Basic Decoder handle (168 bytes, 8-slot pool) */
typedef struct AdxBasic {
    Sint16         used;           /* +0x00 Allocation flag (1 = active) */
    Sint16         format;         /* +0x02 Header format code (1 = ADX) */
    Sint32         stat;           /* +0x04 Decoder state (0=stop, 1=exec, 2=busy, 3=end) */
    struct AdxPd  *pd;             /* +0x08 Low-level ADXPD packet decoder handle */
    Sint8          code_type;      /* +0x0C Encoding type */
    Sint8          bit_depth;      /* +0x0D Sample bit depth */
    Sint8          nch;            /* +0x0E Channel count */
    Sint8          blk_bytes;      /* +0x0F Input bytes per block */
    Sint32         blk_smpl;       /* +0x10 Output samples per block */
    Sint32         sfreq;          /* +0x14 Sample frequency (Hz) */
    Sint32         total_smpl;     /* +0x18 Total sample count */
    Sint16         cutoff;         /* +0x1C Cutoff frequency */
    Sint32         lp_ins;         /* +0x20 Loop inserted samples */
    Sint16         lp_flg;         /* +0x24 Loop enable flag */
    Sint16         lp_type;        /* +0x26 Loop type */
    Sint32         lp_start_smpl;  /* +0x28 Loop start sample */
    Sint32         lp_start_byte;  /* +0x2C Loop start byte offset */
    Sint32         lp_end_smpl;    /* +0x30 Loop end sample */
    Sint32         lp_end_byte;    /* +0x34 Loop end byte offset */
    Sint32         max_nch;        /* +0x38 Max channels (2) */
    Sint16        *pcm_buf;        /* +0x3C Output PCM buffer base */
    Sint32         pcm_buf_smpl;   /* +0x40 PCM ring buffer capacity in samples */
    Sint32         pcm_buf_dist;   /* +0x44 PCM stereo channel stride in samples */
    Sint16         filter_k0;      /* +0x48 ADX IIR filter coefficient 0 */
    Sint16         filter_k1;      /* +0x4A ADX IIR filter coefficient 1 */
    Uint8          dec_work[4];    /* +0x4C..+0x4F Decoder state work */
    AdxBasicXfer   xfer;           /* +0x50..+0x7B Current decode transfer params */
    Sint16         xfer_k0;        /* +0x7C Transfer filter coefficient 0 */
    Sint16         xfer_k1;        /* +0x7E Transfer filter coefficient 1 */
    Uint8         *dec_work_ptr;   /* +0x80 Pointer to dec_work */
    Sint32         dec_total_smpl; /* +0x84 Cumulative decoded samples */
    AdxBasicGetCb  cb_get;         /* +0x88 Output buffer query callback */
    void          *cb_get_obj;     /* +0x8C Output buffer query object */
    AdxBasicDoneCb cb_done;        /* +0x90 Decode completion callback */
    void          *cb_done_obj;    /* +0x94 Decode completion object */
    Sint32         out_wpos;       /* +0x98 Default output write cursor */
    Sint32         last_smpl;      /* +0x9C Samples decoded in last batch */
    Sint32         last_bytes;     /* +0xA0 Input bytes consumed in last batch */
    Sint32         dec_state;      /* +0xA4 Decoder reset state */
} AdxBasic;

/* CRI ADX Basic Decoder creation parameters (passed to adxb_create) */
typedef struct AdxBasicPrm {
    unsigned char pad_00[20]; /* Unused creation prefix */
    Sint16 *pcm_buf;       /* +0x14 Output PCM ring buffer pointer */
    Sint32  pcm_buf_smpl;  /* +0x18 PCM ring buffer capacity in samples */
    Sint32  pcm_buf_dist;  /* +0x1C Stereo right-channel stride in samples */
} AdxBasicPrm;

/* CRI ADX SCSP Sound Output handle (60 bytes, 8-slot pool) */
typedef struct AdxSnd {
    Sint8   used;       /* +0x00 Allocation flag (1 = active) */
    Sint8   bits;       /* +0x01 PCM sample width (8 or 16) */
    Sint8   id;         /* +0x02 SCSP PCM stream slot ID (0..7) */
    Sint8   nch;        /* +0x03 Channel count (1 = mono, 2 = stereo) */
    Sint32  stat;       /* +0x04 Playback state (0 = stop, 1 = playing) */
    Sint8   mixs[2];    /* +0x08 SCSP DSP MIXS channel per L/R */
    Uint8   ef_pan[2];  /* +0x0A Packed (mixs << 3) | ef_level per L/R */
    Sint8  *buf8;       /* +0x0C 8-bit PCM sound RAM ring buffer */
    Sint16 *buf16;      /* +0x10 16-bit PCM sound RAM ring buffer */
    Sint32  buf_smpl;   /* +0x14 PCM ring capacity in samples (4096-aligned) */
    Sint32  buf_dist;   /* +0x18 Stereo R-channel stride (buf_smpl + 32) */
    Sint32  nsmpl;      /* +0x1C Valid PCM samples buffered */
    Sint32  wpos;       /* +0x20 PCM write sample cursor */
    Sint32  rpos;       /* +0x24 Last read SCSP play sample cursor */
    Sint32  clear_rem;  /* +0x28 Remaining silence samples to zero */
    Sint32  clear_unit; /* +0x2C Max silence samples zeroed per tick */
    Uint16  cmd_prm[6]; /* +0x30..+0x3B SCSP 68k start/param command words */
} AdxSnd;

typedef void (*AdxStreamLoopCb)(struct AdxPlayer *player);

/* CRI ADX Stream Player handle (96 bytes, 16-slot pool) */
typedef struct AdxStream {
    Sint8            used;           /* +0x00 Allocation flag (1 = active) */
    Sint8            stat;           /* +0x01 State (0=stop,1=decinfo,2=prep,3=play,4=decend,5=playend) */
    Sint8            open_mode;      /* +0x02 Stream open mode */
    Sint8            pause_flg;      /* +0x03 Pause flag */
    Sint8            stop_req;       /* +0x04 Stop request flag */
    Sint8            ready_flg;      /* +0x05 Prebuffer ready flag */
    Sint8            loop_en;        /* +0x06 Loop enable flag */
    AdxRingBuf      *ring;           /* +0x08 Bitstream ring buffer */
    AdxBasic        *adxb;           /* +0x0C ADXB decoder handle */
    AdxSnd          *snd;            /* +0x10 ADXSND SCSP output handle */
    Sint8           *filter[2];      /* +0x14 SCSP DSP de-emphasis filter pointers */
    Sint16           max_nch;        /* +0x1C Max output channels */
    Sint16           vol;            /* +0x1E Output volume */
    Sint16           pan[2];         /* +0x20 Pan per channel (-128 = auto) */
    Sint32           prep_smpl;      /* +0x24 Prebuffer sample threshold */
    Sint32           vsync_hz;       /* +0x28 Server tick rate (Hz) */
    Sint32           total_dec_smpl; /* +0x2C Cumulative decoded samples */
    Sint32           last_rpos;      /* +0x30 Last observed SCSP play cursor */
    Sint32           last_time;      /* +0x34 Last reported play position */
    Sint32           interp_smpl;    /* +0x38 Sub-block play position interpolation */
    Sint32           smpl_per_tick;  /* +0x3C Samples per server tick */
    Sint32           cur_smpl;       /* +0x40 Current stream sample offset */
    Sint32           cur_byte;       /* +0x44 Current stream byte offset */
    Sint32           sector_size;    /* +0x48 Loop alignment unit in bytes */
    Sint32           lp_skip_bytes;  /* +0x4C Loop boundary skip bytes */
    Sint16           underrun_flg;   /* +0x50 Ring buffer underrun flag (-1/0) */
    Sint16           underrun_cnt;   /* +0x52 Consecutive underrun ticks */
    AdxStreamLoopCb  lp_cb;          /* +0x54 Loop callback */
    struct AdxPlayer *lp_cb_obj;     /* +0x58 Loop callback object */
    Sint32           lp_cnt;         /* +0x5C Loop counter */
} AdxStream;

/* CRI ADX SCU-DSP hardware decode slot (24 bytes, 8-slot pool) */
typedef struct AdxDspSlot {
    Sint32 src_word;   /* +0x00 Bitstream address ((addr | 0x20000000) >> 2), -1 = idle */
    Sint32 nblk;       /* +0x04 ADX blocks to decode */
    Sint32 dst_l_word; /* +0x08 Left PCM output word address */
    Sint32 dst_r_word; /* +0x0C Right PCM output word address */
    Sint32 stride;     /* +0x10 Output stride (32 = mono, 16 = stereo) */
    Sint32 rem;        /* +0x14 Remaining blocks (-1 initial) */
} AdxDspSlot;

/* CRI ADX Packet Decoder handle (40 bytes, 8-slot pool) */
typedef struct AdxPd {
    Sint32  used;   /* +0x00 Allocation flag (1 = active) */
    Sint32  id;     /* +0x04 Slot index (0..7) */
    Sint32  mode;   /* +0x08 Decode mode (1 = SCU-DSP, 0 = CPU) */
    Sint32  stat;   /* +0x0C State (0 = stop, 1 = start, 2 = busy, 3 = end) */
    Sint32  ndec;   /* +0x10 Blocks decoded in last batch */
    Sint32  nch;    /* +0x14 Channel count (1 = mono, 2 = stereo) */
    void   *in_buf; /* +0x18 Input ADX bitstream pointer */
    Sint32  nblk;   /* +0x1C Input block count */
    Sint16 *out_l;  /* +0x20 Left PCM output pointer */
    Sint16 *out_r;  /* +0x24 Right PCM output pointer */
} AdxPd;

/* CRI ADX file header binary layout (44+ bytes, big-endian, magic 0x8000) */
typedef struct AdxHdrRaw {
    Uint16 magic;         /* +0x00 0x8000 */
    Sint16 data_off;      /* +0x02 Offset from byte 4 to ADX data */
    Sint8  code_type;     /* +0x04 Encoding type (3 = standard ADX) */
    Sint8  blk_bytes;     /* +0x05 Bytes per block (18) */
    Sint8  bit_depth;     /* +0x06 Sample bit depth (4) */
    Sint8  nch;           /* +0x07 Channel count (1 or 2) */
    Sint32 sfreq;         /* +0x08 Sample rate (Hz) */
    Sint32 total_smpl;    /* +0x0C Total samples */
    Sint16 cutoff;        /* +0x10 High-pass cutoff frequency */
    unsigned char pad_12[2];
    Sint16 lp_ins;        /* +0x14 Loop inserted samples */
    Sint16 lp_flg;        /* +0x16 Loop enabled (1) */
    unsigned char pad_18[2];
    Sint16 lp_type;       /* +0x1A Loop type */
    Sint32 lp_start_smpl; /* +0x1C Loop start sample */
    Sint32 lp_start_byte; /* +0x20 Loop start byte */
    Sint32 lp_end_smpl;   /* +0x24 Loop end sample */
    Sint32 lp_end_byte;   /* +0x28 Loop end byte */
} AdxHdrRaw;

/* CRI ADX CD-block file handle (alias of GfsHandle, 68 bytes = 0x44) */
typedef GfsHandle AdxCdHandle;

/* Resident CRI ADX global pools & state */
extern Sint32      g_adx_command_mode;     /* SCSP command mode */
extern volatile Uint8 *g_adx_command_status; /* Command status byte */
extern Uint8      *g_adx_command_request;     /* Command request byte */
extern Sint32      g_adx_command_lock;     /* SCSP command queue lock flag */
extern Uint32      g_adx_dsp_program[];   /* SCU-DSP ADX decoder microcode (256 words) */
extern Sint32      g_adx_dsp_complete;     /* SCU-DSP ready/complete flag */
extern ScspDspFilterStep g_adx_filter_template[SCSP_DSP_FILTER_STEPS]; /* SCSP DSP filter MPRO template */
extern Sint32      g_adx_next_stream_id;     /* Next unique ADX CD stream ID */
extern Sint32      g_adx_cd_error;     /* ADX CD fatal error / timeout flag */
extern Sint32      g_adx_cd_trace_cursor;                  /* ADX CD trace ring cursor */
extern Sint32      g_adx_cd_transfer_active;     /* CD transfer in progress */
extern AdxStream   g_adx_streams[16]; /* ADX stream handle pool (16 x 96 B = 1536 B) */
extern AdxSnd      g_adx_sound_pool[8];  /* ADX SCSP output pool (8 x 60 B = 480 B) */
extern AdxBasic    g_adxb_pool[8];                         /* ADXB handle pool (8 x 168 B) */
extern AdxRingBuf  g_adx_ring_pool[16]; /* ADX ring buffer pool (16 x 36 B = 576 B) */
extern Sint32      g_adx_dsp_prefix_blocks[8];  /* SCU-DSP pre-decoded unaligned block count */
extern AdxDspSlot  g_adx_dsp_slots[8];                     /* SCU-DSP decode slot table (8 x 24 B = 192 B) */
extern Sint8       g_adx_temp_usage[128];/* SCSP DSP TEMP register usage bitmap */
extern Sint8       g_adx_effect_usage[16]; /* SCSP DSP EFREG usage bitmap */
extern Sint8       g_adx_mix_usage[16]; /* SCSP DSP MIXS usage bitmap */
extern AdxPd       g_adx_packet_decoders[8];  /* ADXPD packet decoder pool (8 x 40 B = 320 B) */
extern Sint32      g_adx_read_fad;     /* Active ADX CD read start FAD */
extern Sint32      g_adx_read_stream_id;     /* Active ADX CD stream ID */
extern Sint32      g_adx_cd_trace[256];                    /* ADX CD read/stop trace ring buffer */
extern Sint32      g_adx_read_sectors;     /* Active ADX CD read sector count */
extern AdxCdHandle g_adx_cd_files[16];                     /* ADX CD file handle pool (16 x 68 B = 1088 B) */
extern Sint32      g_adx_read_filter;     /* Active ADX CD filter number */

/* Cygnus C runtime memory helpers */
extern void *memset(void *dst, int c, unsigned int n);
extern void *memcpy(void *dst, const void *src, unsigned int n);

/* External SBL / SCU-DSP / CDC / ASM ADX routines */
extern Sint32 adxs_lock(AdxStream *st);
extern void   adxs_unlock(AdxStream *st, Sint32 imask);
extern Uint16 adxsnd_pitch(Sint32 sfreq);
extern Sint32 adxsnd_command_ready(void);
extern AdxSnd *adxsnd_alloc(void);
extern void   adxsnd_release(AdxSnd *snd);
extern void   adxsnd_copy_words(Uint32 *dst, const Uint32 *src, Sint32 nbyte);
extern void   adxsnd_advance_write_cursor(AdxSnd *snd, Sint32 nsmpl);
extern void   adxsnd_clear_played_samples(AdxSnd *snd);
extern Sint32 adxb_get_output_window(AdxBasic *adxb, Sint32 *wpos, Sint32 *req, Sint32 *skip);
extern Sint32 adx_scmd_reserve(Sint32 ncmd);
extern void   adx_scmd_exec(void);
extern void   adx_dsp_prepare_stereo(Sint32 ch, void *in_buf, Sint32 nblk, Sint16 *out_l, Sint16 *out_r);
extern void   adx_scsp_set_filter_rate(Sint8 *mpro, Sint32 sfreq);
extern Sint32 adxpd_decode_stereo(struct AdxPd *pd, void *in_buf, Sint32 nblk_right, Sint16 *out_l, Sint16 *out_r);
extern Sint32 adx_parse_header(const AdxHdrRaw *buf, Sint32 nbyte, Sint16 *hdr_size,
                           Sint8 *code_type, Sint8 *bit_depth, Sint8 *blk_bytes,
                           Sint8 *nch, Sint32 *sfreq, Sint32 *total_smpl,
                           Sint32 *blk_smpl);
extern Sint32 adx_parse_cutoff(const AdxHdrRaw *buf, Sint32 nbyte, Sint16 *cutoff);
extern Sint32 adx_parse_loop(const AdxHdrRaw *buf, Sint32 nbyte, Sint32 *lp_ins,
                           Sint16 *lp_flg, Sint16 *lp_type, Sint32 *lp_start_smpl,
                           Sint32 *lp_start_byte, Sint32 *lp_end_smpl,
                           Sint32 *lp_end_byte);
extern Sint32 adx_unpack_mono(void *in_buf, Sint32 nblk, Sint16 *out_l);
extern Sint32 adx_unpack_stereo(void *in_buf, Sint32 nblk, Sint16 *out_l, Sint16 *out_r);
extern void   DSP_LoadProgram(Uint8 address, const Uint32 *src, Uint16 words);
extern void   DSP_WriteData(Uint8 address, const Uint32 *src, Uint16 words);
extern void   DSP_ReadData(Uint32 *dst, Uint8 address, Uint16 words);
extern void   DSP_Start(Uint8 address);
extern void   DSP_Stop(void);
extern Bool   DSP_CheckEnd(void);

/* CRI ADX SCSP & SCU-DSP Driver API */
extern void   adx_scmd_init(void);
extern Sint32 adx_scmd_reserve(Sint32 ncmd);
extern Sint32 adx_scmd_send(const Uint16 *cmd);
extern void   adx_scmd_exec(void);
extern void   adx_dsp_init(void);
extern void   adx_dsp_finish(void);
extern void   adx_dsp_entry_mono(Sint32 ch, void *in_buf, Sint32 nblk, Sint16 *out_l);
extern void   adx_dsp_start(void);
extern Sint32 adx_dsp_check_end(void);
extern Sint32 adx_dsp_get_num_blk(Sint32 ch);
extern void   adx_dsp_reset(Sint32 ch);
extern void   adx_scsp_scan_temp(const Sint8 *mpro, Sint8 *used_map);
extern void   adx_scsp_scan_mixs(const Sint8 *mpro, Sint8 *used_map);
extern void   adx_scsp_scan_efreg(const Sint8 *mpro, Sint8 *used_map);
extern void   adx_scsp_scan_all(const Sint8 *mpro);
extern Sint32 adx_scsp_alloc_temp(Sint32 count);
extern void   adx_scsp_patch_filter(Sint8 *dst, Sint32 mixs, Sint32 efreg, Sint8 delay_a,
                                    Sint8 delay_b, Sint8 delay_c, Sint8 tap_a, Sint8 tap_b,
                                    Sint8 tap_c, Sint8 tap_d);
extern Sint32 adx_scsp_sfreq_to_coef(Sint32 sfreq);
extern void   adx_scsp_init_coefs(Uint16 *coef_ram);
extern Sint8 *adx_scsp_find_filter(Sint32 mixs);

/* CRI ADX Packet Decoder & Header Parser API */
extern void   adxpd_init(void);
extern AdxPd *adxpd_create(void);
extern void   adxpd_destroy(AdxPd *pd);
extern void   adxpd_set_mode(AdxPd *pd, Sint32 mode);
extern Sint32 adxpd_get_stat(const AdxPd *pd);
extern Sint32 adxpd_entry_mono(AdxPd *pd, void *in_buf, Sint32 nblk, Sint16 *out_l);
extern void   adxpd_start(AdxPd *pd);
extern void   adxpd_stop(AdxPd *pd);
extern void   adxpd_reset(AdxPd *pd);
extern Sint32 adxpd_get_num_blk(const AdxPd *pd);
extern void   adxpd_exec_cpu(AdxPd *pd);
extern void   adxpd_exec_dsp(AdxPd *pd);
extern void   adxpd_exec_server(void);

/* CRI ADX CD-Block Driver API */
extern Sint32 adx_cd_lock(void);
extern void   adx_cd_unlock(Sint32 imask);
extern void   adx_cd_wait_ms(Sint32 ms);
extern Sint32 adx_cd_wait_hirq(Sint32 mask);
extern Sint32 adx_cd_get_stat(Sint32 *fad_out);
extern Sint32 adx_cd_set_filter(Sint32 unused, Sint32 flt, Sint32 cond, Sint32 sub);
extern Sint32 adx_cd_reset_filter(Sint32 unused, Sint32 flt);
extern Sint32 adx_cd_connect_cd(Sint32 flt);
extern Sint32 adx_cd_check_stop(Sint32 flt, Sint32 fad, Sint32 nsct);
extern Sint32 adx_cd_get_fad(Sint32 id);
extern Sint32 adx_cd_alloc_id(void);
extern void   adx_cd_init(void);

/* CRI ADX SCSP Sound Output API */
extern void    adxsnd_init(void);
extern void    adxsnd_fill16(Sint16 *dst, Sint16 val, Sint32 count);
extern void    adxsnd_clear_pcm(AdxSnd *snd, Sint32 pos, Sint32 count);
extern Sint32  adxsnd_get_play_pos(const AdxSnd *snd);
extern void    adxsnd_set_play_pos(const AdxSnd *snd, Sint32 pos);
extern Sint32  adxsnd_get_write_space(AdxSnd *snd, Sint32 *len_out, void **ptr_l, void **ptr_r);
extern Sint32  adxsnd_write_pcm(AdxSnd *snd, const void *src, Sint32 nsmpl);
extern void    adxsnd_start_clear(AdxSnd *snd);
extern Sint32  adxsnd_start(AdxSnd *snd);
extern void    adxsnd_stop(AdxSnd *snd);
extern void    adxsnd_set_out_pan(AdxSnd *snd, Sint32 ch, Sint32 vol, Sint32 pan);
extern Sint32  adxsnd_get_nsmpl(const AdxSnd *snd);
extern Sint32  adxsnd_get_space(const AdxSnd *snd);
extern Sint32  adxsnd_get_wpos(const AdxSnd *snd);
extern Sint32  adxsnd_get_rpos(const AdxSnd *snd);
extern void    adxsnd_set_buf(AdxSnd *snd, void *buf, Sint32 nsmpl);
extern void    adxsnd_set_vol(AdxSnd *snd, Sint32 vol);
extern void    adxsnd_set_sfreq(AdxSnd *snd, Sint32 sfreq);
extern void    adxsnd_set_bits(AdxSnd *snd, Sint32 bits);
extern void    adxsnd_set_nch(AdxSnd *snd, Sint32 nch);
extern void    adxsnd_set_ef_route(AdxSnd *snd, Sint32 ch, Sint32 mixs, Sint32 level);
extern void    adxsnd_set_level(AdxSnd *snd, Sint32 level);
extern void    adxsnd_set_pan(AdxSnd *snd, Sint32 pan);
extern void    adxsnd_set_id(AdxSnd *snd, Sint32 id);
extern void    adxsnd_set_clear_unit(AdxSnd *snd, Sint32 unit);
extern AdxSnd *adxsnd_create(void);
extern void    adxsnd_destroy(AdxSnd *snd);
extern void    adxsnd_exec_server(void);

/* CRI ADX Stream Player API */
typedef struct AdxPlayerParams {
    Sint32 open_mode;
    Sint8 *buffer;
    Sint32 size, sectors;
    Sint32 channels;
    Uint8 *work;
    Sint32 samples, stride;
    Uint32 channel[2];
    Sint32 sound_id;
} AdxPlayerParams;

extern void       adxs_init(void);
extern AdxStream *adxs_create(AdxPlayerParams *params);
extern Sint32     adxs_is_ready(const AdxStream *st);
extern void   adxs_apply_snd_params(AdxStream *st, Sint32 sfreq);
extern Sint32 adxs_cb_get_out(AdxStream *st, Sint32 *wpos, Sint32 *req_smpl, Sint32 *skip_smpl);
extern void   adxs_loop_notify_nop(Sint32 cur, Sint32 end);
extern Sint32 adxs_get_sfreq(const AdxStream *st);
extern Sint32 adxs_get_total_smpl(const AdxStream *st);
extern Sint32 adxs_get_pan(const AdxStream *st, Sint32 channel);
extern Sint32 adxs_get_loop_count(const AdxStream *st);
extern Sint32 adxs_exec_dec(AdxStream *st);
extern Sint32 adxs_exec_dec_wrap(AdxStream *st);
extern void   adxs_exec_decinfo(AdxStream *st);
extern void   adxs_exec_prep(AdxStream *st);
extern void   adxs_exec_play(AdxStream *st);
extern void   adxs_exec_decend(AdxStream *st);
extern void   adxs_exec_playend(AdxStream *st);
extern void   adxs_exec_hndl(AdxStream *st);
extern void   adxs_exec_server(void);

/* Additional ADXB lifecycle routines */
extern void      adxb_default_done_cb(void *obj, Sint32 nbyte, Sint32 nsmpl);
extern AdxBasic *adxb_create(const AdxBasicPrm *prm);
extern void      adxb_destroy(AdxBasic *adxb);
extern Sint32    adxb_parse_hdr(AdxBasic *adxb, const AdxHdrRaw *hdr_buf, Sint32 nbyte);

/* CRI ADX Ring Buffer API */
extern void        adx_ring_err(Sint32 code);
extern Sint32      adx_ring_lock(void);
extern void        adx_ring_unlock(AdxRingBuf *rb, Sint32 imask);
extern void        adx_ring_init(void);
extern AdxRingBuf *adx_ring_create(Sint8 *buf, Sint32 bsize, Sint32 xsize, Sint8 mode);
extern void        adx_ring_destroy(AdxRingBuf *rb);
extern void        adx_ring_reset(AdxRingBuf *rb);
extern Sint32      adx_ring_get_ndata(const AdxRingBuf *rb);
extern Sint32      adx_ring_get_space(const AdxRingBuf *rb);
extern Sint8      *adx_ring_get_read_ptr(AdxRingBuf *rb, Sint32 *len_out);
extern Sint32      adx_ring_advance_read(AdxRingBuf *rb, Sint32 nbyte);
extern Sint8      *adx_ring_get_write_ptr(AdxRingBuf *rb, Sint32 *len_out);
extern Sint8      *adx_ring_get_buf(const AdxRingBuf *rb);
extern Sint32      adx_ring_get_bsize(const AdxRingBuf *rb);
extern Sint32      adx_ring_advance_write(AdxRingBuf *rb, Sint32 nbyte);
extern void        adx_ring_seek(AdxRingBuf *rb, Sint32 pos);

extern void adxb_decode_blocks(AdxBasic *adxb, Sint32 nblk);
extern void adxb_prepare_decode(AdxBasic *adxb);
extern void adxb_poll_decode(AdxBasic *adxb);
extern Sint32 adxb_entry_hdr(AdxBasic *adxb, void *hdr_buf, Sint32 nbyte);
extern void   adxb_set_get_cb(AdxBasic *adxb, AdxBasicGetCb cb, void *obj);
extern Sint32 adxb_get_lp_end_byte(const AdxBasic *adxb);
extern Sint32 adxb_get_sfreq(const AdxBasic *adxb);
extern Sint32 adxb_get_code_type(const AdxBasic *adxb);
extern Sint32 adxb_get_blk_size(const AdxBasic *adxb);
extern Sint32 adxb_get_nch(const AdxBasic *adxb);
extern Sint32 adxb_get_total_smpl(const AdxBasic *adxb);
extern Sint32 adxb_get_lp_flg(const AdxBasic *adxb);
extern Sint32 adxb_get_lp_type(const AdxBasic *adxb);
extern Sint32 adxb_get_lp_start_smpl(const AdxBasic *adxb);
extern Sint32 adxb_get_lp_start_byte(const AdxBasic *adxb);
extern Sint32 adxb_get_lp_end_smpl(const AdxBasic *adxb);
extern Sint32 adxb_get_stat(const AdxBasic *adxb);
extern void   adxb_entry_data(AdxBasic *adxb, void *buf, Sint32 nbyte);
extern void   adxb_start(AdxBasic *adxb);
extern void   adxb_stop(AdxBasic *adxb);
extern void   adxb_reset_end(AdxBasic *adxb);
extern Sint32 adxb_get_last_bytes(const AdxBasic *adxb);
extern Sint32 adxb_get_last_smpl(const AdxBasic *adxb);
extern struct AdxPd *adxb_get_pd(const AdxBasic *adxb);
extern void   adxb_start_dec_st(AdxBasic *adxb, Sint32 nblk);
extern void   adxb_copy_pcm(Sint16 *dst, const Sint16 *src, Sint32 nsmpl);
extern void   adxb_wrap_pcm_st(Sint16 *buf, Sint32 pos, Sint32 dist, Sint32 nsmpl);
extern void   adxb_wrap_pcm_mono(Sint16 *buf, Sint32 pos, Sint32 dist, Sint32 nsmpl);
extern void   adxb_decode_finish(AdxBasic *adxb);
extern void   adxb_exec_hndl(AdxBasic *adxb);
extern void   adxb_exec_server(void);

/* CRI ADX CD file access & stream control helpers */
extern Sint32 adx_cd_stop_read(Sint32 id);
extern Sint32 adx_cd_start_read(Sint32 id, Sint32 filter, Sint32 fad, Sint32 count);
extern Sint32 adx_file_sector_count(AdxCdHandle *file);
extern Sint32 adx_file_reset_selector(AdxCdHandle *file);
extern Sint32 adx_file_seek_relative(AdxCdHandle *file, Sint32 offset, Sint32 origin);
extern Sint32 adx_file_position(AdxCdHandle *file);
extern void   adx_file_stop_read(AdxCdHandle *file);
extern Sint32 adx_file_seek(AdxCdHandle *file, Sint32 offset, Sint32 origin);
extern void   adx_file_set_mode(AdxCdHandle *file, Sint32 mode);
extern Sint32 adx_file_request_sectors(AdxCdHandle *file, Sint32 count);
extern Sint32 adx_file_seek_transfer(AdxCdHandle *file, Sint32 offset, Sint32 origin);
extern Sint32 adx_file_read_sectors(AdxCdHandle *file, Sint32 sectors, void *buf, Sint32 size);
extern Sint32 adx_file_recover_drive(void);
extern Sint32 adx_file_load_by_id(Sint32 id, Sint32 offset, Uint8 *buf, Sint32 size);
extern Sint32 adx_file_request_below_threshold(AdxCdHandle *file, Sint32 count, Sint32 capacity, Sint32 threshold);
extern void   adx_player_noop_callback(struct AdxPlayer *player);
extern void   adxb_init_pool(void);
extern void   adxs_init_dsp(void);
extern void   adxs_finish_dsp(void);
extern void   adxsnd_set_command_mode(Sint32 mode);
extern void   adxs_destroy(AdxStream *st);
extern void   adxs_set_vsync_hz(AdxStream *st, Sint32 hz);
extern void   adxs_set_pan(AdxStream *st, Sint32 ch, Sint32 pan);
extern void   adxs_set_level(AdxStream *st, Sint32 level);
extern void   adxs_set_decoder_mode(AdxStream *st, Sint32 mode);
extern void   adxs_enable_loop(AdxStream *st, Sint32 loop);
extern void   adxs_stop(AdxStream *st);
extern void   adxs_toggle_pause(AdxStream *st);
extern Sint32 adxs_status(AdxStream *st);
extern void   adxs_get_time(AdxStream *st, Sint32 *time, Sint32 *scale);
extern Sint32 adxs_loop_flag(AdxStream *st);
extern Sint32 adxs_loop_start_sample(AdxStream *st);
extern Sint32 adxs_loop_end_sample(AdxStream *st);
extern Sint8 *adxs_ring_buffer(AdxStream *st);
extern void   adxs_seek_ring(AdxStream *st, Sint32 pos);
extern void   adxs_advance_write(AdxStream *st, Sint32 size);
extern void   adxs_start(AdxStream *st);
extern void   adxs_set_sector_size(AdxStream *st, Uint32 size);
extern void   adxs_set_loop_callback(AdxStream *st, AdxStreamLoopCb callback, struct AdxPlayer *player);
extern Sint32 adxs_decoded_samples(const AdxStream *st);
extern Sint32 adxs_write_space(AdxStream *st);
extern Sint32 adxs_ring_size(AdxStream *st);
extern Sint8 *adxs_write_ptr(AdxStream *st, Sint32 *size);

#endif /* BAROQUE_ADX_H */
