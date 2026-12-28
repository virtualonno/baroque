#include "saturn/spr.h"

/* Allocation is shared with the slave SH-2. Only the bump pointer needs
 * protection; command assembly happens after releasing the semaphore. */
#define SPR_LOCK 6
#define SPR_UNCACHED(ptr) ((SprCommand **)((Uint32)&(ptr) | SATURN_UNCACHED_MASK))

static __inline__ void submit_command(SprCommand *entry, Uint16 priority)
{
    entry->next = NULL;
    entry->flags = 0;
    SPR_2QueueCommand(entry, priority);
}

static __inline__ void set_shading(SprCommand *entry, const GouraudQuad *shade)
{
    const Rgb15 *src = shade->col;
    GouraudQuad *next = g_spr_shade_cursor;
    Rgb15 *dst = next->col;

    *dst = *src;
    *++dst = *++src;
    *++dst = *++src;
    *++dst = *++src;
    entry->cmd.grda = g_spr_shade_link + g_spr_shade_count;
    g_spr_shade_cursor = next + 1;
    g_spr_shade_count++;
}

static __inline__ void set_quad(SprCommand *entry, const Point2S *points)
{
    entry->cmd.xa = points[0].x;
    entry->cmd.ya = points[0].y;
    entry->cmd.xb = points[1].x;
    entry->cmd.yb = points[1].y;
    entry->cmd.xc = points[2].x;
    entry->cmd.yc = points[2].y;
    entry->cmd.xd = points[3].x;
    entry->cmd.yd = points[3].y;
}

void SPR_2SysClip(Sint32 prio, Sint32 max_x, Sint32 max_y)
{
    Uint16 priority = prio;
    Uint16 x = max_x;
    Uint16 y = max_y;
    SprCommand *entry;
    SprCommand **cursor;
    SprCommand **limit;

    TASK_LockWithRetry(SPR_LOCK, 32);
    cursor = SPR_UNCACHED(g_spr_command_cursor);
    limit = SPR_UNCACHED(g_spr_command_limit);
    if (*cursor < *limit) {
        entry = *cursor;
        *cursor = entry + 1;
        TASK_Unlock(SPR_LOCK);
        entry->cmd.ctrl = VDP1_CTRL_CMD_SCLIP;
        entry->cmd.xc = x;
        entry->cmd.yc = y;
        submit_command(entry, priority);
    } else {
        TASK_Unlock(SPR_LOCK);
    }
}

void SPR_2UserClip(Sint32 prio, Sint32 x0, Sint32 y0, Sint32 x1, Sint32 y1)
{
    Uint16 priority = prio;
    Uint16 left = x0;
    Uint16 top = y0;
    Uint16 right = x1;
    Uint16 bottom = y1;
    SprCommand *entry;
    SprCommand **cursor;
    SprCommand **limit;

    TASK_LockWithRetry(SPR_LOCK, 32);
    cursor = SPR_UNCACHED(g_spr_command_cursor);
    limit = SPR_UNCACHED(g_spr_command_limit);
    if (*cursor < *limit) {
        entry = *cursor;
        *cursor = entry + 1;
        TASK_Unlock(SPR_LOCK);
        entry->cmd.ctrl = VDP1_CTRL_CMD_UCLIP;
        entry->cmd.xa = left;
        entry->cmd.ya = top;
        entry->cmd.xc = right;
        entry->cmd.yc = bottom;
        submit_command(entry, priority);
    } else {
        TASK_Unlock(SPR_LOCK);
    }
}

void SPR_2LocalCoord(Sint32 prio, Sint32 x, Sint32 y)
{
    Uint16 priority = prio;
    Sint16 origin_x = x;
    Sint16 origin_y = y;
    SprCommand *entry;
    SprCommand **cursor;
    SprCommand **limit;

    TASK_LockWithRetry(SPR_LOCK, 32);
    cursor = SPR_UNCACHED(g_spr_command_cursor);
    limit = SPR_UNCACHED(g_spr_command_limit);
    if (*cursor < *limit) {
        entry = *cursor;
        *cursor = entry + 1;
        TASK_Unlock(SPR_LOCK);
        entry->cmd.ctrl = VDP1_CTRL_CMD_LCOORD;
        entry->cmd.xa = origin_x;
        entry->cmd.ya = origin_y;
        submit_command(entry, priority);
    } else {
        TASK_Unlock(SPR_LOCK);
    }
}

