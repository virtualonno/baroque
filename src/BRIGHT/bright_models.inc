#include "baroque/bright.h"

/* 3D geometry, Gouraud shading tables, and texture pack descriptors. */

/* Calibration target quad texture metadata */
static BrightTargetTexHeader s_target_tex_header = {
    0x00004000UL, 1U
};

static BrightTargetTexEntry s_target_tex_entries[2] = {
    { 0x00000000UL, 128U, 128U, { 0, 0, 0, 0 } },
    { 0x00002000UL, 128U, 128U, { 0, 0, 0, 0 } }
};

/* Calibration target quad vertices, Gouraud color, polygon, and attributes */
static Vec3Fx s_target_verts_0[4] = {
    { 0x00400000L, -0x00400000L, 0 },
    { -0x00400000L, -0x00400000L, 0 },
    { -0x00400000L, 0x00400000L, 0 },
    { 0x00400000L, 0x00400000L, 0 }
};

static Vec3Fx s_target_verts_1[4] = {
    { 0x00400000L, -0x00400000L, 0 },
    { -0x00400000L, -0x00400000L, 0 },
    { -0x00400000L, 0x00400000L, 0 },
    { 0x00400000L, 0x00400000L, 0 }
};

static GouraudQuad s_target_gouraud =
    { { 0x98C6U, 0x98C6U, 0x98C6U, 0x98C6U } };

static BrightPolygon s_target_poly =
    { { 0, 0, -0x00010000L }, { 1, 0, 3, 2 } };

static BrightPolyAttr s_target_attr =
    { 0x1100U, 0x048CU, 0, 0 };

static const GouraudQuad *s_target_gouraud_ptrs[1] = {
    &s_target_gouraud
};

/* Target meshes (0x0605ACB0, 0x0605ACCC) and hidden test descriptors (0x0605ACE8) */
BrightTargetMesh g_bright_target_mesh_0 = {
    0, s_target_verts_0, 4U, &s_target_poly, 1U,
    &s_target_attr, s_target_gouraud_ptrs
};

BrightTargetMesh g_bright_target_mesh_1 = {
    0, s_target_verts_1, 4U, &s_target_poly, 1U,
    &s_target_attr, s_target_gouraud_ptrs
};

BrightHiddenObj g_bright_hidden_objs[2] = {
    { 5U, &s_target_tex_entries[0], &g_bright_target_mesh_0, (Sint32)0xFF000000L, { 0, 0 } },
    { 5U, &s_target_tex_entries[1], &g_bright_target_mesh_1, (Sint32)0xFF000000L, { 0, 0 } }
};

