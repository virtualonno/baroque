/* Effect-model catalog: Q16 meshes with indexed quads, VDP1 materials and
 * optional Gouraud shades; named groups retain the runtime asset boundaries. */
#include "baroque/brq_render.h"

BrqPolygon g_brqBillboardFaces[1] = { { { 0, 0, BRQ_FACE_NORMAL_NEGATIVE_Z }, { 0, 1, 2, 3 } } };
BrqMaterial g_brqBillboardMaterials[2] = { { 0x1100, 0x0488, 12, 15 }, { 0x1140, 0x0488, 12, 15 } };

Vec3Fx g_brqWaveStripPoints[10] = {
    { 0x2cdb02, -0x11b0f9, 0x163e63 },
    { 0x2a6083, -0x12373e, 0x22edfa },
    { 0x22f0f2, -0xd6460, 0x21ad14 },
    { 0x24ec22, -0xcac43, 0x15b13a },
    { 0x2e571d, -0x1075dc, 0x90295 },
    { 0x261aee, -0xb5ef3, 0x92ca5 },
    { 0x2ecb78, -0xe8da5, -0x47205 },
    { 0x261fd8, -0x95096, -0x388ba },
    { 0x26f745, -0x120553, 0x2ec161 },
    { 0x2035dc, -0xd82b6, 0x2cd4a8 }
};
BrqPolygon g_brqWaveStripFaces[4] = {
    { { -0x085d6, -0x0d765, -0x0230b }, { 1, 0, 3, 2 } },
    { { -0x085d6, -0x0d765, -0x0230b }, { 0, 4, 5, 3 } },
    { { -0x085d6, -0x0d765, -0x0230b }, { 4, 6, 7, 5 } },
    { { -0x085d6, -0x0d765, -0x0230b }, { 8, 1, 2, 9 } }
};
BrqMaterial g_brqWaveStripMaterials[4] = {
    { 0x0140, 0x0488, 0, 2 }, { 0x0740, 0x0488, 0, 1 },
    { 0x0740, 0x0488, 0, 0 }, { 0x0740, 0x0488, 0, 3 }
};
BrqMeshData g_brqWaveStripMeshes[1] = { { 0, g_brqWaveStripPoints, 10, g_brqWaveStripFaces, 4, g_brqWaveStripMaterials, NULL } };

Vec3Fx g_brqWaveStripPoints2[10] = {
    { 0x181412, -0xd414e, 0x4a4f06 },
    { 0x11f8e2, -0xa6745, 0x5018e2 },
    { 0xf602d, -0x82418, 0x4c1b64 },
    { 0x14466c, -0xa4eb1, 0x46b6e9 },
    { 0x1db3dd, -0xf8275, 0x42b0be },
    { 0x18c930, -0xbf2f1, 0x3f94a8 },
    { 0x22b4c2, -0x111c7e, 0x396e14 },
    { 0x1ccc1b, -0xd068d, 0x36e1a3 },
    { 0x26f745, -0x120553, 0x2ec161 },
    { 0x2035dc, -0xd82b6, 0x2cd4a8 }
};
BrqPolygon g_brqWaveStripFaces2[4] = {
    { { -0x085d6, -0x0d765, -0x0230b }, { 1, 0, 3, 2 } },
    { { -0x085d6, -0x0d765, -0x0230b }, { 0, 4, 5, 3 } },
    { { -0x085d6, -0x0d765, -0x0230b }, { 4, 6, 7, 5 } },
    { { -0x085d6, -0x0d765, -0x0230b }, { 6, 8, 9, 7 } }
};
BrqMaterial g_brqWaveStripMaterials2[4] = {
    { 0x0140, 0x0488, 0, 3 }, { 0x0740, 0x0488, 0, 2 },
    { 0x0740, 0x0488, 0, 1 }, { 0x0740, 0x0488, 0, 0 }
};
BrqMeshData g_brqWaveStripMeshes2[1] = { { 0, g_brqWaveStripPoints2, 10, g_brqWaveStripFaces2, 4, g_brqWaveStripMaterials2, NULL } };

Vec3Fx g_brqWaveStripPoints3[10] = {
    { -0x1b2d0, 0x0f858, 0x554de6 },
    { -0x82ada, 0x563af, 0x52d837 },
    { -0x59cf4, 0x48a30, 0x4e5020 },
    { -0x06aa6, 0x0ea85, 0x50be07 },
    { 0x4ec50, -0x333bc, 0x55a9e1 },
    { 0x4e6a7, -0x2759b, 0x512ef3 },
    { 0xb88c7, -0x70652, 0x53e9db },
    { 0xa3566, -0x580de, 0x4fa020 },
    { 0x11f8e2, -0xa6745, 0x5018e2 },
    { 0xf602d, -0x82418, 0x4c1b64 }
};
BrqPolygon g_brqWaveStripFaces3[4] = {
    { { -0x085d6, -0x0d765, -0x0230b }, { 1, 0, 3, 2 } },
    { { -0x085d6, -0x0d765, -0x0230b }, { 0, 4, 5, 3 } },
    { { -0x085d6, -0x0d765, -0x0230b }, { 4, 6, 7, 5 } },
    { { -0x085d6, -0x0d765, -0x0230b }, { 6, 8, 9, 7 } }
};
BrqMaterial g_brqWaveStripMaterials3[4] = {
    { 0x0140, 0x0488, 0, 3 }, { 0x0740, 0x0488, 0, 2 },
    { 0x0740, 0x0488, 0, 1 }, { 0x0740, 0x0488, 0, 0 }
};
BrqMeshData g_brqWaveStripMeshes3[1] = { { 0, g_brqWaveStripPoints3, 10, g_brqWaveStripFaces3, 4, g_brqWaveStripMaterials3, NULL } };

Vec3Fx g_brqWaveStripPoints4[10] = {
    { -0x82ada, 0x563af, 0x52d837 },
    { -0xe5312, 0x9f25a, 0x4e5851 },
    { -0xa8f7c, 0x85295, 0x49f495 },
    { -0x59cf4, 0x48a30, 0x4e5020 },
    { -0x14049b, 0xe87b4, 0x47ea8c },
    { -0xf231f, 0xc2bda, 0x43c6dc },
    { -0x191b98, 0x1306c8, 0x3fb779 },
    { -0x133af4, 0xffdbf, 0x3bede6 },
    { -0x1d77ef, 0x175340, 0x35f2bd },
    { -0x16bd2f, 0x13b02d, 0x329b29 }
};
BrqPolygon g_brqWaveStripFaces4[4] = {
    { { -0x085d6, -0x0d765, -0x0230b }, { 1, 0, 3, 2 } },
    { { -0x085d6, -0x0d765, -0x0230b }, { 4, 1, 2, 5 } },
    { { -0x085d6, -0x0d765, -0x0230b }, { 6, 4, 5, 7 } },
    { { -0x085d6, -0x0d765, -0x0230b }, { 8, 6, 7, 9 } }
};
BrqMaterial g_brqWaveStripMaterials4[4] = {
    { 0x0140, 0x0488, 0, 0 }, { 0x0740, 0x0488, 0, 1 },
    { 0x0740, 0x0488, 0, 2 }, { 0x0740, 0x0488, 0, 3 }
};
BrqMeshData g_brqWaveStripMeshes4[1] = { { 0, g_brqWaveStripPoints4, 10, g_brqWaveStripFaces4, 4, g_brqWaveStripMaterials4, NULL } };

Vec3Fx g_brqWaveStripPoints5[10] = {
    { -0x1d77ef, 0x175340, 0x35f2bd },
    { -0x20fe2e, 0x1b520c, 0x2ad9ee },
    { -0x1993bc, 0x172bd3, 0x280972 },
    { -0x16bd2f, 0x13b02d, 0x329b29 },
    { -0x239810, 0x1ee9f5, 0x1eb305 },
    { -0x1bacb2, 0x1a5ac7, 0x1c7b57 },
    { -0x253538, 0x22045a, 0x11ca99 },
    { -0x1cfad4, 0x1d28ef, 0x1039ad },
    { -0x25cb78, 0x248da5, 0x47205 },
    { -0x1d1fd8, 0x1f5096, 0x388ba }
};
BrqPolygon g_brqWaveStripFaces5[4] = {
    { { -0x085d6, -0x0d765, -0x0230b }, { 1, 0, 3, 2 } },
    { { -0x085d6, -0x0d765, -0x0230b }, { 4, 1, 2, 5 } },
    { { -0x085d6, -0x0d765, -0x0230b }, { 6, 4, 5, 7 } },
    { { -0x085d6, -0x0d765, -0x0230b }, { 8, 6, 7, 9 } }
};
BrqMaterial g_brqWaveStripMaterials5[4] = {
    { 0x0140, 0x0488, 0, 0 }, { 0x0740, 0x0488, 0, 1 },
    { 0x0740, 0x0488, 0, 2 }, { 0x0740, 0x0488, 0, 3 }
};
BrqMeshData g_brqWaveStripMeshes5[1] = { { 0, g_brqWaveStripPoints5, 10, g_brqWaveStripFaces5, 4, g_brqWaveStripMaterials5, NULL } };

BrqMeshData *g_brqWaveStripFrames[5] = {
    g_brqWaveStripMeshes, g_brqWaveStripMeshes2, g_brqWaveStripMeshes3,
    g_brqWaveStripMeshes4, g_brqWaveStripMeshes5
};

