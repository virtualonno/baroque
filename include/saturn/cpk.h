#if !defined(SATURN_CPK_H)
#define SATURN_CPK_H

#include "saturn/types.h"
#include "baroque/adx.h"
#include "saturn/sh2.h"
#include "saturn/gfs.h"
#include "saturn/smpc.h"
#include "saturn/vdp2.h"

/*
 * Sega Saturn Cinepak playback API, decoder work areas, and callbacks.
 */

/* Cinepak error codes */
typedef Sint32 CpkErrCode;

#define CPK_ERR_OK              0x0000L
#define CPK_ERR_OUT_OF_HANDLE   0x0101L
#define CPK_ERR_TOO_SMALL_BUF   0x0102L
#define CPK_ERR_NO_INIT         0x0103L
#define CPK_ERR_INVALID_HN      0x0201L
#define CPK_ERR_ILL_CREATE_MODE 0x0202L
#define CPK_ERR_TOO_SMALL_FLBUF 0x0301L
#define CPK_ERR_TOO_SMALL_RBUF  0x0302L
#define CPK_ERR_NOT_FILM        0x0303L
#define CPK_ERR_TOO_SMALL_PBUF  0x0304L
#define CPK_ERR_ILL_PBUF_SIZE   0x0305L
#define CPK_ERR_ILL_PARA        0x0503L
#define CPK_ERR_HNDL_NULL       0x0504L
#define CPK_ERR_CHANGE_PCM_PARA 0x0602L
#define CPK_ERR_CHANGE_TIME_SC  0x0603L
#define CPK_ERR_CHANGE_NO_DATA  0x0605L
#define CPK_ERR_NOT_SUPPORTED   0x0801L
#define CPK_ERR_DMA_CPU         0x0802L
#define CPK_ERR_GFS             0x0901L

/* Debug log FourCC tags */
#define CPK_DBG_TAG_RWRI 0x52577269UL /* 'RWri' */
#define CPK_DBG_TAG_RREA 0x52526561UL /* 'RRea' */
#define CPK_DBG_TAG_DON  0x444F6E20UL /* 'DOn ' */
#define CPK_DBG_TAG_DOFF 0x444F6666UL /* 'DOff' */
#define CPK_DBG_TAG_LOSF 0x4C6F7346UL /* 'LosF' */
#define CPK_DBG_TAG_TASK 0x5461736BUL

/* Playback status */
typedef enum CpkPlayStatus {
    CPK_STAT_PLAY_ERR_STOP = -1,
    CPK_STAT_PLAY_STOP     = 0,
    CPK_STAT_PLAY_PAUSE    = 1,
    CPK_STAT_PLAY_HEADER   = 2,
    CPK_STAT_PLAY_START    = 3,
    CPK_STAT_PLAY_TIME     = 4,
    CPK_STAT_PLAY_END      = 5
} CpkPlayStatus;

/* Pause control commands */
typedef enum CpkPauseCmd {
    CPK_PAUSE_ON_AT_ONCE = 0,
    CPK_PAUSE_ON_KEYFRAME = 1,
    CPK_PAUSE_OFF = 2
} CpkPauseCmd;

/* Seamless movie change status */
typedef enum CpkChangeStatus {
    CPK_CHANGE_OK        = 0,
    CPK_CHANGE_NO_DATA   = 1,
    CPK_CHANGE_NO_ENTRY  = 2,
    CPK_CHANGE_TOO_LARGE_HEADER = 3
} CpkChangeStatus;

/* CPU mode */
typedef enum CpkCpu {
    CPK_CPU_MAIN = 1,
    CPK_CPU_SLAVE = 2,
    CPK_CPU_DUAL = 3
} CpkCpu;

/* Cinepak/FILM selector values used by the playback and decoder paths. */
enum {
    CPK_AUDIO_CHANNEL_MONO = 1,
    CPK_AUDIO_CHANNEL_STEREO = 2,

    CPK_BATCH_COUNT_SINGLE = 1,
    CPK_BATCH_COUNT_DUAL = 2,
    CPK_BATCH_COUNT_TRIPLE = 3,

    CPK_CINEPAK_CHUNK_CODEBOOK_DETAIL = 0x20,
    CPK_CINEPAK_CHUNK_CODEBOOK_DETAIL_KEY = 0x21,
    CPK_CINEPAK_CHUNK_CODEBOOK_SMOOTH = 0x22,
    CPK_CINEPAK_CHUNK_CODEBOOK_SMOOTH_KEY = 0x23,
    CPK_CINEPAK_CHUNK_FRAME_INTRA = 0x30,
    CPK_CINEPAK_CHUNK_FRAME_INTER = 0x31,
    CPK_CINEPAK_CHUNK_FRAME_INTRA_NO_CODEBOOK = 0x32,

