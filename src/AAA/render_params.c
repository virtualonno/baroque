/*
 * 3D renderer initialization, clip/projection/camera/lighting parameter
 * setters, Slave SH-2 cache-purge callbacks, and frame begin/end.
 */

#include "saturn/types.h"
#include "baroque/sys.h"
#include "baroque/render.h"

Fixed32 g_aaa_proj_min_y __attribute__((section(".cbss"))) = 0;
Uint32 g_aaa_fallback_bucket __attribute__((section(".cbss"))) = 0;
Fixed32 g_aaa_brightness_index_scale __attribute__((section(".b0"))) = 0;
Fixed32 g_aaa_far_depth_scale __attribute__((section(".b0"))) = 0;
Uint32 g_aaa_slave_projected_vertices[0x2000 / sizeof(Uint32)] __attribute__((section(".b1"))) = { 0 };
Sint16 g_aaa_screen_max_y __attribute__((section(".b1"))) = 0;
Uint32 g_aaa_merged_buckets[256] __attribute__((section(".b2"))) = { 0 };
Uint16 g_aaa_draw_count __attribute__((section(".b2"))) = 0;
Fixed32 g_aaa_light_z __attribute__((section(".b2"))) = 0;
Fixed32 g_aaa_camera_z __attribute__((section(".b2"))) = 0;
Fixed32 g_aaa_eye_light_z __attribute__((section(".b2"))) = 0;
Uint16 g_aaa_fog_shift __attribute__((section(".b2"))) = 0;
Fixed32 g_aaa_brightness_constant __attribute__((section(".b2"))) = 0;
Sint16 g_aaa_screen_center_y __attribute__((section(".b2"))) = 0;
Fixed32 g_aaa_camera_y __attribute__((section(".b2"))) = 0;
Fixed32 g_aaa_viewport_scale_x __attribute__((section(".b2"))) = 0;
Uint16 g_aaa_render_sync __attribute__((section(".b2"))) = 0;
RenderTransform g_aaa_camera_node __attribute__((section(".b3"))) = { 0 };
Fixed32 g_aaa_eye_light_x __attribute__((section(".b3"))) = 0;
Fixed32 g_aaa_relative_fog_depth __attribute__((section(".b3"))) = 0;
Fixed32 g_aaa_viewport_half_height __attribute__((section(".b3"))) = 0;
Fixed32 g_aaa_specular_scale __attribute__((section(".b3"))) = 0;
Sint16 g_aaa_clip_min_y __attribute__((section(".b3"))) = 0;
Sint16 g_aaa_screen_max_x __attribute__((section(".b3"))) = 0;
Fixed32 g_aaa_relative_near_z __attribute__((section(".b3"))) = 0;
Fixed32 g_aaa_proj_max_x __attribute__((section(".b4"))) = 0;
RenderTransform g_aaa_view_node __attribute__((section(".b5"))) = { 0 };
Fixed32 g_aaa_brightness_green __attribute__((section(".b5"))) = 0;

Uint32 aaa_get_render_version(void)
{
    return 194U;
}

void aaa_init_3d_system(void)
{
    TASK_InitLock(0);
    TASK_InitLock(1);
    TASK_InitSemaphore(2, 255);
    TASK_InitSemaphore(3, 0);
    TASK_InitLock(4);
    TASK_InitCondition(5);
    TASK_Schedule(aaa_render_worker_b, 0, 2);
    TASK_Schedule(aaa_render_worker_a, 0, 1);

    MTH_SetScale(FIXED_ONE, FIXED_ONE, FIXED_ONE, &g_aaa_camera_node.mtx.rot);
    g_aaa_camera_node.flags = 0U;
    g_aaa_camera_node.mesh = NULL;

    aaa_set_screen_center(160, 112);
    aaa_set_clip_x(-160, 159);
    aaa_set_clip_y(-112, 111);
    aaa_set_proj_scale_x((Fixed32)0xFF600000L, (Fixed32)0x009F0000L);
    aaa_set_proj_scale_y((Fixed32)0xFF900000L, (Fixed32)0x006F0000L);
    aaa_set_light_pos(0, 0, 0);
    aaa_set_camera_rot(0, 0, 0);
    aaa_set_shading_mode(0);
    aaa_set_camera_offset(0, 0, (Fixed32)0xFEEADF33L);
    aaa_set_z_range(0, 0x7FFF0000L);
    aaa_set_fog_depth(0x7FFF0000L, 0x7FFF);
    aaa_set_brightness_curve(FIXED_ONE, FIXED_ONE, FIXED_ONE, FIXED_ONE,
                             255, 255, FIXED_ONE);
    aaa_set_specular_scale(FIXED_ONE);

    g_aaa_command_end = g_aaa_command_cursor = AAA_CMD_BUF_BASE;
    *(Uint16 *)((Uint32)&g_aaa_render_sync | SATURN_UNCACHED_MASK) = 0U;
}