Vec3Fx g_brqWaveAttackPoints[34] = {
    { -0x1b2d0, 0x0f858, 0x554de6 },
    { -0x82ada, 0x563af, 0x52d837 },
    { -0x59cf4, 0x48a30, 0x4e5020 },
    { -0x06aa6, 0x0ea85, 0x50be07 },
    { -0xe5312, 0x9f25a, 0x4e5851 },
    { -0xa8f7c, 0x85295, 0x49f495 },
    { -0x14049b, 0xe87b4, 0x47ea8c },
    { -0xf231f, 0xc2bda, 0x43c6dc },
    { -0x191b98, 0x1306c8, 0x3fb779 },
    { -0x133af4, 0xffdbf, 0x3bede6 },
    { -0x1d77ef, 0x175340, 0x35f2bd },
    { -0x16bd2f, 0x13b02d, 0x329b29 },
    { -0x20fe2e, 0x1b520c, 0x2ad9ee },
    { -0x1993bc, 0x172bd3, 0x280972 },
    { -0x239810, 0x1ee9f5, 0x1eb305 },
    { -0x1bacb2, 0x1a5ac7, 0x1c7b57 },
    { -0x253538, 0x22045a, 0x11ca99 },
    { -0x1cfad4, 0x1d28ef, 0x1039ad },
    { -0x25cb78, 0x248da5, 0x47205 },
    { -0x1d1fd8, 0x1f5096, 0x388ba },
    { 0x4ec50, -0x333bc, 0x55a9e1 },
    { 0x4e6a7, -0x2759b, 0x512ef3 },
    { 0xb88c7, -0x70652, 0x53e9db },
    { 0xa3566, -0x580de, 0x4fa020 },
    { 0x11f8e2, -0xa6745, 0x5018e2 },
    { 0xf602d, -0x82418, 0x4c1b64 },
    { 0x181412, -0xd414e, 0x4a4f06 },
    { 0x14466c, -0xa4eb1, 0x46b6e9 },
    { 0x1db3dd, -0xf8275, 0x42b0be },
    { 0x18c930, -0xbf2f1, 0x3f94a8 },
    { 0x22b4c2, -0x111c7e, 0x396e14 },
    { 0x1ccc1b, -0xd068d, 0x36e1a3 },
    { 0x26f745, -0x120553, 0x2ec161 },
    { 0x2035dc, -0xd82b6, 0x2cd4a8 }
};
BrqPolygon g_brqWaveAttackFaces[13] = {
    { { 0x085d6, 0x0d765, 0x0230b }, { 0, 1, 2, 3 } },
    { { 0x085d6, 0x0d765, 0x0230b }, { 1, 4, 5, 2 } },
    { { 0x085d6, 0x0d765, 0x0230b }, { 4, 6, 7, 5 } },
    { { 0x085d6, 0x0d765, 0x0230b }, { 6, 8, 9, 7 } },
    { { 0x085d6, 0x0d765, 0x0230b }, { 8, 10, 11, 9 } },
    { { 0x085d6, 0x0d765, 0x0230b }, { 10, 12, 13, 11 } },
    { { 0x085d6, 0x0d765, 0x0230b }, { 20, 0, 3, 21 } },
    { { 0x085d6, 0x0d765, 0x0230b }, { 22, 20, 21, 23 } },
    { { 0x085d6, 0x0d765, 0x0230b }, { 24, 22, 23, 25 } },
    { { 0x085d6, 0x0d765, 0x0230b }, { 26, 24, 25, 27 } },
    { { 0x085d6, 0x0d765, 0x0230b }, { 28, 26, 27, 29 } },
    { { 0x085d6, 0x0d765, 0x0230b }, { 30, 28, 29, 31 } },
    { { 0x085d6, 0x0d765, 0x0230b }, { 32, 30, 31, 33 } }
};
BrqMaterial g_brqWaveAttackMaterials[1] = { { 0x0150, 0x0488, 0, 0 } };
BrqMeshData g_brqWaveAttackMeshes[13] = {
    { 0, g_brqWaveAttackPoints, 34, &g_brqWaveAttackFaces[12], 1, g_brqWaveAttackMaterials, NULL },
    { 0, g_brqWaveAttackPoints, 34, &g_brqWaveAttackFaces[11], 1, g_brqWaveAttackMaterials, NULL },
    { 0, g_brqWaveAttackPoints, 34, &g_brqWaveAttackFaces[10], 1, g_brqWaveAttackMaterials, NULL },
    { 0, g_brqWaveAttackPoints, 34, &g_brqWaveAttackFaces[9], 1, g_brqWaveAttackMaterials, NULL },
    { 0, g_brqWaveAttackPoints, 34, &g_brqWaveAttackFaces[8], 1, g_brqWaveAttackMaterials, NULL },
    { 0, g_brqWaveAttackPoints, 34, &g_brqWaveAttackFaces[7], 1, g_brqWaveAttackMaterials, NULL },
    { 0, g_brqWaveAttackPoints, 34, &g_brqWaveAttackFaces[6], 1, g_brqWaveAttackMaterials, NULL },
    { 0, g_brqWaveAttackPoints, 34, g_brqWaveAttackFaces, 1, g_brqWaveAttackMaterials, NULL },
    { 0, g_brqWaveAttackPoints, 34, &g_brqWaveAttackFaces[1], 1, g_brqWaveAttackMaterials, NULL },
    { 0, g_brqWaveAttackPoints, 34, &g_brqWaveAttackFaces[2], 1, g_brqWaveAttackMaterials, NULL },
    { 0, g_brqWaveAttackPoints, 34, &g_brqWaveAttackFaces[3], 1, g_brqWaveAttackMaterials, NULL },
    { 0, g_brqWaveAttackPoints, 34, &g_brqWaveAttackFaces[4], 1, g_brqWaveAttackMaterials, NULL },
    { 0, g_brqWaveAttackPoints, 34, &g_brqWaveAttackFaces[5], 1, g_brqWaveAttackMaterials, NULL }
};

Vec3Fx g_brqImpactPoints[4] = {
    { -0x03333, -0x03333, 0 },
    { 0x03333, -0x03333, 0 },
    { 0x03333, 0x03333, 0 },
    { -0x03333, 0x03333, 0 }
};
BrqMaterial g_brqImpactMaterials[1] = { { 0x0344, 0x0428, 0xffff, 0 } };
Vec3Fx g_brqImpactPoints2[4] = {
    { -0x80000, -0x80000, 0 },
    { 0x80000, -0x80000, 0 },
    { 0x80000, 0x80000, 0 },
    { -0x80000, 0x80000, 0 }
};
BrqMeshData g_brqImpactMesh2[1] = { { 0, g_brqImpactPoints2, 4, g_brqBillboardFaces, 1, g_brqBillboardMaterials, NULL } };

Vec3Fx g_brqImpactPoints3[4] = {
    { -0x30000, -0x40000, 0 },
    { 0x30000, -0x40000, 0 },
    { 0x30000, 0x40000, 0 },
    { -0x30000, 0x40000, 0 }
};
BrqMeshData g_brqImpactMesh3[1] = { { 0, g_brqImpactPoints3, 4, g_brqBillboardFaces, 1, g_brqBillboardMaterials, NULL } };

GouraudQuad g_brq_status_marker_shade[1] = { { { 0x8280, 0x8280, 0x8280, 0x8280 } } };
GouraudQuad *g_brq_status_marker_shades[1] = { &g_brq_status_marker_shade[0] };
Vec3Fx g_brqImpactPoints4[4] = {
    { -0x20000, -0x20000, 0 },
    { 0x20000, -0x20000, 0 },
    { 0x20000, 0x20000, 0 },
    { -0x20000, 0x20000, 0 }
};
BrqMeshData g_brqImpactMesh4[1] = { { 0, g_brqImpactPoints4, 4, g_brqBillboardFaces, 1, &g_brqBillboardMaterials[1], NULL } };

BrqMaterial g_brqImpactMaterials2[1] = { { 0x1144, 0x0428, 0x9408, 0 } };
BrqMeshData g_brqImpactMesh[1] = { { 0, g_brqImpactPoints, 4, g_brqBillboardFaces, 1, g_brqImpactMaterials2, NULL } };

Vec3Fx g_brqStatusOrbitPoints[4] = {
    { -0x20000, -0x20000, 0 },
    { 0x20000, -0x20000, 0 },
    { 0x20000, 0x20000, 0 },
    { -0x20000, 0x20000, 0 }
};
BrqMeshData g_brqStatusOrbitMesh[1] = { { 0, g_brqStatusOrbitPoints, 4, g_brqBillboardFaces, 1, &g_brqBillboardMaterials[1], NULL } };

Vec3Fx g_brqDriftingFanPoints[4] = {
    { -0x20000, -0x50000, 0 },
    { 0x20000, -0x50000, 0 },
    { 0x20000, 0x03333, 0 },
    { -0x20000, 0x03333, 0 }
};
BrqMeshData g_brqDriftingFanMesh[1] = { { 0, g_brqDriftingFanPoints, 4, g_brqBillboardFaces, 1, g_brqBillboardMaterials, NULL } };

Vec3Fx g_brqProjectilePoints[4] = {
    { -0x30000, -0x30000, 0 },
    { 0x30000, -0x30000, 0 },
    { 0x30000, 0x30000, 0 },
    { -0x30000, 0x30000, 0 }
};
BrqMeshData g_brqProjectileMeshes[1] = { { 0, g_brqProjectilePoints, 4, g_brqBillboardFaces, 1, g_brqBillboardMaterials, NULL } };

Vec3Fx g_brqProjectilePoints2[4] = {
    { -0x80000, -0x30000, 0 },
    { 0x80000, -0x30000, 0 },
    { 0x80000, 0x30000, 0 },
    { -0x80000, 0x30000, 0 }
};
BrqMeshData g_brqProjectileMeshes2[1] = { { 0, g_brqProjectilePoints2, 4, g_brqBillboardFaces, 1, g_brqBillboardMaterials, NULL } };

BrqMeshData g_brqProjectileMeshes3[1] = { { 0, g_brqProjectilePoints2, 4, g_brqBillboardFaces, 1, g_brqBillboardMaterials, NULL } };

BrqMeshData *g_brqProjectileFrames[4] = {
    g_brqProjectileMeshes, g_brqProjectileMeshes2, g_brqProjectileMeshes,
    g_brqProjectileMeshes3
};

Vec3Fx g_brqFlutterPoints[4] = {
    { -0x20000, -0x10000, 0 },
    { 0x20000, -0x10000, 0 },
    { 0x20000, 0x10000, 0 },
    { -0x20000, 0x10000, 0 }
};
BrqMeshData g_brqFlutterMesh[1] = { { 0, g_brqFlutterPoints, 4, g_brqBillboardFaces, 1, &g_brqBillboardMaterials[1], NULL } };

Vec3Fx g_brqBouncePoints[3] = {
    { 0, -0x30000, 0 },
    { 0x13333, 0x19999, 0 },
    { -0x13333, 0x19999, 0 }
};
Vec3Fx g_brqBouncePoints2[4] = {
    { -0x16666, -0x30000, 0 },
    { 0x20000, -0x18000, 0 },
    { 0x19999, 0x29999, 0 },
    { -0x20000, 0x33333, 0 }
};
BrqPolygon g_brqBounceFaces[2] = {
    { { 0, 0, -0x10000 }, { 0, 1, 2, 0 } },
    { { 0, 0, -0x10000 }, { 0, 1, 2, 3 } }
};
BrqMaterial g_brqBounceMaterials[1] = { { 0x0344, 0x042b, 0xd290, 0 } };
BrqMeshData g_brqBounceTriangleMesh[1] = { { 0, g_brqBouncePoints, 3, g_brqBounceFaces, 1, g_brqBounceMaterials, NULL } };

BrqMeshData g_brqBounceQuadMesh[1] = { { 0, g_brqBouncePoints2, 4, &g_brqBounceFaces[1], 1, g_brqBounceMaterials, NULL } };