    CPK_PCM_PLAY_DISABLED = 0,

    CPK_STREAM_MODE_CPU = 0,
    CPK_STREAM_MODE_DMA = 1,
    CPK_STREAM_MODE_SCU = 2
};

/* FourCC tags */
#define CPK_TAG_WORK 0x574F524BUL
#define CPK_TAG_STAT 0x53544154UL
#define CPK_TAG_RING 0x52494E47UL
#define CPK_TAG_AUDI 0x41554449UL
#define CPK_TAG_NEXT 0x4E455854UL
#define CPK_TAG_CPPC 0x43505043UL
#define CPK_TAG_TIME 0x54494D45UL
#define CPK_TAG_ERR  0x45525220UL
#define CPK_TAG_MEM  0x4D454D20UL
#define CPK_TAG_GFS  0x47465320UL
#define CPK_TAG_STM  0x53544D20UL
#define CPK_TAG_FILM 0x46494C4DUL
#define CPK_TAG_RAW  0x72617720UL

#define CPK_INIT_MAGIC   0x12345678UL
#define CPK_HANDLE_MAX   32

extern void cpk_expand_codebook(Uint8 *src, Uint32 *out, Uint32 **limit);
extern void cpk_key_32(Uint32 key, Sint32 range, Sint32 *p, Sint32 **limit);
extern void cpk_key_16(Uint32 key, Sint32 range, Sint16 *p, Sint16 **limit);
extern void cpk_draw_intra(Uint8 *dst, Sint32 stride, Uint32 width, Uint32 height,
                           Uint8 *src, Uint32 *detail, Uint32 *smooth, Bool mixed);
extern void cpk_draw_inter(Uint8 *dst, Sint32 stride, Uint32 width, Uint32 height,
                           Uint8 *src, Uint32 *detail, Uint32 *smooth, Bool mixed);
extern void cpk_expand_codebook16(Uint32, Uint32, Uint32);
extern void cpk_draw_intra16(Uint32, Uint32, Uint32, Uint32, Uint32, Uint32, Uint32, Uint32);
extern void cpk_draw_inter16(Uint32, Uint32, Uint32, Uint32, Uint32, Uint32, Uint32, Uint32);
extern void cpk_move_bytes(Uint8 *dst, const Uint8 *src, Sint32 count);
extern void cpk_move_words(Uint32 *dst, const Uint32 *src, Sint32 count);
extern Uint32 g_cpk_frt_upper;
extern Uint16 g_cpk_frt_prev;
extern const Uint8 g_cpk_slave_commands[2];
extern void cpk_slave_main(void);

/* Error callback signature */
typedef void (*CpkErrFunc)(void *obj, CpkErrCode err_code);

/* Forward declaration of handle type */
typedef struct CpkWork *CpkWorkPtr;
typedef CpkWorkPtr *CpkHn;

/* User creation parameters passed to CPK_CreateMemMovie / CPK_CreateStmMovie */
typedef struct CpkCreatePara {
    struct CpkWork *work_addr; /* +0x00 Work buffer address */
    Uint32 work_size;   /* +0x04 Work buffer byte size */
    Uint8 *buf_addr;    /* +0x08 Ring buffer address */
    Uint32 buf_size;    /* +0x0C Ring buffer byte size */
    Uint8 *pcm_addr;    /* +0x10 Sound RAM PCM buffer address */
    Uint32 pcm_size;    /* +0x14 Sound RAM PCM buffer size (samples) */
} CpkCreatePara;

/* Internal movie parameter block stored at CpkWork + 0x04 (52 bytes) */
typedef struct CpkPara {
    Uint8 *buf_addr;       /* +0x00 Ring buffer base */
    Sint32 buf_size;       /* +0x04 Ring buffer size */
    Sint32 start_tr_size;  /* +0x08 Start trigger byte size */
    Uint8 *dec_addr;       /* +0x0C Decode output buffer address */
    Sint32 dec_line_size;  /* +0x10 Decode line stride (bytes) */
    Sint32 pcm_enable;     /* +0x14 Enable audio playback */
    Sint32 pcm_stream_no;  /* +0x18 PCM stream number */
    Sint32 pcm_level;      /* +0x1C PCM volume level (0..7) */
    Uint8 *pcm_addr;       /* +0x20 PCM buffer address */
    Sint32 pcm_size;       /* +0x24 PCM buffer size (samples) */
    Sint32 pcm_pan;        /* +0x28 PCM pan */
    Sint32 pcm_vol;        /* +0x2C PCM volume */
    Sint32 reserved;
} CpkPara;