void aaa_purge_clip_x(void)
{
    CSH_Purge(&g_aaa_screen_min_x, 2);
    CSH_Purge(&g_aaa_screen_max_x, 2);
    TASK_Retire();
}

void aaa_set_clip_x(Sint16 min_x, Sint16 max_x)
{
    if (min_x < max_x) {
        g_aaa_clip_min_x = min_x;
        g_aaa_clip_max_x = max_x;
        g_aaa_screen_min_x = (Sint16)(min_x + g_aaa_screen_center_x);
        g_aaa_screen_max_x = (Sint16)(max_x + g_aaa_screen_center_x);
        g_aaa_viewport_half_width = MTH_Div(
            MTH_IntToFixed((Sint16)(max_x - min_x + 1)), 0x00020000L);
    }
    TASK_Schedule(aaa_purge_clip_x, 0, 2);
}

void aaa_purge_clip_y(void)
{
    CSH_Purge(&g_aaa_screen_min_y, 2);
    CSH_Purge(&g_aaa_screen_max_y, 2);
    TASK_Retire();
}

void aaa_set_clip_y(Sint16 min_y, Sint16 max_y)
{
    if (min_y < max_y) {
        g_aaa_clip_min_y = min_y;
        g_aaa_clip_max_y = max_y;
        g_aaa_screen_min_y = (Sint16)(min_y + g_aaa_screen_center_y);
        g_aaa_screen_max_y = (Sint16)(max_y + g_aaa_screen_center_y);
        g_aaa_viewport_half_height = MTH_Div(
            MTH_IntToFixed((Sint16)(max_y - min_y + 1)), 0x00020000L);
    }
    TASK_Schedule(aaa_purge_clip_y, 0, 2);
}

void aaa_purge_screen_clip(void)
{
    CSH_Purge(&g_aaa_screen_min_x, 2);
    CSH_Purge(&g_aaa_screen_max_x, 2);
    CSH_Purge(&g_aaa_screen_min_y, 2);
    CSH_Purge(&g_aaa_screen_max_y, 2);
    TASK_Retire();
}

void aaa_set_screen_center(Sint16 cx, Sint16 cy)
{
    g_aaa_screen_center_x = cx;
    g_aaa_screen_center_y = cy;
    g_aaa_screen_min_x = (Sint16)(g_aaa_clip_min_x + cx);
    g_aaa_screen_max_x = (Sint16)(g_aaa_clip_max_x + cx);
    g_aaa_screen_min_y = (Sint16)(g_aaa_clip_min_y + cy);
    g_aaa_screen_max_y = (Sint16)(g_aaa_clip_max_y + cy);
    TASK_Schedule(aaa_purge_screen_clip, 0, 2);
}

void aaa_set_proj_scale_x(Fixed32 min_sx, Fixed32 max_sx)
{
    if (min_sx < max_sx) {
        g_aaa_proj_min_x = min_sx;
        g_aaa_proj_max_x = max_sx;
        g_aaa_proj_half_width = MTH_Div(max_sx - min_sx, 0x00020000L);
    }
}

void aaa_set_proj_scale_y(Fixed32 min_sy, Fixed32 max_sy)
{
    if (min_sy < max_sy) {
        g_aaa_proj_min_y = min_sy;
        g_aaa_proj_max_y = max_sy;
        g_aaa_proj_half_height = MTH_Div(max_sy - min_sy, 0x00020000L);
    }
}

void aaa_purge_camera_offset(void)
{
    CSH_Purge(&g_aaa_camera_z, 4);
    CSH_Purge(&g_aaa_viewport_scale_x, 4);
    CSH_Purge(&g_aaa_viewport_scale_y, 4);
    CSH_Purge(&g_aaa_camera_x, 4);
    CSH_Purge(&g_aaa_camera_y, 4);
    TASK_Retire();
}

