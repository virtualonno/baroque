/*
 * 3D mesh/model/scene/pivot node submission and Slave SH-2 command queue
 * signaling and synchronization.
 */

#include "saturn/types.h"
#include "baroque/sys.h"
#include "baroque/render.h"

Fixed32 g_aaa_depth_brightness[256] __attribute__((section(".b0"))) = { 0 };
Fixed32 g_aaa_near_z __attribute__((section(".b0"))) = 0;
Fixed32 g_aaa_brightness_center __attribute__((section(".b0"))) = 0;
Fixed32 g_aaa_cam_ry __attribute__((section(".b1"))) = 0;
Fixed32 g_aaa_camera_x __attribute__((section(".b1"))) = 0;
Fixed32 g_aaa_light_x __attribute__((section(".b1"))) = 0;
Sint16 g_aaa_clip_max_x __attribute__((section(".b1"))) = 0;
Fixed32 g_aaa_eye_light_y __attribute__((section(".b1"))) = 0;
Fixed32 g_aaa_viewport_scale_y __attribute__((section(".b1"))) = 0;
Fixed32 g_aaa_camera_near_ratio __attribute__((section(".b1"))) = 0;
Fixed32 g_aaa_far_z __attribute__((section(".b1"))) = 0;
Uint16 g_aaa_draw_count_2 __attribute__((section(".b1"))) = 0;
Sint16 g_aaa_clip_max_y __attribute__((section(".b1"))) = 0;
Fixed32 g_aaa_proj_half_width __attribute__((section(".b1"))) = 0;
Uint32 g_aaa_slave_buckets_a[256] __attribute__((section(".b2"))) = { 0 };
Fixed32 g_aaa_viewport_half_width __attribute__((section(".b2"))) = 0;
Sint16 g_aaa_screen_center_x __attribute__((section(".b2"))) = 0;
Fixed32 g_aaa_relative_far_z __attribute__((section(".b2"))) = 0;
Uint16 g_aaa_draw_count_1 __attribute__((section(".b2"))) = 0;
Uint32 g_aaa_master_buckets_a[256] __attribute__((section(".b2"))) = { 0 };
Uint32 g_aaa_master_projected_vertices[0x2000 / sizeof(Uint32)] __attribute__((section(".b2"))) = { 0 };
Fixed32 g_aaa_brightness_quadratic __attribute__((section(".b2"))) = 0;
Fixed32 g_aaa_light_y __attribute__((section(".b2"))) = 0;
RenderTransform g_aaa_command_buffer[256] __attribute__((section(".b3"))) = { 0 };
Fixed32 g_aaa_brightness_blue __attribute__((section(".b3"))) = 0;
Fixed32 g_aaa_cam_rz __attribute__((section(".b3"))) = 0;
Uint32 g_aaa_master_buckets_b[256] __attribute__((section(".b4"))) = { 0 };
Fixed32 g_aaa_proj_min_x __attribute__((section(".b4"))) = 0;
Fixed32 g_aaa_brightness_red __attribute__((section(".b4"))) = 0;
Fixed32 g_aaa_brightness_linear __attribute__((section(".b4"))) = 0;
RenderTransform *g_aaa_command_cursor __attribute__((section(".b4"))) = 0;
Fixed32 g_aaa_proj_half_height __attribute__((section(".b4"))) = 0;
Vec3Fx g_aaa_eye_forward __attribute__((section(".b5"))) = { 0 };
Sint16 g_aaa_screen_min_y __attribute__((section(".b5"))) = 0;
Uint32 g_aaa_slave_buckets_b[256] __attribute__((section(".b5"))) = { 0 };
Sint32 g_aaa_shading_mode __attribute__((section(".b5"))) = 0;
Sint16 g_aaa_clip_min_x __attribute__((section(".b5"))) = 0;
Fixed32 g_aaa_camera_proj_ratio __attribute__((section(".b5"))) = 0;
Sint16 g_aaa_screen_min_x __attribute__((section(".b5"))) = 0;
RenderTransform *g_aaa_command_end __attribute__((section(".b5"))) = 0;
Fixed32 g_aaa_cam_rx __attribute__((section(".b5"))) = 0;