/* FILM sample table entry (16 bytes each, starting at CpkHeader + 0x40) */
typedef struct CpkSampleInfo {
    Uint32 offset;         /* +0x00 Data offset relative to film body */
    Uint32 size;           /* +0x04 Sample byte size */
    Sint32 time;           /* +0x08 Presentation timestamp (-1 = audio chunk) */
    Sint32 duration;       /* +0x0C Sample duration */
} CpkSampleInfo;

/* Sega FILM header mapped at start of ring buffer */
typedef struct CpkHeader {
    Uint32 film_id;        /* +0x00 'FILM' */
    Uint32 header_size;    /* +0x04 Header byte size */
    Uint32 version;        /* +0x08 Format version */
    Uint32 reserved_0c;
    Uint32 fdsc_id;        /* +0x10 'FDSC' */
    Uint32 fdsc_size;
    Uint32 video_codec;    /* +0x18 'cvid' / 'raw ' / 0 */
    Uint32 height;         /* +0x1C Video height */
    Uint32 width;          /* +0x20 Video width */
    Uint8  color_depth;    /* +0x24 Bits per pixel (16/24) */
    Uint8  audio_ch;       /* +0x25 Audio channels (1=mono, 2=stereo) */
    Uint8  audio_bits;     /* +0x26 Audio sample bits (8/16) */
    Uint8  audio_comp;     /* +0x27 Audio compression */
    Uint32 sample_rate;    /* +0x28 Audio sampling rate (16.16 fixed) */
    Uint32 color_key;      /* +0x2C Chroma key color (bit 31 enables keying) */
    Uint32 stab_id;        /* +0x30 'STAB' */
    Uint32 stab_size;
    Uint32 time_scale;     /* +0x38 Video time scale */
    Uint32 sample_num;     /* +0x3C Number of STAB entries */
    CpkSampleInfo sample_info[1]; /* +0x40 Variable-length sample table */
} CpkHeader;

/* Pending PCM DMA entry (12 bytes) */
typedef struct CpkPcmDmaEntry {
    Uint8 *dst;            /* +0x00 Destination PCM address */
    Uint8 *src;            /* +0x04 Source ring address */
    Sint32 size;           /* +0x08 Byte size */
} CpkPcmDmaEntry;

