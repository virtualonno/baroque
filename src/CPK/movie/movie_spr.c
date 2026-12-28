/* VDP1 sprite VRAM management, archive loading, command submission, and 3D rotation. */

#include "saturn/vdp1.h"
#include "baroque/cpk_movie.h"

CpkDmaQueueEntry g_cpk_dma_queue[8] __attribute__((section(".b0"))) = { 0 };
static Uint32 g_cpk_dma_queue_tail[4] __attribute__((section(".b0"))) = { 0 };
CpkSprCharEntry g_cpk_sprite_chars[16] __attribute__((section(".b0"))) = { 0 };
Uint16 g_cpk_palette_shadow[512] __attribute__((section(".b0"))) = { 0 };
Uint16 g_cpk_text_width __attribute__((section(".b0"))) = 0;
Uint16 g_cpk_movie_id __attribute__((section(".b0"))) = 0;
Uint16 g_cpk_reset_requested __attribute__((section(".b1"))) = 0;
Uint16 g_cpk_title_timer __attribute__((section(".b1"))) = 0;
Uint32 g_cpk_palette_bytes __attribute__((section(".b1"))) = 0;
static Uint32 g_cpk_palette_reserved __attribute__((section(".b1"))) = 0;
Uint16 g_cpk_title_input_delay __attribute__((section(".b1"))) = 0;
Uint32 g_cpk_movie_destination __attribute__((section(".b1"))) = 0;
CpkImgInfo g_cpk_bitmap_info __attribute__((section(".b2"))) = { 0 };
Uint16 g_cpk_text_y __attribute__((section(".b2"))) = 0;
Uint8 *g_cpk_image_buffer __attribute__((section(".b2"))) = 0;
Uint32 g_cpk_playback_reset_aux __attribute__((section(".b2"))) = 0;
Uint32 g_cpk_menu_scroll_y __attribute__((section(".b2"))) = 0;
CpkVdp1Cmd g_cpk_sprite_commands[32] __attribute__((section(".b3"))) = { 0 };

/* Sprite origin flags select the quadrant used to place a character. */
enum {
    CPK_SPRITE_ORIGIN_CENTER = 0,
    CPK_SPRITE_ORIGIN_TOP_LEFT = 1,
    CPK_SPRITE_ORIGIN_TOP_RIGHT = 4,
    CPK_SPRITE_ORIGIN_BOTTOM_LEFT = 8
};

/* 0x0605A7AC */
void cpk_spr_vram_init(void)
{
    Sint32 p;

    p = 0x25C80000;
    do {
        p -= 4;
        *(Uint32 *)p = 0x80008000UL;
    } while (p > 0x25C00000);
    g_cpk_texture_cursor = 0x25C08000UL;
    g_cpk_sprite_char_index = 0;
}

/* 0x0605A7E8 */
Uint32 cpk_spr_load_archive(const Uint8 *src)
{
    Uint32 mode;
    Uint32 pal_cnt;
    Uint32 bpp;
    Uint32 sz;
    Uint8 *buf;
    const Uint8 *hdr;
    Uint16 count;
    const Uint8 *pix;
    Uint16 h;

    mode = src[0];
    pal_cnt = (Uint32)src[2] | ((Uint32)src[3] << 8);
    bpp = src[4];
    if (pal_cnt != 0) {
        if (bpp != 0) {
            cpk_write_color_ram(256, 256, pal_cnt * 2, src + 12);
        } else {
            cpk_write_color_ram(256, 512, pal_cnt * 2, src + 12);
        }
    }

    sz = src[8];
    sz |= (Uint32)src[9] << 8;
    sz |= (Uint32)src[10] << 16;
    sz |= (Uint32)src[11] << 24;
    hdr = (const Uint8 *)cpk_mem_alloc((Sint32)sz);
    buf = (Uint8 *)hdr;
    src += pal_cnt * 2 + 12;
    if (mode == 0) {
        cpk_lz_decompress(sz, src, (Uint8 *)hdr);
    }

    count = hdr[0];
    count |= (Uint16)hdr[1] << 8;
    pix = hdr + (count * 2 + 2);
    hdr += 2;
    while (count-- != 0) {
        sz = (Uint32)hdr[0] * ((Uint32)hdr[1] << 5);
        if (bpp != 0) {
            sz *= 2;
        }
        DMA_ScuCopy((void *)g_cpk_texture_cursor, pix, sz);
        g_cpk_sprite_chars[g_cpk_sprite_char_index].srca = (Uint16)((g_cpk_texture_cursor - 0x25C00000UL) >> 3);
        h = hdr[1];
        if (h == 32) {
            h = 254;
        } else {
            h = (Uint16)(h * 8);
        }
        g_cpk_sprite_chars[g_cpk_sprite_char_index].size = (Uint16)(((Uint16)hdr[0] << 8) | h);
        pix += sz;
        hdr += 2;
        g_cpk_texture_cursor += sz;
        g_cpk_sprite_char_index++;
    }
    if (mode == 0) {
        cpk_mem_free(&buf);
    }
    return 0;
}

