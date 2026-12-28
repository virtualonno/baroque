#include "saturn/types.h"
#include "saturn/sh2.h"
#include "saturn/cdc.h"
#include "baroque/adx.h"

Sint32 g_adx_read_fad __attribute__((section(".xbss"))) = 0;
Sint32 g_adx_read_stream_id __attribute__((section(".xbss"))) = 0;
Sint32 g_adx_cd_trace[256] __attribute__((section(".b0"))) = { 0 };
Sint32 g_adx_read_sectors __attribute__((section(".b1"))) = 0;
AdxCdHandle g_adx_cd_files[16] __attribute__((section(".b2"))) = { 0 };
Sint32 g_adx_read_filter __attribute__((section(".b2"))) = 0;
/* CRI ADX CD-Block (CDC) low-level streaming driver. */

#define TRACE_READ(op) do { \
    for (i = 0; i < 16; i++) { \
        if (g_adx_cd_files[i].id == id) \
            break; \
    } \
    g_adx_cd_trace[g_adx_cd_trace_cursor] = (id << 16) | (op); \
    g_adx_cd_trace[g_adx_cd_trace_cursor + 1] = (fad - g_adx_cd_files[i].start_fad) * 2048; \
    g_adx_cd_trace[g_adx_cd_trace_cursor + 2] = fad; \
    g_adx_cd_trace[g_adx_cd_trace_cursor + 3] = count; \
    g_adx_cd_trace_cursor = (g_adx_cd_trace_cursor + 4) % 128; \
    g_adx_cd_trace[g_adx_cd_trace_cursor] = -1; \
} while (0)

void adx_cd_err(void)
{
}

Sint32 adx_cd_lock(void)
{
    Sint32 imask;

    imask = (Sint32)((sh2_get_sr() & 0xF0UL) >> 4);
    sh2_set_sr(sh2_get_sr() | 0xF0UL);
    return imask;
}

void adx_cd_unlock(Sint32 imask)
{
    Uint32 sr;

    sr = sh2_get_sr();
    sr &= ~0xF0UL;
    sr |= ((Uint32)imask << 4);
    sh2_set_sr(sr);
}

void adx_cd_wait_ms(Sint32 ms)
{
    Sint32 i;
    Sint32 n;

    n = ms * 7000;
    for (i = 0; i < n; i++) {
    }
}

Sint32 adx_cd_wait_hirq(Sint32 mask)
{
    Sint32 i;

    for (i = 0; i < 100000; i++) {
        if ((CDC_GetHirq() & mask) != 0) {
            break;
        }
    }
    if (i >= 100000) {
        return 0;
    }
    return 1;
}

Sint32 adx_cd_get_stat(Sint32 *fad_out)
{
    CdcStatus stat;
    Sint32 imask;
    Sint32 i;

    i = 0;
    imask = adx_cd_lock();
    if (CDC_GetPeriodicStatus(&stat) != 0) {
        if (CDC_GetStatus(&stat) != 0) {
            for (; i < 100000; i++) {
                if (CDC_GetPeriodicStatus(&stat) == 0) {
                    break;
                }
            }
        }
    }
    adx_cd_unlock(imask);

    if (i >= 100000 || stat.status == 0xFFU) {
        g_adx_cd_error = 1;
        if (fad_out != NULL) {
            *fad_out = 0;
        }
        return -1;
    }
    if (fad_out != NULL) {
        *fad_out = stat.fad;
    }
    return (Sint32)(stat.status & 0x0FU);
}

Sint32 adx_cd_set_filter(Sint32 unused, Sint32 flt, Sint32 cond, Sint32 sub)
{
    Sint32 imask;
    Sint32 ok;

    ok = 0;
    imask = adx_cd_lock();
    CDC_SetFilterRange(flt, cond, sub);
    if (adx_cd_wait_hirq(0x40) != 0) {
        CDC_SetFilterMode(flt, 0x40);
        if (adx_cd_wait_hirq(0x40) != 0) {
            CDC_SetFilterConnection(flt, 3, flt, 0xFF);
            if (adx_cd_wait_hirq(0x40) != 0) {
                ok = 1;
            }
        }
    }
    adx_cd_unlock(imask);
    return ok;
}

Sint32 adx_cd_reset_filter(Sint32 unused, Sint32 flt)
{
    Sint32 imask;
    Sint32 ok;

    ok = 0;
    imask = adx_cd_lock();
    CDC_ResetSelector(0, flt);
    if (adx_cd_wait_hirq(0x40) != 0) {
        CDC_SetFilterConnection(flt, 3, 0xFF, 0xFF);
        if (adx_cd_wait_hirq(0x40) != 0) {
            ok = 1;
        }
    }
    adx_cd_unlock(imask);
    return ok;
}

Sint32 adx_cd_connect_cd(Sint32 flt)
{
    Sint32 i;
    Sint32 ok;

    ok = 0;
    adx_cd_lock();
    for (i = 0; i < 10; i++) {
        if (CDC_SetDeviceConnection(flt) == 0) {
            break;
        }
        adx_cd_wait_ms(1);
    }
    if (i < 10) {
        if (adx_cd_wait_hirq(0x40) == 1) {
            ok = 1;
        }
    }
    adx_cd_lock();
    return ok;
}