RenderTransform *aaa_submit_mesh_node(const RenderTransform *parent,
                                      const RenderMesh *mesh,
                                      const Vec3Fx *rot,
                                      const Vec3Fx *pos,
                                      const Vec3Fx *scale,
                                      Sint16 tex_base,
                                      Sint16 pal_base,
                                      const void *gouraud,
                                      Uint16 draw_mode)
{
    Mat3x4Fx local_mtx;
    Vec3Fx center;
    Vec3Fx dir;
    Vec3Fx fwd;
    RenderTransform *node;
    Fixed32 scaled_r;
    Fixed32 dist;
    Fixed32 dot;

    if (g_aaa_draw_count < 256U) {
        TASK_LockWithRetry(0, 32);
        node = g_aaa_command_end;
        g_aaa_command_end = node + 1;
        TASK_Unlock(0);

        if (parent == NULL) {
            parent = &g_aaa_camera_node;
        }

        if (rot != NULL) {
            MTH_SetRotation(rot->x, rot->y, rot->z, &local_mtx.rot);
        } else {
            MTH_SetScale(FIXED_ONE, FIXED_ONE, FIXED_ONE, &local_mtx.rot);
        }

        if (pos != NULL) {
            local_mtx.trans.x = pos->x;
            local_mtx.trans.y = pos->y;
            local_mtx.trans.z = pos->z;
        } else {
            local_mtx.trans.x = local_mtx.trans.y = local_mtx.trans.z = 0;
        }

        MTH_ComposeAffine(&local_mtx, &parent->mtx, &node->mtx);

        if (mesh != NULL) {
            scaled_r = MTH_Mul(mesh->radius, g_aaa_camera_proj_ratio);
            center.x = center.y = center.z = fwd.x = fwd.y = 0;
            MTH_TransformPoint(&center, &node->mtx, &center);
            center.z += scaled_r;
            fwd.z = FIXED_ONE;
            dist = MTH_Normalize(&center, &dir) - scaled_r;
            dot = MTH_Dot(&fwd, &dir);
            if (dist > g_aaa_relative_fog_depth || dist < -g_aaa_camera_z - mesh->radius || dot <= 0x0000D918L) {
                mesh = NULL;
            }
        }

        node->mesh = mesh;
        if (mesh != NULL) {
            if (scale == NULL) {
                node->scale.x = node->scale.y = node->scale.z = FIXED_ONE;
            } else {
                node->scale.x = scale->x;
                node->scale.y = scale->y;
                node->scale.z = scale->z;
            }
            node->tex_base = tex_base;
            node->pal_base = pal_base;
            node->gouraud = gouraud;
            node->draw_mode = draw_mode;
        }

        node->flags = 0U;
        g_aaa_draw_count++;
        aaa_signal_slave_job();
        return node;
    }

    return NULL;
}