/* Internal movie status block at CpkWork + 0x38 (328 bytes) */
typedef struct CpkStatus {
    Uint32 tag_stat;          /* +0x00 'STAT' */
    Sint32 play_status;       /* +0x04 CpkPlayStatus */
    Sint32 disp_flag;         /* +0x08 Display timing ready flag */
    Sint32 play_err;
    Sint32 cnt_frame;         /* +0x10 Decoded frame counter */
    Uint32 header_size;       /* +0x14 FILM header size */
    Sint32 disp_frame_flag;   /* +0x18 Frame decoded & ready */
    Sint32 next_disp_flag;    /* +0x1C Pending frame display flag */
    Sint32 dec_flag;          /* +0x20 Decode active flag */
    Sint32 frame_time;        /* +0x24 Current frame time */
    Sint32 frame_dur;         /* +0x28 Current frame duration */
    Sint32 no_video;          /* +0x2C 1 if audio-only */
    Sint32 no_audio;          /* +0x30 1 if video-only */
    Sint32 color_depth;       /* +0x34 Active output color depth */
    Sint32 pause_req;         /* +0x38 Pending pause-on-keyframe request */
    Sint32 play_mode;         /* +0x3C Playback mode flag */
    Sint32 no_frame_skip;     /* +0x40 Non-zero disables keyframe skipping */
    Sint32 pcm_cmd_blk_no;    /* +0x44 Sound driver command block no (default 21) */
    Sint32 audio_end_idx;     /* +0x48 Last audio sample index */
    Sint32 pcm_stream_no;     /* +0x4C Sound driver PCM stream no (default 8) */

    /* Ring buffer state (+0x50..+0x77) */
    Uint32 tag_ring;          /* +0x50 'RING' */
    Sint32 ring_write_total;  /* +0x54 Total bytes written into ring */
    Sint32 ring_read_total;   /* +0x58 Total bytes consumed from ring */
    Uint8 *ring_write_ptr;    /* +0x5C Current write pointer */
    Uint8 *ring_read_ptr;     /* +0x60 Current read pointer */
    Uint8 *ring_buf_start;    /* +0x64 Usable ring start (after header) */
    Uint8 *ring_buf_end;      /* +0x68 Usable ring end */
    Sint32 ring_hdr_aligned;  /* +0x6C Header size rounded up to 2048 B */
    Sint32 ring_buf_size;     /* +0x70 Usable ring size */
    Sint32 ring_spare_size;   /* +0x74 Spare tail wrap area size */

    /* Audio / PCM state (+0x78..+0xAF) */
    Uint32 tag_audi;          /* +0x78 'AUDI' */
    Sint32 pcm_play_flag;     /* +0x7C Active audio enable */
    Sint32 pcm_buf_byte_size; /* +0x80 PCM buffer byte size per channel */
    Uint8 *pcm_buf_r_addr;    /* +0x84 Right-channel PCM buffer address */
    Uint8 *pcm_write_ptr;     /* +0x88 Current PCM write pointer */
    Sint32 audio_freq;        /* +0x8C Audio frequency (Hz) */
    Sint32 cnt_4ksample;      /* +0x90 Number of 4096-sample audio wraps */
    Sint32 silence_written;   /* +0x94 Non-zero once tail silence is written or suppressed */
    Sint32 cnt_write_sample;  /* +0x98 Total audio samples written */
    Sint32 cnt_start_sample;  /* +0x9C Audio start sample baseline */
    Sint32 cnt_pause_sample;  /* +0xA0 Accumulated audio samples before pause */
    Uint32 frt_start;         /* +0xA4 FRT counter at playback start */
    Sint32 frt_clk_scale;     /* +0xA8 FRT ticks per unit (868/814/874/820) */
    Sint32 audio_handed_off;  /* +0xAC Non-zero after seamless handover transfers audio */

    /* Seamless next-movie state (+0xB0..+0xBB) */
    Uint32 tag_next;          /* +0xB0 'NEXT' */
    CpkHn  next_hn;           /* +0xB4 Chained next handle */
    Sint32 wait_change;       /* +0xB8 Waiting for previous movie to finish */

    /* PCM copy / DMA state (+0xBC..+0x103) */
    Uint32 tag_cppc;          /* +0xBC 'CPPC' */
    Sint32 key_out_range;     /* +0xC0 Key-out range / copy mode */
    Sint32 dma_busy;          /* +0xC4 DMA transfer in progress */
    Sint32 dma_pending_write; /* +0xC8 Deferred PCM write size while DMA busy */
    Sint32 dma_pending_read;  /* +0xCC Deferred ring read size while DMA busy */
    Sint32 dma_idx;           /* +0xD0 Active DMA entry index */
    CpkPcmDmaEntry dma_ent[4];/* +0xD4..+0x103 Queued DMA entries */

    /* Timing state (+0x104..+0x127) */
    Uint32 tag_time;          /* +0x104 'TIME' */
    Sint32 vbl_cnt;           /* +0x108 VBlank counter */
    Sint32 vbl_frac;          /* +0x10C Fractional VBlank accumulator (1024=1) */
    Sint32 vbl_start;         /* +0x110 VBlank start count */
    Sint32 vbl_pause;         /* +0x114 VBlank count at pause */
    Sint32 vbl_resume;        /* +0x118 VBlank count at resume */
    Sint32 disp_time;         /* +0x11C Last displayed video time */
    Sint32 play_speed;        /* +0x120 Playback speed (fixed 1024, 0=1x) */
    Sint32 play_speed_flag;   /* +0x124 Speed mode flag (default 1) */

    /* Error / diagnostics counters (+0x128..+0x147) */
    Uint32 tag_err;           /* +0x128 'ERR ' */
    Sint32 err_cnt[5];        /* +0x12C..+0x13F Error counters */
    Sint32 max_delay;         /* +0x140 Max frame display delay */
    Sint32 max_delay_frame;   /* +0x144 Frame index of max delay */
} CpkStatus;

/* Complete Cinepak handle work area (*CpkHn) */
typedef struct CpkWork {
    Uint32     tag_work;      /* +0x00 'WORK' */
    CpkPara    para;          /* +0x04..+0x37 (52 bytes) */
    CpkStatus  status;        /* +0x38..+0x17F (328 bytes) */
    CpkHeader *hdr;           /* +0x180 Pointer to FILM header */
    Uint32     id;            /* +0x184 'MEM ' / 'GFS ' / 'STM ' */
    GfsFile   *stream_hn;     /* +0x188 Underlying GFS / STM handle */
    Sint32     load_sct;      /* +0x18C Load sector count */
    Sint32     prefetch_started;
    Sint32     read_pending;
    Sint32     read_size;
    Sint32     read_reported;
    Sint32     preloaded_sectors;
    Sint32     file_sectors;
    Sint32     gfs_transfer_mode;
    Sint32     stream_reserved;
    void     (*fn_start)(CpkHn hn);
    void     (*fn_task)(CpkHn hn);
    Sint32   (*fn_preload)(CpkHn hn, Sint32 size);
    void     (*fn_set_load_num)(CpkHn hn, Sint32 load_sct);
    void     (*fn_set_tr_mode)(CpkHn hn, Sint32 mode);
    void     (*fn_get_stock_size)(CpkHn hn, Sint32 *size, Sint32 *total);
    void     (*fn_get_stock_time)(CpkHn hn, Sint32 *time, Sint32 *total);
} CpkWork;

