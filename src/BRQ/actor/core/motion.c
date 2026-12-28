#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "baroque/brq_object.h"

/* One turn in 256 steps, with 12 fractional bits. */
const Sint16 brq_heading_sine[256] = {
        0,   100,   200,   301,   401,   501,   601,   700,
      799,   897,   995,  1092,  1189,  1284,  1379,  1474,
     1567,  1659,  1751,  1841,  1930,  2018,  2105,  2191,
     2275,  2358,  2439,  2519,  2598,  2675,  2750,  2824,
     2896,  2966,  3034,  3101,  3166,  3229,  3289,  3348,
     3405,  3460,  3513,  3563,  3612,  3658,  3702,  3744,
     3784,  3821,  3856,  3889,  3919,  3947,  3973,  3996,
     4017,  4035,  4051,  4065,  4076,  4084,  4091,  4094,
     4096,  4094,  4091,  4084,  4076,  4065,  4051,  4035,
     4017,  3996,  3973,  3947,  3919,  3889,  3856,  3821,
     3784,  3744,  3702,  3658,  3612,  3563,  3513,  3460,
     3405,  3348,  3289,  3229,  3166,  3101,  3034,  2966,
     2896,  2824,  2750,  2675,  2598,  2519,  2439,  2358,
     2275,  2191,  2105,  2018,  1930,  1841,  1751,  1659,
     1567,  1474,  1379,  1284,  1189,  1092,   995,   897,
      799,   700,   601,   501,   401,   301,   200,   100,
        0,  -100,  -200,  -301,  -401,  -501,  -601,  -700,
     -799,  -897,  -995, -1092, -1189, -1284, -1379, -1474,
    -1567, -1659, -1751, -1841, -1930, -2018, -2105, -2191,
    -2275, -2358, -2439, -2519, -2598, -2675, -2750, -2824,
    -2896, -2966, -3034, -3101, -3166, -3229, -3289, -3348,
    -3405, -3460, -3513, -3563, -3612, -3658, -3702, -3744,
    -3784, -3821, -3856, -3889, -3919, -3947, -3973, -3996,
    -4017, -4035, -4051, -4065, -4076, -4084, -4091, -4094,
    -4096, -4094, -4091, -4084, -4076, -4065, -4051, -4035,
    -4017, -3996, -3973, -3947, -3919, -3889, -3856, -3821,
    -3784, -3744, -3702, -3658, -3612, -3563, -3513, -3460,
    -3405, -3348, -3289, -3229, -3166, -3101, -3034, -2966,
    -2896, -2824, -2750, -2675, -2598, -2519, -2439, -2358,
    -2275, -2191, -2105, -2018, -1930, -1841, -1751, -1659,
    -1567, -1474, -1379, -1284, -1189, -1092,  -995,  -897,
     -799,  -700,  -601,  -501,  -401,  -301,  -200,  -100
};

/* Slope thresholds in the first octant, with 8 fractional bits. */
const Sint16 brq_heading_thresholds[32] = {
        3,     9,    15,    22,    28,    34,    41,    47,
       54,    60,    67,    74,    81,    88,    95,   102,
      109,   117,   124,   132,   140,   149,   157,   166,
      175,   185,   194,   204,   215,   226,   237,   249
};

/* 0606c34c */
void brq_set_velocity(Fixed32 speed, Fixed32 pitch, Fixed32 heading, BrqObject *object)
{
    object->velocity.x = MTH_Mul(speed, MTH_Mul(MTH_Cos(pitch), MTH_Sin(heading)));
    object->velocity.y = MTH_Mul(speed, -MTH_Sin(pitch));
    object->velocity.z = MTH_Mul(speed, MTH_Mul(MTH_Cos(pitch), MTH_Cos(heading)));
}

/* 0606c3d4 */
Fixed32 brq_velocity_x(Fixed32 speed, Fixed32 pitch, Fixed32 heading)
{
    return MTH_Mul(speed, MTH_Mul(MTH_Cos(pitch), MTH_Sin(heading)));
}

/* 0606c41c */
Fixed32 brq_velocity_z(Fixed32 speed, Fixed32 pitch, Fixed32 heading)
{
    return MTH_Mul(speed, MTH_Mul(MTH_Cos(pitch), MTH_Cos(heading)));
}

/* 0606c460 */
Uint16 brq_heading_to_object(BrqObject *from, BrqObject *to)
{
    /* Like the sound angle calculation, fold signed word deltas into
     * one octant before looking up the slope. */
    struct { Sint16 value; } dx, dz;
    Sint32 delta;
    Uint16 slope;
    Uint16 angle, i;

    delta = (to->x >> 16) - (from->x >> 16);
    dx.value = delta;
    angle = 64;
    if (dx.value < 0) {
        dx.value = -delta;
        angle = 128;
    }
    delta = (from->z >> 16) - (to->z >> 16);
    dz.value = delta;
    if (dz.value < 0) {
        dz.value = -delta;
        angle ^= 64;
    }
    if (!(angle & 64)) {
        delta = (Uint16)dx.value;
        dx.value = dz.value;
        dz.value = delta;
    }
    if (dz.value >= dx.value) {
        angle |= 32;
        if (dx.value == dz.value)
            return angle;
        delta = (Uint16)dx.value;
        dx.value = dz.value;
        dz.value = delta;
    }
    while ((Sint8)((dx.value >> 8) | (dz.value >> 8))) {
        dx.value = (Uint32)dx.value >> 1;
        dz.value = (Uint32)dz.value >> 1;
    }
    slope = (dz.value << 8) / dx.value;
    i = 0;
    while ((Sint16)slope >= brq_heading_thresholds[i]) {
        if (++i > 31) {
            if (angle & 32)
                return angle;
            return (angle + i) & 255;
        }
    }
    if (angle & 32)
        i = (i ^ 31) + 1;
    return (angle + i) & 255;
}

/* 0606c55c */
Uint16 brq_relative_heading(BrqObject *from, BrqObject *to)
{
    Uint16 heading = brq_heading_to_object(from, to);

    heading -= FIXED_TO_INT(from->heading);
    return heading & 255;
}

/* 0606c584 */
void brq_move_object_item(BrqObject *from, BrqObject *to)
{
    Uint8 *src, *dst;
    Uint16 i;

    src = (Uint8 *)&brq_object_stats(from)->flags;
    dst = (Uint8 *)&brq_object_stats(to)->flags;
    for (i = 0; i < sizeof(BrqInventorySlot); i++) {
        dst[i] = src[i];
        src[i] = 0;
    }
}