Vec3Fx g_brqHitTripletPoints[18] = {
    { 0, -0x0ae14, -0x40000 },
    { 0x183f1, -0x0a773, -0x3b20c },
    { 0x183f1, 0x0a773, -0x3b20c },
    { 0, 0x0ae14, -0x40000 },
    { 0x2ccd3, -0x09495, -0x2d412 },
    { 0x2ccd3, 0x09495, -0x2d412 },
    { 0x3a89a, -0x07858, -0x187db },
    { 0x3a89a, 0x07858, -0x187db },
    { 0x3f5c2, -0x0570a, 0 },
    { 0x3f5c2, 0x0570a, 0 },
    { -0x3f5c2, -0x0570a, 0 },
    { -0x3f5c2, 0x0570a, 0 },
    { -0x3a89a, -0x07858, -0x187db },
    { -0x3a89a, 0x07858, -0x187db },
    { -0x2ccd3, -0x09495, -0x2d412 },
    { -0x2ccd3, 0x09495, -0x2d412 },
    { -0x183f1, -0x0a773, -0x3b20c },
    { -0x183f1, 0x0a773, -0x3b20c }
};
BrqPolygon g_brqHitTripletFaces[8] = {
    { { 0x0326e, 0, -0x0fafb }, { 0, 1, 2, 3 } },
    { { 0x08f34, 0, -0x0d432 }, { 1, 4, 5, 2 } },
    { { 0x0d581, 0, -0x08d3c }, { 4, 6, 7, 5 } },
    { { 0x0fb2f, 0, -0x03175 }, { 6, 8, 9, 7 } },
    { { -0x0fb2f, 0, -0x03175 }, { 10, 12, 13, 11 } },
    { { -0x0d581, 0, -0x08d3c }, { 12, 14, 15, 13 } },
    { { -0x08f34, 0, -0x0d432 }, { 14, 16, 17, 15 } },
    { { -0x0326e, 0, -0x0fafb }, { 16, 0, 3, 17 } }
};
BrqMeshData g_brqHitTripletMeshes[8] = {
    { 0, g_brqHitTripletPoints, 18, &g_brqHitTripletFaces[4], 1, &g_brqBillboardMaterials[1], NULL },
    { 0, g_brqHitTripletPoints, 18, &g_brqHitTripletFaces[5], 1, &g_brqBillboardMaterials[1], NULL },
    { 0, g_brqHitTripletPoints, 18, &g_brqHitTripletFaces[6], 1, &g_brqBillboardMaterials[1], NULL },
    { 0, g_brqHitTripletPoints, 18, &g_brqHitTripletFaces[7], 1, &g_brqBillboardMaterials[1], NULL },
    { 0, g_brqHitTripletPoints, 18, g_brqHitTripletFaces, 1, &g_brqBillboardMaterials[1], NULL },
    { 0, g_brqHitTripletPoints, 18, &g_brqHitTripletFaces[1], 1, &g_brqBillboardMaterials[1], NULL },
    { 0, g_brqHitTripletPoints, 18, &g_brqHitTripletFaces[2], 1, &g_brqBillboardMaterials[1], NULL },
    { 0, g_brqHitTripletPoints, 18, &g_brqHitTripletFaces[3], 1, &g_brqBillboardMaterials[1], NULL }
};

Vec3Fx g_brqDebrisPoints[4] = {
    { -0x38000, -0x28000, 0 },
    { 0x38000, -0x28000, 0 },
    { 0x38000, 0x28000, 0 },
    { -0x38000, 0x28000, 0 }
};
BrqMeshData g_brqDebrisMesh[1] = { { 0, g_brqDebrisPoints, 4, g_brqBillboardFaces, 1, &g_brqBillboardMaterials[1], NULL } };

BrqMaterial g_brqFlashMaterials[3] = {
    { 0x0344, 0x0428, 0x839f, 0 }, { 0x0344, 0x0428, 0x83ff, 0 },
    { 0x0344, 0x0428, 0xd3ff, 0 }
};
BrqMeshData g_brqFlashMeshes[1] = { { 0, g_brqImpactPoints, 4, g_brqBillboardFaces, 1, g_brqFlashMaterials, NULL } };

BrqMeshData g_brqFlashMeshes2[1] = { { 0, g_brqImpactPoints, 4, g_brqBillboardFaces, 1, &g_brqFlashMaterials[1], NULL } };

BrqMeshData g_brqFlashMeshes3[1] = { { 0, g_brqImpactPoints, 4, g_brqBillboardFaces, 1, &g_brqFlashMaterials[2], NULL } };

BrqMeshData g_brqFlashMeshes4[1] = { { 0, g_brqImpactPoints, 4, g_brqBillboardFaces, 1, g_brqImpactMaterials, NULL } };

BrqMeshData *g_brqFlashFrames[4] = {
    g_brqFlashMeshes, g_brqFlashMeshes2, g_brqFlashMeshes3,
    g_brqFlashMeshes4
};

BrqMaterial g_brqHitBurstMaterials[4] = {
    { 0x0344, 0x0428, 0x95d6, 0 }, { 0x0344, 0x0428, 0x8239, 0 },
    { 0x0344, 0x0428, 0x8d32, 0 }, { 0x0344, 0x0428, 0x95d6, 0 }
};
BrqMeshData g_brqHitBurstMeshes[4] = {
    { 0, g_brqImpactPoints, 4, g_brqBillboardFaces, 1, g_brqHitBurstMaterials, NULL },
    { 0, g_brqImpactPoints, 4, g_brqBillboardFaces, 1, &g_brqHitBurstMaterials[1], NULL },
    { 0, g_brqImpactPoints, 4, g_brqBillboardFaces, 1, &g_brqHitBurstMaterials[2], NULL },
    { 0, g_brqImpactPoints, 4, g_brqBillboardFaces, 1, &g_brqHitBurstMaterials[3], NULL }
};

GouraudQuad g_brq_burst_pair_shade[1] = { { { 0xfbde, 0xca52, 0xa108, 0xca52 } } };
GouraudQuad *g_brq_burst_pair_shades[11] = {
    &g_brq_burst_pair_shade[0], &g_brq_burst_pair_shade[0], &g_brq_burst_pair_shade[0],
    &g_brq_burst_pair_shade[0], &g_brq_burst_pair_shade[0], &g_brq_burst_pair_shade[0],
    &g_brq_burst_pair_shade[0], &g_brq_burst_pair_shade[0], &g_brq_burst_pair_shade[0],
    &g_brq_burst_pair_shade[0], &g_brq_burst_pair_shade[0]
};
Vec3Fx g_brqBurstPairPoints[12] = {
    { -0x1e2de, 0x02752, 0x33bda },
    { -0x0b765, 0x135e9, 0x2c5fd },
    { 0x1ff55, 0x0161e, 0x28d01 },
    { -0x013f7, -0x24865, 0x2ff2e },
    { -0x1cada, 0x0cb6a, -0x2c20c },
    { -0x0147a, -0x2689a, -0x309c7 },
    { 0x21e00, 0x016d5, -0x29930 },
    { -0x011de, 0x24752, -0x2a52b },
    { -0x0154c, -0x4a16f, 0 },
    { 0x40f1a, 0x00c98, 0 },
    { -0x487bb, 0x00d91, 0 },
    { 0x1b717, 0x4d439, 0x14ccc }
};
BrqPolygon g_brqBurstPairFaces[10] = {
    { { 0x04673, 0x01c84, 0x0f474 }, { 0, 1, 2, 3 } },
    { { -0x001bd, 0x01566, -0x0ff1a }, { 4, 5, 6, 7 } },
    { { 0x0ac8b, -0x098ba, -0x06f83 }, { 8, 9, 6, 5 } },
    { { -0x089a6, -0x082b0, -0x0abc6 }, { 10, 8, 5, 4 } },
    { { -0x08d0e, 0x0cac7, -0x04340 }, { 11, 10, 4, 7 } },
    { { 0x0b41f, 0x07c6a, -0x084b5 }, { 11, 7, 6, 9 } },
    { { 0x0a34d, -0x09089, 0x08617 }, { 9, 8, 3, 2 } },
    { { -0x0a34d, -0x09b0f, 0x079c0 }, { 8, 10, 0, 3 } },
    { { -0x098ad, 0x0a717, 0x077a0 }, { 10, 11, 1, 0 } },
    { { 0x08120, 0x00333, 0x0dd07 }, { 11, 9, 2, 1 } }
};
BrqMaterial g_brqBurstPairMaterials[10] = {
    { 0x1104, 0x042c, 0xff6f, 0 }, { 0x1704, 0x042c, 0xfdc2, 0 },
    { 0x1704, 0x042c, 0xfdc2, 0 }, { 0x1704, 0x042c, 0xd1e0, 0 },
    { 0x1704, 0x042c, 0xfeeb, 0 }, { 0x1704, 0x042c, 0xfda3, 0 },
    { 0x1704, 0x042c, 0xff63, 0 }, { 0x1704, 0x042c, 0xfee8, 0 },
    { 0x1704, 0x042c, 0xffef, 0 }, { 0x1704, 0x042c, 0xfee7, 0 }
};
Vec3Fx g_brqBurstPairPoints2[12] = {
    { -0x0b5d6, 0x02581, 0x0ecb2 },
    { 0x02182, 0x1897f, 0x0d36e },
    { 0x0dd2f, -0x026b5, 0x17a16 },
    { 0x02ea4, -0x0d1ca, 0x10474 },
    { -0x08b22, -0x0344d, -0x0666c },
    { -0x02f83, -0x03395, -0x0c096 },
    { 0x1035a, 0x0157a, -0x0eb92 },
    { -0x022b0, 0x0547a, -0x11803 },
    { -0x08909, -0x1e64c, -0x0002d },
    { 0x19af4, 0x00a23, -0x036e2 },
    { -0x17119, -0x096a7, 0x02ada },
    { 0x06d84, 0x1d3d7, 0x0052b }
};
BrqPolygon g_brqBurstPairFaces2[10] = {
    { { -0x00432, 0x014a2, 0x0ff21 }, { 0, 1, 2, 3 } },
    { { -0x0a6c8, -0x05d97, -0x0aa30 }, { 7, 4, 5, 6 } },
    { { 0x04fec, -0x07000, -0x0d7e2 }, { 8, 9, 6, 5 } },
    { { -0x0754c, -0x034b5, -0x0dd5c }, { 10, 8, 5, 4 } },
    { { -0x0bef3, 0x08e07, -0x05e5c }, { 11, 10, 4, 7 } },
    { { 0x0ac50, 0x08361, -0x08851 }, { 9, 11, 7, 6 } },
    { { 0x0aaee, -0x0b6ae, 0x0364c }, { 2, 9, 8, 3 } },
    { { -0x07780, -0x06c22, 0x0c6e9 }, { 8, 10, 0, 3 } },
    { { -0x0c6bb, 0x09c3c, 0x02851 }, { 10, 11, 1, 0 } },
    { { 0x0c5dc, 0x07346, 0x07275 }, { 11, 9, 2, 1 } }
};
BrqMaterial g_brqBurstPairMaterials2[10] = {
    { 0x1104, 0x042c, 0xfeef, 0 }, { 0x1704, 0x042c, 0xf204, 0 },
    { 0x1704, 0x042c, 0xfee7, 0 }, { 0x1704, 0x042c, 0xe203, 0 },
    { 0x1704, 0x042c, 0xee85, 0 }, { 0x1704, 0x042c, 0xf285, 0 },
    { 0x1704, 0x042c, 0xfee7, 0 }, { 0x1704, 0x042c, 0xff4b, 0 },
    { 0x1704, 0x042c, 0xf645, 0 }, { 0x1704, 0x042c, 0xfee7, 0 }
};
Vec3Fx g_brqBurstPairPoints3[12] = {
    { -0x164d6, -0x0104e, 0x12f14 },
    { 0x02624, 0x0d7d5, 0x0f412 },
    { 0x119a6, 0x02219, 0x1494a },
    { -0x0150b, -0x0ffc5, 0x155fd },
    { -0x17353, -0x02119, -0x19e42 },
    { 0x03006, -0x0bdb8, -0x1e0b7 },
    { 0x0bb85, -0x031de, -0x1b8a0 },
    { -0x018db, 0x0ce56, -0x16638 },
    { -0x028f5, -0x1896b, -0x028ef },
    { 0x1590f, -0x0061e, -0x00d1b },
    { -0x1ace7, -0x01f76, -0x01006 },
    { -0x005fd, 0x1b404, -0x0646d }
};
BrqPolygon g_brqBurstPairFaces3[10] = {
    { { 0x00765, 0x0331f, 0x0fab9 }, { 0, 1, 2, 3 } },
    { { -0x00b4a, 0x049ad, -0x0f4ea }, { 4, 5, 6, 7 } },
    { { 0x0b418, -0x0b041, -0x02d2f }, { 8, 9, 6, 5 } },
    { { -0x0aeb1, -0x0b985, -0x01879 }, { 4, 10, 8, 5 } },
    { { -0x0b3f1, 0x08e48, -0x0719c }, { 11, 10, 4, 7 } },
    { { 0x0c4af, 0x08b08, -0x056b5 }, { 6, 9, 11, 7 } },
    { { 0x0af62, -0x0b2a9, 0x03573 }, { 2, 9, 8, 3 } },
    { { -0x0a4a8, -0x0b594, 0x049d4 }, { 3, 8, 10, 0 } },
    { { -0x0b923, 0x0ad91, 0x0218f }, { 0, 10, 11, 1 } },
    { { 0x0b6bb, 0x0a0c4, 0x04f55 }, { 11, 9, 2, 1 } }
};
BrqMaterial g_brqBurstPairMaterials3[10] = {
    { 0x1104, 0x042c, 0xe629, 0 }, { 0x1704, 0x042c, 0xff31, 0 },
    { 0x1704, 0x042c, 0xfeef, 0 }, { 0x1704, 0x042c, 0xff31, 0 },
    { 0x1704, 0x042c, 0xfeef, 0 }, { 0x1704, 0x042c, 0xfeef, 0 },
    { 0x1704, 0x042c, 0xee4b, 0 }, { 0x1704, 0x042c, 0xee4b, 0 },
    { 0x1704, 0x042c, 0xe609, 0 }, { 0x1704, 0x042c, 0xee4b, 0 }
};
BrqMeshData g_brqBurstPairMeshes[3] = {
    { 0, g_brqBurstPairPoints, 12, g_brqBurstPairFaces, 10, g_brqBurstPairMaterials, NULL },
    { 0, g_brqBurstPairPoints2, 12, g_brqBurstPairFaces2, 10, g_brqBurstPairMaterials2, NULL },
    { 0, g_brqBurstPairPoints3, 12, g_brqBurstPairFaces3, 10, g_brqBurstPairMaterials3, NULL }
};

