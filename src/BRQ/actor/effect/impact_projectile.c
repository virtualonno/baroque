#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

/* 06065fbc */
void brq_update_impact_projectile(BrqObject *object)
{
    Vec3Fx scale;
    BrqObject *target;
    BrqEntityRecord *child;
    Fixed32 angle;
    Sint32 i;

    if (!(object->effect_flags & 1)) {
        g_brq_objects->flags &= ~0x40;
        g_brq_impact_target = g_brq_objects;
        g_brq_impact_cooldown = 3;
        object->heading = g_brq_objects->angles.y;
        object->x = g_brq_objects->x + brq_velocity_x(0x20000, 0, g_brq_objects->angles.y);
        object->y = -0x2d0000;
        object->z = g_brq_objects->z + brq_velocity_z(0x20000, 0, g_brq_objects->angles.y);
        brq_set_velocity(0x100000, 0, object->heading, object);
        object->shape = &g_brq_impact_shape;
        object->flags = g_brq_objects->angles.y & 0xff0000;
        object->effect_flags |= 1;
        aaa_play_sfx(0x11b, 0, NULL);
        object->spread.hit[0] = 0;
    }
    if (object->spread.hit[0]) {
        if (!--object->spread.hit[0]) brq_release_object(object);
        return;
    }
    object->x += object->velocity.x;
    object->z += object->velocity.z;
    angle = object->flags >> 16;
    angle -= brq_heading_to_object(object, g_brq_objects);
    angle ^= 0x80;
    angle += 32;
    angle &= 255;
    angle >>= 6;
    scale.x = scale.y = scale.z = FIXED_ONE;
    brq_draw_visible_actor(object, 0, g_brqProjectileFrames[angle], &object->angles,
                           (Vec3Fx *)&object->x, &scale, g_brq_impact_frames[angle] + 45, 3, 0, 0);
    target = brq_trace_object_and_world(object, g_brq_objects + 1, 0);
    if (target) {
        if (target != (BrqObject *)1) {
            if (target->flags & 0x1000) return;
            brq_set_object_effect(object, 999, 0);
            brq_apply_hit(object, target, 0, 0xfe000000, 0);
            brq_release_object(object);
            return;
        } else {
            brq_set_velocity(g_brq_contact.distance, 0, object->heading, object);
            g_brq_impact_target = object;
            g_brq_impact_cooldown = 3;
            aaa_play_sfx(0x11c, 0x200, object);
            object->spread.hit[0] = 12;
            /* Fan out five bouncing pairs on contact with a wall. */
            angle = object->heading;
            if (g_brq_contact.z < 0) {
                angle = angle - 0x400000;
                angle -= g_brq_contact.z;
            } else {
                angle += 0x400000;
                angle -= g_brq_contact.z;
                angle -= 0x800000;
            }
            angle &= 0xff0000;
            for (i = 0; i < 5; i++) {
                child = brq_attach_record(object, brq_update_bouncing_pair);
                if (child) {
                    child->x = object->x;
                    child->z = object->z;
                    child->param_a = angle;
                    child->param_b = i;
                }
            }
        }
        brq_release_object(object);
    } else if (brq_ground_distance(object, g_brq_objects) > 0x2800000) {
        brq_release_object(object);
    }
}
