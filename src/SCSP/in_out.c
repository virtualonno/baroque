#include "saturn/types.h"
#include "saturn/scsp_dsp_asm.h"

/*
 * IN_OUT.EXA is an SCSP DSP image, not SH-2 code. Its 1,344 bytes are laid
 * out as a 64-byte area header, 64 COEF halfwords, 32 MADRS halfwords, a
 * 64-byte reserved zero region, and 128 four-halfword MPRO steps.
 */
#define SCSP_DSP_MPRO_NOP \
    SCSP_DSP_MPRO_STEP(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, \
                       0, 0, 0, 0, 0, 0, 0, 0, 0)

#define SCSP_DSP_MPRO_NOPS_8 \
    SCSP_DSP_MPRO_NOP, SCSP_DSP_MPRO_NOP, SCSP_DSP_MPRO_NOP, SCSP_DSP_MPRO_NOP, \
    SCSP_DSP_MPRO_NOP, SCSP_DSP_MPRO_NOP, SCSP_DSP_MPRO_NOP, SCSP_DSP_MPRO_NOP

typedef struct ScspDspEffectImage {
    Uint8 header[64];
    Uint16 coef[64];
    Uint16 madrs[32];
    Uint8 reserved[64];
    ScspDspMproStep mpro[128];
} ScspDspEffectImage;

ScspDspEffectImage g_in_out_image = {
    { "in_out.EXB" },
    {
        0x7ff8, 0x4000, 0x0000, 0xc000, 0x8008, 0x7ff8, 0x7ff8,
        0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0,
        0, 0x0400, 0x0598, 0x11e0, 0x4000, 0x7298, 0xccb0, 0x7ff8
    },
    { 0 },
    { 0 },
    {
        /* MPRO steps 0..3: the four active input/output pass-through steps. */
        SCSP_DSP_MPRO_STEP(0, 0, 0, 1, 1, 32, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 1, 0, 0, 5, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(0, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 0, 0, 0, 0, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(127, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 1, 0, 0, 6, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0,
                           0, 0, 0, 0, 0, 0, 0, 0, 0),

        /* MPRO steps 4..91: 88 hardware NOP steps. */
        SCSP_DSP_MPRO_NOPS_8, SCSP_DSP_MPRO_NOPS_8, SCSP_DSP_MPRO_NOPS_8,
        SCSP_DSP_MPRO_NOPS_8, SCSP_DSP_MPRO_NOPS_8, SCSP_DSP_MPRO_NOPS_8,
        SCSP_DSP_MPRO_NOPS_8, SCSP_DSP_MPRO_NOPS_8, SCSP_DSP_MPRO_NOPS_8,
        SCSP_DSP_MPRO_NOPS_8, SCSP_DSP_MPRO_NOPS_8,

        /* MPRO steps 92..127: six copies of the six-step CRI ADX filter. */
        /* Filter copy 0. */
        SCSP_DSP_MPRO_STEP(0x6f, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 1, 0, 0, 0x3e, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(0x6e, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 0, 1, 0, 0x3d, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(0, 0, 0, 1, 1, 47, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 0, 1, 0, 0x3c, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(3, 1, 0x6d, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
                           0, 0, 0, 1, 0, 0, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(0x6d, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 1, 0, 0, 0x3f, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(5, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0xf, 0, 0, 0,
                           0, 0, 0, 1, 0, 0, 0, 0, 0),

        /* Filter copy 1. */
        SCSP_DSP_MPRO_STEP(0x72, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 1, 0, 0, 0x3e, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(0x71, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 0, 1, 0, 0x3d, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(0, 0, 0, 1, 1, 46, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 0, 1, 0, 0x3c, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(3, 1, 0x70, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
                           0, 0, 0, 1, 0, 0, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(0x70, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 1, 0, 0, 0x3f, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(5, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0xe, 0, 0, 0,
                           0, 0, 0, 1, 0, 0, 0, 0, 0),

        /* Filter copies 2..5 repeat the same six-step shape with their
         * channel-specific temporary and coefficient slots. */
        SCSP_DSP_MPRO_STEP(0x75, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 1, 0, 0, 0x3e, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(0x74, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 0, 1, 0, 0x3d, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(0, 0, 0, 1, 1, 45, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 0, 1, 0, 0x3c, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(3, 1, 0x73, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
                           0, 0, 0, 1, 0, 0, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(0x73, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 1, 0, 0, 0x3f, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(5, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0xd, 0, 0, 0,
                           0, 0, 0, 1, 0, 0, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(0x78, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 1, 0, 0, 0x3e, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(0x77, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 0, 1, 0, 0x3d, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(0, 0, 0, 1, 1, 44, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 0, 1, 0, 0x3c, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(3, 1, 0x76, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
                           0, 0, 0, 1, 0, 0, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(0x76, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 1, 0, 0, 0x3f, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(5, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0xc, 0, 0, 0,
                           0, 0, 0, 1, 0, 0, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(0x7b, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 1, 0, 0, 0x3e, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(0x7a, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 0, 1, 0, 0x3d, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(0, 0, 0, 1, 1, 43, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 0, 1, 0, 0x3c, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(3, 1, 0x79, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
                           0, 0, 0, 1, 0, 0, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(0x79, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 1, 0, 0, 0x3f, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(5, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0xb, 0, 0, 0,
                           0, 0, 0, 1, 0, 0, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(0x7e, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 1, 0, 0, 0x3e, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(0x7d, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 0, 1, 0, 0x3d, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(0, 0, 0, 1, 1, 42, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 0, 1, 0, 0x3c, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(3, 1, 0x7c, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
                           0, 0, 0, 1, 0, 0, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(0x7c, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                           0, 0, 1, 0, 0, 0x3f, 0, 0, 0),
        SCSP_DSP_MPRO_STEP(5, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0xa, 0, 0, 0,
                           0, 0, 0, 1, 0, 0, 0, 0, 0)
    }
};