GouraudQuad g_brqBurstDarkQuad[1] = { { { 0xd294, 0xd294, 0xa529, 0xa529 } } };
GouraudQuad g_brqBurstLightQuad[1] = { { { 0xd294, 0xd294, BRQ_RGB15_WHITE, BRQ_RGB15_WHITE } } };
GouraudQuad *g_brqBurstChargeShades1[15] = {
    &g_brqBurstLightQuad[0], &g_brqBurstDarkQuad[0], &g_brqBurstDarkQuad[0],
    &g_brqBurstLightQuad[0], &g_brqBurstDarkQuad[0], &g_brqBurstLightQuad[0],
    &g_brqBurstLightQuad[0], &g_brqBurstLightQuad[0], &g_brqBurstLightQuad[0],
    &g_brqBurstLightQuad[0], &g_brqBurstDarkQuad[0], &g_brqBurstDarkQuad[0],
    &g_brqBurstLightQuad[0], &g_brqBurstDarkQuad[0], &g_brqBurstLightQuad[0]
};
Vec3Fx g_brqBurstChargePoints[24] = {
    { 0x10000, -0xceaac, 0xceaee },
    { 0x09999, -0xd0edf, 0xd0f21 },
    { 0x09999, -0x88858, 0x8889a },
    { 0x23333, -0x985c2, 0x98604 },
    { 0x09999, -0x6b1b0, 0x6b1f2 },
    { 0x29999, -0x6d5e3, 0x6d624 },
    { 0x13333, -0x401d1, 0x40212 },
    { 0x2cccc, -0x59013, 0x5904e },
    { 0x06666, -0x19a5e, 0x19a99 },
    { 0x26666, -0x401d1, 0x40212 },
    { -0x03333, -0x00c1b, 0x00c5d },
    { 0x06666, -0x05487, 0x054c9 },
    { 0, -0xd3312, 0xd3353 },
    { -0x13333, -0x8ac8b, 0x8accc },
    { -0x0cccc, -0x74282, 0x742c3 },
    { -0x23333, -0x4b6d5, 0x4b717 },
    { -0x0cccc, -0x22b29, 0x22b6a },
    { -0x0cccc, -0x0c120, 0x0c161 },
    { -0x0cccc, -0xc35a8, 0xc35e3 },
    { -0x23333, -0x8d0be, 0x8d0ff },
    { -0x1cccc, -0x71e4f, 0x71e90 },
    { -0x29999, -0x4ff41, 0x4ff83 },
    { -0x23333, -0x2bbfb, 0x2bc3c },
    { -0x1cccc, -0x1e2c3, 0x1e305 }
};
BrqPolygon g_brqBurstChargeFaces[15] = {
    { { 0, -0x0b504, -0x0b504 }, { 1, 0, 3, 2 } },
    { { 0, -0x0b504, -0x0b504 }, { 2, 3, 5, 4 } },
    { { 0, -0x0b504, -0x0b504 }, { 4, 5, 7, 6 } },
    { { 0, -0x0b504, -0x0b504 }, { 6, 7, 9, 8 } },
    { { 0, -0x0b504, -0x0b504 }, { 8, 9, 11, 10 } },
    { { 0, -0x0b504, -0x0b504 }, { 12, 1, 2, 13 } },
    { { 0, -0x0b504, -0x0b504 }, { 13, 2, 4, 14 } },
    { { 0, -0x0b504, -0x0b504 }, { 14, 4, 6, 15 } },
    { { 0, -0x0b504, -0x0b504 }, { 15, 6, 8, 16 } },
    { { 0, -0x0b504, -0x0b504 }, { 16, 8, 10, 17 } },
    { { 0, -0x0b504, -0x0b504 }, { 18, 12, 13, 19 } },
    { { 0, -0x0b504, -0x0b504 }, { 19, 13, 14, 20 } },
    { { 0, -0x0b504, -0x0b504 }, { 20, 14, 15, 21 } },
    { { 0, -0x0b504, -0x0b504 }, { 21, 15, 16, 22 } },
    { { 0, -0x0b504, -0x0b504 }, { 22, 16, 17, 23 } }
};
BrqMaterial g_brqBurstChargeMaterials[15] = {
    { 0x1344, 0x042c, 0xeacd, 0 }, { 0x1744, 0x042c, 0xeacd, 0 },
    { 0x1744, 0x042c, 0xeacd, 0 }, { 0x1744, 0x042c, 0xeacd, 0 },
    { 0x1744, 0x042c, 0xeacd, 0 }, { 0x1744, 0x042c, 0xeacd, 0 },
    { 0x1744, 0x042c, 0xeacd, 0 }, { 0x1744, 0x042c, 0xeacd, 0 },
    { 0x1744, 0x042c, 0xeacd, 0 }, { 0x1744, 0x042c, 0xeacd, 0 },
    { 0x1744, 0x042c, 0xeacd, 0 }, { 0x1744, 0x042c, 0xeacd, 0 },
    { 0x1744, 0x042c, 0xeacd, 0 }, { 0x1744, 0x042c, 0xeacd, 0 },
    { 0x1744, 0x042c, 0xeacd, 0 }
};
GouraudQuad *g_brqBurstChargeShades2[15] = {
    &g_brqBurstDarkQuad[0], &g_brqBurstLightQuad[0], &g_brqBurstDarkQuad[0],
    &g_brqBurstLightQuad[0], &g_brqBurstLightQuad[0], &g_brqBurstLightQuad[0],
    &g_brqBurstLightQuad[0], &g_brqBurstLightQuad[0], &g_brqBurstLightQuad[0],
    &g_brqBurstLightQuad[0], &g_brqBurstLightQuad[0], &g_brqBurstLightQuad[0],
    &g_brqBurstDarkQuad[0], &g_brqBurstDarkQuad[0], &g_brqBurstDarkQuad[0]
};
Vec3Fx g_brqBurstChargePoints2[24] = {
    { -0x10000, -0x04844, 0x04886 },
    { -0x29999, -0x2431f, 0x24361 },
    { -0x06666, -0x3d161, 0x3d1a3 },
    { 0, 0x00020, 0x00020 },
    { -0x29999, -0x48666, 0x486a7 },
    { -0x10000, -0x6c9a6, 0x6c9e8 },
    { -0x23333, -0x614a2, 0x614e3 },
    { -0x13333, -0x7c717, 0x7c758 },
    { -0x29999, -0x7eb4a, 0x7eb8b },
    { -0x10000, -0x9e624, 0x9e666 },
    { -0x23333, -0x9c1f2, 0x9c233 },
    { -0x09999, -0xc0532, 0xc0573 },
    { 0x16666, -0x46233, 0x46275 },
    { 0x10000, -0x0d916, 0x0d958 },
    { 0x03333, -0x6a573, 0x6a5b5 },
    { 0, -0x75a78, 0x75ab9 },
    { 0x20000, -0xa52c3, 0xa5305 },
    { 0, -0xc9604, 0xc9645 },
    { 0x29999, -0x43dfa, 0x43e3b },
    { 0x1cccc, -0x1d687, 0x1d6c8 },
    { 0x30000, -0x55f9d, 0x55fdf },
    { 0x13333, -0x77eab, 0x77eec },
    { 0x30000, -0x9e624, 0x9e666 },
    { 0x10000, -0xbe0ff, 0xbe141 }
};
BrqPolygon g_brqBurstChargeFaces2[15] = {
    { { 0, -0x0b504, -0x0b504 }, { 0, 1, 2, 3 } },
    { { 0, -0x0b504, -0x0b504 }, { 1, 4, 5, 2 } },
    { { 0, -0x0b504, -0x0b504 }, { 4, 6, 7, 5 } },
    { { 0, -0x0b504, -0x0b504 }, { 6, 8, 9, 7 } },
    { { 0, -0x0b504, -0x0b504 }, { 8, 10, 11, 9 } },
    { { 0, -0x0b504, -0x0b504 }, { 3, 2, 12, 13 } },
    { { 0, -0x0b504, -0x0b504 }, { 2, 5, 14, 12 } },
    { { 0, -0x0b504, -0x0b504 }, { 5, 7, 15, 14 } },
    { { 0, -0x0b504, -0x0b504 }, { 7, 9, 16, 15 } },
    { { 0, -0x0b504, -0x0b504 }, { 9, 11, 17, 16 } },
    { { 0, -0x0b504, -0x0b504 }, { 13, 12, 18, 19 } },
    { { 0, -0x0b504, -0x0b504 }, { 12, 14, 20, 18 } },
    { { 0, -0x0b504, -0x0b504 }, { 14, 15, 21, 20 } },
    { { 0, -0x0b504, -0x0b504 }, { 15, 16, 22, 21 } },
    { { 0, -0x0b504, -0x0b504 }, { 16, 17, 23, 22 } }
};
GouraudQuad *g_brqBurstChargeShades3[15] = {
    &g_brqBurstDarkQuad[0], &g_brqBurstLightQuad[0], &g_brqBurstDarkQuad[0],
    &g_brqBurstDarkQuad[0], &g_brqBurstLightQuad[0], &g_brqBurstLightQuad[0],
    &g_brqBurstLightQuad[0], &g_brqBurstLightQuad[0], &g_brqBurstLightQuad[0],
    &g_brqBurstDarkQuad[0], &g_brqBurstDarkQuad[0], &g_brqBurstDarkQuad[0],
    &g_brqBurstDarkQuad[0], &g_brqBurstLightQuad[0], &g_brqBurstDarkQuad[0]
};
GouraudQuad * *g_brqBurstChargeShades[3] = { g_brqBurstChargeShades1, g_brqBurstChargeShades2, g_brqBurstChargeShades3 };
Vec3Fx g_brqBurstChargePoints3[24] = {
    { -0x19999, -0x0fd4f, 0x0fd8a },
    { -0x10000, -0x090b0, 0x090f2 },
    { -0x13333, -0x364c2, 0x36504 },
    { -0x30000, -0x46233, 0x46275 },
    { -0x13333, -0x614a2, 0x614e3 },
    { -0x33333, -0x6c9a6, 0x6c9e8 },
    { -0x06666, -0x97985, 0x979c7 },
    { -0x2cccc, -0x8a04e, 0x8a090 },
    { -0x09999, -0xa9b29, 0xa9b6a },
    { -0x20000, -0x9e624, 0x9e666 },
    { -0x03333, -0xd26d5, 0xd2717 },
    { -0x0cccc, -0xcde69, 0xcdeab },
    { -0x06666, 0x00020, 0x00020 },
    { 0, -0x3ad2f, 0x3ad6a },
    { 0x19999, -0x638d4, 0x63916 },
    { 0x06666, -0xa2e8a, 0xa2ecb },
    { 0x09999, -0xbe0ff, 0xbe141 },
    { 0x03333, -0xcde69, 0xcdeab },
    { 0x03333, -0x06c7e, 0x06cbf },
    { 0x1cccc, -0x3f594, 0x3f5d6 },
    { 0x33333, -0x6ede0, 0x6ee1b },
    { 0x33333, -0x8a04e, 0x8a090 },
    { 0x30000, -0x99dbf, 0x99dfa },
    { 0x09999, -0xc9604, 0xc9645 }
};
BrqPolygon g_brqBurstChargeFaces3[15] = {
    { { 0, -0x0b504, -0x0b504 }, { 1, 0, 3, 2 } },
    { { 0, -0x0b504, -0x0b504 }, { 2, 3, 5, 4 } },
    { { 0, -0x0b504, -0x0b504 }, { 4, 5, 7, 6 } },
    { { 0, -0x0b504, -0x0b504 }, { 6, 7, 9, 8 } },
    { { 0, -0x0b504, -0x0b504 }, { 8, 9, 11, 10 } },
    { { 0, -0x0b504, -0x0b504 }, { 12, 1, 2, 13 } },
    { { 0, -0x0b504, -0x0b504 }, { 13, 2, 4, 14 } },
    { { 0, -0x0b504, -0x0b504 }, { 14, 4, 6, 15 } },
    { { 0, -0x0b504, -0x0b504 }, { 15, 6, 8, 16 } },
    { { 0, -0x0b504, -0x0b504 }, { 16, 8, 10, 17 } },
    { { 0, -0x0b504, -0x0b504 }, { 18, 12, 13, 19 } },
    { { 0, -0x0b504, -0x0b504 }, { 19, 13, 14, 20 } },
    { { 0, -0x0b504, -0x0b504 }, { 20, 14, 15, 21 } },
    { { 0, -0x0b504, -0x0b504 }, { 21, 15, 16, 22 } },
    { { 0, -0x0b504, -0x0b504 }, { 22, 16, 17, 23 } }
};
BrqMeshData g_brqBurstChargeMeshes[3] = {
    { 0, g_brqBurstChargePoints, 24, g_brqBurstChargeFaces, 15, g_brqBurstChargeMaterials, NULL },
    { 0, g_brqBurstChargePoints2, 24, g_brqBurstChargeFaces2, 15, g_brqBurstChargeMaterials, NULL },
    { 0, g_brqBurstChargePoints3, 24, g_brqBurstChargeFaces3, 15, g_brqBurstChargeMaterials, NULL }
};