void SPR_2NormSpr(Uint16 priority, Uint16 control, Uint16 mode, Uint16 color,
                   Uint16 id, const Point2S *points, const GouraudQuad *shade)
{
    SprCommand *entry;
    SprCommand **cursor;
    SprCommand **limit;

    TASK_LockWithRetry(SPR_LOCK, 32);
    cursor = SPR_UNCACHED(g_spr_command_cursor);
    limit = SPR_UNCACHED(g_spr_command_limit);
    if (*cursor < *limit) {
        entry = *cursor;
        *cursor = entry + 1;
        TASK_Unlock(SPR_LOCK);
        entry->cmd.ctrl = control | VDP1_CTRL_CMD_NORM_SPR;
        entry->cmd.pmod = (mode & 0xFFC7) | g_spr_characters[id].color_mode;
        if ((mode & 0x38) == 8) {
            entry->cmd.colr = g_spr_palette_link + (color << 2);
        } else {
            entry->cmd.colr = color;
        }
        entry->cmd.srca = g_spr_characters[id].address;
        entry->cmd.size = g_spr_characters[id].size;
        if (mode & 4) {
            set_shading(entry, shade);
        }
        entry->cmd.xa = points[0].x;
        entry->cmd.ya = points[0].y;
        submit_command(entry, priority);
    } else {
        TASK_Unlock(SPR_LOCK);
    }
}

void SPR_2ScaleSpr(Uint16 priority, Uint16 control, Uint16 mode, Uint16 color,
                   Uint16 id, const Point2S *points, const GouraudQuad *shade)
{
    SprCommand *entry;
    SprCommand **cursor;
    SprCommand **limit;

    TASK_LockWithRetry(SPR_LOCK, 32);
    cursor = SPR_UNCACHED(g_spr_command_cursor);
    limit = SPR_UNCACHED(g_spr_command_limit);
    if (*cursor < *limit) {
        entry = *cursor;
        *cursor = entry + 1;
        TASK_Unlock(SPR_LOCK);
        entry->cmd.ctrl = control | VDP1_CTRL_CMD_SCAL_SPR;
        entry->cmd.pmod = (mode & 0xFFC7) | g_spr_characters[id].color_mode;
        if ((mode & 0x38) == 8) {
            entry->cmd.colr = g_spr_palette_link + (color << 2);
        } else {
            entry->cmd.colr = color;
        }
        entry->cmd.srca = g_spr_characters[id].address;
        entry->cmd.size = g_spr_characters[id].size;
        if (mode & 4) {
            set_shading(entry, shade);
        }
        if (control & 0xF00) {
            entry->cmd.xa = points[0].x;
            entry->cmd.ya = points[0].y;
            entry->cmd.xb = points[1].x;
            entry->cmd.yb = points[1].y;
        } else {
            entry->cmd.xa = points[0].x;
            entry->cmd.ya = points[0].y;
            entry->cmd.xc = points[1].x;
            entry->cmd.yc = points[1].y;
        }
        submit_command(entry, priority);
    } else {
        TASK_Unlock(SPR_LOCK);
    }
}

