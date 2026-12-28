#if !defined(SATURN_SH2_H)
#define SATURN_SH2_H

#include "saturn/types.h"

/*
 * Hitachi SH-2 (SH7604) on-chip peripheral register maps (0xFFFFFE00..0xFFFFFFFF)
 * and CPU status register / DMA controller interfaces.
 */

/* Serial Communication Interface (SCI) at 0xFFFFFE00 */
typedef struct Sh2SciRegs {
    Uint8 smr;    /* +0x00 Serial Mode Register */
    Uint8 brr;    /* +0x01 Bit Rate Register */
    Uint8 scr;    /* +0x02 Serial Control Register */
    Uint8 tdr;    /* +0x03 Transmit Data Register */
    Uint8 ssr;    /* +0x04 Serial Status Register */
    Uint8 rdr;    /* +0x05 Receive Data Register */
} Sh2SciRegs;

/* Free-Running Timer (FRT) at 0xFFFFFE10 */
typedef struct Sh2FrtRegs {
    Uint8  tier;  /* +0x00 Timer Interrupt Enable Register */
    Uint8  ftcsr; /* +0x01 Free-Running Timer Control/Status */
    Uint16 frc;   /* +0x02 Free-Running Counter (H/L) */
    Uint16 ocr;   /* +0x04 Output Compare Register A/B */
    Uint8  tcr;   /* +0x06 Timer Control Register */
    Uint8  tocr;  /* +0x07 Timer Output Compare Control */
    Uint16 icr;   /* +0x08 Input Capture Register */
} Sh2FrtRegs;

/* Interrupt Controller (INTC) priority & vector registers */
typedef struct Sh2IntcRegs {
    Uint16 ipra;  /* 0xFFFFFEE2 Interrupt Priority Level A */
    Uint16 vcra;  /* 0xFFFFFE60 Vector Number A */
} Sh2IntcRegs;

/* Watchdog Timer (WDT) at 0xFFFFFE80 */
typedef struct Sh2WdtRegs {
    Uint8 wtcsr;  /* +0x00 Watchdog Timer Control/Status */
    Uint8 wtcnt;  /* +0x01 Watchdog Timer Counter */
    Uint8 rstcsr; /* +0x02 Reset Control/Status */
} Sh2WdtRegs;

/* Hardware 32/64-bit Divider Unit (DIVU) at 0xFFFFFF00 */
typedef struct Sh2DivuRegs {
    Sint32 dvsr;   /* +0x00 Divisor Register */
    Sint32 dvdnt;  /* +0x04 Dividend Register (32-bit start) */
    Uint32 dvcr;   /* +0x08 Division Control Register */
    Uint32 vcrdiv; /* +0x0C Vector Number Register */
    Sint32 dvdnth; /* +0x10 Dividend High (64-bit) */
    Sint32 dvdntl; /* +0x14 Dividend Low (64-bit start) */
    Sint32 dvdntuh;/* +0x18 Alias of DVDNTH */
    Sint32 dvdntul;/* +0x1C Alias of DVDNTL */
} Sh2DivuRegs;

/* On-chip DMA Controller (DMAC) channel at 0xFFFFFF80 / 0xFFFFFF90 */
typedef struct Sh2DmacChRegs {
    Uint32 sar;   /* +0x00 Source Address Register */
    Uint32 dar;   /* +0x04 Destination Address Register */
    Uint32 tcr;   /* +0x08 Transfer Count Register */
    Uint32 chcr;  /* +0x0C Channel Control Register */
} Sh2DmacChRegs;

typedef struct Sh2DmacRegs {
    Sh2DmacChRegs ch[2]; /* 0xFFFFFF80..0xFFFFFF9F Channel 0 & 1 */
    Uint32 vcrdma0;      /* 0xFFFFFFA0 Vector Number Ch 0 */
    Uint32 pad_0xa4;
    Uint32 vcrdma1;      /* 0xFFFFFFA8 Vector Number Ch 1 */
    Uint32 pad_0xac;
    Uint32 dmaor;        /* 0xFFFFFFB0 DMA Operation Register */
} Sh2DmacRegs;

