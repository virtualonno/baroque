#if !defined(AAA_VIDEO_DATA_H)
#define AAA_VIDEO_DATA_H

#include "saturn/types.h"

extern Uint16 spr_display_enabled;
extern Uint16 spr_list_open;
extern Uint16 spr_frame_interval;
extern Uint8 *scl_line_scroll_0;
extern Uint8 *scl_line_scroll_1;
extern Uint8 *scl_vertical_cell;
extern volatile Uint16 g_aaa_scl_process;
extern Uint16 scl_dma_count;
extern volatile Uint16 scl_copy_count;

typedef struct SclTransfer {
    void *dst;
    const void *src;
    Uint32 words;
} SclTransfer;

typedef struct SclPlaneSet {
    Uint8 *first[4];
    Uint8 *second[4];
} SclPlaneSet;

typedef struct SclRotationSet {
    Uint8 *first[16];
    Uint8 *second[16];
} SclRotationSet;

extern SclPlaneSet g_scl_normal_planes[4];
extern SclRotationSet g_scl_rotation_planes[2];

extern volatile SclTransfer g_scl_copy_queue[8];
extern SclTransfer g_dma_queue[320];
extern SclTransfer *g_scl_dma_read;
extern SclTransfer *g_scl_dma_tail;

#endif