/* Main texture pack header (0x0605AD18) and 25 texture descriptors (0x0605AD60) */
BrightTexHeader g_bright_tex_header = {
    0x0001A108UL, 25U,
    g_bright_tex_entries, 25U,
    NULL, &g_bright_scene,
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

BrightTexEntry g_bright_tex_entries[25] = {
    { 0x00000000UL, 128U, 128U },
    { 0x00002000UL, 128U, 128U },
    { 0x00004000UL, 128U, 128U },
    { 0x00006000UL,  64U,  64U },
    { 0x00006800UL, 128U, 128U },
    { 0x00008800UL,  48U,  48U },
    { 0x00008C80UL, 128U,  64U },
    { 0x00009C80UL, 128U,  64U },
    { 0x0000AC80UL,  64U,  32U },
    { 0x0000B080UL,   8U,   1U },
    { 0x0000B084UL,   8U,   1U },
    { 0x0000B088UL, 128U,  66U },
    { 0x0000C108UL, 128U,  64U },
    { 0x0000D108UL,  64U,  32U },
    { 0x00000000UL,   0U,   0U },
    { 0x0000D508UL, 128U,  72U },
    { 0x0000E708UL, 128U, 128U },
    { 0x00010708UL, 128U, 128U },
    { 0x00012708UL, 128U,  80U },
    { 0x00013B08UL, 128U,  32U },
    { 0x00014308UL, 128U,  80U },
    { 0x00000000UL,   0U,   0U },
    { 0x00015708UL, 128U, 128U },
    { 0x00017708UL,  40U, 128U },
    { 0x00018108UL, 128U, 128U }
};

/* 3D corridor scene vertices (0x0605AE28..0x0605B0C7) */
static Vec3Fx s_corridor_verts_0[15] = {
    { 0x00300000L, 0, -0x00400000L },
    { 0x00300000L, 0, 0 },
    { 0x00400000L, 0, 0 },
    { 0x00400000L, 0, -0x00400000L },
    { 0x00300000L, 0, 0x00400000L },
    { 0x00400000L, 0, 0x00400000L },
    { -0x00300000L, 0, 0x00400000L },
    { -0x00300000L, 0, 0 },
    { -0x00400000L, 0, 0 },
    { -0x00400000L, 0, 0x00400000L },
    { -0x00300000L, 0, -0x00400000L },
    { -0x00400000L, 0, -0x00400000L },
    { 0, 0, 0x00400000L },
    { 0, 0, 0 },
    { 0, 0, -0x00400000L }
};

static Vec3Fx s_corridor_verts_1[24] = {
    { 0x00050000L, 0, 0x000F0000L },
    { 0x00050000L, 0, -0x000F0000L },
    { 0x000F0000L, 0, -0x000A0000L },
    { 0x000F0000L, 0, 0x000A0000L },
    { -0x00050000L, 0, 0x000F0000L },
    { -0x00050000L, 0, -0x000F0000L },
    { -0x000F0000L, 0, 0x000A0000L },
    { -0x000F0000L, 0, -0x000A0000L },
    { 0x00050000L, 0, -0x00400000L },
    { -0x00050000L, 0, -0x00400000L },
    { 0x00050000L, 0, 0x00400000L },
    { -0x00050000L, 0, 0x00400000L },
    { 0x000F0000L, 0, 0x00400000L },
    { 0x000F0000L, 0, -0x00400000L },
    { -0x00400000L, 0, -0x000A0000L },
    { -0x00400000L, 0, 0x000A0000L },
    { -0x000F0000L, 0, 0x00400000L },
    { 0x00400000L, 0, 0x000A0000L },
    { 0x00400000L, 0, -0x000A0000L },
    { -0x000F0000L, 0, -0x00400000L },
    { 0x00400000L, 0, 0x00400000L },
    { 0x00400000L, 0, -0x00400000L },
    { -0x00400000L, 0, -0x00400000L },
    { -0x00400000L, 0, 0x00400000L }
};

static Vec3Fx s_corridor_verts_2[8] = {
    { -0x000A0000L, -0x00020000L, 0x000A0000L },
    { 0x000A0000L, -0x00020000L, 0x000A0000L },
    { 0x000A0000L, -0x00020000L, 0x00320000L },
    { -0x000A0000L, -0x00020000L, 0x00320000L },
    { -0x000A0000L, -0x00020000L, -0x000A0000L },
    { 0x000A0000L, -0x00020000L, -0x000A0000L },
    { -0x000A0000L, -0x00020000L, -0x00320000L },
    { 0x000A0000L, -0x00020000L, -0x00320000L }
};

static Vec3Fx s_corridor_verts_3[9] = {
    { 0x00400000L, -0x00400000L, 0 },
    { 0, -0x00400000L, 0 },
    { 0, -0x00800000L, 0 },
    { 0x00400000L, -0x00800000L, 0 },
    { -0x00400000L, -0x00400000L, 0 },
    { -0x00400000L, -0x00800000L, 0 },
    { 0, 0, 0 },
    { 0x00400000L, 0, 0 },
    { -0x00400000L, 0, 0 }
};

/* 3D corridor Gouraud palette (0x0605B0C8) and per-mesh pointer tables */
static GouraudQuad s_corridor_gourauds[14] = {
    { { 0xB9F0U, 0xBA12U, 0xA96CU, 0xA96CU } },
    { { 0xBA12U, 0xB9F0U, 0xA96CU, 0xA96CU } },
    { { 0xB1D0U, 0xCA96U, 0x98E8U, 0x98E8U } },
    { { 0xCA96U, 0xB1D0U, 0x98E8U, 0x98E8U } },
    { { 0x990AU, 0x990AU, 0x990AU, 0x990AU } },
    { { 0xADAFU, 0xADAFU, 0x990AU, 0x990AU } },
    { { 0x8044U, 0xADAFU, 0xADAFU, 0x8044U } },
    { { 0xADAFU, 0x8044U, 0x8044U, 0xADAFU } },
    { { 0xADAFU, 0xADAFU, 0x8044U, 0x8044U } },
    { { 0xC210U, 0xC210U, 0x8842U, 0x8842U } },
    { { 0xC210U, 0xC210U, 0xC210U, 0xC210U } },
    { { 0x8024U, 0x8024U, 0x90A6U, 0x90A6U } },
    { { 0x90A6U, 0x90A6U, 0x8864U, 0x990AU } },
    { { 0x90A6U, 0x90A6U, 0x990AU, 0x8864U } }
};

static const GouraudQuad *s_corridor_gptrs_0[8] = {
    &s_corridor_gourauds[0], &s_corridor_gourauds[1], &s_corridor_gourauds[0], &s_corridor_gourauds[1],
    &s_corridor_gourauds[2], &s_corridor_gourauds[3], &s_corridor_gourauds[3], &s_corridor_gourauds[2]
};

static const GouraudQuad *s_corridor_gptrs_1[15] = {
    &s_corridor_gourauds[4], &s_corridor_gourauds[4], &s_corridor_gourauds[4], &s_corridor_gourauds[4],
    &s_corridor_gourauds[4], &s_corridor_gourauds[5], &s_corridor_gourauds[5], &s_corridor_gourauds[6],
    &s_corridor_gourauds[5], &s_corridor_gourauds[7], &s_corridor_gourauds[5], &s_corridor_gourauds[8],
    &s_corridor_gourauds[8], &s_corridor_gourauds[8], &s_corridor_gourauds[8]
};

static const GouraudQuad *s_corridor_gptrs_2[3] = {
    &s_corridor_gourauds[9], &s_corridor_gourauds[10], &s_corridor_gourauds[9]
};

static const GouraudQuad *s_corridor_gptrs_3[4] = {
    &s_corridor_gourauds[11], &s_corridor_gourauds[11], &s_corridor_gourauds[12], &s_corridor_gourauds[13]
};

/* 3D corridor polygon and attribute tables (0x0605B1B0..0x0605B4F7) */
static BrightPolyAttr s_corridor_attrs_3[4] = {
    { 0x0520U, 0x048CU, 0, 0 },
    { 0x0520U, 0x048CU, 0, 0 },
    { 0x0500U, 0x048CU, 0, 0 },
    { 0x0500U, 0x048CU, 0, 0 }
};

static BrightPolygon s_corridor_polys_0[8] = {
    { { 0, -0x00010000L, 0 }, { 0, 1, 2, 3 } },
    { { 0, -0x00010000L, 0 }, { 1, 4, 5, 2 } },
    { { 0, -0x00010000L, 0 }, { 6, 7, 8, 9 } },
    { { 0, -0x00010000L, 0 }, { 7, 10, 11, 8 } },
    { { 0, -0x00010000L, 0 }, { 12, 13, 7, 6 } },
    { { 0, -0x00010000L, 0 }, { 13, 14, 10, 7 } },
    { { 0, -0x00010000L, 0 }, { 13, 12, 4, 1 } },
    { { 0, -0x00010000L, 0 }, { 14, 13, 1, 0 } }
};

static BrightPolyAttr s_corridor_attrs_0[8] = {
    { 0x0500U, 0x048CU, 12, 12 },
    { 0x0500U, 0x048CU, 12, 12 },
    { 0x0500U, 0x048CU, 12, 12 },
    { 0x0500U, 0x048CU, 12, 12 },
    { 0x0500U, 0x048CU, 6, 6 },
    { 0x0500U, 0x048CU, 6, 6 },
    { 0x0500U, 0x048CU, 6, 6 },
    { 0x0500U, 0x048CU, 6, 6 }
};

static BrightPolygon s_corridor_polys_1[15] = {
    { { 0, 0x00010000L, 0 }, { 2, 3, 0, 1 } },
    { { 0, 0x00010000L, 0 }, { 1, 0, 4, 5 } },
    { { 0, 0x00010000L, 0 }, { 5, 4, 6, 7 } },
    { { 0, 0x00010000L, 0 }, { 8, 1, 5, 9 } },
    { { 0, 0x00010000L, 0 }, { 0, 10, 11, 4 } },
    { { 0, 0x00010000L, 0 }, { 10, 0, 3, 12 } },
    { { 0, 0x00010000L, 0 }, { 1, 8, 13, 2 } },
    { { 0, 0x00010000L, 0 }, { 14, 7, 6, 15 } },
    { { 0, 0x00010000L, 0 }, { 4, 11, 16, 6 } },
    { { 0, 0x00010000L, 0 }, { 2, 18, 17, 3 } },
    { { 0, 0x00010000L, 0 }, { 9, 5, 7, 19 } },
    { { 0, 0x00010000L, 0 }, { 12, 3, 17, 20 } },
    { { 0, 0x00010000L, 0 }, { 2, 13, 21, 18 } },
    { { 0, 0x00010000L, 0 }, { 19, 7, 14, 22 } },
    { { 0, 0x00010000L, 0 }, { 6, 16, 23, 15 } }
};

static BrightPolyAttr s_corridor_attrs_1[15] = {
    { 0x0300U, 0x048CU, 11, 11 },
    { 0x0300U, 0x048CU, 11, 11 },
    { 0x0300U, 0x048CU, 11, 11 },
    { 0x0300U, 0x048CU, 11, 11 },
    { 0x0300U, 0x048CU, 11, 11 },
    { 0x0300U, 0x048CU, 6, 6 },
    { 0x0300U, 0x048CU, 6, 6 },
    { 0x0300U, 0x048CU, 6, 6 },
    { 0x0300U, 0x048CU, 6, 6 },
    { 0x0300U, 0x048CU, 6, 6 },
    { 0x0300U, 0x048CU, 6, 6 },
    { 0x0300U, 0x048CU, 2, 2 },
    { 0x0300U, 0x048CU, 2, 2 },
    { 0x0300U, 0x048CU, 2, 2 },
    { 0x0300U, 0x048CU, 2, 2 }
};

static BrightPolygon s_corridor_polys_2[3] = {
    { { 0, 0x00010000L, 0 }, { 0, 1, 2, 3 } },
    { { 0, 0x00010000L, 0 }, { 4, 5, 1, 0 } },
    { { 0, 0x00010000L, 0 }, { 5, 4, 6, 7 } }
};

static BrightPolyAttr s_corridor_attrs_2[3] = {
    { 0x0500U, 0x048CU, 5, 5 },
    { 0x0500U, 0x048CU, 5, 5 },
    { 0x0500U, 0x048CU, 5, 5 }
};

static BrightPolygon s_corridor_polys_3[4] = {
    { { 0, 0, -0x00010000L }, { 2, 3, 0, 1 } },
    { { 0, 0, -0x00010000L }, { 5, 2, 1, 4 } },
    { { 0, 0, -0x00010000L }, { 1, 0, 7, 6 } },
    { { 0, 0, -0x00010000L }, { 4, 1, 6, 8 } }
};

/* 3D corridor meshes (0x0605B4F8..0x0605B587) */
static BrightCorridorMesh s_corridor_mesh_0 = {
    0x005A827BL, s_corridor_verts_0, 15U, s_corridor_polys_0, 8U,
    s_corridor_attrs_0, s_corridor_gptrs_0, { 0, 0 }
};

static BrightCorridorMesh s_corridor_mesh_1 = {
    0x005A827BL, s_corridor_verts_1, 24U, s_corridor_polys_1, 15U,
    s_corridor_attrs_1, s_corridor_gptrs_1, { 0, 0 }
};

static BrightCorridorMesh s_corridor_mesh_2 = {
    0x00330786L, s_corridor_verts_2, 8U, s_corridor_polys_2, 3U,
    s_corridor_attrs_2, s_corridor_gptrs_2, { 0, 0 }
};

static BrightCorridorMesh s_corridor_mesh_3 = {
    0x008F1BC0L, s_corridor_verts_3, 9U, s_corridor_polys_3, 4U,
    s_corridor_attrs_3, s_corridor_gptrs_3, { 0, 0 }
};

/* 3D corridor scene graph (0x0605B588..0x0605B61B) */
static BrightSceneNode s_corridor_nodes[5] = {
    { &s_corridor_mesh_3, { 0x00400000L, 0, 0 }, { 0, 0x00400000L, 0 } },
    { &s_corridor_mesh_1, { 0, -0x00800000L, 0 }, { 0, 0, 0 } },
    { &s_corridor_mesh_0, { 0, 0, 0 }, { 0, 0, 0 } },
    { &s_corridor_mesh_2, { 0, -0x00800000L, 0 }, { 0, 0, 0 } },
    { &s_corridor_mesh_3, { -0x00400000L, 0, 0 }, { 0, -0x00400000L, 0 } }
};

BrightScene g_bright_scene = {
    s_corridor_nodes, 5U
};