/* 0x0605A998 */
void cpk_spr_upload_char8(const Uint8 *src, Uint16 width, Uint16 height)
{
    Uint32 sz;

    sz = (Uint32)width * (Uint32)height;
    DMA_ScuCopy((Uint8 *)g_cpk_texture_cursor, src, sz);
    g_cpk_sprite_chars[g_cpk_sprite_char_index].srca = (Uint16)((g_cpk_texture_cursor - 0x25C00000UL) >> 3);
    g_cpk_sprite_chars[g_cpk_sprite_char_index].size = (Uint16)(((width >> 3) << 8) | height);
    g_cpk_texture_cursor += sz;
    g_cpk_sprite_char_index++;
}

/* 0x0605AA10 */
Uint8 *cpk_spr_upload_char16(const Uint16 *src)
{
    Uint16 width;
    Uint16 height;
    Uint32 sz;
    const Uint8 *pix;

    width = *src++;
    height = *src++;
    sz = (Uint32)width * (Uint32)height * 2;
    pix = (const Uint8 *)src;
    DMA_ScuCopy((Uint8 *)g_cpk_texture_cursor, pix, sz);
    g_cpk_sprite_chars[g_cpk_sprite_char_index].srca = (Uint16)((g_cpk_texture_cursor - 0x25C00000UL) >> 3);
    g_cpk_sprite_chars[g_cpk_sprite_char_index].size = (Uint16)(((width >> 3) << 8) | height);
    g_cpk_texture_cursor += sz;
    g_cpk_sprite_char_index++;
    return (Uint8 *)(pix + sz);
}

/* 0x0605AA94 */
Uint16 cpk_spr_load_char16_file(Sint32 fid, Uint16 count)
{
    Uint8 *buf;
    Uint8 *p;
    Uint16 i;

    buf = cpk_gfs_load_lz_file(fid);
    if (buf == NULL) {
        return 0;
    }
    p = (Uint8 *)buf;
    for (i = 0; i < count; i++) {
        p = cpk_spr_upload_char16((const Uint16 *)p);
    }
    cpk_mem_free(&buf);
    return count;
}

/* 0x0605AAEC */
void cpk_spr_cmd_init(void)
{
    Uint16 i;
    CpkVdp1Cmd *cmd;

    cmd = g_cpk_sprite_commands;
    for (i = 0; i < 32; i++) {
        cmd->ctrl = 0;
        cmd->link = 0;
        cmd->pmod = 0;
        cmd->colr = 0;
        cmd->srca = 0;
        cmd->size = 0;
        cmd->xa = 0;
        cmd->ya = 0;
        cmd->xb = 0;
        cmd->yb = 0;
        cmd->xc = 0;
        cmd->yc = 0;
        cmd->xd = 0;
        cmd->yd = 0;
        cmd->grda = 0;
        cmd->dummy = 0;
        cmd++;
    }

    cmd = g_cpk_sprite_commands;
    cmd->ctrl = 9;
    cmd->xc = 351;
    cmd->yc = 223;
    cmd++;

    cmd->ctrl = 10;
    cmd++;

    cmd->ctrl = 8;
    cmd->xc = 351;
    cmd->yc = 223;
    cmd++;

    cmd->ctrl = 4;
    cmd->pmod = 40;
    cmd->xb = 351;
    cmd->xc = 351;
    cmd->yc = 223;
    cmd->yd = 223;
}

