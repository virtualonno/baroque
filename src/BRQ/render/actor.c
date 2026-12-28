#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "baroque/brq_object.h"
#include "actor_models.inc"

/* 0605d818 */
Sint32 brq_draw_visible_actor(BrqObject *object, Sint32 slot, const BrqMesh *model, Vec3Fx *angles,
                              Vec3Fx *pos, Vec3Fx *scale, Sint16 texture, Sint16 frame,
                              GouraudQuad **gouraud, Uint16 flags)
{
    if (!(object->flags & 2)) {
        if (brq_test_view_angle(pos)) {
            return brq_submit_actor(object, slot, model, angles, pos, scale, texture,
                                    frame, gouraud, flags);
        }
    }
    return 0;
}

/* 0605d89c */
Sint32 brq_draw_actor_in_view(BrqObject *object, Sint32 slot, const BrqMesh *model, Vec3Fx *angles,
                              Vec3Fx *pos, Vec3Fx *scale, Sint16 texture, Sint16 frame,
                              GouraudQuad **gouraud, Uint16 flags)
{
    if (object->flags & 2) {
        return 0;
    }
    if (!brq_in_view(object)) {
        return 0;
    }
    return brq_submit_actor(object, slot, model, angles, pos, scale, texture,
                                frame, gouraud, flags);
}

/* 0605d920 */
Sint32 brq_submit_actor(BrqObject *object, Sint32 slot, const BrqMesh *model, Vec3Fx *angles,
                        Vec3Fx *pos, Vec3Fx *scale, Sint16 texture, Sint16 frame,
                        GouraudQuad **gouraud, Uint16 flags)
{
    Vec3Fx ground, shadow;

    /* Render a flattened copy on the floor before submitting the model. */
    if (flags & 0x2000) {
        flags &= ~0x2000;
        g_brq_actor_draw_angles.y = angles->y;
        g_brq_actor_draw_angles.z = angles->z;
        ground.y = 0;
        if (slot) {
            ground.x = object->x + pos->x;
            ground.z = object->z + pos->z;
        } else {
            ground.x = pos->x;
            ground.z = pos->z;
        }
        if (scale) {
            shadow.x = scale->x;
            shadow.y = -(scale->y >> 2);
            shadow.z = scale->z;
        } else {
            shadow.x = shadow.z = FIXED_ONE;
            shadow.y = -FIXED_ONE / 4;
        }
        if (brq_object_type(object) == 1) {
            shadow.y >>= 1;
        }
        aaa_submit_model(0, model, &g_brq_actor_draw_angles, &ground, &shadow, texture,
                         0, 0, flags | 0x100);
    }
    return (Sint32)aaa_submit_model((const RenderTransform *)slot, model, angles, pos, scale, texture,
                                    frame, gouraud, flags);
}

/* 0605da50 */
Sint32 brq_submit_unhidden_actor(BrqObject *object, Sint32 slot, const BrqMesh *model, Vec3Fx *angles,
                        Vec3Fx *pos, Vec3Fx *scale, Sint16 texture, Sint16 frame,
                        GouraudQuad **gouraud, Uint16 flags)
{
    Vec3Fx ground, shadow;
    if (object->flags & 2)
        return 0;

    /* Render a flattened copy on the floor before submitting the model. */
    if (flags & 0x2000) {
        flags &= ~0x2000;
        g_brq_actor_alt_angles.y = angles->y;
        g_brq_actor_alt_angles.z = angles->z;
        ground.y = 0;
        if (slot) {
            ground.x = object->x + pos->x;
            ground.z = object->z + pos->z;
        } else {
            ground.x = pos->x;
            ground.z = pos->z;
        }
        if (scale) {
            shadow.x = scale->x;
            shadow.y = -(scale->y >> 2);
            shadow.z = scale->z;
        } else {
            shadow.x = shadow.z = FIXED_ONE;
            shadow.y = -FIXED_ONE / 4;
        }
        if (brq_object_type(object) == 1) {
            shadow.y >>= 1;
        }
        aaa_submit_model(0, model, &g_brq_actor_alt_angles, &ground, &shadow, texture,
                         0, 0, flags | 0x100);
    }
    return (Sint32)aaa_submit_model((const RenderTransform *)slot, model, angles, pos, scale, texture,
                                    frame, gouraud, flags);
}
