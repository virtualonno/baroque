#include "baroque/brq_internal.h"
#include "baroque/brq.h"
#include "baroque/brq_render.h"

#define PALETTE_TASKS 32
#define FINISH 1

BrqPaletteTask g_brq_palette_tasks[32] __attribute__((section(".b0"))) = { 0 };

/* 0608748c */
void brq_reset_palette_tasks(void)
{
    BrqPaletteTask *task;

    task = g_brq_palette_tasks;
    do {
        brq_clear_palette_task(task);
        task++;
    } while (task < &g_brq_palette_tasks[PALETTE_TASKS]);
}

/* 060874c4 */
void brq_clear_palette_task(BrqPaletteTask *task)
{
    Uint16 i;

    for (i = 0; i < sizeof(BrqPaletteTask); i++) {
        ((Uint8 *)task)[i] = 0;
    }
}

/* 060874e0 */
void brq_update_palettes(void)
{
    BrqPaletteTask *task;

    task = g_brq_palette_tasks;
    do {
        if (task->update != NULL && --task->delay == 0) {
            task->delay = task->rate & 255;
            task->update(task);
        }
        task++;
    } while (task < &g_brq_palette_tasks[PALETTE_TASKS]);
}

/* 06087538 */
BrqPaletteTask *brq_find_palette_task(void)
{
    BrqPaletteTask *task;

    task = g_brq_palette_tasks;
    do {
        if (!task->update) {
            return task;
        }
        task++;
    } while (task < &g_brq_palette_tasks[PALETTE_TASKS]);
    return NULL;
}

/* 06087564 */
Uint16 brq_palette_task_index(BrqPaletteTask *task)
{
    Uint16 index;

    if (task != NULL) {
        index = ((Uint8 *)task - (Uint8 *)g_brq_palette_tasks) / sizeof(BrqPaletteTask);
    } else {
        index = 0xffff;
    }
    return index;
}

/* 06087594 */
BrqPaletteTask *brq_palette_task(Uint16 index)
{
    return &g_brq_palette_tasks[index];
}

/* 060875ac */
Bool brq_palette_active(Uint16 index)
{
    if (brq_palette_task(index)->update != NULL) {
        return TRUE;
    }
    return FALSE;
}

/* 060875d0 */
void brq_finish_palette(Uint16 index)
{
    brq_palette_task(index)->flags |= FINISH;
}

/* 060875f0 */
Uint16 brq_start_fade(BrqPaletteTask *params)
{
    BrqPaletteTask *task;

    task = brq_find_palette_task();
    if (task != NULL) {
        task->delay = 1;
        task->update = brq_fade_palette;
        task->bank = params->bank;
        task->range = params->range;
        task->target = params->target;
        task->rate = params->rate;
    }
    return brq_palette_task_index(task);
}

/* Components stay in their packed positions throughout interpolation. */
#define STEP_COLOR(component, goal, step, changed) \
    if ((component) != (goal)) { \
        changed; \
        if ((component) < (goal)) { \
            (component) += (step); \
            if ((component) > (goal)) (component) = (goal); \
        } else { \
            (component) -= (step); \
            if ((component) < (goal)) (component) = (goal); \
        } \
    }

/* 06087654 */
void brq_fade_palette(BrqPaletteTask *task)
{
    Sint32 r, g, b, tr, tg, tb;
    Sint32 dr, dg, db;
    Uint16 i, count;
    Rgb15 *src, *dst;

    if (task->flags & FINISH) {
        brq_clear_palette_task(task);
        return;
    }
    task->flags |= FINISH;
    i = task->rate >> 8;
    if (i != 0) {
        dr = i;
        dg = dr << 5;
        db = dr << 10;
    } else {
        dr = 1;
        dg = 32;
        db = 1024;
    }
    src = (Rgb15 *)task->target;
    if ((Uint32)src & 0xffff0000) {
        count = task->range;
        dst = g_spr_palette_banks[task->bank];
        do {
            /* An odd pointer repeats the same source bank. */
            if (task->target & 1) {
                src = (Rgb15 *)(task->target & ~1UL);
            }
            for (i = 0; i < 16; i++) {
                r = *dst & 31;
                g = *dst & 0x3e0;
                b = *dst & 0x7c00;
                tr = *src & 31;
                tg = *src & 0x3e0;
                tb = *src++ & 0x7c00;
                STEP_COLOR(r, tr, dr, task->flags &= ~FINISH);
                STEP_COLOR(g, tg, dg, task->flags &= ~FINISH);
                STEP_COLOR(b, tb, db, task->flags &= ~FINISH);
                *dst++ = r | g | b | 0x8000;
            }
        } while (--count != 0);
    } else {
        tr = task->target & 31;
        tg = task->target & 0x3e0;
        tb = task->target & 0x7c00;
        count = task->range;
        dst = g_spr_palette_banks[task->bank];
        do {
            for (i = 0; i < 16; i++) {
                r = *dst & 31;
                g = *dst & 0x3e0;
                b = *dst & 0x7c00;
                STEP_COLOR(r, tr, dr, task->flags &= ~FINISH);
                STEP_COLOR(g, tg, dg, task->flags &= ~FINISH);
                STEP_COLOR(b, tb, db, task->flags &= ~FINISH);
                *dst++ = r | g | b | 0x8000;
            }
        } while (--count != 0);
    }
}