GouraudQuad g_brq_lift_column_shade[1] = { { { 0xe31e, 0xe31e, 0xc214, 0xc214 } } };
GouraudQuad *g_brq_lift_column_shades[1] = { &g_brq_lift_column_shade[0] };
Vec3Fx g_brqLiftColumnPoints[4] = {
    { -0x80000, -0xa0000, 0 },
    { 0x80000, -0xa0000, 0 },
    { 0x80000, 0, 0 },
    { -0x80000, 0, 0 }
};
BrqMeshData g_brqLiftColumnMesh[1] = { { 0, g_brqLiftColumnPoints, 4, g_brqBillboardFaces, 1, g_brqBillboardMaterials, NULL } };

GouraudQuad g_brq_drain_ring_shade[1] = { { { 0xfc00, 0xfc00, 0xf39c, 0xf39c } } };
GouraudQuad g_brq_lift_ring_shade[1] = { { { 0x8300, 0x8300, 0xf39c, 0xf39c } } };
GouraudQuad *g_brq_drain_ring_shades[1] = { &g_brq_drain_ring_shade[0] };
GouraudQuad *g_brq_lift_ring_shades[1] = { &g_brq_lift_ring_shade[0] };
Vec3Fx g_brqDrainRingPoints[4] = {
    { -0x80000, -0xa0000, -0x1e0000 },
    { 0x80000, -0xa0000, -0x1e0000 },
    { 0x80000, 0, -0x1e0000 },
    { -0x80000, 0, -0x1e0000 }
};
BrqMaterial g_brqDrainRingMaterials[1] = { { 0x1344, 0x052c, 0xd294, 0 } };
BrqMeshData g_brqDrainRingMesh[1] = { { 0, g_brqDrainRingPoints, 4, g_brqBillboardFaces, 1, g_brqDrainRingMaterials, NULL } };

Vec3Fx g_brqLiftRingPoints[4] = {
    { -0x20000, -0xa0000, 0 },
    { 0x20000, -0xa0000, 0 },
    { 0x04ccc, 0, 0 },
    { -0x04ccc, 0, 0 }
};
BrqMeshData g_brqLiftRingMesh[1] = { { 0, g_brqLiftRingPoints, 4, g_brqBillboardFaces, 1, g_brqDrainRingMaterials, NULL } };

Vec3Fx g_brqLiftRingPoints2[20] = {
    { -0x5e0be, -0x81717, 0 },
    { 0, -0xa0000, 0 },
    { 0, -0x60000, 0 },
    { -0x386d5, -0x4daa6, 0 },
    { -0x982b6, -0x31717, 0 },
    { -0x5b4d0, -0x1daa6, 0 },
    { -0x982b6, 0x31717, 0 },
    { -0x5b4d0, 0x1daa6, 0 },
    { -0x5e0be, 0x81717, 0 },
    { -0x386d5, 0x4daa6, 0 },
    { 0, 0xa0000, 0 },
    { 0, 0x60000, 0 },
    { 0x5e0be, 0x81717, 0 },
    { 0x386d5, 0x4daa6, 0 },
    { 0x982b6, 0x31717, 0 },
    { 0x5b4d0, 0x1daa6, 0 },
    { 0x982b6, -0x31717, 0 },
    { 0x5b4d0, -0x1daa6, 0 },
    { 0x5e0be, -0x81717, 0 },
    { 0x386d5, -0x4daa6, 0 }
};
BrqPolygon g_brqLiftRingFaces[10] = {
    { { 0, 0, -0x10000 }, { 0, 1, 2, 3 } },
    { { 0, 0, -0x10000 }, { 4, 0, 3, 5 } },
    { { 0, 0, -0x10000 }, { 6, 4, 5, 7 } },
    { { 0, 0, -0x10000 }, { 8, 6, 7, 9 } },
    { { 0, 0, -0x10000 }, { 10, 8, 9, 11 } },
    { { 0, 0, -0x10000 }, { 12, 10, 11, 13 } },
    { { 0, 0, -0x10000 }, { 14, 12, 13, 15 } },
    { { 0, 0, -0x10000 }, { 16, 14, 15, 17 } },
    { { 0, 0, -0x10000 }, { 18, 16, 17, 19 } },
    { { 0, 0, -0x10000 }, { 1, 18, 19, 2 } }
};
BrqMaterial g_brqLiftRingMaterials[10] = {
    { 0x1304, 0x052c, 0xc210, 0 }, { 0x1704, 0x052c, 0xc210, 0 },
    { 0x1704, 0x052c, 0xc210, 0 }, { 0x1704, 0x052c, 0xc210, 0 },
    { 0x1704, 0x052c, 0xc210, 0 }, { 0x1704, 0x052c, 0xc210, 0 },
    { 0x1704, 0x052c, 0xc210, 0 }, { 0x1704, 0x052c, 0xc210, 0 },
    { 0x1704, 0x052c, 0xc210, 0 }, { 0x1704, 0x052c, 0xc210, 0 }
};
BrqMeshData g_brqLiftRingSegments[1] = { { 0, g_brqLiftRingPoints2, 20, g_brqLiftRingFaces, 10, g_brqLiftRingMaterials, NULL } };