void *aaa_submit_model(const void *parent,
                       const void *mesh,
                       const Vec3Fx *rot,
                       const Vec3Fx *pos,
                       const Vec3Fx *scale,
                       Sint16 tex_base,
                       Sint16 pal_base,
                       const void *gouraud,
                       Uint16 draw_mode)
{
    Mat3x4Fx local_mtx;
    RenderTransform *node;

    if (g_aaa_draw_count < 256U) {
        TASK_LockWithRetry(0, 32);
        node = g_aaa_command_end;
        g_aaa_command_end = node + 1;
        TASK_Unlock(0);

        if (parent == NULL) {
            parent = &g_aaa_camera_node;
        }

        if (rot != NULL) {
            MTH_SetRotation(rot->x, rot->y, rot->z, &node->mtx.rot);
        } else {
            MTH_SetScale(FIXED_ONE, FIXED_ONE, FIXED_ONE, &node->mtx.rot);
        }

        if (pos != NULL) {
            local_mtx.trans.x = pos->x;
            local_mtx.trans.y = pos->y;
            local_mtx.trans.z = pos->z;
        } else {
            local_mtx.trans.x = local_mtx.trans.y = local_mtx.trans.z = 0;
        }

        if (((const RenderTransform *)parent)->flags & 1U) {
            MTH_ComposeRotation(&((const RenderTransform *)parent)->mtx.rot, &node->mtx.rot, &node->mtx.rot);
            MTH_TransformPoint(&local_mtx.trans, &((const RenderTransform *)parent)->parent->mtx, &node->mtx.trans);
        } else {
            MTH_TransformPoint(&local_mtx.trans, &((const RenderTransform *)parent)->mtx, &node->mtx.trans);
        }

        node->mesh = (const RenderMesh *)mesh;
        if (mesh != NULL) {
            if (scale == NULL) {
                node->scale.x = node->scale.y = node->scale.z = FIXED_ONE;
            } else {
                node->scale.x = scale->x;
                node->scale.y = scale->y;
                node->scale.z = scale->z;
            }
            node->tex_base = tex_base;
            node->pal_base = pal_base;
            node->gouraud = gouraud;
            node->draw_mode = draw_mode;
        }

        node->flags = 0U;
        g_aaa_draw_count++;
        aaa_signal_slave_job();
        return node;
    }

    return NULL;
}

void *aaa_submit_scene(const void *parent,
                       const void *scene_ptr,
                       const Vec3Fx *rot,
                       const Vec3Fx *pos,
                       const Vec3Fx *scale,
                       Sint16 tex_base,
                       Sint16 pal_base,
                       const void *const *gouraud_list)
{
    Vec3Fx node_rot;
    Vec3Fx node_pos;
    Vec3Fx view_pos;
    const RenderScene *scene;
    const RenderSceneNode *nodes;
    const RenderTransform *par;
    RenderTransform *first;
    Uint8 count;

    scene = (const RenderScene *)scene_ptr;
    nodes = scene->nodes;
    count = scene->count;

    if (parent == NULL) {
        par = &g_aaa_camera_node;
    } else {
        par = (const RenderTransform *)parent;
    }

    if (pos != NULL) {
        node_pos.x = pos->x + nodes->pos.x;
        node_pos.y = pos->y + nodes->pos.y;
        node_pos.z = pos->z + nodes->pos.z;
        MTH_TransformPoint(&node_pos, &par->mtx, &view_pos);
    } else {
        node_pos.x = nodes->pos.x;
        node_pos.y = nodes->pos.y;
        node_pos.z = nodes->pos.z;
        view_pos.x = view_pos.y = view_pos.z = 0;
        MTH_TransformPoint(&node_pos, &par->mtx, &view_pos);
    }
    if (MTH_Length(&view_pos) >= g_aaa_relative_fog_depth) {
        if (count > g_aaa_fog_shift) {
            count = (Uint8)g_aaa_fog_shift;
        }
    }

    if (rot != NULL) {
        node_rot.x = rot->x + nodes->rot.x;
        node_rot.y = rot->y + nodes->rot.y;
        node_rot.z = rot->z + nodes->rot.z;
    } else {
        node_rot.x = nodes->rot.x;
        node_rot.y = nodes->rot.y;
        node_rot.z = nodes->rot.z;
    }

    if (gouraud_list != NULL) {
        first = aaa_submit_mesh_node((const RenderTransform *)parent, nodes->mesh,
                                     &node_rot, &node_pos, scale, tex_base, pal_base,
                                     *gouraud_list, 0U);
    } else {
        first = aaa_submit_mesh_node((const RenderTransform *)parent, nodes->mesh,
                                     &node_rot, &node_pos, scale, tex_base, pal_base,
                                     NULL, 0U);
    }

    while (--count != 0U) {
        if (first == NULL) {
            break;
        }
        nodes++;
        if (gouraud_list != NULL) {
            gouraud_list++;
        }

        if (pos != NULL) {
            node_pos.x = pos->x + nodes->pos.x;
            node_pos.y = pos->y + nodes->pos.y;
            node_pos.z = pos->z + nodes->pos.z;
        } else {
            node_pos.x = nodes->pos.x;
            node_pos.y = nodes->pos.y;
            node_pos.z = nodes->pos.z;
        }

        if (rot != NULL) {
            node_rot.x = rot->x + nodes->rot.x;
            node_rot.y = rot->y + nodes->rot.y;
            node_rot.z = rot->z + nodes->rot.z;
        } else {
            node_rot.x = nodes->rot.x;
            node_rot.y = nodes->rot.y;
            node_rot.z = nodes->rot.z;
        }

        if (gouraud_list != NULL) {
            aaa_submit_mesh_node((const RenderTransform *)parent, nodes->mesh,
                                 &node_rot, &node_pos, scale, tex_base, pal_base,
                                 *gouraud_list, 0U);
        } else {
            aaa_submit_mesh_node((const RenderTransform *)parent, nodes->mesh,
                                 &node_rot, &node_pos, scale, tex_base, pal_base,
                                 NULL, 0U);
        }
    }

    return first;
}

