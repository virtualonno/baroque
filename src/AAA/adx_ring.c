/*
 * CRI ADX bitstream ring buffer (ADXRBF) and interrupt-mask lock primitives.
 */

#include "saturn/types.h"
#include "saturn/sh2.h"
#include "baroque/adx.h"

AdxRingBuf g_adx_ring_pool[16] __attribute__((section(".xbss"))) = { 0 };

void adx_ring_err(Sint32 code)
{
}

Sint32 adx_ring_lock(void)
{
    Sint32 imask;

    imask = (Sint32)((sh2_get_sr() & 0xF0UL) >> 4);
    sh2_set_sr(sh2_get_sr() | 0xF0UL);
    return imask;
}

void adx_ring_unlock(AdxRingBuf *rb, Sint32 imask)
{
    Uint32 sr;

    sr = sh2_get_sr();
    sr &= ~0xF0UL;
    sr |= ((Uint32)imask << 4);
    sh2_set_sr(sr);
}

void adx_ring_init(void)
{
    memset(g_adx_ring_pool, 0, sizeof(g_adx_ring_pool));
}

AdxRingBuf *adx_ring_create(Sint8 *buf, Sint32 bsize, Sint32 xsize, Sint8 mode)
{
    Sint32 i;
    AdxRingBuf *rb;

    for (i = 0; i < 16; i++) {
        if (g_adx_ring_pool[i].used == 0) {
            break;
        }
    }
    if (i == 16) {
        return NULL;
    }

    rb = &g_adx_ring_pool[i];
    rb->used = 1;
    rb->buf = buf;
    rb->bsize = bsize;
    rb->xsize = xsize;
    rb->mode = mode;
    adx_ring_reset(rb);
    return rb;
}

void adx_ring_destroy(AdxRingBuf *rb)
{
    if (rb != NULL) {
        memset(rb, 0, sizeof(*rb));
        rb->used = 0;
    }
}

void adx_ring_reset(AdxRingBuf *rb)
{
    rb->ndata = 0;
    rb->wpos = 0;
    rb->rpos = 0;
    rb->overflow = 0;
}

Sint32 adx_ring_get_overflow(const AdxRingBuf *rb)
{
    return rb->overflow;
}

void adx_ring_clear_overflow(AdxRingBuf *rb)
{
    rb->overflow = 0;
}

Sint32 adx_ring_get_ndata(const AdxRingBuf *rb)
{
    return rb->ndata;
}

Sint32 adx_ring_get_space(const AdxRingBuf *rb)
{
    return rb->bsize - rb->ndata;
}

Sint8 *adx_ring_get_read_ptr(AdxRingBuf *rb, Sint32 *len_out)
{
    Sint32 imask;
    Sint32 avail;
    Sint32 contig;

    imask = adx_ring_lock();
    contig = rb->bsize - rb->rpos + rb->xsize;
    avail = rb->ndata;
    if (avail > contig) {
        avail = contig;
    }
    *len_out = avail;
    adx_ring_unlock(rb, imask);
    return rb->buf + rb->rpos;
}

Sint32 adx_ring_advance_read(AdxRingBuf *rb, Sint32 nbyte)
{
    Sint32 imask;

    imask = adx_ring_lock();
    if (nbyte > rb->ndata) {
        nbyte = rb->ndata;
    }
    rb->rpos = (rb->rpos + nbyte) % rb->bsize;
    rb->ndata -= nbyte;
    if (rb->ndata < 0) {
        adx_ring_err(1);
    }
    adx_ring_unlock(rb, imask);
    return nbyte;
}

Sint8 *adx_ring_get_write_ptr(AdxRingBuf *rb, Sint32 *len_out)
{
    if (rb->mode == 1) {
        *len_out = (adx_ring_get_space(rb) < rb->bsize - rb->wpos)
                   ? adx_ring_get_space(rb)
                   : (rb->bsize - rb->wpos);
    } else {
        *len_out = rb->bsize - rb->wpos;
    }
    return rb->buf + rb->wpos;
}

Sint8 *adx_ring_get_buf(const AdxRingBuf *rb)
{
    return rb->buf;
}

Sint32 adx_ring_get_bsize(const AdxRingBuf *rb)
{
    return rb->bsize;
}

Sint32 adx_ring_advance_write(AdxRingBuf *rb, Sint32 nbyte)
{
    Sint32 imask;
    Sint32 prev_wpos;

    imask = adx_ring_lock();
    prev_wpos = rb->wpos;
    if (rb->mode == 0) {
        rb->ndata += nbyte;
        rb->wpos = (rb->wpos + nbyte) % rb->bsize;
        if (rb->ndata > rb->bsize) {
            adx_ring_err(2);
            rb->overflow = 1;
            rb->ndata = rb->bsize;
            rb->rpos = rb->wpos;
        }
    } else {
        nbyte = (nbyte < adx_ring_get_space(rb)) ? nbyte : adx_ring_get_space(rb);
        rb->ndata += nbyte;
        rb->wpos = (rb->wpos + nbyte) % rb->bsize;
    }

    if (rb->wpos <= prev_wpos || prev_wpos < rb->xsize) {
        memcpy(rb->buf + rb->bsize, rb->buf, (unsigned int)rb->xsize);
    }

    adx_ring_unlock(rb, imask);
    return nbyte;
}

void adx_ring_seek(AdxRingBuf *rb, Sint32 pos)
{
    Sint32 imask;

    imask = adx_ring_lock();
    rb->ndata = 0;
    rb->rpos = pos;
    rb->wpos = pos;
    adx_ring_unlock(rb, imask);
}