/* 0x0605AC18 */
void cpk_spr_cmd_begin(void)
{
    g_cpk_command_cursor = &g_cpk_sprite_commands[4];
    g_cpk_command_count = 3;
}

/* 0x0605AC38 */
void cpk_spr_cmd_flush(void)
{
    g_cpk_command_cursor->ctrl = 0x8000;
    DMA_ScuCopy(VDP1_VRAM_PTR, g_cpk_sprite_commands, 1024);
}

/* 0x0605AC6C */
Uint16 cpk_spr_cmd_push(
    Uint16 ctrl, Uint16 pmod, Uint16 colr, Uint16 srca, Uint16 size,
    Uint16 xa, Uint16 ya, Uint16 xb, Uint16 yb,
    Uint16 xd, Uint16 yd, Uint16 xc, Uint16 yc)
{
    if (g_cpk_command_count != 31) {
        if (ctrl == 0) {
            g_cpk_command_cursor->ctrl = 2;
        } else {
            g_cpk_command_cursor->ctrl = ctrl;
        }
        g_cpk_command_cursor->pmod = pmod;
        g_cpk_command_cursor->colr = colr;
        g_cpk_command_cursor->srca = srca;
        g_cpk_command_cursor->size = size;
        g_cpk_command_cursor->xa = xa;
        g_cpk_command_cursor->ya = ya;
        g_cpk_command_cursor->xb = xb;
        g_cpk_command_cursor->yb = yb;
        g_cpk_command_cursor->xc = xc;
        g_cpk_command_cursor->yc = yc;
        g_cpk_command_cursor->xd = xd;
        g_cpk_command_cursor->yd = yd;
        g_cpk_command_cursor++;
        g_cpk_command_count++;
        return 0;
    }
    return 0xFFFF;
}

/* 0x0605AD88 */
Uint16 cpk_scale_pct(Uint16 val, Uint16 pct)
{
    return (Uint16)((Sint32)((Uint32)val * (Uint32)pct) / 100);
}