void SPR_2DistSpr(Sint32 prio, Sint32 ctrl, Sint32 draw_mode, Sint32 palette,
                  Uint16 char_no, const Quad2S *quad, const void *shade)
{
    Uint16 priority = prio;
    Uint16 control = ctrl;
    Uint16 mode = draw_mode;
    Uint16 color = palette;
    Uint16 id = char_no;
    SprCommand *entry;
    SprCommand **cursor;
    SprCommand **limit;

    TASK_LockWithRetry(SPR_LOCK, 32);
    cursor = SPR_UNCACHED(g_spr_command_cursor);
    limit = SPR_UNCACHED(g_spr_command_limit);
    if (*cursor < *limit) {
        entry = *cursor;
        *cursor = entry + 1;
        TASK_Unlock(SPR_LOCK);
        entry->cmd.ctrl = control | VDP1_CTRL_CMD_DIST_SPR;
        entry->cmd.pmod = (mode & 0xFFC7) | g_spr_characters[id].color_mode;
        if ((mode & 0x38) == 8) {
            entry->cmd.colr = g_spr_palette_link + (color << 2);
        } else {
            entry->cmd.colr = color;
        }
        entry->cmd.srca = g_spr_characters[id].address;
        entry->cmd.size = g_spr_characters[id].size;
        if (mode & 4) {
            set_shading(entry, shade);
        }
        set_quad(entry, quad->pt);
        submit_command(entry, priority);
    } else {
        TASK_Unlock(SPR_LOCK);
    }
}

void SPR_2Polygon(Uint16 priority, Uint16 mode, Rgb15 color,
                   const Point2S *points, const GouraudQuad *shade)
{
    SprCommand *entry;
    SprCommand **cursor;
    SprCommand **limit;

    TASK_LockWithRetry(SPR_LOCK, 32);
    cursor = SPR_UNCACHED(g_spr_command_cursor);
    limit = SPR_UNCACHED(g_spr_command_limit);
    if (*cursor < *limit) {
        entry = *cursor;
        *cursor = entry + 1;
        TASK_Unlock(SPR_LOCK);
        entry->cmd.ctrl = VDP1_CTRL_CMD_POLY;
        entry->cmd.pmod = (mode & 0xFFC7) | 0xC0;
        entry->cmd.colr = color;
        if (mode & 4) {
            set_shading(entry, shade);
        }
        set_quad(entry, points);
        submit_command(entry, priority);
    } else {
        TASK_Unlock(SPR_LOCK);
    }
}

void SPR_2Polyline(Uint16 priority, Uint16 mode, Rgb15 color,
                   const Point2S *points, const GouraudQuad *shade)
{
    SprCommand *entry;
    SprCommand **cursor;
    SprCommand **limit;

    TASK_LockWithRetry(SPR_LOCK, 32);
    cursor = SPR_UNCACHED(g_spr_command_cursor);
    limit = SPR_UNCACHED(g_spr_command_limit);
    if (*cursor < *limit) {
        entry = *cursor;
        *cursor = entry + 1;
        TASK_Unlock(SPR_LOCK);
        entry->cmd.ctrl = VDP1_CTRL_CMD_POLYLINE;
        entry->cmd.pmod = (mode & 0xFFC7) | 0xC0;
        entry->cmd.colr = color;
        if (mode & 4) {
            set_shading(entry, shade);
        }
        set_quad(entry, points);
        submit_command(entry, priority);
    } else {
        TASK_Unlock(SPR_LOCK);
    }
}

void SPR_2Line(Uint16 priority, Uint16 mode, Rgb15 color,
                   const Point2S *points, const GouraudQuad *shade)
{
    SprCommand *entry;
    SprCommand **cursor;
    SprCommand **limit;

    TASK_LockWithRetry(SPR_LOCK, 32);
    cursor = SPR_UNCACHED(g_spr_command_cursor);
    limit = SPR_UNCACHED(g_spr_command_limit);
    if (*cursor < *limit) {
        entry = *cursor;
        *cursor = entry + 1;
        TASK_Unlock(SPR_LOCK);
        entry->cmd.ctrl = VDP1_CTRL_CMD_LINE;
        entry->cmd.pmod = (mode & 0xFFC7) | 0xC0;
        entry->cmd.colr = color;
        if (mode & 4) {
            set_shading(entry, shade);
        }
        entry->cmd.xa = points[0].x;
        entry->cmd.ya = points[0].y;
        entry->cmd.xb = points[1].x;
        entry->cmd.yb = points[1].y;
        submit_command(entry, priority);
    } else {
        TASK_Unlock(SPR_LOCK);
    }
}
