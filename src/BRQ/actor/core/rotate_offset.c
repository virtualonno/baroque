#include "baroque/sys.h"
#include "baroque/brq_object.h"

/* 06067c70 */
void brq_rotate_offset(Vec3Fx *out, Fixed32 x, Fixed32 y, Fixed32 z,
                       Fixed32 roll, Fixed32 pitch, Fixed32 yaw)
{
    Fixed32 c, s, rotated, other;

    roll &= 0xff0000;
    pitch &= 0xff0000;
    yaw &= 0xff0000;
    if (roll) {
        c = MTH_Cos(roll);
        s = MTH_Sin(roll);
        rotated = MTH_Mul(x, c) - MTH_Mul(y, s);
        y = MTH_Mul(y, c) + MTH_Mul(x, s);
        x = rotated;
    }
    if (pitch) {
        c = MTH_Cos(pitch);
        s = MTH_Sin(pitch);
        rotated = MTH_Mul(y, c) - MTH_Mul(z, s);
        other = MTH_Mul(z, c) + MTH_Mul(y, s);
        y = rotated;
        z = other;
    }
    if (yaw) {
        c = MTH_Cos(yaw);
        s = MTH_Sin(yaw);
        rotated = MTH_Mul(x, c) + MTH_Mul(z, s);
        other = MTH_Mul(z, c) - MTH_Mul(x, s);
        x = rotated;
        z = other;
    }
    out->x = x;
    out->y = y;
    out->z = z;
}
