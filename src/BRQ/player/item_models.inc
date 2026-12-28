/* Inventory item billboards, throw speeds and collision shapes. */
#include "baroque/brq_object.h"

#include "baroque/brq_render.h"

Vec3Fx g_brqItemQuads[15][4] = {
    {
        { 0x180000, -0x100000, 0 }, { -0x180000, -0x100000, 0 },
        { -0x180000, 0, 0 }, { 0x180000, 0, 0 }
    },
    {
        { 0x133333, -0xd3333, 0 }, { -0x133333, -0xd3333, 0 },
        { -0x133333, 0, 0 }, { 0x133333, 0, 0 }
    },
    {
        { 0x100000, -0x100000, 0 }, { -0x100000, -0x100000, 0 },
        { -0x100000, 0, 0 }, { 0x100000, 0, 0 }
    },
    {
        { 0x100000, -0xecccc, 0 }, { -0x100000, -0xecccc, 0 },
        { -0x100000, 0, 0 }, { 0x100000, 0, 0 }
    },
    {
        { 0x80000, -0xb9999, 0 }, { -0x80000, -0xb9999, 0 },
        { -0x80000, 0, 0 }, { 0x80000, 0, 0 }
    },
    {
        { 0x99999, -0xb9999, 0 }, { -0x99999, -0xb9999, 0 },
        { -0x99999, 0, 0 }, { 0x99999, 0, 0 }
    },
    {
        { 0x80000, -0xf9999, 0 }, { -0x80000, -0xf9999, 0 },
        { -0x80000, 0, 0 }, { 0x80000, 0, 0 }
    },
    {
        { 0x80000, -0xc6666, 0 }, { -0x80000, -0xc6666, 0 },
        { -0x80000, 0, 0 }, { 0x80000, 0, 0 }
    },
    {
        { 0x66666, -0x86666, 0 }, { -0x66666, -0x86666, 0 },
        { -0x66666, 0, 0 }, { 0x66666, 0, 0 }
    },
    {
        { 0x133333, -0xe0000, 0 }, { -0x133333, -0xe0000, 0 },
        { -0x133333, 0, 0 }, { 0x133333, 0, 0 }
    },
    {
        { 0xccccc, -0xb9999, 0 }, { -0xccccc, -0xb9999, 0 },
        { -0xccccc, 0, 0 }, { 0xccccc, 0, 0 }
    },
    {
        { 0x66666, -0xd3333, 0 }, { -0x66666, -0xd3333, 0 },
        { -0x66666, 0, 0 }, { 0x66666, 0, 0 }
    },
    {
        { 0x100000, -0x120000, 0 }, { -0x100000, -0x120000, 0 },
        { -0x100000, 0, 0 }, { 0x100000, 0, 0 }
    },
    {
        { 0x4cccc, -0x99999, 0 }, { -0x4cccc, -0x99999, 0 },
        { -0x4cccc, 0, 0 }, { 0x4cccc, 0, 0 }
    },
    {
        { 0xccccc, -0xc0000, 0 }, { -0xccccc, -0xc0000, 0 },
        { -0xccccc, 0, 0 }, { 0xccccc, 0, 0 }
    }
};
GouraudQuad g_brqItemColors = { { 0xad6b, 0xad6b, 0xad6b, 0xad6b } };
BrqPolygon g_brqItemFace = { { 0, 0, -FIXED_ONE }, { 1, 0, 3, 2 } };
BrqMaterial g_brqItemMaterial = { 0x1080, 0x048c, 0, 0 };
GouraudQuad *g_brqItemShades[1] = { &g_brqItemColors };

#define ITEM_MESH(index, radius) \
    { radius, g_brqItemQuads[index], 4, &g_brqItemFace, 1, \
      &g_brqItemMaterial, g_brqItemShades }

BrqMeshData g_brq_item_meshes[15] = {
    ITEM_MESH(0, 0x481c6a), ITEM_MESH(1, 0x3a3fdf),
    ITEM_MESH(2, 0x389189), ITEM_MESH(3, 0x367d0e),
    ITEM_MESH(4, 0x233a51), ITEM_MESH(5, 0x25a4a2),
    ITEM_MESH(6, 0x2bd446), ITEM_MESH(7, 0x24e446),
    ITEM_MESH(8, 0x1a669a), ITEM_MESH(9, 0x3b67c8),
    ITEM_MESH(10, 0x2b2f83), ITEM_MESH(11, 0x24ac98),
    ITEM_MESH(12, 0x3c353f), ITEM_MESH(13, 0x10f879),
    ITEM_MESH(14, 0x2bdd07)
};
Vec3Fx g_brq_item_model_scales = { 0, 0, 0 };

Uint16 g_brq_launch_parameters[14] = {
    320, 96, 320, 80, 112, 128, 160,
    64, 48, 144, 192, 32, 69, 336
};
BrqBounds g_brqItemBounds[14] = {
    { 0x1e0000, -0x100000, 0 },
    { 0x180000, -0x100000, 0 },
    { 0x140000, -0x100000, 0 },
    { 0x140000, -0x100000, 0 },
    { 0xa0000, -0x100000, 0 },
    { 0xc0000, -0x100000, 0 },
    { 0xa0000, -0x100000, 0 },
    { 0xa0000, -0x100000, 0 },
    { 0x80000, -0x100000, 0 },
    { 0x180000, -0x100000, 0 },
    { 0x100000, -0x100000, 0 },
    { 0x80000, -0x100000, 0 },
    { 0x140000, -0x100000, 0 },
    { 0xa0000, -0x100000, 0 }
};

BrqShape g_brq_item_shapes[14] = {
    { 0x1e0000, &g_brqItemBounds[0], { 0 } },
    { 0x180000, &g_brqItemBounds[1], { 0 } },
    { 0x140000, &g_brqItemBounds[2], { 0 } },
    { 0x140000, &g_brqItemBounds[3], { 0 } },
    { 0xa0000, &g_brqItemBounds[4], { 0 } },
    { 0xc0000, &g_brqItemBounds[5], { 0 } },
    { 0xa0000, &g_brqItemBounds[6], { 0 } },
    { 0xa0000, &g_brqItemBounds[7], { 0 } },
    { 0x80000, &g_brqItemBounds[8], { 0 } },
    { 0x180000, &g_brqItemBounds[9], { 0 } },
    { 0x100000, &g_brqItemBounds[10], { 0 } },
    { 0x80000, &g_brqItemBounds[11], { 0 } },
    { 0x140000, &g_brqItemBounds[12], { 0 } },
    { 0x140000, &g_brqItemBounds[13], { 0 } }
};