/* Ring log: each entry records its start in the first word of the buffer. */
typedef struct CpkDbgSys {
    char   tag[16];           /* +0x00 "cpkd_sys_start" */
    Sint32 mode;              /* +0x10 Debug logging enabled flag */
    Uint8 *buf_start;         /* +0x14 Log buffer start */
    Uint8 *buf_end;           /* +0x18 Log buffer end */
    Uint8 *write_ptr;         /* +0x1C Current log write cursor */
    Sint32 wrap_cnt;          /* +0x20 Log wrap counter */
} CpkDbgSys;

extern volatile Sint32 g_cpk_vbl_cnt;
extern CpkHn g_cpk_next_handle;
extern CpkWorkPtr g_cpk_handle_tbl[32];
extern const Uint32 g_cpk_bit_tbl[32];

/* Cinepak work RAM shared by the playback and decoder tasks. */
extern CpkErrFunc g_cpk_err_func;
extern Uint32 g_cpk_init_flag;
extern volatile Sint32 g_cpk_cpu_mode;
extern volatile Uint32 g_cpk_handle_mask;
extern volatile Sint32 g_cpk_scu_dma_busy;
extern volatile Sint32 g_cpk_scu_dma_val;
extern volatile Sint32 g_cpk_vbl_flag;
extern char g_cpk_version_str[32];
extern CpkErrCode g_cpk_err_code;
extern Sint32 g_cpk_scu_dma_alloc;
extern void *g_cpk_err_obj;
extern volatile Sint32 g_cpk_lib_flag;
extern CpkDbgSys g_cpk_dbg_sys;
extern volatile Uint8 *g_cpk_slv_smpc_cmd;
extern void (*g_cpk_slv_func)(void);
extern void (* volatile g_cpk_slv_func_uc)(void);
extern volatile Uint8 *g_cpk_slv_smpc_sf;
extern volatile Uint8 *g_cpk_slv_smpc_oreg;
extern Sint32 g_cpk_slv_flag_34;
extern Sint32 g_cpk_slv_flag_38;
extern Uint32 g_cpk_slv_vbr;

/* Cinepak RGB clamp lookup tables (5-bit and 8-bit saturated ranges). */
extern Uint32 g_cpk_clamp5_low[32];
extern Uint32 g_cpk_clamp5_mid[32];
extern Uint32 g_cpk_clamp5_high[32];
extern Uint32 g_cpk_clamp8_low[256];
extern Uint32 g_cpk_clamp8_mid[256];
extern Uint32 g_cpk_clamp8_high[256];

/* Cinepak PCM wrapper .data/.bss globals */
typedef struct CpkPcmEntry {
    CpkHn hn;
    AdxStream *pcm;
} CpkPcmEntry;

typedef struct CpkPcmOpenPara {
    Sint32 mode;            /* +0x00 (0) */
    Uint8 *work_addr;
    Sint32 work_size;
    Sint32 header_size;     /* +0x0C (36) */
    Sint32 tr_mode;         /* +0x10 (2) */
    Uint8 *ring_addr;
    Sint32 ring_size;
    Sint32 buf_size;
    Sint32 ch_no[2];
    Sint32 level;
} CpkPcmOpenPara;

extern Uint8 *g_cpk_pcm_work_addr;
extern Sint32 g_cpk_pcm_work_size;
extern Sint32 g_cpk_pcm_hdr_size;
extern Sint32 g_cpk_pcm_level;
extern Sint32 g_cpk_pcm_nch;
extern Sint32 g_cpk_pcm_ch_tbl[2];
extern Uint8 *g_cpk_pcm_ring_addr;
extern Sint32 g_cpk_pcm_ring_size;
extern Sint32 g_cpk_pcm_buf_size;
extern Sint32 g_cpk_pcm_load_num;
extern Sint32 g_cpk_pcm_start_tr;
extern Sint32 g_cpk_pcm_pan_tbl[2];
extern Sint32 g_cpk_pcm_entry_cnt;
extern CpkPcmEntry g_cpk_pcm_entries[1];

/* SBL machine.h-matching interrupt mask helpers for Cinepak 1.20 */
static __inline__ Uint32 cpk_get_imask(void)
{
    return (sh2_get_sr() & 0x000000F0UL) >> 4;
}

static __inline__ void cpk_set_imask(Uint32 level)
{
    Uint32 sr;

    sr = sh2_get_sr();
    sr &= ~0x000000F0UL;
    sr |= (level & 0x0FUL) << 4;
    sh2_set_sr(sr);
}

/* Saturn BIOS system vectors */
#define SYS_SETUINT_VEC     (*(Sint32 (**)(Uint32 num, void (*hdr)(void)))0x06000310UL)
#define SYS_GETSYSCK_VAL    (*(Uint32 *)0x06000324UL)

