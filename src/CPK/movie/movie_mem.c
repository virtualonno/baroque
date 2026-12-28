/* GFS file loaders, Low-WRAM 2 KiB allocator, LZSS unpacker, and DMA queue. */

#include "saturn/types.h"
#include "baroque/cpk_movie.h"

Uint8 g_cpk_root_entries[0x3000] __attribute__((section(".b0"))) = { 0 };
CpkGfsWork g_cpk_gfs_work __attribute__((section(".b0"))) = { { 0 } };
Uint8 g_cpk_subdir_entries[0x3780] __attribute__((section(".b0"))) = { 0 };
GfsDirectory g_cpk_subdir __attribute__((section(".b0"))) = { 0 };
GfsDirectory g_cpk_root_dir __attribute__((section(".b1"))) = { 0 };
Uint32 g_cpk_lz_write_offset __attribute__((section(".b2"))) = 0;
const Uint8 *g_cpk_lz_input __attribute__((section(".b2"))) = 0;
Uint32 g_cpk_lz_byte_count __attribute__((section(".b2"))) = 0;
Uint32 g_cpk_allocation_table[512] __attribute__((section(".b3"))) = { 0 };
Uint32 g_cpk_lz_read_offset __attribute__((section(".b4"))) = 0;
Uint8 g_cpk_lz_window[0x414] __attribute__((section(".b5"))) = { 0 };
Uint8 *g_cpk_lz_output __attribute__((section(".b5"))) = 0;
Uint32 g_cpk_lz_output_size __attribute__((section(".b5"))) = 0;

/* VRAM blitter encodes source pixel widths as these transfer modes. */
enum {
    CPK_VRAM_BPP_4BIT = 0,
    CPK_VRAM_BPP_8BIT = 1,
    CPK_VRAM_BPP_16BIT = 3,
    CPK_VRAM_BPP_32BIT = 4
};

/* 0x0605B450 */
void cpk_gfs_err_noop(void *context, Sint32 error)
{
}

/* 0x0605B45C */
void cpk_gfs_init(void)
{
    g_cpk_root_dir.named = 1;
    g_cpk_root_dir.entries = g_cpk_root_entries;
    g_cpk_root_dir.capacity = 512;
    if (GFS_Init(10, &g_cpk_gfs_work.work, &g_cpk_root_dir) >= 0) {
        GFS_SetErrorCallback(cpk_gfs_err_noop, NULL);
    }
}

/* 0x0605B4A8 */
void cpk_gfs_noop(void)
{
}

/* 0x0605B4B4 */
void cpk_gfs_cd_chdir(const char *name)
{
    Sint32 fid;

    fid = GFS_NameToId(name);
    g_cpk_subdir.named = 1;
    g_cpk_subdir.entries = g_cpk_subdir_entries;
    g_cpk_subdir.capacity = 512;
    GFS_LoadDirectory(fid, &g_cpk_subdir);
    GFS_SetDirectory(&g_cpk_subdir);
}

/* 0x0605B500 */
GfsFile *cpk_gfs_open_name(const char *name)
{
    Sint32 fid;

    fid = GFS_NameToId(name);
    return GFS_OpenFile(fid);
}

/* 0x0605B524 */
void cpk_gfs_close(GfsFile *gfs)
{
    GFS_CloseFile(gfs);
}

/* 0x0605B53C */
Uint32 cpk_gfs_read_retry(Sint32 fid, Uint8 *buf, Sint32 size)
{
    Sint32 ret;

    do {
        ret = GFS_LoadFile(fid, 0, buf, size);
    } while (ret < 0);
    return 0;
}

/* 0x0605B578 */
Sint32 cpk_gfs_get_file_size(Sint32 fid)
{
    GfsFile *gfs;
    Sint32 fsize;

    gfs = GFS_OpenFile(fid);
    GFS_GetFileAttributes(gfs, NULL, NULL, &fsize, NULL);
    GFS_CloseFile(gfs);
    return fsize;
}

