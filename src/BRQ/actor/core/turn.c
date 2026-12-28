#include "baroque/brq_object.h"

/* 0606488c */
Fixed32 brq_approach_yaw(BrqObject *object, Fixed32 target, Fixed32 step)
{
    Fixed32 yaw = object->angles.y;
    Fixed32 delta = (yaw - target) & 0xffffff;

    if (delta < 0x800000) {
        yaw -= step;
        if (delta < step)
            yaw = target;
    } else {
        yaw += step;
        if (step + delta > 0xffffff)
            yaw = target;
    }
    return yaw & 0xffffff;
}