/* Error reporting */
extern void CPK_ERR_Init(void);
extern void CPK_ERR_SetCode(CpkErrCode code);
extern CpkErrCode CPK_ERR_GetCode(void);
extern void CPK_ERR_SetFunc(CpkErrFunc func, void *obj);

/* Debug logging */
extern void CPK_DBG_SetMode(Sint32 mode);

/* Cinepak playback control */
extern void CPK_Finish(void);
extern Bool cpk_open_pcm(CpkHn hn);
extern void cpk_close_pcm(CpkHn hn);
extern CpkHn CPK_CreateMemMovie(CpkCreatePara *para);
extern void CPK_DestroyMemMovie(CpkHn hn);
extern CpkHn CPK_CreateStmMovie(CpkCreatePara *para, GfsFile *stm);
extern void CPK_DestroyStmMovie(CpkHn hn);
extern CpkPlayStatus CPK_GetPlayStatus(CpkHn hn);
extern Bool CPK_IsPcmEnd(CpkHn hn);
extern void CPK_Stop(CpkHn hn);
extern void CPK_SetPcmPan(CpkHn hn, Sint32 pan);
extern void cpk_finish_core(void);
extern CpkHn cpk_create_mem_core(CpkCreatePara *para);
extern void cpk_destroy_mem_core(CpkHn hn);
extern void CPK_Task(CpkHn hn);
extern void CPK_VblIn(void);
extern void CPK_Start(CpkHn hn);
extern void cpk_stop_core(CpkHn hn);
extern Bool CPK_Pause(CpkHn hn, CpkPauseCmd cmd);
extern Sint32 CPK_GetTime(CpkHn hn);
extern void CPK_SetVolume(CpkHn hn, Sint32 vol);
extern void CPK_SetPan(CpkHn hn, Sint32 pan);
extern void CPK_SetPcmVolume(CpkHn hn, Sint32 vol);
extern void CPK_SetSpeedMode(CpkHn hn, Sint32 speed, Sint32 mode);
extern void CPK_EntryNext(CpkHn hn);
extern void CPK_Change(void);
extern CpkChangeStatus CPK_CheckChange(void);
extern void CPK_SetDecodeAddr(CpkHn hn, Uint8 *addr, Sint32 line_size);
extern void CPK_SetLoadNum(CpkHn hn, Sint32 load_sct);
extern Sint32 CPK_GetTimeScale(CpkHn hn);
extern CpkPlayStatus cpk_get_play_status_core(CpkHn hn);
extern CpkHeader *CPK_GetHeader(CpkHn hn);
extern Bool CPK_IsDispTime(CpkHn hn);
extern Bool CPK_IsDispFrame(CpkHn hn);
extern void CPK_CompleteDisp(CpkHn hn);
extern CpkErrCode CPK_GetErr(void);
extern void CPK_SetErrFunc(CpkErrFunc func, void *obj);
extern void CPK_SetCpu(CpkCpu cpu);
extern Uint8 *CPK_GetWriteBuf(CpkHn hn, Sint32 *free_size, Sint32 *total_size);
extern void CPK_NotifyWriteSize(CpkHn hn, Sint32 write_size);
extern Sint32 CPK_PreloadMovie(CpkHn hn, Sint32 size);
extern Sint32 cpk_mem_preload_noop(CpkHn hn, Sint32 size);
extern void cpk_mem_ignore_load_num(CpkHn hn, Sint32 load_sct);
extern Sint32 CPK_PreloadHeader(CpkHn hn);
extern void CPK_SetStartTriggerSize(CpkHn hn, Sint32 size);
extern void CPK_SetPcmCmdBlockNo(CpkHn hn, Sint32 blk_no);
extern void CPK_SetPcmStreamNo(CpkHn hn, Sint32 stm_no);
extern void CPK_SetTrModePcm(CpkHn hn, Sint32 mode);
extern void CPK_SetTrMode(CpkHn hn, Sint32 mode);
extern void cpk_mem_ignore_tr_mode(CpkHn hn, Sint32 mode);
extern Sint32 CPK_AllocScuDma(void);
extern void CPK_FreeScuDma(void);
extern void CPK_SetColorDepth(CpkHn hn, Sint32 depth);
/* Stream callbacks include prefetched sectors in total. Memory movies
 * only write the stock already in the ring. */
extern void CPK_GetStockSize(CpkHn hn, Sint32 *size, Sint32 *total);
extern void cpk_mem_get_stock_size(CpkHn hn, Sint32 *size, Sint32 *total);
extern void CPK_GetStockTime(CpkHn hn, Sint32 *time, Sint32 *total);
extern void cpk_mem_get_stock_time(CpkHn hn, Sint32 *time, Sint32 *total);
extern CpkHn cpk_alloc_stream(GfsFile *stream, CpkWork *work, Uint32 work_size,
                              Uint8 *buf, Sint32 size, Uint8 *pcm, Sint32 samples);
