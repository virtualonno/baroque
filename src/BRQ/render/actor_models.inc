/* Actor-render data: sprite parts, an 18-vertex floor-item mesh, 52 Q16
 * scale words, eight X/Z probe pairs, and length-prefixed scale keyframes. */
#include "baroque/brq_vram.h"
#include "baroque/brq_render.h"

Vec3Fx g_brq_actor_draw_angles = { 0xc00000, 0, 0 };
Vec3Fx g_brq_actor_alt_angles = { 0xc00000, 0, 0 };
Uint32 g_brq_actor_palette_offsets[2] = { 0x1bc0, 0x30000 };
BrqSpritePart g_brq_actor_sprite_parts[6] = {
    { 0x0000, 64, 88, 0 },
    { 0x0b00, 40, 40, 1 },
    { 0x0e20, 16, 32, 1 },
    { 0x0f20, 24, 64, 1 },
    { 0x1220, 56, 88, 2 },
    { 0x0000, 0, 0, 0 }
};

Vec3Fx g_brqFloorItemPoints[18] = {
    { 0x100000, -0x2c0000, 0 },
    { -0x100000, -0x2c0000, 0 },
    { -0x100000, 0, 0 },
    { 0x100000, 0, 0 },
    { 0xb8000, -0x380000, 0 },
    { -0x88000, -0x380000, 0 },
    { -0x88000, -0x240000, 0 },
    { 0xb8000, -0x240000, 0 },
    { -0x88000, -0x2c0000, 0 },
    { -0x108000, -0x2c0000, 0 },
    { -0x108000, -0x1c0000, 0 },
    { -0x88000, -0x1c0000, 0 },
    { 0x80000, -0x200000, 0 },
    { -0x40000, -0x200000, 0 },
    { -0x40000, 0, 0 },
    { 0x80000, 0, 0 },
    { -0xc0000, -0x2c0000, 0 },
    { -0xc0000, 0, 0 }
};
GouraudQuad g_brq_floor_item_shade[1] = { { { 0xa529, 0xa108, 0xa529, 0xa94a } } };
BrqPolygon g_brqFloorItemFaces[5] = {
    { { 0, 0, BRQ_FACE_NORMAL_NEGATIVE_Z }, { 1, 0, 3, 2 } },
    { { 0, 0, BRQ_FACE_NORMAL_NEGATIVE_Z }, { 5, 4, 7, 6 } },
    { { 0, 0, BRQ_FACE_NORMAL_NEGATIVE_Z }, { 9, 8, 11, 10 } },
    { { 0, 0, BRQ_FACE_NORMAL_NEGATIVE_Z }, { 13, 12, 15, 14 } },
    { { 0, 0, BRQ_FACE_NORMAL_NEGATIVE_Z }, { 16, 0, 3, 17 } }
};
BrqMaterial g_brqFloorItemMaterials[5] = {
    { 0x1100, 0x048c, 0, 0 }, { 0x1700, 0x048c, 1, 1 },
    { 0x1700, 0x048c, 2, 2 }, { 0x1700, 0x048c, 3, 3 },
    { 0x1700, 0x048c, 4, 4 }
};
GouraudQuad *g_brq_floor_item_shades[5] = {
    &g_brq_floor_item_shade[0], &g_brq_floor_item_shade[0], &g_brq_floor_item_shade[0],
    &g_brq_floor_item_shade[0], &g_brq_floor_item_shade[0]
};
BrqMeshData g_brq_floor_item_mesh[1] = { { 0, g_brqFloorItemPoints, 18, g_brqFloorItemFaces, 5, g_brqFloorItemMaterials, g_brq_floor_item_shades } };

/* Two scale factors per type, followed by X/Z tile probes. */
Fixed32 g_brq_actor_scales[BRQ_ACTOR_SCALE_COUNT] = {
    0x10000, 0x10000, 0x10000, 0x10000, 0x18000, 0x10000,
    0x10000, 0x10000, 0x10000, 0x10000, 0x10000, 0x10000,
    0x10000, 0x10000, 0x10000, 0x10000, 0x10000, 0x10000,
    0x10000, 0x10000, 0x10000, 0x10000, 0x10000, 0x10000,
    0x10000, 0x10000, 0x10000, 0x10000, 0x10000, 0x10000,
    0x20000, 0x20000, 0x10000, 0x10000, 0x10000, 0x10000,
    0x10000, 0x10000, 0x10000, 0x10000, 0x10000, 0x10000,
    0x10000, 0x10000, 0x04ccc, 0x04ccc, 0x10000, 0x0b333,
    0x0b333, 0x0b333, 0x08000, 0x08000
};
Fixed32 g_brq_tile_probe_offsets[BRQ_TILE_PROBE_OFFSET_COUNT] = {
    0, 0x800000, 0x800000, 0,
    0, -0x800000, -0x800000, 0,
    0x800000, 0x800000, 0x800000, -0x800000,
    -0x800000, -0x800000, -0x800000, 0x800000
};