/* Bus State Controller (BSC) at 0xFFFFFFE0 */
typedef struct Sh2BscRegs {
    Uint32 bcr1;   /* +0x00 Bus Control Register 1 */
    Uint32 bcr2;   /* +0x04 Bus Control Register 2 */
    Uint32 wcr;    /* +0x08 Wait Control Register */
    Uint32 mcr;    /* +0x0C Individual Memory Control */
    Uint32 rtcsr;  /* +0x10 Refresh Timer Control/Status */
    Uint32 rtcnt;  /* +0x14 Refresh Timer Counter */
    Uint32 rtcor;  /* +0x18 Refresh Time Constant */
} Sh2BscRegs;

#define SH2_SCI   ((volatile Sh2SciRegs  *)0xFFFFFE00UL)
#define SH2_FRT   ((volatile Sh2FrtRegs  *)0xFFFFFE10UL)
#define SH2_FRT_FRC_H (*(volatile Uint8  *)0xFFFFFE12UL)
#define SH2_FRT_FRC_L (*(volatile Uint8  *)0xFFFFFE13UL)
#define SH2_INTC_VCRA (*(volatile Uint16 *)0xFFFFFE60UL)
#define SH2_INTC_IPRA (*(volatile Uint16 *)0xFFFFFEE2UL)
#define SH2_WDT   ((volatile Sh2WdtRegs  *)0xFFFFFE80UL)
#define SH2_CCR   (*(volatile Uint8      *)0xFFFFFE92UL)
#define SH2_CCR_WORD (*(volatile Uint16  *)0xFFFFFE92UL)
#define SH2_DIVU  ((volatile Sh2DivuRegs *)0xFFFFFF00UL)
#define SH2_DMAC  ((volatile Sh2DmacRegs *)0xFFFFFF80UL)
#define SH2_BSC   ((volatile Sh2BscRegs  *)0xFFFFFFE0UL)
#define SH2_BCR1_WORD  (*(volatile Uint16 *)0xFFFFFFE0UL)
#define SH2_BCR1_SWORD (*(volatile Sint16 *)0xFFFFFFE0UL)
#define SH2_IS_SLAVE   (SH2_BCR1_WORD & 0x8000U)
#define SH2_DMAC_REG(addr, ch) (*(volatile Uint32 *)((addr) + sizeof(Sh2DmacChRegs) * (ch)))
#define SH2_DMAC_SAR(ch)    SH2_DMAC_REG(0xFFFFFF80UL, (ch))
#define SH2_DMAC_DAR(ch)    SH2_DMAC_REG(0xFFFFFF84UL, (ch))
#define SH2_DMAC_TCR(ch)    SH2_DMAC_REG(0xFFFFFF88UL, (ch))
#define SH2_DMAC_CHCR(ch)   SH2_DMAC_REG(0xFFFFFF8CUL, (ch))
#define SH2_DMAC_VCRDMA(ch) (*(volatile Uint32 *)(0xFFFFFFA0UL + (ch) * 8UL))
#define SH2_DMAC_DMAOR      (*(volatile Uint32 *)0xFFFFFFB0UL)
#define SH2_DMAC_DRCR       ((volatile Uint8 *)0xFFFFFE71UL)
typedef volatile Sint16 Sh2TriggerReg;
#define SH2_SLAVE_FRT_TRIG ((Sh2TriggerReg *)0x21000000UL)

/* SBL SEGA_DMA CPU-DMA parameter & status structures */
typedef struct DmaCpuComPrm {
    Uint32 pr;   /* +0x00 Priority mode (DMA_CPU_FIX / DMA_CPU_ROR) */
    Uint32 dme;  /* +0x04 DMA master enable (DMA_CPU_DIS / DMA_CPU_ENA) */
    Uint32 msk;  /* +0x08 Parameter update mask */
} DmaCpuComPrm;

typedef struct DmaCpuPrm {
    Uint32 sar;  /* +0x00 Source address */
    Uint32 dar;  /* +0x04 Destination address */
    Uint32 tcr;  /* +0x08 Transfer count */
    Uint32 dm;   /* +0x0C Destination address mode */
    Uint32 sm;   /* +0x10 Source address mode */
    Uint32 ts;   /* +0x14 Transfer unit size */
    Uint32 ar;   /* +0x18 Auto-request mode */
    Uint32 ie;   /* +0x1C Interrupt enable */
    Uint32 drcr; /* +0x20 DMA request/response select */
    Uint32 msk;  /* +0x24 Parameter update mask */
} DmaCpuPrm;