extern void cpk_release_stream_sectors(CpkHn hn);
extern void cpk_stream_read(CpkHn hn);
extern void cpk_stream_task(CpkHn hn);
extern void cpk_stream_set_tr_mode(CpkHn hn, Sint32 mode);
extern void cpk_stream_get_stock_size(CpkHn hn, Sint32 *size, Sint32 *total);
extern void cpk_stream_get_stock_time(CpkHn hn, Sint32 *time, Sint32 *total);
extern void cpk_stream_start(CpkHn hn);
extern void cpk_stm_set_load_num(CpkHn hn, Sint32 load_sct);
extern Sint32 cpk_gfs_preload(CpkHn hn, Sint32 size);

/* External string helper used by Cinepak */
extern char *strncpy(char *dst, const char *src, unsigned int n);

/* Resident PCM, stream, and DMA helpers are declared by baroque/adx.h. */
extern Uint32 DMA_CpuResult(void);
extern void DMA_CpuMemCopy4(void *dst, const void *src, Uint32 count);

/* cpk_pcm_bridge.c */
extern void CPK_SetPcmWork(Uint8 *ring, Sint32 level, Sint32 nch, const Sint32 *ch_tbl, Uint8 *work, Sint32 work_size);
extern void CPK_SetPcmLoadParam(Sint32 load_num, Sint32 start_tr);
extern void CPK_SetPcmChannelPan(Sint32 pan_l, Sint32 pan_r);
extern AdxStream *cpk_pcm_create_handle(void);
extern Sint32 cpk_pcm_reg_handle(CpkHn hn, AdxStream *pcm);
extern Sint32 cpk_pcm_find_index(CpkHn hn);
extern void cpk_pcm_unreg_handle(CpkHn hn);
extern AdxStream *cpk_pcm_get_handle(CpkHn hn);
extern Bool CPK_InitWithPcm(void);

/* cpk_snd.c */
extern void cpk_snd_init(void);
extern void cpk_snd_finish(void);
extern void cpk_snd_vbl_stub(void);
extern void cpk_snd_freq_stub(CpkHn hn, Sint32 *freq, Sint32 *ch);
extern void cpk_snd_param_stub(CpkHn hn, Sint32 a, Sint32 b);
extern void cpk_snd_pause_stub(void *a, Sint32 b, void *c, Sint32 d, Sint32 e);
extern void cpk_snd_notify_read_ring(CpkHn hn, Sint32 size);
extern void cpk_snd_start(CpkHn hn);
extern void cpk_snd_stop(CpkHn hn);
extern void cpk_snd_notify_write(CpkHn hn, Sint32 size);
extern void cpk_snd_get_write_buf(CpkHn hn, Uint8 **buf_l, Uint8 **buf_r, Sint32 *size_one, Sint32 *size_total);
extern void cpk_snd_dma_task(CpkHn hn);
extern void cpk_snd_noop(void);
extern Sint32 cpk_snd_copy_pcm(CpkHn hn);