/* Queue an explicit quad, line, or axis-aligned sprite command. */
Uint16 cpk_submit_task_sprite(CpkTaskSlot *task)
{
    CpkSprDisp *spr;
    Uint16 w, h, x;
    Uint32 y;
    Uint16 xa, ya, xb, yb, yc, xc, xd, yd;
    Uint16 *points, top;
    Uint32 bottom;

    spr = &task->spr;
    if (task->spr.flags & 16) {
        points = task->quad_pts;
        xa = *points++;
        ya = *points++;
        xb = *points++;
        yb = *points++;
        xc = *points++;
        yc = *points++;
        xd = *points++;
        yd = *points++;
        return cpk_spr_cmd_push(spr->ctrl, task->spr.pmod, task->spr.colr,
            g_cpk_sprite_chars[spr->char_id].srca, g_cpk_sprite_chars[spr->char_id].size,
            xa, ya, xb, yb, xd, yd, xc, yc);
    }

    /* VDP1 line command: only the first two vertices are used. */
    if (spr->ctrl == 6) {
        xc = task->x0 >> 16;
        xd = 0;
        ya = task->y0 >> 16;
        yb = task->x1 >> 16;
        yd = task->y1 >> 16;
        return cpk_spr_cmd_push(spr->ctrl, task->spr.pmod, task->spr.colr,
            g_cpk_sprite_chars[spr->char_id].srca, g_cpk_sprite_chars[spr->char_id].size,
            xc, ya, yb, yd, xd, xd, xd, xd);
    }

    /* The origin flags select full extents or half extents per axis. */
    switch (task->spr.flags & 13) {
    case CPK_SPRITE_ORIGIN_TOP_LEFT:
        w = (g_cpk_sprite_chars[spr->char_id].size >> 8) * 8;
        h = g_cpk_sprite_chars[spr->char_id].size & 255;
        break;
    case CPK_SPRITE_ORIGIN_CENTER:
        w = (g_cpk_sprite_chars[spr->char_id].size >> 8) * 4;
        h = (g_cpk_sprite_chars[spr->char_id].size & 255) >> 1;
        break;
    case CPK_SPRITE_ORIGIN_TOP_RIGHT:
    case CPK_SPRITE_ORIGIN_BOTTOM_LEFT:
        w = (g_cpk_sprite_chars[spr->char_id].size >> 8) * 8;
        h = (g_cpk_sprite_chars[spr->char_id].size & 255) >> 1;
        break;
    default:
        w = h = 0;
        break;
    }
    w = cpk_scale_pct(w, spr->scale);
    h = cpk_scale_pct(h, spr->scale);
    x = task->v_28 >> 16;
    y = (Uint16)(task->v_2c >> 16);

    switch (spr->flags & 13) {
    case CPK_SPRITE_ORIGIN_TOP_LEFT:
        top = y;
        xa = x;
        ya = yb = top;
        xd = xa;
        if (task->spr.flags & 2)
            w >>= 1;
        xb = w + xa;
        xc = xb;
        bottom = y + h - 1;
        yd = bottom;
        yc = yd;
        break;
    default:
    case CPK_SPRITE_ORIGIN_CENTER:
        xa = x - w;
        xd = xa;
        ya = y - h;
        xb = x + w;
        yb = ya;
        bottom = y + h;
        yd = bottom;
        yc = yd;
        xc = xb;
        break;
    case CPK_SPRITE_ORIGIN_TOP_RIGHT:
        xa = x - w;
        xd = xa;
        xb = x;
        ya = y - h;
        yb = ya;
        bottom = y + h;
        yd = bottom;
        yc = yd;
        xc = xb;
        break;
    case CPK_SPRITE_ORIGIN_BOTTOM_LEFT:
        xa = x;
        xd = xa;
        xb = w + xa;
        ya = y - h;
        yb = ya;
        bottom = y + h;
        yd = bottom;
        yc = yd;
        xc = xb;
        break;
    }
    return cpk_spr_cmd_push(spr->ctrl, spr->pmod, spr->colr,
        g_cpk_sprite_chars[spr->char_id].srca, g_cpk_sprite_chars[spr->char_id].size,
        xa, ya, xb, yb, xd, yd, xc, yc);
}

/* 0x0605B064 */
Uint16 cpk_spr_draw_task_rot(CpkTaskSlot *task, Fixed32 angle)
{
    Fixed32 pt[3];
    CpkSprDisp *spr;
    Uint16 w;
    Uint16 h;
    Sint16 x;
    Sint16 y;
    Sint16 xa;
    Sint16 ya;
    Sint16 xb;
    Sint16 yb;
    Sint16 xc;
    Sint16 yc;
    Sint16 xd;
    Sint16 yd;

    spr = &task->spr;
    if (task->spr.flags & 1) {
        w = (Uint16)((g_cpk_sprite_chars[task->spr.char_id].size >> 8) * 8);
        h = (Uint16)(g_cpk_sprite_chars[task->spr.char_id].size & 0xFF);
    } else {
        w = (Uint16)((g_cpk_sprite_chars[task->spr.char_id].size >> 8) * 4);
        h = (Uint16)((g_cpk_sprite_chars[task->spr.char_id].size & 0xFF) >> 1);
    }

    w = cpk_scale_pct(w, spr->scale);
    h = cpk_scale_pct(h, spr->scale);
    x = (Sint16)((Sint32)task->v_28 >> 16);
    y = (Sint16)((Sint32)task->v_2c >> 16);

    if (spr->flags & 1) {
        xa = x;
        ya = y;
        xd = xa;
        yb = ya;
        if (task->spr.flags & 2) {
            xb = (Sint16)((w >> 1) + xd);
            xc = xb;
        } else {
            xb = (Sint16)(w + xa);
            xc = xb;
        }
        yd = (Sint16)(h + y);
        yc = yd;
    } else {
        Fixed32 hh = (Fixed32)h << 16;
        Fixed32 nh = -hh;
        Fixed32 hw = (Fixed32)w << 16;
        Fixed32 nw = -hw;

        cpk_vec3_rotate(pt, nw, nh, 0, angle, 0, 0);
        xa = (Sint16)(x + (Sint16)(pt[0] >> 16));
        ya = (Sint16)(y + (Sint16)(pt[1] >> 16));

        cpk_vec3_rotate(pt, hw, nh, 0, angle, 0, 0);
        xb = (Sint16)(x + (Sint16)(pt[0] >> 16));
        yb = (Sint16)(y + (Sint16)(pt[1] >> 16));

        cpk_vec3_rotate(pt, hw, hh, 0, angle, 0, 0);
        xc = (Sint16)(x + (Sint16)(pt[0] >> 16));
        yc = (Sint16)(y + (Sint16)(pt[1] >> 16));

        cpk_vec3_rotate(pt, nw, hh, 0, angle, 0, 0);
        xd = (Sint16)(x + (Sint16)(pt[0] >> 16));
        yd = (Sint16)(y + (Sint16)(pt[1] >> 16));
    }

    return cpk_spr_cmd_push(
        spr->ctrl,
        spr->pmod,
        spr->colr,
        g_cpk_sprite_chars[spr->char_id].srca,
        g_cpk_sprite_chars[spr->char_id].size,
        (Uint16)xa, (Uint16)ya,
        (Uint16)xb, (Uint16)yb,
        (Uint16)xd, (Uint16)yd,
        (Uint16)xc, (Uint16)yc);
}