GouraudQuad g_brqLiftColors[8] = {
    { { 0x839c, 0x839c, 0xffff, 0xffff } },
    { { 0x8318, 0x8318, 0xef7b, 0xef7b } },
    { { 0x8294, 0x8294, 0xdad6, 0xdad6 } },
    { { 0x8210, 0x8210, 0xc631, 0xc631 } },
    { { 0x818c, 0x818c, 0xb18c, 0xb18c } },
    { { 0x8108, 0x8108, 0xa108, 0xa108 } },
    { { 0x8084, 0x8084, 0x9084, 0x9084 } },
    { { 0x8000, 0x8000, 0x8000, 0x8000 } }
};
GouraudQuad *g_brqLiftRingShades1[10] = {
    &g_brqLiftColors[0], &g_brqLiftColors[0], &g_brqLiftColors[0],
    &g_brqLiftColors[0], &g_brqLiftColors[0], &g_brqLiftColors[0],
    &g_brqLiftColors[0], &g_brqLiftColors[0], &g_brqLiftColors[0],
    &g_brqLiftColors[0]
};
GouraudQuad *g_brqLiftRingShades2[10] = {
    &g_brqLiftColors[1], &g_brqLiftColors[1], &g_brqLiftColors[1],
    &g_brqLiftColors[1], &g_brqLiftColors[1], &g_brqLiftColors[1],
    &g_brqLiftColors[1], &g_brqLiftColors[1], &g_brqLiftColors[1],
    &g_brqLiftColors[1]
};
GouraudQuad *g_brqLiftRingShades3[10] = {
    &g_brqLiftColors[2], &g_brqLiftColors[2], &g_brqLiftColors[2],
    &g_brqLiftColors[2], &g_brqLiftColors[2], &g_brqLiftColors[2],
    &g_brqLiftColors[2], &g_brqLiftColors[2], &g_brqLiftColors[2],
    &g_brqLiftColors[2]
};
GouraudQuad *g_brqLiftRingShades4[10] = {
    &g_brqLiftColors[3], &g_brqLiftColors[3], &g_brqLiftColors[3],
    &g_brqLiftColors[3], &g_brqLiftColors[3], &g_brqLiftColors[3],
    &g_brqLiftColors[3], &g_brqLiftColors[3], &g_brqLiftColors[3],
    &g_brqLiftColors[3]
};
GouraudQuad *g_brqLiftRingShades5[10] = {
    &g_brqLiftColors[4], &g_brqLiftColors[4], &g_brqLiftColors[4],
    &g_brqLiftColors[4], &g_brqLiftColors[4], &g_brqLiftColors[4],
    &g_brqLiftColors[4], &g_brqLiftColors[4], &g_brqLiftColors[4],
    &g_brqLiftColors[4]
};
GouraudQuad *g_brqLiftRingShades6[10] = {
    &g_brqLiftColors[5], &g_brqLiftColors[5], &g_brqLiftColors[5],
    &g_brqLiftColors[5], &g_brqLiftColors[5], &g_brqLiftColors[5],
    &g_brqLiftColors[5], &g_brqLiftColors[5], &g_brqLiftColors[5],
    &g_brqLiftColors[5]
};
GouraudQuad *g_brqLiftRingShades7[10] = {
    &g_brqLiftColors[6], &g_brqLiftColors[6], &g_brqLiftColors[6],
    &g_brqLiftColors[6], &g_brqLiftColors[6], &g_brqLiftColors[6],
    &g_brqLiftColors[6], &g_brqLiftColors[6], &g_brqLiftColors[6],
    &g_brqLiftColors[6]
};
GouraudQuad *g_brqLiftRingShades8[10] = {
    &g_brqLiftColors[7], &g_brqLiftColors[7], &g_brqLiftColors[7],
    &g_brqLiftColors[7], &g_brqLiftColors[7], &g_brqLiftColors[7],
    &g_brqLiftColors[7], &g_brqLiftColors[7], &g_brqLiftColors[7],
    &g_brqLiftColors[7]
};
GouraudQuad * *g_brqLiftRingShadeFrames[8] = {
    g_brqLiftRingShades1, g_brqLiftRingShades2, g_brqLiftRingShades3, g_brqLiftRingShades4,
    g_brqLiftRingShades5, g_brqLiftRingShades6, g_brqLiftRingShades7, g_brqLiftRingShades8
};

GouraudQuad g_brqRoomColors[12] = {
    { { 0x8816, 0x8816, 0xf800, 0xf800 } },
    { { 0x9014, 0x9014, 0xf000, 0xf000 } },
    { { 0x9812, 0x9812, 0xe800, 0xe800 } },
    { { 0xa010, 0xa010, 0xe000, 0xe000 } },
    { { 0xa80e, 0xa80e, 0xd802, 0xd802 } },
    { { 0xb00c, 0xb00c, 0xd004, 0xd004 } },
    { { 0xb80a, 0xb80a, 0xc806, 0xc806 } },
    { { 0xc008, 0xc008, 0xc008, 0xc008 } },
    { { 0xc806, 0xc806, 0xb80a, 0xb80a } },
    { { 0xd004, 0xd004, 0xb00c, 0xb00c } },
    { { 0xd842, 0xd842, 0xa80e, 0xa80e } },
    { { 0xe080, 0xe080, 0xa010, 0xa010 } }
};
GouraudQuad *g_brq_room_marker_shades[108] = {
    &g_brqRoomColors[0], &g_brqRoomColors[0], &g_brqRoomColors[0],
    &g_brqRoomColors[0], &g_brqRoomColors[0], &g_brqRoomColors[0],
    &g_brqRoomColors[0], &g_brqRoomColors[0], &g_brqRoomColors[0],
    &g_brqRoomColors[1], &g_brqRoomColors[1], &g_brqRoomColors[1],
    &g_brqRoomColors[1], &g_brqRoomColors[1], &g_brqRoomColors[1],
    &g_brqRoomColors[1], &g_brqRoomColors[1], &g_brqRoomColors[1],
    &g_brqRoomColors[2], &g_brqRoomColors[2], &g_brqRoomColors[2],
    &g_brqRoomColors[2], &g_brqRoomColors[2], &g_brqRoomColors[2],
    &g_brqRoomColors[2], &g_brqRoomColors[2], &g_brqRoomColors[2],
    &g_brqRoomColors[3], &g_brqRoomColors[3], &g_brqRoomColors[3],
    &g_brqRoomColors[3], &g_brqRoomColors[3], &g_brqRoomColors[3],
    &g_brqRoomColors[3], &g_brqRoomColors[3], &g_brqRoomColors[3],
    &g_brqRoomColors[4], &g_brqRoomColors[4], &g_brqRoomColors[4],
    &g_brqRoomColors[4], &g_brqRoomColors[4], &g_brqRoomColors[4],
    &g_brqRoomColors[4], &g_brqRoomColors[4], &g_brqRoomColors[4],
    &g_brqRoomColors[5], &g_brqRoomColors[5], &g_brqRoomColors[5],
    &g_brqRoomColors[5], &g_brqRoomColors[5], &g_brqRoomColors[5],
    &g_brqRoomColors[5], &g_brqRoomColors[5], &g_brqRoomColors[5],
    &g_brqRoomColors[6], &g_brqRoomColors[6], &g_brqRoomColors[6],
    &g_brqRoomColors[6], &g_brqRoomColors[6], &g_brqRoomColors[6],
    &g_brqRoomColors[6], &g_brqRoomColors[6], &g_brqRoomColors[6],
    &g_brqRoomColors[7], &g_brqRoomColors[7], &g_brqRoomColors[7],
    &g_brqRoomColors[7], &g_brqRoomColors[7], &g_brqRoomColors[7],
    &g_brqRoomColors[7], &g_brqRoomColors[7], &g_brqRoomColors[7],
    &g_brqRoomColors[8], &g_brqRoomColors[8], &g_brqRoomColors[8],
    &g_brqRoomColors[8], &g_brqRoomColors[8], &g_brqRoomColors[8],
    &g_brqRoomColors[8], &g_brqRoomColors[8], &g_brqRoomColors[8],
    &g_brqRoomColors[9], &g_brqRoomColors[9], &g_brqRoomColors[9],
    &g_brqRoomColors[9], &g_brqRoomColors[9], &g_brqRoomColors[9],
    &g_brqRoomColors[9], &g_brqRoomColors[9], &g_brqRoomColors[9],
    &g_brqRoomColors[10], &g_brqRoomColors[10], &g_brqRoomColors[10],
    &g_brqRoomColors[10], &g_brqRoomColors[10], &g_brqRoomColors[10],
    &g_brqRoomColors[10], &g_brqRoomColors[10], &g_brqRoomColors[10],
    &g_brqRoomColors[11], &g_brqRoomColors[11], &g_brqRoomColors[11],
    &g_brqRoomColors[11], &g_brqRoomColors[11], &g_brqRoomColors[11],
    &g_brqRoomColors[11], &g_brqRoomColors[11], &g_brqRoomColors[11]
};
Vec3Fx g_brqRoomPoints[16] = {
    { 0, -0x320000, -0x1e0000 },
    { 0x153694, -0x320000, -0x153694 },
    { 0x153694, 0, -0x153694 },
    { 0, 0, -0x1e0000 },
    { 0x1e0000, -0x320000, 0 },
    { 0x1e0000, 0, 0 },
    { 0x153694, -0x320000, 0x153694 },
    { 0x153694, 0, 0x153694 },
    { 0, -0x320000, 0x1e0000 },
    { 0, 0, 0x1e0000 },
    { -0x153694, -0x320000, 0x153694 },
    { -0x153694, 0, 0x153694 },
    { -0x1e0000, -0x320000, 0 },
    { -0x1e0000, 0, 0 },
    { -0x153694, -0x320000, -0x153694 },
    { -0x153694, 0, -0x153694 }
};
BrqPolygon g_brqRoomFaces[8] = {
    { { 0x061f8, 0, -0x0ec84 }, { 0, 1, 2, 3 } },
    { { 0x0ec84, 0, -0x061f8 }, { 1, 4, 5, 2 } },
    { { 0x0ec84, 0, 0x061f8 }, { 4, 6, 7, 5 } },
    { { 0x061f8, 0, 0x0ec84 }, { 6, 8, 9, 7 } },
    { { -0x061f8, 0, 0x0ec84 }, { 8, 10, 11, 9 } },
    { { -0x0ec84, 0, 0x061f8 }, { 10, 12, 13, 11 } },
    { { -0x0ec84, 0, -0x061f8 }, { 12, 14, 15, 13 } },
    { { -0x061f8, 0, -0x0ec84 }, { 14, 0, 3, 15 } }
};
BrqMaterial g_brqRoomMaterials[32] = {
    { 0x1340, 0x058c, 16, 78 }, { 0x1340, 0x058c, 16, 79 },
    { 0x1340, 0x058c, 16, 80 }, { 0x1340, 0x058c, 16, 81 },
    { 0x1340, 0x058c, 16, 78 }, { 0x1340, 0x058c, 16, 79 },
    { 0x1340, 0x058c, 16, 80 }, { 0x1340, 0x058c, 16, 81 },
    { 0x1340, 0x058c, 16, 79 }, { 0x1340, 0x058c, 16, 80 },
    { 0x1340, 0x058c, 16, 81 }, { 0x1340, 0x058c, 16, 78 },
    { 0x1340, 0x058c, 16, 79 }, { 0x1340, 0x058c, 16, 80 },
    { 0x1340, 0x058c, 16, 81 }, { 0x1340, 0x058c, 16, 78 },
    { 0x1340, 0x058c, 16, 80 }, { 0x1340, 0x058c, 16, 81 },
    { 0x1340, 0x058c, 16, 78 }, { 0x1340, 0x058c, 16, 79 },
    { 0x1340, 0x058c, 16, 80 }, { 0x1340, 0x058c, 16, 81 },
    { 0x1340, 0x058c, 16, 78 }, { 0x1340, 0x058c, 16, 79 },
    { 0x1340, 0x058c, 16, 81 }, { 0x1340, 0x058c, 16, 78 },
    { 0x1340, 0x058c, 16, 79 }, { 0x1340, 0x058c, 16, 80 },
    { 0x1340, 0x058c, 16, 81 }, { 0x1340, 0x058c, 16, 78 },
    { 0x1340, 0x058c, 16, 79 }, { 0x1340, 0x058c, 16, 80 }
};
BrqMeshData g_brqRoomMeshes[4] = {
    { 0x1e0000, g_brqRoomPoints, 16, g_brqRoomFaces, 8, g_brqRoomMaterials, NULL },
    { 0x1e0000, g_brqRoomPoints, 16, g_brqRoomFaces, 8, &g_brqRoomMaterials[8], NULL },
    { 0x1e0000, g_brqRoomPoints, 16, g_brqRoomFaces, 8, &g_brqRoomMaterials[16], NULL },
    { 0x1e0000, g_brqRoomPoints, 16, g_brqRoomFaces, 8, &g_brqRoomMaterials[24], NULL }
};

