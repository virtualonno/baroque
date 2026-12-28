#include "baroque/brq_internal.h"
#include "baroque/render.h"
#include "baroque/brq_object.h"

/* 0606c020 */
RenderTransform *brq_submit_visible_mesh(const RenderTransform *parent, const RenderMesh *mesh,
                                         const Vec3Fx *rot, Vec3Fx *pos, const Vec3Fx *scale,
                                         Sint16 tex_base, Sint16 pal_base, const GouraudQuad *gouraud,
                                         Uint16 draw_mode)
{
    if (!brq_test_view_angle(pos)) {
        return NULL;
    } else {
        return aaa_submit_mesh_node(parent, mesh, rot, pos, scale, tex_base, pal_base,
                                    gouraud, draw_mode);
    }
}

/* 0606c098 */
RenderTransform *brq_submit_actor_mesh(BrqObject *object, const RenderTransform *parent,
                                       const RenderMesh *mesh, const Vec3Fx *rot,
                                       const Vec3Fx *pos, const Vec3Fx *scale,
                                       Sint16 tex_base, Sint16 pal_base, const GouraudQuad *gouraud,
                                       Uint16 draw_mode)
{
    if (!brq_in_view(object)) {
        return NULL;
    } else {
        return aaa_submit_mesh_node(parent, mesh, rot, pos, scale, tex_base, pal_base,
                                    gouraud, draw_mode);
    }
}