/* 0x0605B5B8 */
Uint8 *cpk_gfs_load_file(Sint32 fid)
{
    GfsHandle *gfs;
    Sint32 size;
    Uint8 *buf;
    Uint16 retry;

    do {
        gfs = GFS_Open(fid);
    } while (gfs == NULL);
    size = GFS_GetFileSize(gfs);
    GFS_Close(gfs);
    buf = cpk_mem_alloc(size);
    for (retry = 0; retry < 10; retry++) {
        adx_file_load_by_id(fid, 0, buf, size);
        if (fid >= 0) {
            break;
        }
    }
    if (size >= 0) {
        return buf;
    }
    return NULL;
}

/* 0x0605B640 */
Uint8 *cpk_gfs_load_lz_file(Sint32 fid)
{
    GfsHandle *gfs;
    Sint32 size;
    Uint8 *raw;
    Uint8 *dst;
    Sint32 retry;

    do {
        gfs = GFS_Open(fid);
    } while (gfs == NULL);
    size = GFS_GetFileSize(gfs);
    GFS_Close(gfs);
    raw = cpk_mem_alloc(size);
    if (raw == NULL) {
        return NULL;
    }
    for (retry = 0; retry < 10; retry++) {
        adx_file_load_by_id(fid, 0, raw, size);
        if (fid >= 0) {
            break;
        }
    }
    if (size < 0) {
        return NULL;
    }
    size = (Sint32)cpk_lz_get_size((const Uint8 *)raw);
    dst = cpk_mem_alloc(size);
    cpk_lz_decompress((Uint32)size, (const Uint8 *)raw + 12, (Uint8 *)dst);
    cpk_mem_free(&raw);
    return dst;
}

/* 0x0605B6F8 */
Uint8 *cpk_gfs_stream_open(Sint32 fid)
{
    Sint32 size;
    Uint8 *buf;

    CSH_Init();
    do {
        g_cpk_read_file = GFS_Open(fid);
    } while (g_cpk_read_file == NULL);
    adx_file_set_mode(g_cpk_read_file, 0);
    size = GFS_GetFileSize(g_cpk_read_file);
    g_cpk_file_size = size;
    buf = cpk_mem_alloc(size);
    g_cpk_read_cursor = buf;
    if (buf == NULL) {
        GFS_Close(g_cpk_read_file);
        return NULL;
    }
    g_cpk_read_active = 1;
    g_cpk_bytes_read = 0;
    return buf;
}

/* 0x0605B78C */
Uint16 cpk_gfs_stream_poll(void)
{
    Sint32 nsct;
    Sint32 nread;

    if (g_cpk_read_active != 0) {
        adx_file_request_sectors(g_cpk_read_file, 20);
    }
    cpk_wait_vblank();
    if (g_cpk_read_active != 0) {
        nsct = adx_file_sector_count(g_cpk_read_file);
        nread = adx_file_read_sectors(g_cpk_read_file, nsct, g_cpk_read_cursor, 0xA000);
        g_cpk_read_cursor = (Uint8 *)g_cpk_read_cursor + nread;
        g_cpk_bytes_read += nread;
        if (g_cpk_bytes_read >= g_cpk_file_size) {
            GFS_Close(g_cpk_read_file);
            g_cpk_read_active = 0;
        }
    }
    return g_cpk_read_active;
}

/* 0x0605B834 */
void cpk_gfs_prefetch_font(void)
{
    do {
        g_cpk_preload_file = GFS_Open(88);
    } while (g_cpk_preload_file == NULL);
    adx_file_set_mode(g_cpk_preload_file, 1);
    while (adx_file_request_sectors(g_cpk_preload_file, GFS_GetFileSectors(g_cpk_preload_file)) <= 0) {
        cpk_wait_vblank();
    }
    cpk_wait_vblank();
}