/* Each animation starts with its length, followed by duration/scale pairs. */
Fixed32 g_brq_scale_sequence[17] = {
    8, 10, 0x10000, 3, 0x0fd70,
    3, 0x0fae1, 3, 0x0f851, 10,
    0x0f5c2, 3, 0x0f851, 3, 0x0fae1,
    3, 0x0fd70
};
Fixed32 g_brq_short_scale_sequence[9] = {
    4, 20, 0x10000, 10, 0x0fd70,
    20, 0x0fae1, 10, 0x0fd70
};

/* First-contact notices are declared by baroque/brq_render.h. */
Uint32 *g_brq_contact_messages[28] = {
    g_brq_contact_msg_0, g_brq_contact_msg_1, g_brq_contact_msg_2, g_brq_contact_msg_3,
    g_brq_contact_msg_4, NULL, g_brq_contact_msg_6, g_brq_contact_msg_6,
    g_brq_contact_msg_8, g_brq_contact_msg_9, g_brq_contact_msg_10, g_brq_contact_msg_11,
    g_brq_contact_msg_12, g_brq_contact_msg_13, g_brq_contact_msg_14, g_brq_contact_msg_15,
    g_brq_contact_msg_16, NULL, g_brq_contact_msg_6, g_brq_contact_msg_6,
    NULL, NULL, NULL, NULL,
    NULL, g_brq_contact_msg_6, NULL, NULL
};

/* Tilt pairs, defeat sounds and (scale X, scale Y, rise) keyframes. */
Fixed32 g_brq_knockback_offsets[12] = {
    0x20000, 0, 0, 0x20000,
    0xfe0000, 0, 0, 0xfe0000,
    0, 0, -0x00001, -0x00001
};
Uint16 g_brqFadeSoundBase = 0;
Uint16 g_brq_fade_sounds[51] = {
    0x1001, 0x0000, 0x1102, 0x0000, 0x1202, 0x0000, 0x1302, 0x0000,
    0x1400, 0x0000, 0x1500, 0x0000, 0x1602, 0x0000, 0x1701, 0x0000,
    0x1801, 0x0000, 0x1903, 0x0000, 0x1a03, 0x0000, 0x1b00, 0x0000,
    0x1c02, 0x0000, 0x1d00, 0x0000, 0x1e00, 0x0000, 0x1f01, 0x0000,
    0x2000, 0x0000, 0x2100, 0x0000, 0x2202, 0x0000, 0x2300, 0x0000,
    0x2401, 0x0000, 0x0f03, 0x0000, 0xaaa4, 0x0000, 0x1202, 0x0000,
    0x1801, 0x0000, 0x2100
};
Fixed32 g_brq_fade_offsets[39] = {
    0x11999, 0x0e666, 0,
    0x14ccc, 0x0b333, 0,
    0x13333, 0x0cccc, 0,
    0x10000, 0x10000, 0,
    0x0b333, 0x13333, 0,
    0x06666, 0x16666, 0,
    0, 0x19999, 0,
    0, 0x16666, 0xa0000,
    0, 0x13333, 0xa0000,
    0, 0x10000, 0xb0000,
    0, 0x0b333, 0xb0000,
    0, 0x06666, 0xd0000,
    0, 0, 0xd0000
};
Fixed32 g_brq_fade_positions[138] = {
    0x0e666, 0x11999, 0,
    0x0cccc, 0x13333, 0,
    0x0e666, 0x11999, 0,
    0x10000, 0x10000, 0,
    0x11999, 0x0e666, 0,
    0x13333, 0x0cccc, 0,
    0x11999, 0x0e666, 0,
    0x10000, 0x10000, 0,
    0x0e666, 0x11999, 0,
    0x0cccc, 0x13333, 0,
    0x0b333, 0x14ccc, 0,
    0x0cccc, 0x13333, 0,
    0x0e666, 0x11999, 0,
    0x10000, 0x10000, 0,
    0x11999, 0x0e666, 0,
    0x13333, 0x0cccc, 0,
    0x14ccc, 0x0b333, 0,
    0x13333, 0x0cccc, 0,
    0x11999, 0x0e666, 0,
    0x10000, 0x10000, 0,
    0x0e666, 0x11999, 0,
    0x0cccc, 0x13333, 0,
    0x0b333, 0x14ccc, 0,
    0x09999, 0x18000, 0,
    0x0b333, 0x14ccc, 0,
    0x0cccc, 0x13333, 0,
    0x0e666, 0x11999, 0,
    0x10000, 0x10000, 0,
    0x11999, 0x0e666, 0,
    0x13333, 0x0cccc, 0,
    0x14ccc, 0x0b333, 0,
    0x18000, 0x09999, 0,
    0x14ccc, 0x0b333, 0,
    0x13333, 0x0cccc, 0,
    0x11999, 0x0e666, 0,
    0x10000, 0x10000, 0,
    0, 0, 0,
    0x0b333, 0x13333, 0,
    0x06666, 0x16666, 0,
    0, 0x19999, 0,
    0, 0x16666, 0xa0000,
    0, 0x13333, 0xa0000,
    0, 0x10000, 0xa0000,
    0, 0x0b333, 0xa0000,
    0, 0x06666, 0xa0000,
    0, 0, 0xa0000
};