/* cpk_mng.c */
extern void cpk_mng_set_cpu(CpkCpu cpu);
extern void cpk_mng_init_stub(void);
extern void cpk_mng_set_tr_mode(CpkHn hn, Sint32 mode);
extern void cpk_mng_init(void);
extern void cpk_mng_finish(void);
extern void cpk_mng_vbl_update(void);
extern void cpk_mng_vbl_in(void);
extern void cpk_mng_destroy(CpkHn hn);
extern void cpk_mng_get_write_buf(CpkHn hn, Uint8 **buf, Sint32 *free_size, Sint32 *total_size);
extern void cpk_mng_notify_write(CpkHn hn, Sint32 write_size);
extern void cpk_mng_wrap_copy(CpkHn hn, Uint8 *ptr, Sint32 size);
extern void cpk_mng_notify_read(CpkHn hn, Sint32 size);
extern void cpk_mng_consume_ring(CpkHn hn, Sint32 size);
extern Sint32 cpk_mng_get_stock_size(CpkHn hn);
extern Sint32 cpk_mng_get_stock_time(CpkHn hn);
extern CpkPara *cpk_mng_get_para(CpkHn hn);
extern CpkStatus *cpk_mng_get_status(CpkHn hn);
extern CpkHeader *cpk_mng_get_header(CpkHn hn);
extern Sint32 cpk_mng_alloc_scu_dma(void);
extern void cpk_mng_free_scu_dma(void);
extern void cpk_mng_wait_dma(CpkHn hn);
extern void cpk_mng_stop(CpkHn hn);
extern void cpk_mng_pause_off(CpkHn hn);
extern Bool cpk_mng_pause(CpkHn hn, CpkPauseCmd cmd);
extern void cpk_mng_set_play_mode(CpkHn hn, Sint32 mode);
extern void cpk_mng_set_color_depth(CpkHn hn, Sint32 depth);
extern void cpk_mng_set_pan(CpkHn hn, Sint32 pan);
extern void cpk_mng_set_volume(CpkHn hn, Sint32 vol);
extern void cpk_mng_set_speed(CpkHn hn, Sint32 speed, Sint32 mode);
extern void cpk_mng_set_pcm_cmd_blk_no(CpkHn hn, Sint32 blk_no);
extern void cpk_mng_set_pcm_stream_no(CpkHn hn, Sint32 stm_no);
extern void cpk_mng_set_key_out_range(CpkHn hn, Sint32 range);
extern void cpk_mng_set_start_tr_size(CpkHn hn, Sint32 size);
extern Bool cpk_mng_check_change_para(CpkHn hn1, CpkHn hn2);
extern Sint32 cpk_mng_change_movie(CpkHn hn1, CpkHn hn2);
extern void cpk_mng_entry_next(CpkHn hn);
extern CpkHn cpk_mng_get_next(void);
extern CpkChangeStatus cpk_mng_check_change(void);
extern void cpk_mng_change(CpkHn hn);
extern void cpk_mng_disp_on(CpkStatus *st, Sint32 now_time);
extern void cpk_mng_complete_disp(CpkHn hn);
extern void cpk_mng_write_silence(CpkHn hn);
extern Bool cpk_mng_can_skip_frame(CpkHn hn);
extern Sint32 cpk_mng_decode_video(CpkHn hn);
extern void cpk_mng_task(CpkHn hn);

/* Internal Cinepak playback and decoder helpers */
extern CpkHn cpk_mng_create(CpkWork *buffer, Uint32 work_size, CpkPara *para);
extern void cpk_mng_start_header(CpkHn hn);
extern void cpk_mng_mirror_dma_sample(CpkStatus *st, CpkPara *para, CpkHeader *hdr);
extern void cpk_mng_pause_on(CpkHn hn);
extern Sint32 cpk_mng_prepare_playback(CpkHn hn);
extern void cpk_mng_start_play_time(CpkHn hn);
extern CpkHn cpk_mng_handle_at(Sint32 idx);
extern Bool cpk_init_core(void);
extern void cpk_debug_init(void);
extern void cpk_debug_set_buffer(Uint8 *start, Uint8 *end);
extern void cpk_debug_log_text(const char *text);
extern void cpk_debug_log_word(Uint32 val);
extern void cpk_debug_check_wrap(void);
extern void cpk_start_slave(void);
extern void cpk_init_frt(void);
extern Uint32 cpk_read_frt(void);
extern void cpk_reset_timer(CpkHn hn);
extern Uint32 cpk_elapsed_ticks(CpkHn hn);
extern Sint32 cpk_elapsed_samples(CpkHn hn);
extern void cpk_get_play_times(CpkHn hn, Sint32 *video_time, Sint32 *audio_time);
extern void cpk_adjust_play_times(CpkHn hn, Sint32 *video_time, Sint32 *audio_time);
extern Sint32 cpk_bytes_to_time(CpkHn hn, Sint32 size);
extern void cpk_init_clamp_tables(void);
extern Sint32 cpk_decode_cinepak_frame(Uint8 *src, Uint8 *dst, Sint32 line_size,
                                        Uint32 in_depth, Sint32 depth, Uint8 *work,
                                        Sint32 flag, Uint32 color_key, Sint32 range);
extern Sint32 cpk_copy_raw_frame(Uint8 *src, void *dst, Sint32 line_size, Uint32 in_depth,
                                 Sint32 out_depth, Uint32 height, Uint32 width,
                                 Uint8 *ring_start, Uint8 *ring_end);
extern void cpk_fill_u16(Uint8 *dst, Sint32 val, Sint32 cnt);
extern void cpk_copy_ring_words(Uint8 *dst, const Uint8 *src, Sint32 count);
extern void cpk_dsp_load_copy_program(void);
extern void cpk_dsp_start_copy(Uint8 *dst, const Uint8 *src, Sint32 cnt);
extern Sint32 cpk_dsp_is_idle(void);
extern CpkHn cpk_create_stream_core(CpkCreatePara *para, GfsFile *stm);
extern void cpk_destroy_stream_core(CpkHn hn);

#define CPK_READ_FLAGS() do { \
    flags = *src++; \
    flags = (flags << 8) | *src++; \
    flags = (flags << 8) | *src++; \
    flags = (flags << 8) | *src++; \
    bits = 32; \
} while (0)

#endif /* SATURN_CPK_H */
