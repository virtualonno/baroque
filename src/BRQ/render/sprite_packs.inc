/* Texture-pack schema: 24 stage sound IDs, then BrqSpriteChar byte offsets/
 * pixel sizes and BrqSpritePack palette/table cardinalities. */
#include "baroque/brq_vram.h"

Uint16 g_brq_floor_sounds[BRQ_FLOOR_SOUND_COUNT] = {
    0x2ecd, 0x2bcd, 0x2bcd, 0x2bcd, 0x2acd, 0x2acd, 0x30cd, 0x2bcd,
    0x2bcd, 0x2bcd, 0x2bcd, 0x2bcd, 0x2ccd, 0x2acd, 0x2acd, 0x2dcd,
    0x30cd, 0x2bcd, 0x2bcd, 0x2bcd, 0x2bcd, 0x2bcd, 0x2fcd, 0x0000
};

BrqSpriteChar g_brqBaseChars[15] /* 15 base actor sprite entries */ = {
    { 0x0000, 120, 40 }, { 0x0960, 96, 33 }, { 0x0f90, 80, 40 },
    { 0x15d0, 80, 37 }, { 0x1b98, 40, 29 }, { 0x1ddc, 48, 29 },
    { 0x2094, 40, 39 }, { 0x23a0, 40, 31 }, { 0x260c, 32, 21 },
    { 0x275c, 96, 35 }, { 0x2dec, 64, 29 }, { 0x318c, 32, 33 },
    { 0x339c, 80, 45 }, { 0x3aa4, 24, 24 }, { 0x3bc4, 64, 30 }
};
BrqSpritePack g_brq_base_pack = { 0x3f84, 4, g_brqBaseChars, 15 };

BrqSpriteChar g_brqEffectChars[73] /* 73 effect sprite entries */ = {
    { 0x0180, 16, 16 }, { 0x0100, 16, 16 }, { 0x0080, 16, 16 },
    { 0x0000, 16, 16 }, { 0x0380, 16, 16 }, { 0x0300, 16, 16 },
    { 0x0280, 16, 16 }, { 0x0200, 16, 16 }, { 0x0580, 16, 16 },
    { 0x0500, 16, 16 }, { 0x0480, 16, 16 }, { 0x0400, 16, 16 },
    { 0x0780, 16, 16 }, { 0x0700, 16, 16 }, { 0x0680, 16, 16 },
    { 0x0600, 16, 16 }, { 0x0800, 32, 80 }, { 0x0d00, 32, 80 },
    { 0x1200, 32, 80 }, { 0x1700, 48, 48 }, { 0x1b80, 48, 48 },
    { 0x2000, 48, 48 }, { 0x2480, 48, 48 }, { 0x2900, 24, 32 },
    { 0x2a80, 24, 32 }, { 0x2c00, 24, 32 }, { 0x2d80, 24, 32 },
    { 0x2f00, 24, 32 }, { 0x3080, 24, 32 }, { 0x3200, 24, 32 },
    { 0x3380, 24, 32 }, { 0x3500, 24, 32 }, { 0x3680, 16, 16 },
    { 0x3700, 56, 40 }, { 0x3b60, 56, 40 }, { 0x3fc0, 56, 40 },
    { 0x4420, 56, 40 }, { 0x4880, 56, 40 }, { 0x4ce0, 16, 16 },
    { 0x4d60, 16, 16 }, { 0x4de0, 40, 40 }, { 0x5100, 16, 32 },
    { 0x5200, 16, 32 }, { 0x5300, 16, 32 }, { 0x5400, 16, 32 },
    { 0x5500, 24, 24 }, { 0x5620, 64, 24 }, { 0x5920, 24, 24 },
    { 0x5a40, 16, 8 }, { 0x5a80, 24, 24 }, { 0x5ba0, 24, 24 },
    { 0x5cc0, 24, 24 }, { 0x5de0, 24, 24 }, { 0x5f00, 24, 24 },
    { 0x6020, 24, 24 }, { 0x6140, 24, 24 }, { 0x6260, 24, 24 },
    { 0x6380, 24, 24 }, { 0x64a0, 24, 24 }, { 0x65c0, 24, 24 },
    { 0x66e0, 24, 24 }, { 0x6800, 24, 24 }, { 0x6920, 24, 24 },
    { 0x6a40, 32, 64 }, { 0x6e40, 32, 64 }, { 0x7240, 32, 64 },
    { 0x7640, 32, 64 }, { 0x7a40, 16, 16 }, { 0x7a40, 16, 16 },
    { 0x7b40, 32, 32 }, { 0x7d40, 24, 48 }, { 0x7f80, 24, 48 },
    { 0x81c0, 24, 48 }
};
BrqSpritePack g_brq_effect_pack = { 0x8400, 5, g_brqEffectChars, 73 };

/* Text lists in the low work RAM archive. */
Uint32 g_brqSequenceMessage[3] = { 1, 0x218c0a, 0 };
Uint32 g_brqSequenceSuffix[2] = { 0x218c16, 0 };
