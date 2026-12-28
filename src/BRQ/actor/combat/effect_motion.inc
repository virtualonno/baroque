/* Effect-motion tables: Q16 world values, effect-frame indices, callbacks,
 * and BrqPolygon/BrqMaterial/BrqMesh records used by the combat effects. */
#include "baroque/brq_object.h"

#include "baroque/brq_render.h"

/* Effect callbacks are declared by baroque/brq_actors.h. */
Uint16 g_brqEffectHeights[BRQ_EFFECT_HEIGHT_COUNT] = {
    57, 74, 42, 66, 68, 59, 79, 47, 49,
    69, 38, 45, 57, 55, 51, 54, 47, 63,
    43, 50, 55, 45, 51, 34, 58, 77, 48,
    57, 69, 69, 37, 38, 37, 44, 32, 0
};
BrqRecordFn g_brq_lift_callbacks[1] = { brq_update_lift_columns };
BrqRecordFn g_brq_hit_effect_callbacks[9] = {
    brq_emit_hit_ring, brq_update_lift_columns, brq_emit_hit_spokes,
    brq_update_hit_flare, brq_update_ring_emitter, brq_emit_effect_fan,
    brq_update_drifting_fan, brq_emit_hit_triplet, NULL
};
Uint16 g_brq_effect_record_index = 0;

/* Ring emitters, trails and drifting fans. */
Vec3Fx g_brq_ring_offsets[BRQ_RING_OFFSET_COUNT] = {
    { 0x20000, 0x70000, -0x40000 },
    { -0x70000, -0x30000, -0x40000 },
    { 0xc0000, -0x80000, -0x40000 },
    { -0x20000, -0x50000, -0x40000 },
    { -0xd0000, 0x90000, -0x40000 },
    { 0xa0000, 0xc0000, -0x40000 },
    { -0x30000, 0x20000, -0x40000 },
    { 0x50000, -0xb0000, -0x40000 },
    { -0x80000, 0xe0000, -0x40000 },
    { 0x90000, -0x10000, -0x40000 },
    { -0xe0000, -0xa0000, -0x40000 },
    { 0x60000, 0x30000, -0x40000 }
};
Uint16 g_brq_particle_frames[BRQ_PARTICLE_FRAME_COUNT] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 0 };
Fixed32 g_brq_ring_steps[4] = { 0x10000, 0x20000, 0x60000, 0xe0000 };
Fixed32 g_brq_trail_growth[27] = {
    0x80000, 0x70000, 0x60000, 0x90000,
    0x60000, 0x60000, 0x70000, 0x60000,
    0x90000, 0x60000, 0x70000, 0x90000,
    0x50000, 0x60000, 0x90000, 0x60000,
    0xe0000, 0x70000, 0x60000, 0x20000,
    0x60000, 0x60000, 0x60000, 0x20000,
    0x50000, 0x20000, 0x20000
};
Fixed32 g_brq_fan_heights[8] = {
    -0xd0000, -0x30000, 0x50000, -0xa0000,
    -0x40000, -0xc0000, 0x90000, -0x50000
};
Fixed32 g_brq_fan_stretch_steps[4] = { 0x0147a, 0x00a3d, 0x02666, 0x01c28 };
Fixed32 g_brq_fan_displacements[8] = {
    0x09999, 0x0cccc, 0x10000, 0x11999,
    0x0e666, 0x06666, 0x13333, 0x10000
};

/* Projectile, flutter and burst frames. */
Uint16 g_brq_impact_frames[BRQ_IMPACT_FRAME_COUNT] = { 2, 1, 0, 1 };
BrqBounds g_brq_impact_bounds = { 0x40000, -0x80000, 0 };
BrqShape g_brq_impact_shape = { 0x80000, &g_brq_impact_bounds, { 0 } };
Fixed32 g_brq_flutter_velocities[12] = {
    -0x30000, -0x280000, 0x40000, -0x2b0000,
    -0x50000, -0x260000, 0x20000, -0x2f0000,
    -0x60000, -0x230000, 0x80000, -0x320000
};
Uint16 g_brq_hit_burst_counts[18] = {
    2, 6, 0,
    4, 4, 0,
    6, 2, 0,
    5, 0, 2,
    3, 0, 4,
    1, 0, 6
};
Fixed32 g_brq_charge_roll_steps[6] = {
    0x2a0000, 0xab0000, 0x5a0000,
    0, 0x7e0000, 0xde0000
};
Fixed32 g_brq_charge_scales[6] = {
    0x18000, 0x19000, 0x1b000,
    0x18000, 0x18000, 0x1c000
};
Fixed32 g_brq_charge_angles[3] = { -0x200000, -0x180000, -0x100000 };
Uint16 g_brq_burst_pair_offsets[4] = { 0, 1, 2, 0 };
Fixed32 g_brq_lift_column_angles[4] = { 0x180000, 0x80000, -0x80000, -0x180000 };
Uint16 g_brq_lift_column_frames[4] = { 0, 1, 2, 1 };

Vec3Fx g_brqFanPoints[4] = {
    { -0x38000, -0x38000, 0 },
    { 0x38000, -0x38000, 0 },
    { 0x38000, 0x38000, 0 },
    { -0x38000, 0x38000, 0 }
};
BrqMeshData g_brq_rising_mote_mesh[1] = { { 0, g_brqFanPoints, 4, g_brqBillboardFaces, 1, g_brqBillboardMaterials, NULL } };