/* 0x0605B8A0 */
void cpk_gfs_ensure_text_font(void)
{
    Sint32 size;
    Sint32 nsct;
    Uint8 *buf;

    if (g_cpk_menu_text == NULL) {
        g_cpk_menu_text = (Uint8 *)cpk_gfs_load_file(58);
    }
    if (g_cpk_text_font == NULL) {
        adx_file_seek(g_cpk_preload_file, 0, 0);
        size = GFS_GetFileSize(g_cpk_preload_file);
        buf = (Uint8 *)cpk_mem_alloc(size);
        g_cpk_text_font = buf;
        nsct = GFS_GetFileSectors(g_cpk_preload_file);
        adx_file_read_sectors(g_cpk_preload_file, nsct, buf, size);
    }
}

/* 0x0605B92C */
void cpk_mem_init(void)
{
    Uint16 i;

    for (i = 0; i < 512; i++) {
        g_cpk_allocation_table[i] = 0;
    }
}

/* 0x0605B954 */
Uint16 cpk_mem_blocks_for_size(Sint32 size)
{
    Uint16 blocks;

    blocks = (Uint16)(size / 2048);
    if ((size & 0x7FF) != 0) {
        blocks++;
    }
    return blocks;
}

/* 0x0605B988 */
Uint8 *cpk_mem_alloc(Sint32 size)
{
    Uint16 need;
    Uint32 addr;
    Uint16 i;
    Uint16 j;
    Uint16 run;

    need = cpk_mem_blocks_for_size(size);
    addr = 0x00200000UL;
    for (i = 0; i < 512; i++) {
        if (g_cpk_allocation_table[i] == 0) {
            j = i;
            run = 0;
            for (; j < 512; j++) {
                if (g_cpk_allocation_table[j] != 0) {
                    break;
                }
                run++;
                if (run == need) {
                    while (need-- != 0) {
                        g_cpk_allocation_table[i] = addr;
                        i++;
                    }
                    return (Uint8 *)addr;
                }
            }
        }
        addr += 2048;
    }
    return NULL;
}

/* 0x0605BA28 */
Uint8 *cpk_mem_calloc(Sint32 size)
{
    Uint32 *dst;
    Uint8 *base;
    Uint32 count;

    dst = (Uint32 *)cpk_mem_alloc(size);
    if (dst == NULL) {
        return NULL;
    }
    base = (Uint8 *)dst;
    count = (Uint32)cpk_mem_blocks_for_size(size) << 9;
    while (count != 0) {
        *dst++ = 0;
        count--;
    }
    return base;
}

/* 0x0605BA78 */
Uint32 cpk_mem_free(Uint8 **handle)
{
    Uint32 value;
    Uint16 index;
    Uint16 count;

    value = (Uint32)*handle;
    for (index = 0; index < 512; index++) {
        if (g_cpk_allocation_table[index] == value) {
            count = 0;
            for (; index < 512; index++) {
                if (g_cpk_allocation_table[index] == value) {
                    g_cpk_allocation_table[index] = 0;
                    count++;
                }
            }
            *handle = NULL;
            return count;
        }
    }
    return 0;
}

/* 0x0605BADC */
void cpk_vram_blit_2d(const Uint32 *src, Uint8 *dst, Uint16 w, Uint16 h, Uint32 bpp)
{
    Uint32 *d32;
    Uint16 x;

    switch (bpp) {
    case CPK_VRAM_BPP_32BIT:
        while (h-- != 0) {
            DMA_ScuCopy(dst, src, (Uint32)w * 4);
            src += w;
            dst += 2048;
        }
        break;
    case CPK_VRAM_BPP_16BIT:
        while (h-- != 0) {
            DMA_ScuCopy(dst, src, (Uint32)w * 2);
            src += w >> 1;
            dst += 2048;
        }
        break;
    case CPK_VRAM_BPP_8BIT:
        d32 = (Uint32 *)dst;
        while (h-- != 0) {
            for (x = 0; x < (Uint16)(w >> 2); x++) {
                *d32++ = *src++;
            }
            dst += 512;
            d32 = (Uint32 *)dst;
        }
        break;
    case CPK_VRAM_BPP_4BIT:
        d32 = (Uint32 *)dst;
        while (h-- != 0) {
            for (x = 0; x < (Uint16)(w >> 3); x++) {
                *d32++ = *src++;
            }
            dst += 256;
            d32 = (Uint32 *)dst;
        }
        break;
    }
}