GouraudQuad g_brq_ring_effect_shade[1] = { { { 0xe31e, 0xe31e, 0xc214, 0xc214 } } };
GouraudQuad *g_brq_ring_effect_shades[6] = {
    &g_brq_ring_effect_shade[0], &g_brq_ring_effect_shade[0], &g_brq_ring_effect_shade[0],
    &g_brq_ring_effect_shade[0], &g_brq_ring_effect_shade[0], &g_brq_ring_effect_shade[0]
};
Vec3Fx g_brqRingPoints[12] = {
    { 0, -0xfe666, -0x70000 },
    { 0x60fec, -0xfe666, -0x38000 },
    { 0x60fec, 0, -0x38000 },
    { 0, 0, -0x70000 },
    { 0x60fec, -0xfe666, 0x38000 },
    { 0x60fec, 0, 0x38000 },
    { 0, -0xfe666, 0x70000 },
    { 0, 0, 0x70000 },
    { -0x60fec, -0xfe666, 0x38000 },
    { -0x60fec, 0, 0x38000 },
    { -0x60fec, -0xfe666, -0x38000 },
    { -0x60fec, 0, -0x38000 }
};
BrqPolygon g_brqRingFaces[6] = {
    { { 0x08000, 0, -0x0ddb2 }, { 0, 1, 2, 3 } },
    { { 0x10000, 0, 0 }, { 1, 4, 5, 2 } },
    { { 0x08000, 0, 0x0ddb2 }, { 4, 6, 7, 5 } },
    { { -0x08000, 0, 0x0ddb2 }, { 6, 8, 9, 7 } },
    { { -0x10000, 0, 0 }, { 8, 10, 11, 9 } },
    { { -0x08000, 0, -0x0ddb2 }, { 10, 0, 3, 11 } }
};
BrqMaterial g_brqRingMaterials[6] = {
    { 0x1340, 0x048c, 12, 31 }, { 0x1340, 0x048c, 12, 31 },
    { 0x1340, 0x048c, 12, 31 }, { 0x1340, 0x048c, 12, 31 },
    { 0x1340, 0x048c, 12, 31 }, { 0x1340, 0x048c, 12, 31 }
};
BrqMeshData g_brqRingMesh[1] = { { 0x600000, g_brqRingPoints, 12, g_brqRingFaces, 6, g_brqRingMaterials, NULL } };

GouraudQuad g_brq_burst_gouraud[1] = { { { 0x819f, 0x819f, 0x835f, 0x835f } } };
GouraudQuad *g_brq_burst_shading[48] = {
    &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0],
    &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0],
    &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0],
    &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0],
    &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0],
    &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0],
    &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0],
    &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0],
    &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0],
    &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0],
    &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0],
    &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0],
    &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0],
    &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0],
    &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0],
    &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0], &g_brq_burst_gouraud[0]
};
Vec3Fx g_brqParticleBurstPoints[48] = {
    { 0, 0, -0x600000 },
    { -0x24bcd3, 0, -0x58b141 },
    { -0x1e9d5c, -0xf0000, -0x49e90f },
    { 0, -0xf0000, -0x500000 },
    { -0x43e1d7, 0, -0x43e1d7 },
    { -0x389189, -0xf0000, -0x389189 },
    { -0x58b141, 0, -0x24bcd3 },
    { -0x49e90f, -0xf0000, -0x1e9d5c },
    { -0x600000, 0, 0 },
    { -0x500000, -0xf0000, 0 },
    { -0x58b141, 0, 0x24bcd3 },
    { -0x49e90f, -0xf0000, 0x1e9d5c },
    { -0x43e1d7, 0, 0x43e1d7 },
    { -0x389189, -0xf0000, 0x389189 },
    { -0x24bcd3, 0, 0x58b141 },
    { -0x1e9d5c, -0xf0000, 0x49e90f },
    { 0, 0, 0x600000 },
    { 0, -0xf0000, 0x500000 },
    { 0x24bcd3, 0, 0x58b141 },
    { 0x1e9d5c, -0xf0000, 0x49e90f },
    { 0x43e1d7, 0, 0x43e1d7 },
    { 0x389189, -0xf0000, 0x389189 },
    { 0x49e90f, -0xf0000, 0x1e9d5c },
    { 0x58b141, 0, 0x24bcd3 },
    { 0x500000, -0xf0000, 0 },
    { 0x600000, 0, 0 },
    { 0x49e90f, -0xf0000, -0x1e9d5c },
    { 0x58b141, 0, -0x24bcd3 },
    { 0x43e1d7, 0, -0x43e1d7 },
    { 0x389189, -0xf0000, -0x389189 },
    { 0x1e9d5c, -0xf0000, -0x49e90f },
    { 0x24bcd3, 0, -0x58b141 },
    { -0x1941d1, 0, -0x3cf9db },
    { 0, 0, -0x420000 },
    { -0x2eab43, 0, -0x2eab43 },
    { -0x3cf9db, 0, -0x1941d1 },
    { -0x420000, 0, 0 },
    { -0x3cf9db, 0, 0x1941d1 },
    { -0x2eab43, 0, 0x2eab43 },
    { -0x1941d1, 0, 0x3cf9db },
    { 0, 0, 0x420000 },
    { 0x1941d1, 0, 0x3cf9db },
    { 0x2eab43, 0, 0x2eab43 },
    { 0x3cf9db, 0, 0x1941d1 },
    { 0x420000, 0, 0 },
    { 0x3cf9db, 0, -0x1941d1 },
    { 0x2eab43, 0, -0x2eab43 },
    { 0x1941d1, 0, -0x3cf9db }
};
BrqPolygon g_brqParticleBurstFaces[32] = {
    { { -0x02282, -0x0b90f, -0x0ad7d }, { 0, 1, 2, 3 } },
    { { -0x06247, -0x0b90f, -0x09312 }, { 1, 4, 5, 2 } },
    { { -0x09312, -0x0b90f, -0x06247 }, { 4, 6, 7, 5 } },
    { { -0x0ad7d, -0x0b90f, -0x02282 }, { 6, 8, 9, 7 } },
    { { -0x0ad7d, -0x0b90f, 0x02282 }, { 8, 10, 11, 9 } },
    { { -0x09312, -0x0b90f, 0x06247 }, { 10, 12, 13, 11 } },
    { { -0x06247, -0x0b90f, 0x09312 }, { 12, 14, 15, 13 } },
    { { -0x02282, -0x0b90f, 0x0ad7d }, { 14, 16, 17, 15 } },
    { { 0x02282, -0x0b90f, 0x0ad7d }, { 16, 18, 19, 17 } },
    { { 0x06247, -0x0b90f, 0x09312 }, { 18, 20, 21, 19 } },
    { { 0x09312, -0x0b90f, 0x06247 }, { 20, 23, 22, 21 } },
    { { 0x0ad7d, -0x0b90f, 0x02282 }, { 23, 25, 24, 22 } },
    { { 0x0ad7d, -0x0b90f, -0x02282 }, { 25, 27, 26, 24 } },
    { { 0x09312, -0x0b90f, -0x06247 }, { 27, 28, 29, 26 } },
    { { 0x02282, -0x0b90f, -0x0ad7d }, { 31, 0, 3, 30 } },
    { { 0x06247, -0x0b90f, -0x09312 }, { 28, 31, 30, 29 } },
    { { 0x024d6, -0x0acd9, 0x0b930 }, { 32, 33, 3, 2 } },
    { { 0x068e8, -0x0acd9, 0x09d01 }, { 34, 32, 2, 5 } },
    { { 0x09d01, -0x0acd9, 0x068e8 }, { 35, 34, 5, 7 } },
    { { 0x0b930, -0x0acd9, 0x024d6 }, { 36, 35, 7, 9 } },
    { { 0x0b930, -0x0acd9, -0x024d6 }, { 37, 36, 9, 11 } },
    { { 0x09d01, -0x0acd9, -0x068e8 }, { 38, 37, 11, 13 } },
    { { 0x068e8, -0x0acd9, -0x09d01 }, { 39, 38, 13, 15 } },
    { { 0x024d6, -0x0acd9, -0x0b930 }, { 40, 39, 15, 17 } },
    { { -0x024d6, -0x0acd9, -0x0b930 }, { 41, 40, 17, 19 } },
    { { -0x068e8, -0x0acd9, -0x09d01 }, { 42, 41, 19, 21 } },
    { { -0x09d01, -0x0acd9, -0x068e8 }, { 43, 42, 21, 22 } },
    { { -0x0b930, -0x0acd9, -0x024d6 }, { 44, 43, 22, 24 } },
    { { -0x0b930, -0x0acd9, 0x024d6 }, { 45, 44, 24, 26 } },
    { { -0x09d01, -0x0acd9, 0x068e8 }, { 46, 45, 26, 29 } },
    { { -0x068e8, -0x0acd9, 0x09d01 }, { 47, 46, 29, 30 } },
    { { -0x024d6, -0x0acd9, 0x0b930 }, { 33, 47, 30, 3 } }
};
BrqMaterial g_brqParticleBurstMaterials[32] = {
    { 0x1104, 0x042c, 0xc210, 0 }, { 0x1104, 0x042c, 0xc210, 0 },
    { 0x1104, 0x042c, 0xc210, 0 }, { 0x1104, 0x042c, 0xc210, 0 },
    { 0x1104, 0x042c, 0xc210, 0 }, { 0x1104, 0x042c, 0xc210, 0 },
    { 0x1104, 0x042c, 0xc210, 0 }, { 0x1104, 0x042c, 0xc210, 0 },
    { 0x1104, 0x042c, 0xc210, 0 }, { 0x1104, 0x042c, 0xc210, 0 },
    { 0x1104, 0x042c, 0xc210, 0 }, { 0x1104, 0x042c, 0xc210, 0 },
    { 0x1104, 0x042c, 0xc210, 0 }, { 0x1104, 0x042c, 0xc210, 0 },
    { 0x1104, 0x042c, 0xc210, 0 }, { 0x1104, 0x042c, 0xc210, 0 },
    { 0x1104, 0x042c, 0xc210, 0 }, { 0x1104, 0x042c, 0xc210, 0 },
    { 0x1104, 0x042c, 0xc210, 0 }, { 0x1104, 0x042c, 0xc210, 0 },
    { 0x1104, 0x042c, 0xc210, 0 }, { 0x1104, 0x042c, 0xc210, 0 },
    { 0x1104, 0x042c, 0xc210, 0 }, { 0x1104, 0x042c, 0xc210, 0 },
    { 0x1104, 0x042c, 0xc210, 0 }, { 0x1104, 0x042c, 0xc210, 0 },
    { 0x1104, 0x042c, 0xc210, 0 }, { 0x1104, 0x042c, 0xc210, 0 },
    { 0x1104, 0x042c, 0xc210, 0 }, { 0x1104, 0x042c, 0xc210, 0 },
    { 0x1104, 0x042c, 0xc210, 0 }, { 0x1104, 0x042c, 0xc210, 0 }
};
BrqMeshData g_brqParticleBurstMesh[1] = { { 0x600000, g_brqParticleBurstPoints, 48, g_brqParticleBurstFaces, 32, g_brqParticleBurstMaterials, NULL } };

