#if !defined(SATURN_VDP2_H)
#define SATURN_VDP2_H

#include "saturn/types.h"

/*
 * Sega Saturn VDP2 (Scroll Background / Priority / Color Calculation Processor)
 * VRAM, Color RAM, hardware register map (0x25F80000), and Sega SBL SCL shadow
 * register / configuration types.
 */

#define VDP2_VRAM_BASE   0x25E00000UL  /* 512 KiB VDP2 VRAM (Banks A0/A1/B0/B1) */
#define VDP2_VRAM_A0     0x25E00000UL
#define VDP2_VRAM_A1     0x25E20000UL
#define VDP2_VRAM_B0     0x25E40000UL
#define VDP2_VRAM_B1     0x25E60000UL
#define VDP2_CRAM_BASE   0x25F00000UL  /* 4 KiB Color RAM */
#define VDP2_REG_BASE    0x25F80000UL  /* VDP2 I/O registers */

/*
 * Complete VDP2 hardware register block (288 bytes).
 * SBL's resident shadow register table (Scl_w_reg) shares this exact layout.
 */
typedef struct Vdp2Regs {
    Uint16 tvmd;      /* +0x000 TV Screen Mode */
    Uint16 exten;     /* +0x002 External Signal Enable */
    Uint16 tvstat;    /* +0x004 Screen Status */
    Uint16 vrsize;    /* +0x006 VRAM Size */
    Uint16 hcnt;      /* +0x008 H-Counter */
    Uint16 vcnt;      /* +0x00A V-Counter */
    Uint16 pad_0x0c;  /* +0x00C Reserved */
    Uint16 ramctl;    /* +0x00E RAM Control */
    Uint16 cyca0l;    /* +0x010 VRAM Cycle Pattern A0 Lower */
    Uint16 cyca0u;    /* +0x012 VRAM Cycle Pattern A0 Upper */
    Uint16 cyca1l;    /* +0x014 VRAM Cycle Pattern A1 Lower */
    Uint16 cyca1u;    /* +0x016 VRAM Cycle Pattern A1 Upper */
    Uint16 cycb0l;    /* +0x018 VRAM Cycle Pattern B0 Lower */
    Uint16 cycb0u;    /* +0x01A VRAM Cycle Pattern B0 Upper */
    Uint16 cycb1l;    /* +0x01C VRAM Cycle Pattern B1 Lower */
    Uint16 cycb1u;    /* +0x01E VRAM Cycle Pattern B1 Upper */
    Uint16 bgon;      /* +0x020 Screen Display Enable */
    Uint16 mzctl;     /* +0x022 Mosaic Control */
    Uint16 sfsel;     /* +0x024 Special Function Code Select */
    Uint16 sfcode;    /* +0x026 Special Function Code */
    Uint16 chctla;    /* +0x028 Character Control (NBG0/NBG1) */
    Uint16 chctlb;    /* +0x02A Character Control (NBG2/NBG3/RBG0) */
    Uint16 bmpna;     /* +0x02C Bitmap Palette Number (NBG0/NBG1) */
    Uint16 bmpnb;     /* +0x02E Bitmap Palette Number (RBG0) */
    Uint16 pncn0;     /* +0x030 Pattern Name Control NBG0 */
    Uint16 pncn1;     /* +0x032 Pattern Name Control NBG1 */
    Uint16 pncn2;     /* +0x034 Pattern Name Control NBG2 */
    Uint16 pncn3;     /* +0x036 Pattern Name Control NBG3 */
    Uint16 pncr;      /* +0x038 Pattern Name Control RBG0 */
    Uint16 plsz;      /* +0x03A Plane Size */
    Uint16 mpofn;     /* +0x03C Map Offset (NBG0..NBG3) */
    Uint16 mpofr;     /* +0x03E Map Offset (RBG0 A/B) */
    Uint16 mpabn0;    /* +0x040 Map NBG0 Plane A/B */
    Uint16 mpcdn0;    /* +0x042 Map NBG0 Plane C/D */
    Uint16 mpabn1;    /* +0x044 Map NBG1 Plane A/B */
    Uint16 mpcdn1;    /* +0x046 Map NBG1 Plane C/D */
    Uint16 mpabn2;    /* +0x048 Map NBG2 Plane A/B */
    Uint16 mpcdn2;    /* +0x04A Map NBG2 Plane C/D */
    Uint16 mpabn3;    /* +0x04C Map NBG3 Plane A/B */
    Uint16 mpcdn3;    /* +0x04E Map NBG3 Plane C/D */
    Uint16 mpabra;    /* +0x050 Map RBG0 Param A Plane A/B */
    Uint16 mpcdra;    /* +0x052 Map RBG0 Param A Plane C/D */
    Uint16 mpefra;    /* +0x054 Map RBG0 Param A Plane E/F */
    Uint16 mpghra;    /* +0x056 Map RBG0 Param A Plane G/H */
    Uint16 mpijra;    /* +0x058 Map RBG0 Param A Plane I/J */
    Uint16 mpklra;    /* +0x05A Map RBG0 Param A Plane K/L */
    Uint16 mpmnra;    /* +0x05C Map RBG0 Param A Plane M/N */
    Uint16 mpopra;    /* +0x05E Map RBG0 Param A Plane O/P */
    Uint16 mpabrb;    /* +0x060 Map RBG0 Param B Plane A/B */
    Uint16 mpcdrb;    /* +0x062 Map RBG0 Param B Plane C/D */
    Uint16 mpefrb;    /* +0x064 Map RBG0 Param B Plane E/F */
    Uint16 mpghrb;    /* +0x066 Map RBG0 Param B Plane G/H */
    Uint16 mpijrb;    /* +0x068 Map RBG0 Param B Plane I/J */
    Uint16 mpklrb;    /* +0x06A Map RBG0 Param B Plane K/L */
    Uint16 mpmnrb;    /* +0x06C Map RBG0 Param B Plane M/N */
    Uint16 mpoprb;    /* +0x06E Map RBG0 Param B Plane O/P */
    Uint16 scxin0;    /* +0x070 Screen Scroll Value NBG0 X Int */
    Uint16 scxdn0;    /* +0x072 Screen Scroll Value NBG0 X Frac */
    Uint16 scyin0;    /* +0x074 Screen Scroll Value NBG0 Y Int */
    Uint16 scydn0;    /* +0x076 Screen Scroll Value NBG0 Y Frac */
    Uint16 zmxin0;    /* +0x078 Coordinate Increment NBG0 X Int */
    Uint16 zmxdn0;    /* +0x07A Coordinate Increment NBG0 X Frac */
    Uint16 zmyin0;    /* +0x07C Coordinate Increment NBG0 Y Int */
    Uint16 zmydn0;    /* +0x07E Coordinate Increment NBG0 Y Frac */
    Uint16 scxin1;    /* +0x080 Screen Scroll Value NBG1 X Int */
    Uint16 scxdn1;    /* +0x082 Screen Scroll Value NBG1 X Frac */
    Uint16 scyin1;    /* +0x084 Screen Scroll Value NBG1 Y Int */
    Uint16 scydn1;    /* +0x086 Screen Scroll Value NBG1 Y Frac */
    Uint16 zmxin1;    /* +0x088 Coordinate Increment NBG1 X Int */
    Uint16 zmxdn1;    /* +0x08A Coordinate Increment NBG1 X Frac */
    Uint16 zmyin1;    /* +0x08C Coordinate Increment NBG1 Y Int */
    Uint16 zmydn1;    /* +0x08E Coordinate Increment NBG1 Y Frac */
    Uint16 scxn2;     /* +0x090 Screen Scroll Value NBG2 X */
    Uint16 scyn2;     /* +0x092 Screen Scroll Value NBG2 Y */
    Uint16 scxn3;     /* +0x094 Screen Scroll Value NBG3 X */
    Uint16 scyn3;     /* +0x096 Screen Scroll Value NBG3 Y */
    Uint16 zmctl;     /* +0x098 Reduction Enable */
    Uint16 scrctl;    /* +0x09A Line & Vertical Cell Scroll Control */
    Uint16 vcstau;    /* +0x09C Vertical Cell Scroll Table Addr Upper */
    Uint16 vcstal;    /* +0x09E Vertical Cell Scroll Table Addr Lower */
    Uint16 lsta0u;    /* +0x0A0 Line Scroll Table Addr NBG0 Upper */
    Uint16 lsta0l;    /* +0x0A2 Line Scroll Table Addr NBG0 Lower */
    Uint16 lsta1u;    /* +0x0A4 Line Scroll Table Addr NBG1 Upper */
    Uint16 lsta1l;    /* +0x0A6 Line Scroll Table Addr NBG1 Lower */
    Uint16 lctau;     /* +0x0A8 Line Color Screen Table Addr Upper */
    Uint16 lctal;     /* +0x0AA Line Color Screen Table Addr Lower */
    Uint16 bktau;     /* +0x0AC Back Screen Table Addr Upper */
    Uint16 bktal;     /* +0x0AE Back Screen Table Addr Lower */
    Uint16 rpmd;      /* +0x0B0 Rotation Parameter Mode */
    Uint16 rprctl;    /* +0x0B2 Rotation Parameter Read Control */
    Uint16 ktctl;     /* +0x0B4 Coefficient Table Control */
    Uint16 ktaof;     /* +0x0B6 Coefficient Table Address Offset */
    Uint16 ovpnra;    /* +0x0B8 Screen Over Pattern Name A */
    Uint16 ovpnrb;    /* +0x0BA Screen Over Pattern Name B */
    Uint16 rptau;     /* +0x0BC Rotation Parameter Table Addr Upper */
    Uint16 rptal;     /* +0x0BE Rotation Parameter Table Addr Lower */
    Uint16 wpsx0;     /* +0x0C0 Window 0 Start X */
    Uint16 wpsy0;     /* +0x0C2 Window 0 Start Y */
    Uint16 wpex0;     /* +0x0C4 Window 0 End X */
    Uint16 wpey0;     /* +0x0C6 Window 0 End Y */
    Uint16 wpsx1;     /* +0x0C8 Window 1 Start X */
    Uint16 wpsy1;     /* +0x0CA Window 1 Start Y */
    Uint16 wpex1;     /* +0x0CC Window 1 End X */
    Uint16 wpey1;     /* +0x0CE Window 1 End Y */
    Uint16 wctla;     /* +0x0D0 Window Control (NBG0/NBG1) */
    Uint16 wctlb;     /* +0x0D2 Window Control (NBG2/NBG3) */
    Uint16 wctlc;     /* +0x0D4 Window Control (RBG0/SPRITE) */
    Uint16 wctld;     /* +0x0D6 Window Control (ROT/CC) */
    Uint32 lwta0;     /* +0x0D8 Line Window 0 Table Addr (Upper/Lower) */
    Uint32 lwta1;     /* +0x0DC Line Window 1 Table Addr (Upper/Lower) */
    Uint16 spctl;     /* +0x0E0 Sprite Control */
    Uint16 sdctl;     /* +0x0E2 Shadow Control */
    Uint16 craofa;    /* +0x0E4 Color RAM Address Offset A */
    Uint16 craofb;    /* +0x0E6 Color RAM Address Offset B */
    Uint16 lnclen;    /* +0x0E8 Line Color Screen Enable */
    Uint16 sfprmd;    /* +0x0EA Special Priority Mode */
    Uint16 ccctl;     /* +0x0EC Color Calculation Control */
    Uint16 sfccmd;    /* +0x0EE Special Color Calculation Mode */
    Uint16 prisa;     /* +0x0F0 Priority Number Sprite 0/1 */
    Uint16 prisb;     /* +0x0F2 Priority Number Sprite 2/3 */
    Uint16 prisc;     /* +0x0F4 Priority Number Sprite 4/5 */
    Uint16 prisd;     /* +0x0F6 Priority Number Sprite 6/7 */
    Uint16 prina;     /* +0x0F8 Priority Number NBG0/NBG1 */
    Uint16 prinb;     /* +0x0FA Priority Number NBG2/NBG3 */
    Uint16 prir;      /* +0x0FC Priority Number RBG0 */
    Uint16 pad_0xfe;  /* +0x0FE Reserved */
    Uint16 ccrsa;     /* +0x100 Color Calculation Ratio Sprite 0/1 */
    Uint16 ccrsb;     /* +0x102 Color Calculation Ratio Sprite 2/3 */
    Uint16 ccrsc;     /* +0x104 Color Calculation Ratio Sprite 4/5 */
    Uint16 ccrsd;     /* +0x106 Color Calculation Ratio Sprite 6/7 */
    Uint16 ccrna;     /* +0x108 Color Calculation Ratio NBG0/NBG1 */
    Uint16 ccrnb;     /* +0x10A Color Calculation Ratio NBG2/NBG3 */
    Uint16 ccrr;      /* +0x10C Color Calculation Ratio RBG0 */
    Uint16 ccrlb;     /* +0x10E Color Calculation Ratio Line/Back */
    Uint16 clofen;    /* +0x110 Color Offset Enable */
    Uint16 clofsl;    /* +0x112 Color Offset Select */
    Uint16 coar;      /* +0x114 Color Offset A Red */
    Uint16 coag;      /* +0x116 Color Offset A Green */
    Uint16 coab;      /* +0x118 Color Offset A Blue */
    Uint16 cobr;      /* +0x11A Color Offset B Red */
    Uint16 cobg;      /* +0x11C Color Offset B Green */
    Uint16 cobb;      /* +0x11E Color Offset B Blue */
} Vdp2Regs __attribute__((__may_alias__));

