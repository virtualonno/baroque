#if !defined(BAROQUE_RENDER_H)
#define BAROQUE_RENDER_H

#include "saturn/types.h"
#include "baroque/sys.h"

/*
 * Resident 3D render and scene engine shared fixed-point transform structures
 * and dual-SH2 renderer declarations.
 */

/* 3x3 16.16 fixed-point rotation / scale matrix (36 bytes) */
typedef struct Mat3x3Fx {
    Fixed32 m[3][3];
} Mat3x3Fx;

/* 3x4 16.16 fixed-point affine transform (48 bytes) */
typedef struct Mat3x4Fx {
    Mat3x3Fx rot;   /* +0x00 3x3 linear part */
    Vec3Fx   trans; /* +0x24 Translation vector */
} Mat3x4Fx;

/* 3D Mesh header (matches BrightTargetMesh / BrightCorridorMesh prefix) */
typedef struct RenderMesh {
    Fixed32 radius;      /* +0x00 Bounding sphere radius */
} RenderMesh;

/* 3D Scene node entry (28 bytes, matches BrightSceneNode) */
typedef struct RenderSceneNode {
    const RenderMesh *mesh; /* +0x00 Mesh pointer */
    Vec3Fx            pos;  /* +0x04 Local translation */
    Vec3Fx            rot;  /* +0x10 Local rotation */
} RenderSceneNode;

/* 3D Scene container (8 bytes, matches BrightScene) */
typedef struct RenderScene {
    const RenderSceneNode *nodes;  /* +0x00 Node array */
    Uint8                  count;  /* +0x04 Node count */
} RenderScene;

/*
 * 3D render node / camera transform block (80 bytes):
 *   g_aaa_camera_node: active camera transform node
 *   g_aaa_view_node: secondary / light-space transform node
 */
typedef struct RenderTransform {
    Uint16                        flags;     /* +0x00 Node flags (bit 0 = pivot node) */
    Sint16                        tex_base;  /* +0x02 Texture index offset */
    Sint16                        pal_base;  /* +0x04 Palette index offset */
    Uint16                        draw_mode; /* +0x06 VDP1 draw mode override bits */
    const RenderMesh             *mesh;      /* +0x08 Mesh pointer (NULL = transform-only) */
    Mat3x4Fx                      mtx;       /* +0x0C Affine 3x4 matrix (+0x0C rot, +0x30 trans) */
    Vec3Fx                        scale;     /* +0x3C Non-uniform scale vector */
    const void                   *gouraud;   /* +0x48 Optional Gouraud table override */
    const struct RenderTransform *parent;    /* +0x4C Parent transform (for pivot nodes) */
} RenderTransform;

extern RenderTransform g_aaa_command_buffer[];
#define AAA_CMD_BUF_BASE g_aaa_command_buffer

