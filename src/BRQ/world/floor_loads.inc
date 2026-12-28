/* File lists for brq_load_sequence_step; file 0xffff ends a list. */
#include "baroque/brq_movie.h"

#define LOAD(id, packed, dest) { id, packed, (Uint8 *)(dest) }
#define END_LIST { 0xffff, 0, NULL }

LoadListEntry g_brq_sequence_a[5] = {
    LOAD( 88, 0, 0x220000), LOAD( 90, 0, 0x200000),
    LOAD(129, 0, 0x203c00), LOAD( 67, 0, 0x208000),
    END_LIST
};

LoadListEntry g_brq_sequence_b[7] = {
    LOAD(104, 0, 0x204000), LOAD(102, 0, 0x21c000),
    LOAD(103, 1, 0x280000), LOAD( 75, 0, 0x285000),
    LOAD(219, 1, 0x20e000), LOAD(  6, 0, 0x210000),
    END_LIST
};

LoadListEntry g_brqSurface0Loads[11] = {
    LOAD(198, 1, BAROQUE_STAGE_BASE), LOAD( 91, 0, 0x250000),
    LOAD(123, 1, 0x280000), LOAD(191, 1, 0x2a0000),
    LOAD(214, 1, 0x2b0000), LOAD(216, 1, 0x2c0000),
    LOAD(212, 1, 0x2d0000), LOAD(111, 1, 0x2e0000),
    LOAD(105, 1, 0x2f0000), LOAD( 93, 0, 0x25b000),
    END_LIST
};

LoadListEntry g_brqSurface1Loads[11] = {
    LOAD(199, 1, BAROQUE_STAGE_BASE), LOAD( 91, 0, 0x250000),
    LOAD(123, 1, 0x280000), LOAD(191, 1, 0x2a0000),
    LOAD(215, 1, 0x2b0000), LOAD(216, 1, 0x2c0000),
    LOAD(212, 1, 0x2d0000), LOAD(111, 1, 0x2e0000),
    LOAD(105, 1, 0x2f0000), LOAD( 93, 0, 0x25b000),
    END_LIST
};

LoadListEntry g_brqSurface2Loads[11] = {
    LOAD(200, 1, BAROQUE_STAGE_BASE), LOAD( 91, 0, 0x250000),
    LOAD(123, 1, 0x280000), LOAD(191, 1, 0x2a0000),
    LOAD(215, 1, 0x2b0000), LOAD(216, 1, 0x2c0000),
    LOAD(212, 1, 0x2d0000), LOAD(112, 1, 0x2e0000),
    LOAD(105, 1, 0x2f0000), LOAD( 93, 0, 0x25b000),
    END_LIST
};

LoadListEntry g_brqSurface3Loads[11] = {
    LOAD(201, 1, BAROQUE_STAGE_BASE), LOAD( 91, 0, 0x250000),
    LOAD(123, 1, 0x280000), LOAD(191, 1, 0x2a0000),
    LOAD(215, 1, 0x2b0000), LOAD(216, 1, 0x2c0000),
    LOAD(213, 1, 0x2d0000), LOAD(112, 1, 0x2e0000),
    LOAD(105, 1, 0x2f0000), LOAD( 93, 0, 0x25b000),
    END_LIST
};

LoadListEntry g_brqSurface4Loads[11] = {
    LOAD(202, 1, BAROQUE_STAGE_BASE), LOAD( 91, 0, 0x250000),
    LOAD(123, 1, 0x280000), LOAD(191, 1, 0x2a0000),
    LOAD(215, 1, 0x2b0000), LOAD(217, 1, 0x2c0000),
    LOAD(212, 1, 0x2d0000), LOAD(112, 1, 0x2e0000),
    LOAD(105, 1, 0x2f0000), LOAD( 93, 0, 0x25b000),
    END_LIST
};

LoadListEntry g_brqSurface5Loads[11] = {
    LOAD(203, 1, BAROQUE_STAGE_BASE), LOAD( 91, 0, 0x250000),
    LOAD(123, 1, 0x280000), LOAD(191, 1, 0x2a0000),
    LOAD(215, 1, 0x2b0000), LOAD(217, 1, 0x2c0000),
    LOAD(213, 1, 0x2d0000), LOAD(112, 1, 0x2e0000),
    LOAD(105, 1, 0x2f0000), LOAD( 93, 0, 0x25b000),
    END_LIST
};