#define VDP2_REGS ((volatile Vdp2Regs *)VDP2_REG_BASE)
#define VDP2_REG_BASE_U16 ((volatile Uint16 *)VDP2_REG_BASE)
#define VDP2_REG_TVMD   (*(volatile Uint16 *)(VDP2_REG_BASE + 0x00UL))
#define VDP2_REG_EXTEN  (*(volatile Uint16 *)(VDP2_REG_BASE + 0x02UL))
#define VDP2_TVSTAT_REG (*(volatile Uint16 *)(VDP2_REG_BASE + 0x04UL))
#define VDP2_REG_VRSIZE (*(volatile Uint16 *)(VDP2_REG_BASE + 0x06UL))
#define VDP2_REG_CCRSA  ((volatile Uint16 *)(VDP2_REG_BASE + 0x100UL))
#define VDP2_VRAM ((volatile Uint16   *)VDP2_VRAM_BASE)
#define VDP2_VRAM_U8  ((Uint8  *)VDP2_VRAM_BASE)
#define VDP2_VRAM_U16 ((Uint16 *)VDP2_VRAM_BASE)
#define VDP2_VRAM_U32 ((Uint32 *)VDP2_VRAM_BASE)
#define VDP2_VRAM_A1_PTR ((void   *)VDP2_VRAM_A1)
#define VDP2_VRAM_B1_U16 ((Uint16 *)VDP2_VRAM_B1)
#define VDP2_VRAM_B1_OFFSET_U16(off) ((Uint16 *)((off) + VDP2_VRAM_B1))
#define VDP2_VRAM_OFFSET_PTR(off) ((void   *)(VDP2_VRAM_BASE + (off)))
#define VDP2_VRAM_OFFSET_U16(off) ((Uint16 *)(VDP2_VRAM_BASE + (off)))
#define VDP2_VRAM_OFFSET_U32(off) ((Uint32 *)(VDP2_VRAM_BASE + (off)))
#define VDP2_VRAM_PIXEL_U32(row_off, col_off) ((Uint32 *)(VDP2_VRAM_BASE + (row_off) + (col_off)))
#define VDP2_CRAM ((volatile Uint16   *)VDP2_CRAM_BASE)
#define VDP2_CRAM_U16 ((Uint16 *)VDP2_CRAM_BASE)
#define VDP2_CRAM_U32 ((Uint32 *)VDP2_CRAM_BASE)