Sint32 adx_cd_start_read(Sint32 id, Sint32 filter, Sint32 fad, Sint32 count)
{
    struct AdxCdReadRequest {
        CdcPlay play;
        Sint32 fad;
    } request;
    Sint32 mask, st, i;

    if (count <= 0)
        return 0;
    mask = adx_cd_lock();
    st = adx_cd_get_stat(&request.fad);
    if (st == -1) {
        count = 0;
    } else {
        if (st == 1 || st == 2) {
            if (!adx_cd_connect_cd(filter)) {
                count = 0;
                goto done;
            }
            g_adx_read_stream_id = id;
            g_adx_read_filter = filter;
            g_adx_read_fad = fad;
            g_adx_read_sectors = count;
            request.play.start.type = CDC_POSITION_FAD;
            request.play.start.address.fad = fad;
            request.play.end.type = CDC_POSITION_FAD;
            request.play.end.address.fad = count;
            request.play.mode = 0;
            CDC_Play(&request.play);
            TRACE_READ(1);
        } else if (st == 3) {
            /* Extend only a contiguous read on the same connection, with
             * more than two sectors left before the current end. */
            if (g_adx_read_stream_id != id) {
                count = 0;
                goto done;
            }
            if (g_adx_read_filter != filter) {
                count = 0;
                goto done;
            }
            if (fad != g_adx_read_fad + g_adx_read_sectors || fad - request.fad <= 2) {
                count = 0;
                goto done;
            }

            g_adx_read_stream_id = id;
            g_adx_read_filter = filter;
            g_adx_read_sectors += count;
            request.play.start.type = CDC_POSITION_FAD;
            request.play.start.address.fad = g_adx_read_fad;
            request.play.end.type = CDC_POSITION_FAD;
            request.play.end.address.fad = g_adx_read_sectors;
            request.play.mode = 0xFFU;
            CDC_Play(&request.play);
            TRACE_READ(2);
        } else if (st == 9) {
            request.play.start.type = CDC_POSITION_END;
            request.play.end.type = CDC_POSITION_END;
            request.play.mode = 0xFFU;
            CDC_Play(&request.play);
        } else {
            count = 0;
        }
    }
done:
    adx_cd_unlock(mask);
    return count;
}

Sint32 adx_cd_stop_read(Sint32 id)
{
    struct AdxCdSeekRequest {
        CdcPosition pos;
        Sint32 fad;
    } seek;
    Sint32 st, i;

    if (g_adx_read_stream_id != id)
        return 0;
    st = adx_cd_get_stat(&seek.fad);
    if (st == -1 || st == 1 || st == 2)
        return 0;
    seek.pos.type = CDC_POSITION_END;
    CDC_Seek(&seek.pos);
    for (i = 0; i < 16; i++) {
        if (g_adx_cd_files[i].id == id)
            break;
    }
    g_adx_cd_trace[g_adx_cd_trace_cursor] = (id << 16) | 3;
    g_adx_cd_trace[g_adx_cd_trace_cursor + 1] = g_adx_read_stream_id;
    g_adx_cd_trace[g_adx_cd_trace_cursor + 2] = st;
    g_adx_cd_trace[g_adx_cd_trace_cursor + 3] = seek.fad;
    g_adx_cd_trace_cursor = (g_adx_cd_trace_cursor + 4) % 128;
    g_adx_cd_trace[g_adx_cd_trace_cursor] = -1;
    return 1;
}

Sint32 adx_cd_check_stop(Sint32 flt, Sint32 fad, Sint32 nsct)
{
    CdcPosition pos;
    Sint32 st;

    if (g_adx_read_filter != flt) {
        return 0;
    }
    st = adx_cd_get_stat(NULL);
    if (st == -1 || st == 1 || st == 2) {
        return 0;
    }
    if (fad < g_adx_read_fad + nsct && fad + nsct >= g_adx_read_fad) {
        pos.type = CDC_POSITION_END;
        CDC_Seek(&pos);
        return 1;
    }
    return 0;
}

Sint32 adx_cd_get_fad(Sint32 id)
{
    Sint32 cur_fad;
    Sint32 st;

    if (g_adx_read_stream_id != id) {
        return -1;
    }
    st = adx_cd_get_stat(&cur_fad);
    if (st == -1) {
        return -2;
    }
    if (st == 1 || st == 2) {
        return -1;
    }
    if (st == 3) {
        return cur_fad;
    }
    return -2;
}

Sint32 adx_cd_alloc_id(void)
{
    Sint32 id;
    Sint32 i;

    do {
        id = g_adx_next_stream_id++;
        for (i = 0; i < 16; i++) {
            if (id == g_adx_cd_files[i].id) {
                break;
            }
        }
    } while (i != 16);
    return id;
}

void adx_cd_init(void)
{
    memset(g_adx_cd_files, 0, sizeof(g_adx_cd_files));
    g_adx_next_stream_id = 0;
    g_adx_read_stream_id = -1;
    g_adx_read_filter = -1;
    g_adx_read_fad = 0;
    g_adx_read_sectors = 0;
}