void aaa_set_camera_offset(Fixed32 x, Fixed32 y, Fixed32 z)
{
    g_aaa_camera_x = x;
    g_aaa_camera_y = y;
    g_aaa_camera_z = z;
    g_aaa_viewport_scale_x = MTH_Div(g_aaa_viewport_half_width, g_aaa_proj_half_width);
    g_aaa_viewport_scale_y = MTH_Div(g_aaa_viewport_half_height, g_aaa_proj_half_height);
    g_aaa_camera_proj_ratio = MTH_Div(-z, g_aaa_proj_half_width);
    TASK_Schedule(aaa_purge_camera_offset, 0, 2);
}

void aaa_set_light_pos(Fixed32 x, Fixed32 y, Fixed32 z)
{
    g_aaa_light_x = x;
    g_aaa_light_y = y;
    g_aaa_light_z = z;
}

void aaa_set_camera_rot(Fixed32 rx, Fixed32 ry, Fixed32 rz)
{
    g_aaa_cam_rx = rx;
    g_aaa_cam_ry = ry;
    g_aaa_cam_rz = rz;
}

void aaa_set_shading_mode(Sint32 mode)
{
    g_aaa_shading_mode = mode;
}

void aaa_purge_z_range(void)
{
    CSH_Purge(&g_aaa_relative_near_z, 4);
    CSH_Purge(&g_aaa_relative_far_z, 4);
    CSH_Purge(&g_aaa_far_depth_scale, 4);
    CSH_Purge(&g_aaa_camera_near_ratio, 4);
    TASK_Retire();
}

void aaa_set_z_range(Fixed32 near_z, Fixed32 far_z)
{
    g_aaa_near_z = near_z;
    g_aaa_far_z = far_z;
    g_aaa_relative_near_z = near_z - g_aaa_camera_z;
    g_aaa_relative_far_z = far_z - g_aaa_camera_z;
    g_aaa_far_depth_scale = MTH_Div(0x01000000L, far_z);
    g_aaa_camera_near_ratio = MTH_Div(g_aaa_camera_z, g_aaa_relative_near_z);
    TASK_Schedule(aaa_purge_z_range, 0, 2);
}

void aaa_purge_view_node(void)
{
    CSH_Purge(&g_aaa_view_node, (Sint32)sizeof(RenderTransform));
    TASK_Retire();
}

void aaa_set_camera_vectors(const void *parent_node, const Vec3Fx *rot, const Vec3Fx *pos)
{
    Mat3x4Fx local_mtx;

    if (parent_node == NULL) {
        parent_node = &g_aaa_camera_node;
    }

    MTH_SetRotation(rot->x, rot->y, rot->z, &local_mtx.rot);
    local_mtx.trans.x = pos->x;
    local_mtx.trans.y = pos->y;
    local_mtx.trans.z = pos->z;
    MTH_ComposeAffine(&local_mtx, &((const RenderTransform *)parent_node)->mtx, &g_aaa_view_node.mtx);
    TASK_Schedule(aaa_purge_view_node, 0, 2);
}

void aaa_build_brightness_table(void)
{
    Fixed32 step;
    Fixed32 z;
    Uint16 i;

    step = MTH_Div(g_aaa_relative_far_z - g_aaa_relative_near_z, 0x01000000L);
    g_aaa_brightness_index_scale = MTH_Div(FIXED_ONE, step);

    z = 0;
    for (i = 0U; i <= 255U; i++) {
        Fixed32 dz;
        Fixed32 q;
        Fixed32 lin;
        Fixed32 val;

        dz = z - g_aaa_brightness_center;
        q = MTH_Mul(g_aaa_brightness_quadratic, dz);
        lin = MTH_Mul(g_aaa_brightness_linear, dz);
        val = MTH_Div(FIXED_ONE,
                           g_aaa_brightness_constant + lin + MTH_Mul(q, (q >= 0) ? q : -q));
        if (val <= 0 || val > 0x02000000L) {
            val = 0x02000000L;
        }
        g_aaa_depth_brightness[i] = val;
        z += step;
    }
}

void aaa_purge_brightness_table(void)
{
    CSH_Purge(&g_aaa_brightness_red, 12);
    CSH_Purge(g_aaa_depth_brightness, 1024);
    CSH_Purge(&g_aaa_brightness_index_scale, 4);
    TASK_Retire();
}