/* Resident 3D engine globals in BSS */
extern Fixed32         g_aaa_proj_max_y;
extern Fixed32         g_aaa_proj_min_y;
extern Fixed32         g_aaa_brightness_index_scale;       /* Inverse brightness table step */
extern Fixed32         g_aaa_far_depth_scale;              /* 256.0 / far_z */
extern Sint16          g_aaa_screen_max_y;
extern Uint16          g_aaa_draw_count;                   /* Frame draw list count 0 */
extern Fixed32         g_aaa_camera_z;                     /* Camera offset Z */
extern Fixed32         g_aaa_eye_light_z;                  /* Light-relative eye Z */
extern Uint16          g_aaa_fog_shift;
extern Fixed32         g_aaa_brightness_constant;          /* Brightness curve constant term */
extern Sint16          g_aaa_screen_center_y;
extern Fixed32         g_aaa_camera_y;                     /* Camera offset Y */
extern Fixed32         g_aaa_viewport_scale_x;             /* Viewport X scale factor */
extern Uint16          g_aaa_render_sync;                  /* Slave SH-2 sync flag (accessed uncached) */
extern RenderTransform g_aaa_camera_node;                  /* Active camera transform node */
extern Fixed32         g_aaa_eye_light_x;                  /* Light-relative eye X */
extern Fixed32         g_aaa_relative_fog_depth;           /* Fog depth relative to camera Z */
extern Fixed32         g_aaa_viewport_half_height;         /* Viewport half height (fixed) */
extern Fixed32         g_aaa_specular_scale;               /* Specular / intensity scale */
extern Sint16          g_aaa_clip_min_y;                   /* Clip Y min (relative) */
extern Sint16          g_aaa_screen_max_x;
extern Fixed32         g_aaa_relative_near_z;              /* Near Z relative to camera Z */
extern Fixed32         g_aaa_proj_max_x;
extern RenderTransform g_aaa_view_node;                    /* Secondary / light-space transform node */
extern Fixed32         g_aaa_brightness_green;             /* Brightness curve green */
extern Fixed32         g_aaa_depth_brightness[256];        /* Depth brightness attenuation LUT */
extern Fixed32         g_aaa_near_z;
extern Fixed32         g_aaa_brightness_center;            /* Brightness curve center offset */
extern Fixed32         g_aaa_camera_x;                     /* Camera offset X */
extern Sint16          g_aaa_clip_max_x;                   /* Clip X max (relative) */
extern Fixed32         g_aaa_eye_light_y;                  /* Light-relative eye Y */
extern Fixed32         g_aaa_viewport_scale_y;             /* Viewport Y scale factor */
extern Fixed32         g_aaa_camera_near_ratio;            /* Camera Z / near Z relative */
extern Fixed32         g_aaa_far_z;
extern Uint16          g_aaa_draw_count_2;                 /* Frame draw list count 2 */
extern Sint16          g_aaa_clip_max_y;                   /* Clip Y max (relative) */
extern Fixed32         g_aaa_proj_half_width;              /* Projection X half-span */
extern Uint32          g_aaa_slave_buckets_a[256];         /* Slave Z-sort bucket list A */
extern Fixed32         g_aaa_viewport_half_width;          /* Viewport half width (fixed) */
extern Sint16          g_aaa_screen_center_x;
extern Fixed32         g_aaa_relative_far_z;               /* Far Z relative to camera Z */
extern Uint16          g_aaa_draw_count_1;                 /* Frame draw list count 1 */
extern Uint32          g_aaa_master_buckets_a[256];        /* Master Z-sort bucket list A */
extern Fixed32         g_aaa_brightness_quadratic;         /* Brightness curve quadratic coeff */
extern Fixed32         g_aaa_brightness_blue;              /* Brightness curve blue */
extern Uint32          g_aaa_master_buckets_b[256];        /* Master Z-sort bucket list B */
extern Fixed32         g_aaa_proj_min_x;
extern Fixed32         g_aaa_brightness_red;               /* Brightness curve red (12 B RGB block) */
extern Fixed32         g_aaa_brightness_linear;            /* Brightness curve linear coeff */
extern RenderTransform *g_aaa_command_cursor;              /* Polygon command buffer cursor 0 */
extern Fixed32          g_aaa_proj_half_height;            /* Projection Y half-span */
extern Vec3Fx           g_aaa_eye_forward;                 /* Normalized eye forward vector */
extern Sint16           g_aaa_screen_min_y;
extern Uint32           g_aaa_slave_buckets_b[256];        /* Slave Z-sort bucket list B */
extern Sint32           g_aaa_shading_mode;                /* Shading / camera distance mode */
extern Sint16           g_aaa_clip_min_x;                  /* Clip X min (relative) */
extern Fixed32          g_aaa_camera_proj_ratio;           /* -cam_z / proj_half_w */
extern Sint16           g_aaa_screen_min_x;
extern RenderTransform *g_aaa_command_end;                 /* Polygon command buffer cursor 1 */
struct GouraudQuad;
struct SprCommand;
extern Uint16          g_spr_slave_shade_count;
extern struct GouraudQuad *g_spr_shade_limit;
extern struct SprCommand  *g_spr_command_limit;
extern Uint16          g_spr_shade_link;
extern Uint16          g_spr_palette_link;