typedef struct DmaCpuComStatus {
    Uint32 ae;   /* +0x00 Address error flag */
    Uint32 nmif; /* +0x04 NMI flag */
} DmaCpuComStatus;

#define DMA_CPU_CH0          0UL
#define DMA_CPU_CH1          1UL

#define DMA_CPU_FIX          0UL
#define DMA_CPU_ROR          1UL
#define DMA_CPU_DIS          0UL
#define DMA_CPU_ENA          1UL

#define DMA_CPU_AM_NOM       0UL
#define DMA_CPU_AM_ADD       1UL
#define DMA_CPU_AM_SUB       2UL

#define DMA_CPU_1            0x0000UL
#define DMA_CPU_2            0x0400UL
#define DMA_CPU_4            0x0800UL
#define DMA_CPU_16           0x0C00UL

#define DMA_CPU_MOD          0x0000UL
#define DMA_CPU_AUTO         0x0200UL

#define DMA_CPU_INT_DIS      0UL
#define DMA_CPU_INT_ENA      4UL

#define DMA_CPU_M_PR         0x0001UL
#define DMA_CPU_M_AE         0x0002UL
#define DMA_CPU_M_NMIF       0x0004UL
#define DMA_CPU_M_DME        0x0008UL
#define DMA_CPU_M_COM_ALL    (DMA_CPU_M_PR | DMA_CPU_M_AE | DMA_CPU_M_NMIF | DMA_CPU_M_DME)

#define DMA_CPU_M_SAR        0x0001UL
#define DMA_CPU_M_DAR        0x0002UL
#define DMA_CPU_M_TCR        0x0004UL
#define DMA_CPU_M_DM         0x0008UL
#define DMA_CPU_M_SM         0x0010UL
#define DMA_CPU_M_TS         0x0020UL
#define DMA_CPU_M_AR         0x0040UL
#define DMA_CPU_M_IE         0x0080UL
#define DMA_CPU_M_DRCR       0x0100UL
#define DMA_CPU_M_TE         0x0200UL

#define DMA_CPU_ADR_ERR      4UL
#define DMA_CPU_END          0UL
#define DMA_CPU_FAIL         1UL
#define DMA_CPU_BUSY         2UL

/*
 * SH-2 Status Register (SR) access & interrupt mask intrinsics matching SBL machine.h.
 * Bits [7:4] of SR hold the 4-bit interrupt mask level (0..15).
 */
static __inline__ Uint32 sh2_get_sr(void)
{
    Uint32 sr;
    __asm__ __volatile__("stc sr,%0" : "=r"(sr));
    return sr;
}

static __inline__ void sh2_set_sr(Uint32 sr)
{
    __asm__ __volatile__("ldc %0,sr" : : "r"(sr));
}

static __inline__ void sh2_set_imask(Sint32 level)
{
    sh2_set_sr((sh2_get_sr() & ~0x000000F0UL) | (((Uint32)level & 0x0FUL) << 4));
}

static __inline__ Sint32 sh2_get_imask(void)
{
    return (Sint32)((sh2_get_sr() >> 4) & 0x0FUL);
}

/* Control registers saved in a new task context. */
static __inline__ Uint32 sh2_get_gbr(void)
{
    Uint32 gbr;
    __asm__ __volatile__("stc gbr,%0" : "=r"(gbr));
    return gbr;
}

static __inline__ Uint32 sh2_get_vbr(void)
{
    Uint32 vbr;
    __asm__ __volatile__("stc vbr,%0" : "=r"(vbr));
    return vbr;
}

/*
 * Macro wrappers for SH-2 control and MAC register instructions used in
 * unoptimized (-O0) SBL modules and VBlank interrupt handlers.
 */
#define SH2_SET_SR_BARRIER(sr) __asm__ volatile ("ldc %0,sr" : : "r" (sr) : "memory")
#define SH2_GET_SR(sr)         __asm__ __volatile__("stc sr,%0" : "=r"(sr))
#define SH2_GET_MACL(dst)      __asm__ volatile ("sts macl,%0" : "=r" (dst))
#define SH2_GET_MACH(dst)      __asm__ volatile ("sts mach,%0" : "=r" (dst))
#define SH2_SET_MACH(val)      __asm__ volatile ("lds %0,mach" : : "r" (val))
#define SH2_SET_MACL(val)      __asm__ volatile ("lds %0,macl" : : "r" (val))

#endif /* SATURN_SH2_H */