void aaa_set_brightness_curve(Fixed32 r, Fixed32 g, Fixed32 b, Fixed32 scale,
                              Sint32 flags, Sint32 min_luma, Fixed32 max_luma)
{
    g_aaa_brightness_red = r;
    g_aaa_brightness_green = g;
    g_aaa_brightness_blue = b;
    g_aaa_brightness_constant = scale;
    g_aaa_brightness_linear = flags;
    g_aaa_brightness_quadratic = min_luma;
    g_aaa_brightness_center = max_luma;
    aaa_build_brightness_table();
    TASK_Schedule(aaa_purge_brightness_table, 0, 2);
}

void aaa_purge_specular_scale(void)
{
    CSH_Purge(&g_aaa_specular_scale, 4);
    TASK_Retire();
}

void aaa_set_specular_scale(Fixed32 scale)
{
    g_aaa_specular_scale = scale;
    TASK_Schedule(aaa_purge_specular_scale, 0, 2);
}

void aaa_purge_fog_depth(void)
{
    CSH_Purge(&g_aaa_relative_fog_depth, 4);
    CSH_Purge(&g_aaa_fog_shift, 2);
    TASK_Retire();
}

void aaa_set_fog_depth(Fixed32 depth, Sint32 shift)
{
    g_aaa_relative_fog_depth = depth - g_aaa_camera_z;
    g_aaa_fog_shift = (Uint16)shift;
    TASK_Schedule(aaa_purge_fog_depth, 0, 2);
}

void aaa_purge_frame_state(void)
{
    CSH_Purge(g_aaa_slave_buckets_a, 1024);
    CSH_Purge(g_aaa_slave_buckets_b, 1024);
    CSH_Purge(&g_aaa_command_cursor, 4);
    CSH_Purge(&g_spr_command_limit, 4);
    CSH_Purge(&g_spr_shade_limit, 4);
    CSH_Purge(&g_spr_slave_shade_count, 2);
    CSH_Purge(&g_aaa_eye_forward, 12);
    CSH_Purge(&g_aaa_eye_light_x, 4);
    CSH_Purge(&g_aaa_eye_light_y, 4);
    CSH_Purge(&g_aaa_eye_light_z, 4);
    CSH_Purge(&g_aaa_camera_node, (Sint32)sizeof(RenderTransform));
    CSH_Purge(&g_spr_palette_link, 2);
    CSH_Purge(&g_spr_shade_link, 2);
    CSH_Purge(&g_aaa_draw_count_2, 2);
    TASK_Retire();
}

void aaa_begin_3d_frame(void)
{
    Vec3Fx v;
    Uint16 i;

    g_aaa_command_end = g_aaa_command_cursor = AAA_CMD_BUF_BASE;
    g_aaa_draw_count = g_aaa_draw_count_1 = g_aaa_draw_count_2 = 0U;

    for (i = 0U; i <= 255U; i++) {
        g_aaa_master_buckets_b[i] = g_aaa_master_buckets_a[i] = 0UL;
    }

    for (i = 0U; i <= 255U; i++) {
        g_aaa_slave_buckets_a[i] = g_aaa_slave_buckets_b[i] = 0UL;
    }

    MTH_SetRotation(g_aaa_cam_rx, g_aaa_cam_ry, g_aaa_cam_rz, &g_aaa_camera_node.mtx.rot);

    v.x = v.y = 0;
    v.z = -(g_aaa_shading_mode + g_aaa_camera_z);
    MTH_TransformDirection(&v, &g_aaa_camera_node.mtx.rot, &v);

    g_aaa_eye_light_x = g_aaa_light_x - v.x;
    g_aaa_eye_light_y = g_aaa_light_y - v.y;
    g_aaa_eye_light_z = g_aaa_light_z - v.z;
    MTH_Normalize(&v, &g_aaa_eye_forward);
    MTH_TransposeRotation(&g_aaa_camera_node.mtx.rot, &g_aaa_camera_node.mtx.rot);

    v.x = -g_aaa_light_x;
    v.y = -g_aaa_light_y;
    v.z = -g_aaa_light_z;
    MTH_TransformDirection(&v, &g_aaa_camera_node.mtx.rot, &g_aaa_camera_node.mtx.trans);

    g_aaa_camera_node.mtx.trans.z -= (g_aaa_shading_mode + g_aaa_camera_z);
    *(Uint16 *)((Uint32)&g_aaa_render_sync | SATURN_UNCACHED_MASK) = 0U;
    TASK_Schedule(aaa_purge_frame_state, 0, 2);
}

void aaa_end_3d_frame(void)
{
    aaa_wait_slave_idle();
    aaa_submit_command_list();
}