/* SBL Scroll Surface bitmasks (SCL_NBG0..SCL_SP7) */
#define SCL_NBG0       0x0001U
#define SCL_NBG1       0x0002U
#define SCL_NBG2       0x0004U
#define SCL_NBG3       0x0008U
#define SCL_RBG0       0x0010U
#define SCL_RBG1       0x0020U
#define SCL_SP0        0x0040U
#define SCL_SP1        0x0080U
#define SCL_SP2        0x0100U
#define SCL_SP3        0x0200U
#define SCL_SP4        0x0400U
#define SCL_SP5        0x0800U
#define SCL_SP6        0x1000U
#define SCL_SP7        0x2000U
#define SCL_LNCL       0x4000U
#define SCL_BACK       0x8000U
#define SCL_SPR        SCL_SP0

/* SBL Color Offset register selectors */
#define SCL_OFFSET_A   0U
#define SCL_OFFSET_B   1U

/* SBL Scroll screen configuration table (156 bytes, initialized by SCL_InitConfigTb) */
typedef struct SclConfig {
    Uint16 dispenbl;       /* +0x00 Display enable (ON/OFF) */
    Uint16 charsize;       /* +0x02 Character size (1x1 / 2x2) */
    Uint16 pnamesize;      /* +0x04 Pattern name data size (2 words / 1 word) */
    Uint16 platesize;      /* +0x06 Plane size (1x1 / 2x1 / 2x2) */
    Uint16 bmpsize;        /* +0x08 Bitmap size / cell mode */
    Uint16 coltype;        /* +0x0A Color count mode (16 / 256 / 2048 / 32K / 16M) */
    Uint16 datatype;       /* +0x0C Cell or bitmap data type */
    Uint16 mapover;        /* +0x0E Screen over process (Parameter A) */
    Uint16 flip;           /* +0x10 Pattern name flip mode (Parameter A) */
    Uint16 patnamecontrl;  /* +0x12 Supplementary pattern name control (Parameter A) */
    Uint32 plate_addr[16]; /* +0x14 Map plane addresses (Parameter A) */
    Uint16 mapover_b;      /* +0x54 Screen over process (Parameter B) */
    Uint16 flip_b;         /* +0x56 Pattern name flip mode (Parameter B) */
    Uint16 patnamecontrl_b;/* +0x58 Supplementary pattern name control (Parameter B) */
    Uint32 plate_addr_b[16];/* +0x5C Map plane addresses (Parameter B) */
} SclConfig;

#endif /* SATURN_VDP2_H */