/* 06087898 */
Uint16 brq_start_rotation(BrqPaletteTask *params)
{
    BrqPaletteTask *task;

    task = brq_find_palette_task();
    if (task != NULL) {
        task->delay = 1;
        task->update = brq_rotate_palette;
        task->bank = params->bank;
        task->range = params->range;
        task->rate = params->rate;
    }
    return brq_palette_task_index(task);
}

/* 060878f8 */
void brq_rotate_palette(BrqPaletteTask *task)
{
    Uint16 first, last, phase;
    Rgb15 *bank, *p, *end, saved;

    if ((task->flags & FINISH) && !(task->rate & 0xff00)) {
        brq_clear_palette_task(task);
        return;
    }
    first = (task->range >> 4) & 15;
    last = task->range & 15;
    bank = g_spr_palette_banks[task->bank];
    p = bank;
    phase = task->rate >> 8;
    if (task->range & 0x0f00) {
        p += first;
        saved = *p;
        end = bank + last;
        do {
            *p = *(p + 1);
            p++;
        } while (p < end);
        *p = saved;
    } else {
        p += last;
        saved = *p;
        end = bank + first;
        do {
            *p = *(p - 1);
            p--;
        } while (p > end);
        *p = saved;
    }
    if (++phase == last - first + 1) {
        phase = 0;
    }
    task->rate = (task->rate & 255) | (phase << 8);
}

/* 060879dc */
Uint16 brq_start_palette_sequence(BrqPaletteTask *params)
{
    BrqPaletteTask *task;

    task = brq_find_palette_task();
    if (task != NULL) {
        task->delay = 1;
        task->update = brq_update_palette_sequence;
        task->bank = params->bank;
        task->target = params->target;
        task->rate = params->rate;
        task->range = 0;
    }
    return brq_palette_task_index(task);
}

/* 06087a3c */
void brq_update_palette_sequence(BrqPaletteTask *task)
{
    Sint32 r, g, b, tr, tg, tb;
    Sint32 dr, dg, db;
    Uint16 i;
    Bool changed;
    Rgb15 *src, *dst;

    i = task->rate >> 8;
    if (i != 0) {
        dr = i;
        dg = dr << 5;
        db = dr << 10;
    } else {
        dr = 1;
        dg = 32;
        db = 1024;
    }
    src = ((Rgb15 **)task->target)[task->range];
    if (!src) {
        if (task->flags & FINISH) {
            brq_clear_palette_task(task);
            return;
        }
        task->range = 0;
        src = ((Rgb15 **)task->target)[0];
    }
    dst = g_spr_palette_banks[task->bank];
    changed = FALSE;
    for (i = 0; i < 16; i++) {
        r = *dst & 31;
        g = *dst & 0x3e0;
        b = *dst & 0x7c00;
        tr = *src & 31;
        tg = *src & 0x3e0;
        tb = *src++ & 0x7c00;
        STEP_COLOR(r, tr, dr, changed = TRUE);
        STEP_COLOR(g, tg, dg, changed = TRUE);
        STEP_COLOR(b, tb, db, changed = TRUE);
        *dst++ = r | g | b | 0x8000;
    }
    if (!changed)
        task->range++;
}