LoadListEntry g_brqSurface6Loads[11] = {
    LOAD(204, 1, BAROQUE_STAGE_BASE), LOAD( 91, 0, 0x250000),
    LOAD(123, 1, 0x280000), LOAD(191, 1, 0x2a0000),
    LOAD(215, 1, 0x2b0000), LOAD(217, 1, 0x2c0000),
    LOAD(212, 1, 0x2d0000), LOAD(111, 1, 0x2e0000),
    LOAD(105, 1, 0x2f0000), LOAD( 93, 0, 0x25b000),
    END_LIST
};

LoadListEntry g_brqSurface7Loads[11] = {
    LOAD(205, 1, BAROQUE_STAGE_BASE), LOAD( 91, 0, 0x250000),
    LOAD(123, 1, 0x280000), LOAD(191, 1, 0x2a0000),
    LOAD(215, 1, 0x2b0000), LOAD(216, 1, 0x2c0000),
    LOAD(213, 1, 0x2d0000), LOAD(111, 1, 0x2e0000),
    LOAD(105, 1, 0x2f0000), LOAD( 93, 0, 0x25b000),
    END_LIST
};

LoadListEntry g_brqSurface8Loads[11] = {
    LOAD(206, 1, BAROQUE_STAGE_BASE), LOAD( 91, 0, 0x250000),
    LOAD(123, 1, 0x280000), LOAD(191, 1, 0x2a0000),
    LOAD(215, 1, 0x2b0000), LOAD(217, 1, 0x2c0000),
    LOAD(213, 1, 0x2d0000), LOAD(111, 1, 0x2e0000),
    LOAD(105, 1, 0x2f0000), LOAD( 93, 0, 0x25b000),
    END_LIST
};

LoadListEntry g_brqFloor00Loads[7] = {
    LOAD(209, 1, BAROQUE_STAGE_BASE), LOAD(123, 1, 0x280000),
    LOAD( 97, 1, 0x2a0000), LOAD( 94, 1, 0x2c0000),
    LOAD(125, 1, 0x2d0000), LOAD(210, 0, 0x25b000),
    END_LIST
};

LoadListEntry g_brqFloor01Loads[8] = {
    LOAD(  7, 1, BAROQUE_STAGE_BASE), LOAD(109, 0, 0x250000),
    LOAD(123, 1, 0x280000), LOAD(110, 1, 0x2a0000),
    LOAD( 94, 1, 0x2be000), LOAD(107, 1, 0x2c0000),
    LOAD(  8, 0, 0x25b000), END_LIST
};

LoadListEntry g_brqFloor02Loads[9] = {
    LOAD(  9, 1, BAROQUE_STAGE_BASE), LOAD(123, 1, 0x280000),
    LOAD( 72, 1, 0x2a0000), LOAD(110, 1, 0x2c0000),
    LOAD( 94, 1, 0x2de000), LOAD(101, 1, 0x2e0000),
    LOAD(136, 1, 0x2f0000), LOAD( 10, 0, 0x25b000),
    END_LIST
};

LoadListEntry g_brqFloor03Loads[9] = {
    LOAD( 11, 1, BAROQUE_STAGE_BASE), LOAD( 77, 1, 0x280000),
    LOAD( 72, 1, 0x2a0000), LOAD(110, 1, 0x2c0000),
    LOAD( 94, 1, 0x2de000), LOAD(136, 1, 0x2e0000),
    LOAD(115, 1, 0x2f0000), LOAD(  8, 0, 0x25b000),
    END_LIST
};

LoadListEntry g_brqFloor04Loads[8] = {
    LOAD( 13, 1, BAROQUE_STAGE_BASE), LOAD( 72, 1, 0x280000),
    LOAD(185, 1, 0x2a0000), LOAD( 77, 1, 0x2c0000),
    LOAD(134, 1, 0x2e0000), LOAD(107, 1, 0x2f0000),
    LOAD( 10, 0, 0x25b000), END_LIST
};

LoadListEntry g_brqAlternate00Loads[8] = {
    LOAD( 15, 1, BAROQUE_STAGE_BASE), LOAD( 72, 1, 0x280000),
    LOAD(185, 1, 0x2a0000), LOAD( 77, 1, 0x2c0000),
    LOAD(135, 1, 0x2e0000), LOAD(107, 1, 0x2f0000),
    LOAD( 10, 0, 0x25b000), END_LIST
};

