#if !defined(SATURN_SPR_H)
#define SATURN_SPR_H

#include "saturn/vdp1.h"

enum {
    SPR_COORD_ORIGIN = 0
};

typedef struct SprCharacter {
    Uint16 color_mode;
    Uint16 address;
    Uint16 size;
} SprCharacter;

/* A work entry starts with the 32 bytes that will be sent to VDP1. */
typedef struct SprCommand {
    Vdp1Cmd cmd;
    Uint32 work[5];
    struct SprCommand *next;
    Uint32 flags;
} SprCommand;

typedef struct SprQueue {
    SprCommand *first;
    SprCommand *last;
} SprQueue;

typedef struct SprDmaEntry {
    Uint32 size;
    Vdp1Cmd *dst;
    Uint32 src;
} SprDmaEntry;

extern Vdp1Regs g_spr_vdp1_regs;
extern Rgb15 g_spr_palette_banks[][16];
extern SprCharacter g_spr_characters[];
extern SprQueue g_spr_priority_queues[256];
extern Uint16 g_spr_queued_count;
extern Uint8 *g_spr_char_cursor;
extern Uint16 g_spr_shade_count, g_spr_slave_shade_count;
extern GouraudQuad *g_spr_shade_cursor, *g_spr_shade_limit;
extern GouraudQuad g_spr_shade_buffer[768];
extern Uint8 *g_spr_shade_destination;
extern void *g_spr_palette_destination;
extern Vdp1Cmd *g_spr_command_buffer, *g_spr_link_command;
extern Uint16 g_spr_clip_right, g_spr_clip_bottom, g_spr_clip_left, g_spr_clip_top, g_spr_clear_color;
extern Uint16 g_spr_command_link, g_spr_shade_link, g_spr_palette_link;
extern SprDmaEntry *g_spr_dma_cursor;
extern SprCommand *g_spr_command_cursor, *g_spr_command_limit;
extern Uint16 g_spr_tv_field_mode, g_spr_tv_interlace;
extern Uint8 *g_spr_vram_base;
extern Uint16 g_spr_buffer_index;
extern Vdp1Cmd *g_spr_cmd_a, *g_spr_cmd_b;
extern Uint8 *g_spr_shade_a, *g_spr_shade_b;
extern void *g_spr_palette_a, *g_spr_palette_b;
extern Uint8 *g_spr_textures_base;
extern Uint16 g_spr_cmd_link_a, g_spr_cmd_link_b;
extern Uint16 g_spr_shade_link_a, g_spr_shade_link_b;
extern Uint16 g_spr_palette_link_a, g_spr_palette_link_b;
extern Uint16 g_spr_texture_link;
extern SprCommand g_spr_command_pool[768];
extern SprDmaEntry g_spr_dma_table[512];

/* Saved dual SH-2 task context layout shared with task_switch.S (108 bytes). */
typedef struct Task Task;
struct Task {
    Uint8 id, state, queue, pad;
    Uint32 wait;
    Task *prev, *next;
    Uint32 reserved;
    Uint32 *sp;
    Uint32 regs[15];
    Uint32 gbr, vbr, mach, macl, pr;
    Uint32 *stack;
};

typedef struct TaskQueue {
    Task *head, *tail;
} TaskQueue;

extern Uint8 g_aaa_task_start_flag;
extern Uint8 g_task_dispatch_lock;
extern Uint8 g_task_schedule_lock;
extern Uint8 g_task_shared_lock;
extern Uint8 g_task_slave_lock;
extern Uint8 g_task_master_lock;
extern Uint8 g_task_free_lock;
extern Uint8 g_task_fallback_lock;
extern Uint8 g_task_queue_three_lock;
extern TaskQueue g_task_queues[];
extern Task *g_task_master_current;
extern Task *g_task_slave_current;
extern Task g_task_master_context;
extern Task g_task_idle_context;
extern Task g_task_slave_context;
extern Task g_task_pool[16];
extern Uint32 g_task_idle_stack_top[];
extern Uint32 g_task_slave_stack_top[];

void TASK_SlaveEntry(void);
void TASK_MasterIdleLoop(void);
void TASK_SwitchMaster(void);
void TASK_SwitchSlave(void);
void TASK_InitLock(Sint32 channel);
void TASK_LockWithRetry(Uint32 lock, Uint16 retries);
void TASK_Unlock(Uint32 lock);
void SPR_InitEntryTable(void);
void SPR_InitCharTable(void);
void SPR_ClearQueues(void);

void SPR_2SetPalette(Uint16 pal_id, const void *src, Uint16 count);
void SPR_2FillPalette(Uint16 pal_id, Rgb15 color, Uint16 count);
void SPR_2SetChar(Uint16 char_id, const void *src, Uint16 color_mode, Uint16 w, Uint16 h);
void SPR_2QueueCommand(SprCommand *entry, Uint16 priority);

void SPR_2SysClip(Sint32 prio, Sint32 max_x, Sint32 max_y);
void SPR_2UserClip(Sint32 prio, Sint32 x0, Sint32 y0, Sint32 x1, Sint32 y1);
void SPR_2LocalCoord(Sint32 prio, Sint32 x, Sint32 y);
void SPR_2Polygon(Uint16 priority, Uint16 mode, Rgb15 color,
                   const Point2S *points, const GouraudQuad *shade);
void SPR_2Polyline(Uint16 priority, Uint16 mode, Rgb15 color,
                   const Point2S *points, const GouraudQuad *shade);
void SPR_2Line(Uint16 priority, Uint16 mode, Rgb15 color,
                   const Point2S *points, const GouraudQuad *shade);
void SPR_2NormSpr(Uint16 priority, Uint16 control, Uint16 mode, Uint16 color,
                   Uint16 id, const Point2S *points, const GouraudQuad *shade);
void SPR_2ScaleSpr(Uint16 priority, Uint16 control, Uint16 mode, Uint16 color,
                   Uint16 id, const Point2S *points, const GouraudQuad *shade);
void SPR_2DistSpr(Sint32 prio, Sint32 ctrl, Sint32 draw_mode, Sint32 palette,
                  Uint16 char_no, const Quad2S *quad, const void *shade);

void SPR_2SelectTvMode(Uint16 mode, Uint16 erase);
void SPR_2SetTvMode(Sint32 data, Sint32 x0, Sint32 y0, Sint32 x1, Sint32 y1);

void SPR_2EnableDma(void);
void SPR_2StartDma(const SprDmaEntry *descriptors);
Uint32 SPR_2DmaResult(void);

#endif