Fixed32 g_brq_bounce_heights[5] = {
    -0x30000, -0x3e665, -0x4f332, -0x58ccc,
    -0x67332
};
Uint16 g_brq_ring_textures[4] = { 0, 1, 2, 1 };
Uint16 g_brq_wave_rates[8] = { 0x00d0, 0x0120, 0x0150, 0x0160, 0x0190, 0x01c0, 0x0200, 0x0250 };
Vec3Fx g_brq_wave_points[13] = {
    { 0x26f745, -0x120553, 0x2ec161 },
    { 0x22b4c2, -0x111c7e, 0x396e14 },
    { 0x1db3dd, -0xf8275, 0x42b0be },
    { 0x181412, -0xd414e, 0x4a4f06 },
    { 0x11f8e2, -0xa6745, 0x5018e2 },
    { 0xb88c7, -0x70652, 0x53e9db },
    { 0x4ec50, -0x333bc, 0x55a9e1 },
    { -0x1b2d0, 0x0f858, 0x554de6 },
    { -0x82ada, 0x563af, 0x52d837 },
    { -0xe5312, 0x9f25a, 0x4e5851 },
    { -0x14049b, 0xe87b4, 0x47ea8c },
    { -0x191b98, 0x1306c8, 0x3fb779 },
    { -0x1d77ef, 0x175340, 0x35f2bd }
};
GouraudQuad g_brq_unarmed_shade[1] = { { { 0x8c63, 0x8c63, 0x8c63, 0x8c63 } } };
GouraudQuad *g_brq_unarmed_shades[1] = { &g_brq_unarmed_shade[0] };
BrqBounds g_brq_unarmed_bounds = { 0x40000, -0x80000, 0 };
BrqShape g_brq_unarmed_shape = { 0x80000, &g_brq_unarmed_bounds, { 0 } };
GouraudQuad g_brq_spark_shade[1] = { { { 0xd400, 0xd400, 0xd400, 0xd400 } } };
GouraudQuad *g_brq_spark_shades[1] = { &g_brq_spark_shade[0] };
GouraudQuad g_brq_lift_spoke_shade[1] = { { { 0xbb9c, 0xd4aa, 0xd4aa, 0xbb9c } } };
GouraudQuad *g_brq_lift_spoke_shades[1] = { &g_brq_lift_spoke_shade[0] };

Vec3Fx g_brqLiftSpokePoints[4] = {
    { -0x08000, 0, 0 },
    { 0, -0xc8000, 0 },
    { 0, -0xc8000, 0 },
    { 0x08000, 0, 0 }
};
BrqMaterial g_brqLiftSpokeMaterials[1] = { { 0x0344, 0x042c, 0xc210, 0 } };
BrqMeshData g_brq_lift_spoke_mesh[1] = { { 0, g_brqLiftSpokePoints, 4, g_brqBillboardFaces, 1, g_brqLiftSpokeMaterials, NULL } };

Vec3Fx g_brqOrbitSpokePoints[4] = {
    { -0x03333, -0x28000, 0 },
    { 0x03333, -0x28000, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 }
};
BrqMaterial g_brqOrbitSpokeMaterials[2] = { { 0x0304, 0x0428, 0xffff, 0 }, { 0x0304, 0x0428, 0x83ff, 0 } };
BrqMeshData g_brq_status_mesh_a[1] = { { 0, g_brqOrbitSpokePoints, 4, g_brqBillboardFaces, 1, g_brqOrbitSpokeMaterials, NULL } };

BrqMeshData g_brq_status_mesh_b[1] = { { 0, g_brqOrbitSpokePoints, 4, g_brqBillboardFaces, 1, &g_brqOrbitSpokeMaterials[1], NULL } };

Fixed32 g_brq_particle_heights[8] = {
    -0x10000, 0x10000, 0, -0x18000,
    0x18000, 0x20000, -0x20000, -0x08000
};

BrqPolygon g_brqDriftingMeshFaces[1] = { { { 0, 0, BRQ_FACE_NORMAL_NEGATIVE_Z }, { 0, 1, 2, 3 } } };
Vec3Fx g_brqDriftingMeshPoints[4] = {
    { -0x30000, -0xa0000, 0 },
    { 0x30000, -0xa0000, 0 },
    { 0x33333, 0, 0 },
    { -0x30000, 0, 0 }
};
BrqMaterial g_brqDriftingMeshMaterials[1] = { { 0x1040, 0x048c, 12, 31 } };
BrqMeshData g_brq_drifting_mesh[1] = { { 0, g_brqDriftingMeshPoints, 4, g_brqDriftingMeshFaces, 1, g_brqDriftingMeshMaterials, NULL } };

GouraudQuad g_brq_drifting_shade[1] = { { { 0xfe80, 0xfe80, 0xfe80, 0xfe80 } } };
GouraudQuad *g_brq_drifting_shades[6] = {
    &g_brq_drifting_shade[0], &g_brq_drifting_shade[0], &g_brq_drifting_shade[0],
    &g_brq_drifting_shade[0], &g_brq_drifting_shade[0], &g_brq_drifting_shade[0]
};