LoadListEntry g_brqFloor05Loads[8] = {
    LOAD( 16, 1, BAROQUE_STAGE_BASE), LOAD(185, 1, 0x280000),
    LOAD( 77, 1, 0x2a0000), LOAD( 97, 1, 0x2c0000),
    LOAD(136, 1, 0x2e0000), LOAD( 95, 1, 0x2f0000),
    LOAD( 14, 0, 0x25b000), END_LIST
};

LoadListEntry g_brqFloor06Loads[8] = {
    LOAD( 18, 1, BAROQUE_STAGE_BASE), LOAD( 72, 1, 0x280000),
    LOAD(185, 1, 0x2a0000), LOAD(108, 1, 0x2c0000),
    LOAD(193, 1, 0x2e0000), LOAD(  5, 1, 0x2f0000),
    LOAD( 12, 0, 0x25b000), END_LIST
};

LoadListEntry g_brqFloor07Loads[8] = {
    LOAD( 21, 1, BAROQUE_STAGE_BASE), LOAD( 97, 1, 0x280000),
    LOAD(185, 1, 0x2a0000), LOAD(131, 1, 0x2c0000),
    LOAD( 68, 1, 0x2e0000), LOAD(136, 1, 0x2f0000),
    LOAD( 12, 0, 0x25b000), END_LIST
};

LoadListEntry g_brqFloor08Loads[8] = {
    LOAD( 24, 1, BAROQUE_STAGE_BASE), LOAD( 70, 1, 0x280000),
    LOAD(108, 1, 0x2a0000), LOAD( 97, 1, 0x2c0000),
    LOAD(137, 1, 0x2e0000), LOAD(107, 1, 0x2f0000),
    LOAD( 17, 0, 0x25b000), END_LIST
};

LoadListEntry g_brqFloor09Loads[8] = {
    LOAD( 27, 1, BAROQUE_STAGE_BASE), LOAD(108, 1, 0x280000),
    LOAD(131, 1, 0x2a0000), LOAD( 72, 1, 0x2c0000),
    LOAD( 68, 1, 0x2e0000), LOAD(136, 1, 0x2f0000),
    LOAD( 17, 0, 0x25b000), END_LIST
};

LoadListEntry g_brqFloor10Loads[8] = {
    LOAD( 30, 1, BAROQUE_STAGE_BASE), LOAD(131, 1, 0x280000),
    LOAD( 70, 1, 0x2a0000), LOAD( 96, 1, 0x2c0000),
    LOAD(193, 1, 0x2e0000), LOAD( 68, 1, 0x2f0000),
    LOAD( 19, 0, 0x25b000), END_LIST
};

LoadListEntry g_brqAlternate01Loads[8] = {
    LOAD( 32, 1, BAROQUE_STAGE_BASE), LOAD(131, 1, 0x280000),
    LOAD( 70, 1, 0x2a0000), LOAD( 96, 1, 0x2c0000),
    LOAD(193, 1, 0x2e0000), LOAD( 68, 1, 0x2f0000),
    LOAD( 20, 0, 0x25b000), END_LIST
};

LoadListEntry g_brqFloor11Loads[8] = {
    LOAD( 33, 1, BAROQUE_STAGE_BASE), LOAD(106, 1, 0x280000),
    LOAD( 96, 1, 0x2a0000), LOAD(197, 1, 0x2c0000),
    LOAD( 68, 1, 0x2d0000), LOAD(136, 1, 0x2e0000),
    LOAD( 22, 0, 0x25b000), END_LIST
};

LoadListEntry g_brqAlternate02Loads[8] = {
    LOAD( 35, 1, BAROQUE_STAGE_BASE), LOAD(106, 1, 0x280000),
    LOAD( 96, 1, 0x2a0000), LOAD(197, 1, 0x2c0000),
    LOAD( 68, 1, 0x2d0000), LOAD(136, 1, 0x2e0000),
    LOAD( 23, 0, 0x25b000), END_LIST
};