RenderTransform *aaa_submit_camera_pivot(const RenderTransform *parent,
                                         const Vec3Fx *pos,
                                         const Vec3Fx *axis)
{
    Mat3x4Fx local_mtx;
    RenderTransform *node;

    if (g_aaa_draw_count < 256U) {
        TASK_LockWithRetry(0, 32);
        node = g_aaa_command_end;
        g_aaa_command_end = node + 1;
        TASK_Unlock(0);

        if (parent == NULL) {
            parent = &g_aaa_camera_node;
        }
        node->parent = parent;

        MTH_SetScale(FIXED_ONE, FIXED_ONE, FIXED_ONE, &node->mtx.rot);
        MTH_SetScale(FIXED_ONE, FIXED_ONE, FIXED_ONE, &local_mtx.rot);

        if (pos != NULL) {
            node->mtx.trans.x = pos->x;
            node->mtx.trans.y = pos->y;
            node->mtx.trans.z = pos->z;
            local_mtx.trans.x = -pos->x;
            local_mtx.trans.y = -pos->y;
            local_mtx.trans.x = -pos->z;
        } else {
            node->mtx.trans.x = node->mtx.trans.y = node->mtx.trans.z = 0;
            local_mtx.trans.x = local_mtx.trans.y = local_mtx.trans.z = 0;
        }

        node->mtx.rot.m[1][0] = axis->x;
        node->mtx.rot.m[0][1] = axis->y;
        node->mtx.rot.m[1][2] = axis->z;

        MTH_ComposeAffine(&local_mtx, &node->mtx, &node->mtx);

        node->mesh = NULL;
        node->flags = 1U;
        g_aaa_draw_count++;
        aaa_signal_slave_job();
        return node;
    }

    return NULL;
}

void aaa_signal_slave_job(void)
{
    TASK_WaitSemaphore(2);
    TASK_LockWithRetry(4, 32);
    (*(Uint16 *)((Uint32)&g_aaa_render_sync | SATURN_UNCACHED_MASK))++;
    TASK_Unlock(4);
    TASK_SignalSemaphore(3);
}

void aaa_wait_slave_idle(void)
{
    TASK_LockWithRetry(4, 32);
    while (*(Uint16 *)((Uint32)&g_aaa_render_sync | SATURN_UNCACHED_MASK) != 0U) {
        TASK_WaitCondition(5, 4);
    }
    TASK_Unlock(4);
}
