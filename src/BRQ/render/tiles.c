#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "baroque/brq_render.h"

/* 06072908 */
void brq_draw_tile_model(BrqModel *model, Vec3Fx *angles, Vec3Fx *position,
                         Uint32 rotation, BrqModelShades shades)
{
    switch (rotation) {
    case BRQ_TILE_ROTATION_NORTH:
        g_brq_tile_angles.y = 0;
        break;
    case BRQ_TILE_ROTATION_EAST:
        g_brq_tile_angles.y = 0x400000;
        break;
    case BRQ_TILE_ROTATION_SOUTH:
        g_brq_tile_angles.y = 0x800000;
        break;
    case BRQ_TILE_ROTATION_WEST:
        g_brq_tile_angles.y = 0xc00000;
        break;
    }
    aaa_submit_scene(aaa_submit_mesh_node(0, NULL, &g_brq_tile_angles, position, NULL, 231, 133, 0, 0),
                     model, angles, NULL, 0, 231, 133, (const void *const *)shades);
    g_brq_tile_angles.y = 0;
}

/* 060729d0 */
void brq_draw_scaled_tile(BrqModel *model, Vec3Fx *angles, Vec3Fx *position,
                          Uint32 rotation, BrqModelShades shades, Fixed32 x, Fixed32 y, Fixed32 z)
{
    Vec3Fx scale;

    switch (rotation) {
    case BRQ_TILE_ROTATION_NORTH:
        g_brq_tile_angles.y = 0;
        break;
    case BRQ_TILE_ROTATION_EAST:
        g_brq_tile_angles.y = 0x400000;
        break;
    case BRQ_TILE_ROTATION_SOUTH:
        g_brq_tile_angles.y = 0x800000;
        break;
    case BRQ_TILE_ROTATION_WEST:
        g_brq_tile_angles.y = 0xc00000;
        break;
    }
    scale.x = x;
    scale.y = y;
    scale.z = z;
    aaa_submit_scene(aaa_submit_mesh_node(0, NULL, &g_brq_tile_angles, position, NULL, 231, 133, 0, 0),
                     model, angles, NULL, &scale, 231, 133, (const void *const *)shades);
    g_brq_tile_angles.y = 0;
}