LoadListEntry g_brqFloor12Loads[8] = {
    LOAD( 36, 1, BAROQUE_STAGE_BASE), LOAD( 76, 1, 0x280000),
    LOAD(218, 1, 0x2a0000), LOAD(189, 1, 0x2c0000),
    LOAD(  5, 1, 0x2e0000), LOAD(101, 1, 0x2f0000),
    LOAD( 25, 0, 0x25b000), END_LIST
};

LoadListEntry g_brqAlternate03Loads[8] = {
    LOAD( 38, 1, BAROQUE_STAGE_BASE), LOAD( 76, 1, 0x280000),
    LOAD(218, 1, 0x2a0000), LOAD(189, 1, 0x2c0000),
    LOAD(  5, 1, 0x2e0000), LOAD(101, 1, 0x2f0000),
    LOAD( 26, 0, 0x25b000), END_LIST
};

LoadListEntry g_brqFloor13Loads[8] = {
    LOAD( 39, 1, BAROQUE_STAGE_BASE), LOAD(197, 1, 0x280000),
    LOAD(189, 1, 0x290000), LOAD(106, 1, 0x2b0000),
    LOAD(136, 1, 0x2d0000), LOAD(107, 1, 0x2e0000),
    LOAD( 25, 0, 0x25b000), END_LIST
};

LoadListEntry g_brqAlternate04Loads[8] = {
    LOAD( 41, 1, BAROQUE_STAGE_BASE), LOAD(197, 1, 0x280000),
    LOAD(189, 1, 0x290000), LOAD(106, 1, 0x2b0000),
    LOAD(136, 1, 0x2d0000), LOAD(107, 1, 0x2e0000),
    LOAD( 26, 0, 0x25b000), END_LIST
};

LoadListEntry g_brqFloor14Loads[9] = {
    LOAD( 43, 1, BAROQUE_STAGE_BASE), LOAD(211, 0, 0x250000),
    LOAD(120, 1, 0x280000), LOAD(189, 1, 0x2a0000),
    LOAD(121, 1, 0x2c0000), LOAD(138, 1, 0x2e0000),
    LOAD(113, 1, 0x2f0000), LOAD( 28, 0, 0x25b000),
    END_LIST
};

LoadListEntry g_brqFloor15Loads[8] = {
    LOAD( 44, 1, BAROQUE_STAGE_BASE), LOAD( 76, 1, 0x280000),
    LOAD(120, 1, 0x2a0000), LOAD(218, 1, 0x2c0000),
    LOAD(126, 1, 0x2e0000), LOAD(136, 1, 0x2f0000),
    LOAD( 31, 0, 0x25b000), END_LIST
};

LoadListEntry g_brqFloor16Loads[8] = {
    LOAD( 45, 1, BAROQUE_STAGE_BASE), LOAD( 89, 1, 0x280000),
    LOAD(121, 1, 0x2a0000), LOAD(120, 1, 0x2c0000),
    LOAD(  5, 1, 0x2e0000), LOAD( 68, 1, 0x2f0000),
    LOAD( 34, 0, 0x25b000), END_LIST
};

LoadListEntry g_brqFloor17Loads[7] = {
    LOAD( 46, 1, BAROQUE_STAGE_BASE), LOAD( 89, 1, 0x280000),
    LOAD( 76, 1, 0x2a0000), LOAD(190, 1, 0x2c0000),
    LOAD(107, 1, 0x2e0000), LOAD( 28, 0, 0x25b000),
    END_LIST
};

LoadListEntry g_brqFloor18Loads[6] = {
    LOAD( 47, 1, BAROQUE_STAGE_BASE), LOAD( 76, 1, 0x280000),
    LOAD(190, 1, 0x2a0000), LOAD(121, 1, 0x2c0000),
    LOAD( 31, 0, 0x25b000), END_LIST
};

LoadListEntry g_brqFloor19Loads[7] = {
    LOAD( 48, 1, BAROQUE_STAGE_BASE), LOAD(130, 1, 0x280000),
    LOAD( 98, 1, 0x2a0000), LOAD(190, 1, 0x2c0000),
    LOAD( 68, 1, 0x2e0000), LOAD( 34, 0, 0x25b000),
    END_LIST
};

LoadListEntry g_brqFloor20Loads[6] = {
    LOAD( 49, 1, BAROQUE_STAGE_BASE), LOAD( 98, 1, 0x280000),
    LOAD(192, 1, 0x2a0000), LOAD(190, 1, 0x2c0000),
    LOAD( 37, 0, 0x25b000), END_LIST
};

