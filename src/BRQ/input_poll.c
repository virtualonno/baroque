#include "baroque/brq_input.h"

/* 06059a40 */
void brq_poll_pads(void)
{
    Uint16 i;
    PerRecord *raw;
    Uint32 word;

    for (i = 0; i < 2; i++) {
        word = i * 4;
        raw = PER_GetRawPad(&g_aaa_pad_work[word], 0);
        if (raw) {
            PER_DecodePad(raw, &g_brq_pads[i]);
            if (g_brq_pads[i].pad_id == BRQ_PAD_ID_DIGITAL) {
                g_brq_pads[i].analog_axes[0] = g_brq_pads[i].analog_axes[1] =
                g_brq_pads[i].analog_axes[2] = g_brq_pads[i].analog_axes[3] =
                g_brq_pads[i].analog_dir_held = g_brq_pads[i].analog_dir_trig =
                g_brq_pads[i].analog_dir_rel = 0;
            } else if (g_brq_pads[i].pad_id == BRQ_PAD_ID_ANALOG) {
                word = ~0xf000;
                g_brq_pads[i].held &= ~0xf000;
                g_brq_pads[i].trigger &= word;
                g_brq_pads[i].release &= word;
            } else {
                g_brq_pads[i].held = g_brq_pads[i].trigger = g_brq_pads[i].release = 0;
                g_brq_pads[i].analog_axes[0] = g_brq_pads[i].analog_axes[1] =
                g_brq_pads[i].analog_axes[2] = g_brq_pads[i].analog_axes[3] =
                g_brq_pads[i].analog_dir_held = g_brq_pads[i].analog_dir_trig =
                g_brq_pads[i].analog_dir_rel = 0;
            }
        } else {
            g_brq_pads[i].held = g_brq_pads[i].trigger = g_brq_pads[i].release = 0;
            g_brq_pads[i].analog_axes[0] = g_brq_pads[i].analog_axes[1] =
            g_brq_pads[i].analog_axes[2] = g_brq_pads[i].analog_axes[3] =
            g_brq_pads[i].analog_dir_held = g_brq_pads[i].analog_dir_trig =
            g_brq_pads[i].analog_dir_rel = g_brq_pads[i].pad_id = BRQ_PAD_ID_NONE;
        }
    }
}