/* 0x0605B284 */
void cpk_spr_rot_test(Uint32 w, Uint32 h)
{
    Fixed32 pt[3];

    g_cpk_sprite_angle = 0;
    cpk_vec3_rotate(pt, (Fixed32)((-w) >> 1), (Fixed32)((-h) >> 1), 0, g_cpk_sprite_angle, 0, 0);
    cpk_vec3_rotate(pt, (Fixed32)(w >> 1), (Fixed32)((-h) >> 1), 0, g_cpk_sprite_angle, 0, 0);
    cpk_vec3_rotate(pt, (Fixed32)(w >> 1), (Fixed32)(h >> 1), 0, g_cpk_sprite_angle, 0, 0);
    cpk_vec3_rotate(pt, (Fixed32)((-w) >> 1), (Fixed32)(h >> 1), 0, g_cpk_sprite_angle, 0, 0);

    g_cpk_sprite_angle += 0x00010000;
    if (g_cpk_sprite_angle > 0x00B40000) {
        g_cpk_sprite_angle = (Fixed32)0xFF4C0000UL;
    }
    g_cpk_sprite_phase++;
    if (g_cpk_sprite_phase > 100) {
        g_cpk_sprite_phase = 1;
    }
}

/* 0x0605B354 */
void cpk_vec3_rotate(Fixed32 *out, Fixed32 x, Fixed32 y, Fixed32 z, Fixed32 rz, Fixed32 rx, Fixed32 ry)
{
    Fixed32 c;
    Fixed32 s;
    Fixed32 rotated_first;
    Fixed32 cosine_term;
    Fixed32 sine_term;

    if (rz != 0) {
        c = MTH_Cos(rz);
        s = MTH_Sin(rz);
        rotated_first = MTH_Mul(x, c) - MTH_Mul(y, s);
        cosine_term = MTH_Mul(y, c);
        sine_term = MTH_Mul(x, s);
        x = rotated_first;
        y = cosine_term + sine_term;
    }
    if (rx != 0) {
        c = MTH_Cos(rx);
        s = MTH_Sin(rx);
        rotated_first = MTH_Mul(y, c) - MTH_Mul(z, s);
        cosine_term = MTH_Mul(z, c);
        sine_term = MTH_Mul(y, s);
        y = rotated_first;
        z = cosine_term + sine_term;
    }
    if (ry != 0) {
        c = MTH_Cos(ry);
        s = MTH_Sin(ry);
        rotated_first = MTH_Mul(x, c) + MTH_Mul(z, s);
        cosine_term = MTH_Mul(z, c);
        sine_term = MTH_Mul(x, s);
        x = rotated_first;
        z = cosine_term - sine_term;
    }
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

#include "video_data.inc"