/* 0x0605BC18 */
void cpk_lz_decompress(Uint32 size, const Uint8 *src, Uint8 *dst)
{
    Uint32 i;
    Uint32 j;
    Uint32 k;
    Uint32 r;
    Uint32 c;
    Uint32 flags;

    g_cpk_lz_output_size = size;
    g_cpk_lz_input = src;
    g_cpk_lz_output = dst;
    g_cpk_lz_read_offset = 0;
    g_cpk_lz_write_offset = 0;
    if (size >= 0x40000UL) {
        while (1) {
            g_cpk_lz_byte_count++;
        }
    }
    for (i = 0; i <= 0x410UL; i++) {
        g_cpk_lz_window[i] = 0;
    }
    r = 0x3EE;
    flags = 0;
    for (;;) {
        flags >>= 1;
        if ((flags & 0x100) == 0) {
            flags = (Uint32)src[g_cpk_lz_read_offset++] | 0xFF00UL;
        }
        if (flags & 1) {
            c = src[g_cpk_lz_read_offset++];
            dst[g_cpk_lz_write_offset++] = (Uint8)c;
            g_cpk_lz_window[r++] = (Uint8)c;
            r &= 0x3FF;
            if (g_cpk_lz_write_offset > g_cpk_lz_output_size) {
                break;
            }
        } else {
            i = src[g_cpk_lz_read_offset++];
            j = src[g_cpk_lz_read_offset++];
            i |= (j & 0xF0) << 4;
            j = (j & 0x0F) + 2;
            for (k = 0; k <= j; k++) {
                c = g_cpk_lz_window[(i + k) & 0x3FF];
                dst[g_cpk_lz_write_offset++] = (Uint8)c;
                g_cpk_lz_window[r++] = (Uint8)c;
                r &= 0x3FF;
                if (g_cpk_lz_write_offset > g_cpk_lz_output_size) {
                    return;
                }
            }
        }
    }
}

/* 0x0605BD68 */
Uint32 cpk_lz_get_size(const Uint8 *hdr)
{
    Uint32 b0;
    Uint32 b1;
    Uint32 b2;
    Uint32 b3;

    b0 = hdr[8];
    b1 = hdr[9];
    b2 = hdr[10];
    b3 = hdr[11];
    return b0 | (b1 << 8) | (b2 << 16) | (b3 << 24);
}

/* 0x0605BD9C */
void cpk_vram_fill32(Uint32 *dst, Uint32 val, Uint32 count)
{
    Uint32 *base;

    base = dst;
    dst += count;
    while (dst > base) {
        *--dst = val;
    }
}

/* 0x0605BDB8 */
Uint16 cpk_dma_queue_push(Uint16 type, Uint32 src, Uint32 dst, Uint32 size, Uint16 width, Uint16 height)
{
    CpkDmaQueueEntry *entry;

    if (g_cpk_dma_queue_count == 8) {
        return 0;
    }
    entry = &g_cpk_dma_queue[g_cpk_dma_queue_count];
    entry->type = type;
    entry->src = src;
    entry->dst = dst;
    entry->size = size;
    entry->width = width;
    entry->height = height;
    return ++g_cpk_dma_queue_count;
}

/* 0x0605BE18 */
void cpk_vdp2_fade_colormix(Uint32 surface, Sint16 step)
{
    Sint16 level;
    Sint32 done;

    done = 0;
    if (step > 0) {
        level = 31;
    } else {
        level = 0;
    }
    step = (Sint16)-step;
    do {
        if (done == 0) {
            if (step > 0) {
                level += step;
                if (level >= 31) {
                    level = 31;
                    done = 1;
                }
            } else {
                level += step;
                if (level <= 0) {
                    level = 0;
                    done = 1;
                }
            }
            cpk_set_surface_ratio(surface, (Uint8)level);
        }
        cpk_wait_vblank();
        if (g_cpk_reset_requested != 0) {
            break;
        }
    } while (done == 0);
}
