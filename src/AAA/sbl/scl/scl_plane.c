#include "saturn/sh2.h"
#include "saturn/scl.h"
#include "video_data.h"

Uint16 SCL_PlaneIndex(Uint16 plane)
{
    switch (plane) {
    case SCL_PLANE_NBG0_A: return 0;
    case SCL_PLANE_NBG1_A: return 1;
    case SCL_PLANE_NBG2_A: return 2;
    case SCL_PLANE_NBG3_A: return 3;
    case SCL_PLANE_RBG0_A: return 4;
    case SCL_PLANE_RBG1_A: return 5;
    case SCL_PLANE_NBG0_B: return 6;
    case SCL_PLANE_NBG1_B: return 7;
    case SCL_PLANE_NBG2_B: return 8;
    case SCL_PLANE_NBG3_B: return 9;
    case SCL_PLANE_RBG0_B: return 10;
    case SCL_PLANE_RBG1_B: return 11;
    case SCL_PLANE_ROTATION_A: return 12;
    case SCL_PLANE_ROTATION_B: return 13;
    case SCL_PLANE_EXTENDED_A: return 14;
    case SCL_PLANE_EXTENDED_B: return 15;
    }
    return 0xFFFF;
}

Uint8 *SCL_GetPlaneAddress(Uint16 surface, Uint16 plane)
{
    Uint16 index = SCL_PlaneIndex(plane);

    switch (surface) {
    case SCL_NBG0:
        return g_scl_normal_planes[0].first[index];
    case SCL_NBG1:
        return g_scl_normal_planes[1].first[index];
    case SCL_NBG2:
        return g_scl_normal_planes[2].first[index];
    case SCL_NBG3:
        return g_scl_normal_planes[3].first[index];
    case SCL_RBG0:
        return g_scl_rotation_planes[0].first[index];
    case SCL_RBG1:
        return g_scl_rotation_planes[1].first[index];
    }
    return NULL;
}

Uint8 *SCL_GetSecondPlane(Uint16 surface, Uint16 plane)
{
    Uint16 index = SCL_PlaneIndex(plane);

    switch (surface) {
    case SCL_NBG0:
        return g_scl_normal_planes[0].second[index];
    case SCL_NBG1:
        return g_scl_normal_planes[1].second[index];
    case SCL_NBG2:
        return g_scl_normal_planes[2].second[index];
    case SCL_NBG3:
        return g_scl_normal_planes[3].second[index];
    case SCL_RBG0:
        return g_scl_rotation_planes[0].second[index];
    case SCL_RBG1:
        return g_scl_rotation_planes[1].second[index];
    }
    return NULL;
}
