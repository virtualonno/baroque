#include "baroque/brq_internal.h"
#include "baroque/brq_render.h"
#include "baroque/brq_player.h"
#include "baroque/render.h"
#include "baroque/sys.h"

/* 060725c8 */
void brq_update_visible_tiles(Vec3Fx *light, Vec3Fx *angles)
{
    Vec3Fx delta, pos, eye;
    Sint16 x, z, left, right, top, bottom, col, row;
    Fixed32 start, distance, dot;
    struct { Uint32 *address; } cell;
    Uint32 tile;
    union { Uint32 word; Uint8 bytes[4]; } entry;
    BrqModelShades shades;

    brq_reset_shade_cache();
    x = MTH_FixedToInt(light->x + 0x10000000) / 128;
    z = -MTH_FixedToInt(light->z - 0x10000000) / 128;
    eye.x = light->x + MTH_Mul(g_aaa_eye_forward.x, g_aaa_shading_mode + g_aaa_camera_z - 0x96aed5);
    eye.y = light->y + MTH_Mul(g_aaa_eye_forward.y, g_aaa_shading_mode + g_aaa_camera_z - 0x96aed5);
    eye.z = light->z + MTH_Mul(g_aaa_eye_forward.z, g_aaa_shading_mode + g_aaa_camera_z - 0x96aed5);
    /* Clip the 11 by 11 neighborhood to the map before testing the view cone. */
    left = x - 5;
    right = x + 5;
    top = z - 5;
    bottom = z + 5;
    start = MTH_IntToFixed((Sint16)(left * 128)) - 0xfc00000;
    pos.y = 0;
    pos.z = 0xfc00000 - MTH_IntToFixed((Sint16)(top * 128));
    for (row = top; row <= bottom; pos.z -= 0x800000, row++) {
        if (row < 0 || row >= 64)
            continue;
        pos.x = start;
        for (col = left; col <= right; pos.x += 0x800000, col++) {
            if (col < 0 || col >= 64)
                continue;
            cell.address = &g_brq_floor_grid[row * 64 + col];
            entry.word = *cell.address;
            tile = entry.bytes[3];  /* Low byte on the big-endian SH. */
            if (tile == 255)
                continue;
            delta.x = pos.x - eye.x;
            delta.y = -0x400000 - eye.y;
            delta.z = pos.z - eye.z;
            distance = MTH_Normalize(&delta, &delta) - 0x96aed5;
            dot = MTH_Dot(&g_aaa_eye_forward, &delta);
            if (distance > 0x335c28f || distance < -0x400000 - g_aaa_camera_z || dot <= 0xd918)
                continue;
            if (tile <= 235) {
                shades = brq_tile_shades(cell.address, BRQ_PLAYER->flags & 0x400000);
                brq_draw_tile_model(&g_brq_fixtures->tiles[tile], NULL, &pos, entry.word & 0xc000, shades);
                if ((entry.word & 0xf00) == 0x100) {
                    entry.word &= 0x3000;
                    entry.word <<= 2;
                    brq_draw_tile_model(&g_brq_fixtures->models[19], NULL, &pos, entry.word, NULL);
                }
            } else {
                aaa_submit_scene(NULL, &g_brq_fixtures->models[tile - 236], &g_brq_tile_angles, &pos,
                                 NULL, 231, 133, NULL);
            }
        }
    }
}
