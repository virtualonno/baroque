#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "baroque/brq_player.h"

/* 0605d70c */
Uint16 brq_in_view(BrqObject *object)
{
    Vec3Fx delta;

    delta.x = object->x - g_aaa_eye_light_x;
    delta.y = 0;
    delta.z = object->z - g_aaa_eye_light_z;
    if (MTH_Normalize(&delta, &delta) > 0x027fffff) {
        return FALSE;
    }
    if (MTH_Dot(&g_aaa_eye_forward, &delta) > 0xd1b3) {
        return TRUE;
    }
    return FALSE;
}

/* 0605d774 */
Uint16 brq_test_view_angle(Vec3Fx *object)
{
    Vec3Fx delta;

    delta.x = object->x - g_aaa_eye_light_x;
    delta.y = 0;
    delta.z = object->z - g_aaa_eye_light_z;
    if (MTH_Normalize(&delta, &delta) > 0x027fffff) {
        return FALSE;
    }
    if (MTH_Dot(&g_aaa_eye_forward, &delta) > 0xd1b3) {
        return TRUE;
    }
    return FALSE;
}

/* 0605d7dc */
void brq_set_signed_scale(BrqObject *object, Fixed32 x, Fixed32 y)
{
    if (object->scale.x < 0) {
        object->scale.x = -x;
    } else {
        object->scale.x = x;
    }
    if (object->scale.y < 0) {
        object->scale.y = -y;
    } else {
        object->scale.y = y;
    }
    object->scale.z = 0x10000;
}
