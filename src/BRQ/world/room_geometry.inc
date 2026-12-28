/* Grid contact transforms and room/exit search offsets. */
#include "baroque/render.h"
#include "baroque/brq_dungeon.h"

Uint32 g_brq_queued_hit_filter = 0;

Mat3x4Fx g_brq_contact_rotations[4] = {
    { { { { FIXED_ONE, 0, 0 }, { 0, FIXED_ONE, 0 }, { 0, 0, FIXED_ONE } } }, { 0, 0, 0 } },
    { { { { 0, 0, FIXED_ONE }, { 0, FIXED_ONE, 0 }, { -FIXED_ONE, 0, 0 } } }, { 0, 0, 0 } },
    { { { { -FIXED_ONE, 0, 0 }, { 0, FIXED_ONE, 0 }, { 0, 0, -FIXED_ONE } } }, { 0, 0, 0 } },
    { { { { 0, 0, -FIXED_ONE }, { 0, FIXED_ONE, 0 }, { FIXED_ONE, 0, 0 } } }, { 0, 0, 0 } }
};
BrqSectorStep g_brq_exit_offsets[4] = { { 0, -1 }, { 1, 0 }, { 0, 1 }, { -1, 0 } };
BrqExitSearch g_brq_route_offsets[12] = {
    { 0, -1, 0x1200 }, { -1, -1, 0x0100 }, { 1, -1, 0x0300 },
    { 0, -2, 0x1200 }, { -1, -2, 0x0100 }, { 1, -2, 0x0300 },
    { 0, 1, 0x1000 }, { -1, 1, 0x0100 }, { 1, 1, 0x0300 },
    { 0, 2, 0x1000 }, { -1, 2, 0x0100 }, { 1, 2, 0x0300 }
};
Vec3Fx g_brq_tile_angles = { 0, 0, 0 };
