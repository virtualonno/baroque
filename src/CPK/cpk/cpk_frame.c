#include "cpk_jobs.h"

/* The job tables are a deliberate Saturn ABI bridge: all callback arguments
 * occupy 32-bit SH-2 registers, so typed C decoder entry points are stored in
 * the raw job signatures without a portable C call-type claim. */
typedef void (*CpkExpand)(Uint32, Uint32, Uint32);
typedef void (*CpkKey)(Uint32, Uint32, Uint32, Uint32);
typedef void (*CpkDraw)(Uint32, Uint32, Uint32, Uint32, Uint32, Uint32, Uint32, Uint32);
Uint8 *g_cpk_codebook_end __attribute__((section(".cbss"))) = 0;

/* Cinepak strip records use these chunk identifiers before codebook/frame data. */
enum {
    CPK_CINEPAK_STRIP_INDEPENDENT = 0x10,
    CPK_CINEPAK_STRIP_DEPENDENT = 0x11
};

/* Chunk headers start on halfword boundaries. The high byte is a tag,
 * and the remaining 24 bits include the header in the chunk length. */
#define CHUNK_SIZE(p) \
    (((((Uint32)((const SaturnSint16Alias *)(p))[0] << 16) & 0xffff0000UL) | \
      (((const SaturnSint16Alias *)(p))[1] & 0xffffUL)) & 0x00ffffff)

/* Each strip expands up to two codebooks, optionally applies the color
 * key to the expanded entries, then draws with the resulting pair. */
#define QUEUE_CODEBOOK(slot, table) { \
    g_cpk_job_batches[i].first[slot].active = TRUE; \
    g_cpk_job_batches[i].first[slot].run = expand; \
    g_cpk_job_batches[i].first[slot].a = (Uint32)src; \
    g_cpk_job_batches[i].first[slot].b = (Uint32)(table); \
    g_cpk_job_batches[i].first[slot].c = (Uint32)&g_cpk_codebook_end; \
    if (key_color & 0x80000000UL) { \
        g_cpk_job_batches[i].second[slot].active = TRUE; \
        g_cpk_job_batches[i].second[slot].run = key; \
        g_cpk_job_batches[i].second[slot].a = key_color; \
        g_cpk_job_batches[i].second[slot].b = key_range; \
        g_cpk_job_batches[i].second[slot].c = (Uint32)(table); \
        g_cpk_job_batches[i].second[slot].d = (Uint32)&g_cpk_codebook_end; \
    } \
}

#define QUEUE_DRAW(draw, mixed) { \
    g_cpk_job_batches[i].active = TRUE; \
    g_cpk_job_batches[i].finish = (draw); \
    g_cpk_job_batches[i].args[0] = (Uint32)out; \
    g_cpk_job_batches[i].args[1] = line_size; \
    g_cpk_job_batches[i].args[2] = width; \
    g_cpk_job_batches[i].args[3] = height; \
    g_cpk_job_batches[i].args[4] = (Uint32)(src + 4); \
    g_cpk_job_batches[i].args[5] = (Uint32)detail; \
    g_cpk_job_batches[i].args[6] = (Uint32)smooth; \
    g_cpk_job_batches[i].args[7] = (mixed); \
}

Sint32 cpk_decode_cinepak_frame(Uint8 *src, Uint8 *dst, Sint32 line_size,
                                 Uint32 in_depth, volatile Sint32 depth, Uint8 *work,
                                 Sint32 flag, Uint32 color_key, Sint32 range)
{
    /* Keep the depth read ahead of the call that clears the job lists. */
    Sint32 out_depth = depth;
    Uint8 *dec_work = work;
    Uint32 key_color = color_key;
    Sint32 key_range = range;
    Uint8 *out = NULL, *frame_end, *strip_end;
    Uint32 table_size, pair_size;
    Sint32 width, height;
    Uint16 strips, i;
    Uint8 independent;
    CpkExpand expand;
    CpkDraw intra, inter;
    CpkKey key;
    Sint32 x, y;
    Uint8 *detail, *smooth, *detail_book, *smooth_book;

    if (!dst) {
        return 0;
    }
    independent = *src;
    if (independent > 1) {
        return 0x401;
    }

    cpk_clear_jobs();
    if (out_depth == 24) {
        table_size = 4096;
        pair_size = 8192;
        expand = (CpkExpand)cpk_expand_codebook;
        key = (CpkKey)cpk_key_32;
        intra = (CpkDraw)cpk_draw_intra;
        inter = (CpkDraw)cpk_draw_inter;
    } else {
        table_size = 2048;
        pair_size = 4096;
        expand = (CpkExpand)cpk_expand_codebook16;
        key = (CpkKey)cpk_key_16;
        intra = (CpkDraw)cpk_draw_intra16;
        inter = (CpkDraw)cpk_draw_inter16;
    }

    frame_end = src + CHUNK_SIZE(src);
    strips = ((SaturnUint16Alias *)src)[4];
    src += 12;
    for (i = 0; i < strips; i++) {
        while (*src != CPK_CINEPAK_STRIP_INDEPENDENT &&
               *src != CPK_CINEPAK_STRIP_DEPENDENT) {
            src += CHUNK_SIZE(src);
            if (src >= frame_end) {
                return 0x402;
            }
        }

        x = ((SaturnSint16Alias *)src)[3];
        y = ((SaturnSint16Alias *)src)[2];
        width = ((SaturnSint16Alias *)src)[5] - x;
        height = ((SaturnSint16Alias *)src)[4] - y;
        if (!out) {
            detail_book = dec_work;
            out = (Uint8 *)dst + y * line_size + x * 2;
        } else {
            out += height * line_size;
            /* Dependent strips inherit the preceding codebook. */
            if (!independent) {
                g_cpk_copy_jobs[i - 1].active = TRUE;
                g_cpk_copy_jobs[i - 1].dst = (Uint8 *)dec_work + pair_size;
                g_cpk_copy_jobs[i - 1].src = dec_work;
                g_cpk_copy_jobs[i - 1].bytes = pair_size;
            }
            detail_book = (Uint8 *)dec_work + pair_size;
        }
        smooth_book = detail_book + table_size;
        detail = detail_book;
        smooth = smooth_book;

        strip_end = src + CHUNK_SIZE(src);
        src += 12;
        while (src < strip_end) {
            switch (*src) {
            case CPK_CINEPAK_CHUNK_CODEBOOK_DETAIL:
            case CPK_CINEPAK_CHUNK_CODEBOOK_DETAIL_KEY:
                QUEUE_CODEBOOK(0, detail_book);
                break;
            case CPK_CINEPAK_CHUNK_CODEBOOK_SMOOTH:
            case CPK_CINEPAK_CHUNK_CODEBOOK_SMOOTH_KEY:
                QUEUE_CODEBOOK(1, smooth_book);
                break;
            case CPK_CINEPAK_CHUNK_FRAME_INTRA:
                QUEUE_DRAW(intra, TRUE);
                break;
            case CPK_CINEPAK_CHUNK_FRAME_INTRA_NO_CODEBOOK:
                QUEUE_DRAW(intra, FALSE);
                break;
            case CPK_CINEPAK_CHUNK_FRAME_INTER:
                QUEUE_DRAW(inter, FALSE);
                break;
            }
            src += CHUNK_SIZE(src);
        }
    }

    if (g_cpk_cpu_mode == CPK_CPU_DUAL) {
        cpk_run_batches(strips);
    } else {
        cpk_run_serial_batches(strips);
    }
    return 0;
}
