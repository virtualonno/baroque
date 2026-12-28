/* Input dispatch and the resident SPR/SCL control words. */
#include "saturn/per.h"
#include "video_data.h"

/* The extended peripheral ID indexes the full byte range. Only the
 * Saturn analog pad (0x16) needs a decoder other than the digital one. */
#define DIGITAL PER_DecodeDigital
#define DIGITAL4 DIGITAL, DIGITAL, DIGITAL, DIGITAL
#define DIGITAL16 DIGITAL4, DIGITAL4, DIGITAL4, DIGITAL4
PerDecoder per_decoders[256] = {
    DIGITAL16,
    DIGITAL4, DIGITAL, DIGITAL, PER_DecodeAnalog, DIGITAL, DIGITAL4, DIGITAL4,
    DIGITAL16, DIGITAL16, DIGITAL16, DIGITAL16, DIGITAL16, DIGITAL16,
    DIGITAL16, DIGITAL16, DIGITAL16, DIGITAL16, DIGITAL16, DIGITAL16,
    DIGITAL16, DIGITAL16
};

Uint16 spr_display_enabled = 0;
Uint16 spr_list_open = 0;
Uint16 spr_frame_interval = 0;

Uint8 *scl_line_scroll_0 = NULL;
Uint8 *scl_line_scroll_1 = NULL;
Uint8 *scl_vertical_cell = NULL;
Uint32 g_scl_line_window_0 = 0;
Uint32 g_scl_line_window_1 = 0;
volatile Uint16 g_aaa_scl_process = 0;
Uint16 scl_dma_count = 0;
volatile Uint16 scl_copy_count = 0;
