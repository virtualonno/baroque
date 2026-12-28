#if !defined(SATURN_SCU_H)
#define SATURN_SCU_H

#include "saturn/types.h"

/*
 * Sega Saturn System Control Unit (SCU) register map at 0x25FE0000:
 * 3-level DMA controller, DSP, Timers 0/1, Interrupt controller, and A-Bus control.
 */

#define SCU_REG_BASE 0x25FE0000UL

typedef struct ScuDmaChRegs {
    Uint32 radd;  /* +0x00 Read Address */
    Uint32 wadd;  /* +0x04 Write Address */
    Uint32 cnt;   /* +0x08 Transfer Byte Count */
    Uint32 ad;    /* +0x0C Address Add Value */
    Uint32 en;    /* +0x10 DMA Enable / Starting */
    Uint32 md;    /* +0x14 Mode / Starting Factor */
    Uint32 pad_0x18;
    Uint32 pad_0x1c;
} ScuDmaChRegs;

typedef struct ScuRegs {
    ScuDmaChRegs dma[3]; /* +0x00..+0x5F DMA Levels 0, 1, 2 */
    Uint32 dsta;         /* +0x60 DMA Forced Stop */
    unsigned char pad_0x64[24]; /* +0x64..+0x7B Reserved */
    Uint32 dstat;        /* +0x7C DMA Status Register */
    Uint32 ppaf;         /* +0x80 DSP Program Control Port */
    Uint32 ppd;          /* +0x84 DSP Program RAM Data Port */
    Uint32 pda;          /* +0x88 DSP Data RAM Address Port */
    Uint32 pdd;          /* +0x8C DSP Data RAM Data Port */
    Uint32 t0c;          /* +0x90 Timer 0 Compare Register */
    Uint32 t1s;          /* +0x94 Timer 1 Set Data Register */
    Uint32 t1md;         /* +0x98 Timer 1 Mode Register */
    Uint32 pad_0x9c;     /* +0x9C Reserved */
    Uint32 ims;          /* +0xA0 Interrupt Mask Register */
    Uint32 ist;          /* +0xA4 Interrupt Status Register */
    Uint32 aiack;        /* +0xA8 A-Bus Interrupt Acknowledge */
    Uint32 pad_0xac;     /* +0xAC Reserved */
    Uint32 asr0;         /* +0xB0 A-Bus Set Register 0 */
    Uint32 asr1;         /* +0xB4 A-Bus Set Register 1 */
    Uint32 aref;         /* +0xB8 A-Bus Refresh Register */
    Uint32 pad_0xbc;     /* +0xBC Reserved */
    Uint32 pad_0xc0;     /* +0xC0 Reserved */
    Uint32 rsel;         /* +0xC4 SCU SDRAM Select */
    Uint32 ver;          /* +0xC8 SCU Version Register */
} ScuRegs;

#define SCU_REGS ((volatile ScuRegs *)SCU_REG_BASE)

/* SCU Interrupt bit definitions (IMS / IST) */
#define SCU_INT_VBLANK_IN   (1UL << 0)
#define SCU_INT_VBLANK_OUT  (1UL << 1)
#define SCU_INT_HBLANK_IN   (1UL << 2)
#define SCU_INT_TIMER_0     (1UL << 3)
#define SCU_INT_TIMER_1     (1UL << 4)
#define SCU_INT_DSP_END     (1UL << 5)
#define SCU_INT_SOUND_REQ   (1UL << 6)
#define SCU_INT_SMPC        (1UL << 7)
#define SCU_INT_PAD         (1UL << 8)
#define SCU_INT_DMA2_END    (1UL << 9)
#define SCU_INT_DMA1_END    (1UL << 10)
#define SCU_INT_DMA0_END    (1UL << 11)
#define SCU_INT_DMA_ILLEGAL (1UL << 12)
#define SCU_INT_SPRITE_END  (1UL << 13)

#endif /* SATURN_SCU_H */