LoadListEntry g_brqFloor21Loads[7] = {
    LOAD( 50, 1, BAROQUE_STAGE_BASE), LOAD(130, 1, 0x280000),
    LOAD(192, 1, 0x2a0000), LOAD(190, 1, 0x2c0000),
    LOAD(105, 1, 0x2e0000), LOAD( 37, 0, 0x25b000),
    END_LIST
};

LoadListEntry g_brqAlternate05Loads[7] = {
    LOAD( 51, 1, BAROQUE_STAGE_BASE), LOAD(121, 1, 0x280000),
    LOAD( 72, 1, 0x2a0000), LOAD(218, 1, 0x2c0000),
    LOAD(105, 1, 0x2e0000), LOAD( 37, 0, 0x25b000),
    END_LIST
};

LoadListEntry g_brqAlternate06Loads[7] = {
    LOAD( 52, 1, BAROQUE_STAGE_BASE), LOAD( 76, 1, 0x280000),
    LOAD( 89, 1, 0x2a0000), LOAD(190, 1, 0x2c0000),
    LOAD(105, 1, 0x2e0000), LOAD( 37, 0, 0x25b000),
    END_LIST
};

LoadListEntry g_brqFloor22Loads[4] = {
    LOAD( 53, 1, BAROQUE_STAGE_BASE), LOAD( 57, 1, 0x280000),
    LOAD( 40, 0, 0x25b000), END_LIST
};

LoadListEntry g_brqAlternate07Loads[4] = {
    LOAD( 54, 1, BAROQUE_STAGE_BASE), LOAD( 57, 1, 0x280000),
    LOAD( 42, 0, 0x25b000), END_LIST
};

LoadListEntry g_brqAlternate08Loads[7] = {
    LOAD(207, 1, BAROQUE_STAGE_BASE), LOAD( 77, 1, 0x280000),
    LOAD( 97, 1, 0x2a0000), LOAD(123, 1, 0x2c0000),
    LOAD( 94, 1, 0x2e0000), LOAD( 29, 0, 0x25b000),
    END_LIST
};

LoadListEntry g_brqAlternate09Loads[9] = {
    LOAD(116, 1, BAROQUE_STAGE_BASE), LOAD(114, 1, 0x280000),
    LOAD( 62, 1, 0x290000), LOAD( 62, 1, 0x2a0000),
    LOAD( 62, 1, 0x2b0000), LOAD( 62, 1, 0x2c0000),
    LOAD( 62, 1, 0x2d0000), LOAD(117, 0, 0x25b000),
    END_LIST
};

/* Surface, depth + 1, eight surface variants, then route overrides. */
LoadListEntry *g_brq_floor_data_table[41] = {
    g_brqSurface0Loads, g_brqFloor00Loads, g_brqFloor01Loads,
    g_brqFloor02Loads, g_brqFloor03Loads, g_brqFloor04Loads,
    g_brqFloor05Loads, g_brqFloor06Loads, g_brqFloor07Loads,
    g_brqFloor08Loads, g_brqFloor09Loads, g_brqFloor10Loads,
    g_brqFloor11Loads, g_brqFloor12Loads, g_brqFloor13Loads,
    g_brqFloor14Loads, g_brqFloor15Loads, g_brqFloor16Loads,
    g_brqFloor17Loads, g_brqFloor18Loads, g_brqFloor19Loads,
    g_brqFloor20Loads, g_brqFloor21Loads, g_brqFloor22Loads,
    g_brqSurface1Loads, g_brqSurface2Loads, g_brqSurface3Loads,
    g_brqSurface4Loads, g_brqSurface5Loads, g_brqSurface6Loads,
    g_brqSurface7Loads, g_brqSurface8Loads, g_brqAlternate00Loads,
    g_brqAlternate01Loads, g_brqAlternate02Loads, g_brqAlternate03Loads,
    g_brqAlternate04Loads, g_brqAlternate05Loads, g_brqAlternate06Loads,
    g_brqAlternate07Loads, g_brqAlternate08Loads
};
LoadListEntry *g_brq_stage_data_table[1] = { g_brqAlternate09Loads };
