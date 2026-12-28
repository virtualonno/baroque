#if !defined(SATURN_TYPES_H)
#define SATURN_TYPES_H

/*
 * Standard Sega Saturn fixed-width types and common geometry/color primitives
 * compatible with Cygnus GNU C 2.7-96Q3 (Hitachi SH-2, big-endian, C89).
 */

typedef unsigned char  Uint8;
typedef signed char    Sint8;
typedef unsigned short Uint16;
typedef signed short   Sint16;
typedef unsigned long  Uint32;
typedef signed long    Sint32;
typedef float          Float32;
typedef double         Float64;
typedef Sint32         Fixed32;   /* Signed 16.16 fixed-point */
typedef Sint16         Angle16;   /* 16-bit binary angle (65536 = 360 deg) */
typedef Uint16         Rgb15;     /* Sega Saturn 15-bit BGR555 (bit 15 = MSB) */

/* Explicitly typed views for authenticated Saturn overlays and byte streams. */
typedef Uint16 SaturnUint16Alias __attribute__((__may_alias__));
typedef Sint16 SaturnSint16Alias __attribute__((__may_alias__));
typedef Uint32 SaturnUint32Alias __attribute__((__may_alias__));
typedef Sint32 SaturnSint32Alias __attribute__((__may_alias__));
typedef Sint32         Bool;

#undef NULL
#define NULL ((void *)0)

#undef FALSE
#define FALSE 0

#undef TRUE
#define TRUE 1

#if !defined(OFF)
#define OFF 0
#endif

#if !defined(ON)
#define ON 1
#endif

/* 16.16 fixed-point constants and helpers */
#define FIXED_ONE        ((Fixed32)0x00010000L)
#define FIXED_HALF       ((Fixed32)0x00008000L)
#define FIXED_INT_MASK   ((Fixed32)0xFFFF0000L)
#define TO_FIXED(x)      ((Fixed32)((Sint32)(x) << 16))
#define FIXED_TO_INT(x)  ((Sint16)((x) >> 16))

/* Sega Saturn BGR555 color encoding (bit 15 = opaque/RGB flag) */
#define RGB15_MSB        0x8000U
#define RGB15(r, g, b)   ((Rgb15)(RGB15_MSB | (((b) & 0x1F) << 10) | (((g) & 0x1F) << 5) | ((r) & 0x1F)))

/* Sega Saturn RAM regions */
#define SATURN_LOW_WRAM_BASE   0x00200000UL  /* 1 MiB Low Work RAM (cached) */
#define SATURN_HIGH_WRAM_BASE  0x06000000UL  /* 1 MiB High Work RAM (cached) */
#define SATURN_UNCACHED_MASK   0x20000000UL  /* SH-2 cache-through area bit */

typedef struct Vec3Fx {
    Fixed32 x;
    Fixed32 y;
    Fixed32 z;
} Vec3Fx;

typedef struct Point2S {
    Sint16 x;
    Sint16 y;
} Point2S;

typedef struct Quad2S {
    Point2S pt[4];
} Quad2S;

typedef struct GouraudQuad {
    Rgb15 col[4];
} GouraudQuad;

#endif /* SATURN_TYPES_H */