GouraudQuad g_brq_particle_burst_shade[1] = { { { 0xffe0, 0xffe0, 0xffe0, 0x83ff } } };
GouraudQuad *g_brq_particle_burst_shades[4] = {
    &g_brq_particle_burst_shade[0], &g_brq_particle_burst_shade[0], &g_brq_particle_burst_shade[0],
    &g_brq_particle_burst_shade[0]
};
Vec3Fx g_brqHomingPoints[9] = {
    { -0x71233, -0x71233, 0 },
    { 0, -0xa0000, 0 },
    { 0, 0, 0 },
    { -0xa0000, 0, 0 },
    { 0, 0xa0000, 0 },
    { -0x71233, 0x71233, 0 },
    { 0xa0000, 0, 0 },
    { 0x71233, 0x71233, 0 },
    { 0x71233, -0x71233, 0 }
};
BrqPolygon g_brqHomingFaces[4] = {
    { { 0, 0, -0x10000 }, { 3, 0, 1, 2 } },
    { { 0, 0, -0x10000 }, { 4, 5, 3, 2 } },
    { { 0, 0, -0x10000 }, { 6, 7, 4, 2 } },
    { { 0, 0, -0x10000 }, { 1, 8, 6, 2 } }
};
BrqMaterial g_brqHomingMaterials[4] = {
    { 0x0304, 0x042c, 0xc210, 0 }, { 0x0304, 0x042c, 0xc210, 0 },
    { 0x0304, 0x042c, 0xc210, 0 }, { 0x0304, 0x042c, 0xc210, 0 }
};
BrqMeshData g_brqHomingMesh[1] = { { 0, g_brqHomingPoints, 9, g_brqHomingFaces, 4, g_brqHomingMaterials, NULL } };

GouraudQuad g_brq_fan_ray_shade[1] = { { { 0x83ff, 0x83ff, 0x83ff, BRQ_RGB15_WHITE } } };
GouraudQuad g_brq_fan_ray_white[1] = { { { BRQ_RGB15_WHITE, BRQ_RGB15_WHITE, BRQ_RGB15_WHITE, BRQ_RGB15_WHITE } } };
GouraudQuad *g_brq_fan_ray_shades[6] = {
    &g_brq_fan_ray_shade[0], &g_brq_fan_ray_shade[0], &g_brq_fan_ray_white[0],
    &g_brq_fan_ray_white[0], &g_brq_fan_ray_white[0], &g_brq_fan_ray_white[0]
};
Vec3Fx g_brqFanRayPoints[4] = {
    { -0x08000, -0x13333, 0 },
    { 0, -0x18000, 0 },
    { 0x08000, -0x13333, 0 },
    { 0, 0x08000, 0 }
};
BrqPolygon g_brqFanRayFaces[1] = { { { 0, 0, -0x10000 }, { 0, 1, 2, 3 } } };
BrqMaterial g_brqFanRayMaterials[1] = { { 0x0304, 0x042c, 0xc210, 0 } };
BrqMeshData g_brq_fan_ray_mesh[1] = { { 0, g_brqFanRayPoints, 4, g_brqFanRayFaces, 1, g_brqFanRayMaterials, NULL } };

Vec3Fx g_brqExpandingParticlePoints[12] = {
    { -0x20000, -0x30000, 0 },
    { 0x20000, -0x30000, 0 },
    { 0x20000, 0x10000, 0 },
    { -0x20000, 0x10000, 0 },
    { -0x30000, -0x10000, 0 },
    { 0x10000, -0x10000, 0 },
    { 0x10000, 0x30000, 0 },
    { -0x30000, 0x30000, 0 },
    { -0x30000, -0x30000, 0 },
    { 0x10000, -0x30000, 0 },
    { 0x10000, 0x10000, 0 },
    { -0x30000, 0x10000, 0 }
};
BrqPolygon g_brqExpandingParticleFaces[3] = {
    { { 0, 0, -0x10000 }, { 0, 1, 2, 3 } },
    { { 0, 0, -0x10000 }, { 4, 5, 6, 7 } },
    { { 0, 0, -0x10000 }, { 8, 9, 10, 11 } }
};
BrqMaterial g_brqExpandingParticleMaterials[3] = {
    { 0x1340, 0x050c, 14, 38 }, { 0x1340, 0x050c, 14, 38 },
    { 0x1340, 0x050c, 14, 38 }
};
BrqMeshData g_brq_expanding_particle_mesh[1] = { { 0, g_brqExpandingParticlePoints, 12, g_brqExpandingParticleFaces, 3, g_brqExpandingParticleMaterials, NULL } };

Vec3Fx g_brqStatusMarkerPoints[4] = {
    { -0x0b333, -0x14ccc, 0 },
    { 0x0b333, -0x14ccc, 0 },
    { 0x0b333, 0x14ccc, 0 },
    { -0x0b333, 0x14ccc, 0 }
};
BrqMeshData g_brq_status_marker_mesh[1] = { { 0, g_brqStatusMarkerPoints, 4, g_brqBillboardFaces, 1, g_brqBillboardMaterials, NULL } };

Vec3Fx g_brqWaveTrailPoints[4] = {
    { -0xc0000, -0x300000, 0 },
    { 0xc0000, -0x300000, 0 },
    { 0xc0000, 0, 0 },
    { -0xc0000, 0, 0 }
};
BrqPolygon g_brqWaveTrailFaces[1] = { { { 0x10000, 0, 0 }, { 0, 1, 2, 3 } } };
BrqMeshData g_brq_wave_trail_mesh[1] = { { 0x600000, g_brqWaveTrailPoints, 4, g_brqWaveTrailFaces, 1, &g_brqBillboardMaterials[1], NULL } };

GouraudQuad g_brq_status_dark_shade[1] = { { { 0xffff, 0xc350, 0xffff, 0xc350 } } };
GouraudQuad g_brq_status_light_shade[1] = { { { 0xffff, 0xe3f8, 0xffff, 0xe3f8 } } };
GouraudQuad g_brq_status_white_shade[1] = { { { BRQ_RGB15_WHITE, BRQ_RGB15_WHITE, BRQ_RGB15_WHITE, BRQ_RGB15_WHITE } } };
GouraudQuad *g_brq_status_shades[5] = {
    &g_brq_status_dark_shade[0], &g_brq_status_light_shade[0], &g_brq_status_white_shade[0],
    &g_brq_status_light_shade[0], &g_brq_status_dark_shade[0]
};
Vec3Fx g_brqOrbitPoints[4] = {
    { -0xf0000, -0x120000, 0 },
    { 0xf0000, -0x120000, 0 },
    { 0xf0000, 0x120000, 0 },
    { -0xf0000, 0x120000, 0 }
};
BrqMaterial g_brqOrbitMaterials[3] = {
    { 0x0304, 0x052c, 0xa108, 0 }, { 0x0304, 0x052c, 0xb18c, 0 },
    { 0x0304, 0x052c, 0xc210, 0 }
};
BrqMeshData g_brq_status_pivot_mesh[5] = {
    { 0, g_brqOrbitPoints, 4, g_brqBillboardFaces, 1, g_brqOrbitMaterials, NULL },
    { 0, g_brqOrbitPoints, 4, g_brqBillboardFaces, 1, &g_brqOrbitMaterials[1], NULL },
    { 0, g_brqOrbitPoints, 4, g_brqBillboardFaces, 1, &g_brqOrbitMaterials[2], NULL },
    { 0, g_brqOrbitPoints, 4, g_brqBillboardFaces, 1, &g_brqOrbitMaterials[1], NULL },
    { 0, g_brqOrbitPoints, 4, g_brqBillboardFaces, 1, g_brqOrbitMaterials, NULL }
};

Vec3Fx g_brqStatusPoints[24] = {
    { 0xd153f, 0x19dde0, 0 },
    { 0x241dab, 0x1f2cac, 0 },
    { 0x140af4, 0x2d0c63, 0 },
    { 0x7a346, 0x2a5872, 0 },
    { -0xd153f, 0x19dde0, 0 },
    { -0x7a346, 0x2a5872, 0 },
    { -0x241dab, 0x1f2cac, 0 },
    { -0x140af4, 0x2d0c63, 0 },
    { 0xf807c, 0x8f18f, 0 },
    { 0x2d092a, 0xb2041, 0 },
    { -0xf807c, 0x8f18f, 0 },
    { -0x2d092a, 0xb2041, 0 },
    { 0xf807c, -0x8f18f, 0 },
    { 0x2d092a, -0xb2041, 0 },
    { -0xf807c, -0x8f18f, 0 },
    { -0x2d092a, -0xb2041, 0 },
    { 0xd153f, -0x19dde0, 0 },
    { 0x241dab, -0x1f2cac, 0 },
    { -0xd153f, -0x19dde0, 0 },
    { -0x241dab, -0x1f2cac, 0 },
    { 0x7a346, -0x2a5872, 0 },
    { 0x140af4, -0x2d0c63, 0 },
    { -0x7a346, -0x2a5872, 0 },
    { -0x140af4, -0x2d0c63, 0 }
};
BrqPolygon g_brqStatusFaces[15] = {
    { { 0, 0, -0x10000 }, { 0, 1, 2, 3 } },
    { { 0, 0, -0x10000 }, { 4, 0, 3, 5 } },
    { { 0, 0, -0x10000 }, { 6, 4, 5, 7 } },
    { { 0, 0, -0x10000 }, { 8, 9, 1, 0 } },
    { { 0, 0, -0x10000 }, { 10, 8, 0, 4 } },
    { { 0, 0, -0x10000 }, { 11, 10, 4, 6 } },
    { { 0, 0, -0x10000 }, { 12, 13, 9, 8 } },
    { { 0, 0, -0x10000 }, { 14, 12, 8, 10 } },
    { { 0, 0, -0x10000 }, { 15, 14, 10, 11 } },
    { { 0, 0, -0x10000 }, { 16, 17, 13, 12 } },
    { { 0, 0, -0x10000 }, { 18, 16, 12, 14 } },
    { { 0, 0, -0x10000 }, { 19, 18, 14, 15 } },
    { { 0, 0, -0x10000 }, { 20, 21, 17, 16 } },
    { { 0, 0, -0x10000 }, { 22, 20, 16, 18 } },
    { { 0, 0, -0x10000 }, { 23, 22, 18, 19 } }
};
BrqMaterial g_brqStatusMaterials[15] = {
    { 0x0305, 0x0428, 0x8360, 0 }, { 0x0305, 0x0428, 0x8360, 0 },
    { 0x0305, 0x0428, 0x8360, 0 }, { 0x0305, 0x0428, 0x8360, 0 },
    { 0x0305, 0x0428, 0x8360, 0 }, { 0x0305, 0x0428, 0x8360, 0 },
    { 0x0305, 0x0428, 0x8360, 0 }, { 0x0305, 0x0428, 0x8360, 0 },
    { 0x0305, 0x0428, 0x8360, 0 }, { 0x0305, 0x0428, 0x8360, 0 },
    { 0x0305, 0x0428, 0x8360, 0 }, { 0x0305, 0x0428, 0x8360, 0 },
    { 0x0305, 0x0428, 0x8360, 0 }, { 0x0305, 0x0428, 0x8360, 0 },
    { 0x0305, 0x0428, 0x8360, 0 }
};
BrqMeshData g_brq_status_effect_mesh[1] = { { 0, g_brqStatusPoints, 24, g_brqStatusFaces, 15, g_brqStatusMaterials, NULL } };