/* SBL / Slave SH-2 / Fixed-point math imports */
extern void    TASK_Schedule(void (*callback)(void), Sint32 arg, Sint32 mode);
extern void    TASK_Retire(void);
extern void    TASK_InitLock(Sint32 channel);
extern void    TASK_LockWithRetry(Uint32 lock, Uint16 retries);
extern void    TASK_Unlock(Uint32 lock);
extern void    TASK_InitCondition(Sint32 channel);
extern void    TASK_WaitCondition(Sint32 cond_id, Sint32 lock_id);
extern void    TASK_InitSemaphore(Sint32 channel, Sint32 value);
extern void    TASK_WaitSemaphore(Sint32 sem_id);
extern void    TASK_SignalSemaphore(Sint32 sem_id);
extern void    MTH_SetScale(Fixed32 sx, Fixed32 sy, Fixed32 sz, Mat3x3Fx *out);
extern void    MTH_SetRotation(Fixed32 rx, Fixed32 ry, Fixed32 rz, Mat3x3Fx *out);
extern void    MTH_TransformDirection(const Vec3Fx *src, const Mat3x3Fx *mat, Vec3Fx *dst);
extern void    MTH_ComposeRotation(const Mat3x3Fx *a, const Mat3x3Fx *b, Mat3x3Fx *out);
extern void    MTH_TransformPoint(const Vec3Fx *src, const Mat3x4Fx *mat, Vec3Fx *dst);
extern void    MTH_ComposeAffine(const Mat3x4Fx *a, const Mat3x4Fx *b, Mat3x4Fx *out);
extern void    MTH_TransposeRotation(const Mat3x3Fx *src, Mat3x3Fx *dst);
extern Fixed32 MTH_Dot(const Vec3Fx *a, const Vec3Fx *b);
extern Fixed32 MTH_Length(const Vec3Fx *v);
extern Fixed32 MTH_Normalize(const Vec3Fx *src, Vec3Fx *dst);

/* SH-2 assembly render pipeline stages */
extern void aaa_submit_command_list(void);
extern void aaa_render_worker_a(void);
extern void aaa_render_worker_b(void);

/* 3D scene submission and Slave SH-2 queue synchronization */
extern RenderTransform *aaa_submit_mesh_node(const RenderTransform *parent,
                                             const RenderMesh *mesh,
                                             const Vec3Fx *rot,
                                             const Vec3Fx *pos,
                                             const Vec3Fx *scale,
                                             Sint16 tex_base,
                                             Sint16 pal_base,
                                             const void *gouraud,
                                             Uint16 draw_mode);
extern RenderTransform *aaa_submit_camera_pivot(const RenderTransform *parent,
                                                const Vec3Fx *pos,
                                                const Vec3Fx *axis);
extern void aaa_signal_slave_job(void);
extern void aaa_wait_slave_idle(void);

/* 3D render setup and parameter routines */
extern Uint32 aaa_get_render_version(void);
extern void   aaa_purge_clip_x(void);
extern void   aaa_purge_clip_y(void);
extern void   aaa_purge_screen_clip(void);
extern void   aaa_purge_camera_offset(void);
extern void   aaa_purge_z_range(void);
extern void   aaa_purge_view_node(void);
extern void   aaa_build_brightness_table(void);
extern void   aaa_purge_brightness_table(void);
extern void   aaa_purge_specular_scale(void);
extern void   aaa_set_specular_scale(Fixed32 scale);
extern void   aaa_purge_fog_depth(void);
extern void   aaa_purge_frame_state(void);

extern Fixed32 g_aaa_eye_light_x, g_aaa_eye_light_z;
extern Vec3Fx  g_aaa_eye_forward;

#endif /* BAROQUE_RENDER_H */
