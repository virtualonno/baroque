#if !defined(SATURN_VDP1_H)
#define SATURN_VDP1_H

#include "saturn/types.h"

/*
 * Sega Saturn VDP1 (Sprite / Polygon Processor) memory and register map.
 */

#define VDP1_VRAM_CACHED_BASE 0x05C00000UL  /* Cached alias of VDP1 VRAM */
#define VDP1_VRAM_BASE        0x25C00000UL  /* 512 KiB VDP1 VRAM (command tables & textures) */
#define VDP1_FB_BASE          0x25C80000UL  /* 256 KiB Framebuffer */
#define VDP1_REG_BASE         0x25D00000UL  /* VDP1 I/O registers */

typedef struct Vdp1Regs {
    Uint16 tvmr;  /* +0x00 TV Mode Selection */
    Uint16 fbcr;  /* +0x02 Frame Buffer Change Mode */
    Uint16 ptmr;  /* +0x04 Plot Trigger Register */
    Uint16 ewdr;  /* +0x06 Erase/Write Data Register */
    Uint16 ewlr;  /* +0x08 Erase/Write Upper-Left Coordinate */
    Uint16 ewrr;  /* +0x0A Erase/Write Lower-Right Coordinate */
    Uint16 endr;  /* +0x0C Forced Draw Termination */
    Uint16 pad_0x0e;
    Uint16 edsr;  /* +0x10 Transfer End Status Register */
    Uint16 lopr;  /* +0x12 Last Operation Command Address */
    Uint16 copr;  /* +0x14 Current Operation Command Address */
    Uint16 modr;  /* +0x16 Mode Status Register */
} Vdp1Regs;

/* Hardware 32-byte VDP1 command table entry */
typedef struct Vdp1Cmd {
    Uint16 ctrl;  /* +0x00 Control word (jump, flip, command opcode) */
    Uint16 link;  /* +0x02 Jump link address (address >> 3) */
    Uint16 pmod;  /* +0x04 Draw mode word (color mode, mesh, Gouraud, etc.) */
    Uint16 colr;  /* +0x06 Color / CLUT / color bank */
    Uint16 srca;  /* +0x08 Character pattern address (address >> 3) */
    Uint16 size;  /* +0x0A Character size ((width/8)<<8 | height) */
    Sint16 xa;    /* +0x0C Vertex A X */
    Sint16 ya;    /* +0x0E Vertex A Y */
    Sint16 xb;    /* +0x10 Vertex B X */
    Sint16 yb;    /* +0x12 Vertex B Y */
    Sint16 xc;    /* +0x14 Vertex C X */
    Sint16 yc;    /* +0x16 Vertex C Y */
    Sint16 xd;    /* +0x18 Vertex D X */
    Sint16 yd;    /* +0x1A Vertex D Y */
    Uint16 grda;  /* +0x1C Gouraud shading table address (address >> 3) */
    Uint16 dummy; /* +0x1E Unused padding */
} Vdp1Cmd;

#define VDP1_REGS ((volatile Vdp1Regs *)VDP1_REG_BASE)
#define VDP1_VRAM ((volatile Uint16   *)VDP1_VRAM_BASE)
#define VDP1_VRAM_U8 ((Uint8 *)VDP1_VRAM_BASE)
#define VDP1_VRAM_PTR ((void *)VDP1_VRAM_BASE)
#define VDP1_VRAM_CACHED_PTR ((void *)VDP1_VRAM_CACHED_BASE)
#define VDP1_VRAM_AT_U32(off) ((Uint32 *)(VDP1_VRAM_BASE + (off)))
#define VDP1_FB   ((volatile Uint16   *)VDP1_FB_BASE)
#define VDP1_REG_TVMR (*(volatile Uint16 *)(VDP1_REG_BASE + 0x00UL))
#define VDP1_REG_FBCR (*(volatile Uint16 *)(VDP1_REG_BASE + 0x02UL))
#define VDP1_REG_EDSR (*(volatile Uint16 *)(VDP1_REG_BASE + 0x10UL))

/* VDP1 command control bits */
#define VDP1_CTRL_END          0x8000U
#define VDP1_CTRL_JUMP_NEXT    0x0000U
#define VDP1_CTRL_JUMP_ASSIGN  0x1000U
#define VDP1_CTRL_JUMP_CALL    0x2000U
#define VDP1_CTRL_JUMP_RETURN  0x3000U
#define VDP1_CTRL_CMD_NORM_SPR 0x0000U
#define VDP1_CTRL_CMD_SCAL_SPR 0x0001U
#define VDP1_CTRL_CMD_DIST_SPR 0x0002U
#define VDP1_CTRL_CMD_POLY     0x0004U
#define VDP1_CTRL_CMD_POLYLINE 0x0005U
#define VDP1_CTRL_CMD_LINE     0x0006U
#define VDP1_CTRL_CMD_UCLIP    0x0008U
#define VDP1_CTRL_CMD_SCLIP    0x0009U
#define VDP1_CTRL_CMD_LCOORD   0x000AU

#endif /* SATURN_VDP1_H */
