#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"
#include "baroque/brq_render.h"
#include "baroque/render.h"
#include "baroque/sys.h"

void brq_resolve_mesh_contact(Fixed32 x, Fixed32 y, Fixed32 z, Vec3Fx *velocity,
                  Fixed32 radius, BrqMesh *mesh, BrqContact *contact)
{
    Vec3Fx pos, next, edge, side, dir, cross;
    Vec3Fx *vertices, *normal;
    BrqPolygon *faces;
    Uint16 count, inside, i, *indices;
    Fixed32 start, end, best, distance, plane, dot, length;
    Vec3Fx *hit;
    Uint16 first, j, k, u, v;

    best = distance = 0x7fff0000;
    hit = NULL;
    count = mesh->faces;
    if (!count) {
        contact->hit = 0;
        return;
    }
    vertices = mesh->points;
    faces = mesh->polygons;
    pos.x = x;
    pos.y = y;
    pos.z = z;

    i = 0;
    while (i < count) {
        normal = &faces[i].normal;
        indices = faces[i].vertex;
        first = *indices;
        plane = -MTH_Dot(&vertices[first], normal);
        start = MTH_Dot(&pos, normal) + plane;
        if (start > 0 && start >= radius) {
            if (MTH_Dot(velocity, normal) < 0) {
                next.x = pos.x + velocity->x;
                next.y = pos.y + velocity->y;
                next.z = pos.z + velocity->z;
                end = MTH_Dot(&next, normal) + plane;
                if (end < radius) {
                    /* Project the next position onto the face and test its four edges. */
                    j = 0;
                    k = 1;
                    next.x -= MTH_Mul(normal->x, end);
                    next.y -= MTH_Mul(normal->y, end);
                    next.z -= MTH_Mul(normal->z, end);
                    inside = 1;
                    for (; j < 4; j++, k++) {
                        if (k == 4)
                            k = 0;
                        u = indices[j];
                        v = indices[k];
                        edge.x = vertices[v].x - vertices[u].x;
                        edge.y = vertices[v].y - vertices[u].y;
                        edge.z = vertices[v].z - vertices[u].z;
                        MTH_Normalize(&edge, &edge);
                        MTH_Cross(normal, &edge, &side);
                        MTH_Normalize(&side, &side);
                        plane = -MTH_Dot(&vertices[v], &side);
                        if (MTH_Dot(&next, &side) + plane > radius) {
                            inside = 0;
                            break;
                        }
                    }
                    if (inside == 1 && best > end) {
                        best = end;
                        distance = start;
                        hit = normal;
                    }
                }
            }
        }
        i++;
    }

    /* Measure the horizontal angle, then tilt in the dominant motion plane. */
    if (hit) {
        contact->hit = 1;
        dir.x = velocity->x;
        dir.y = 0;
        dir.z = velocity->z;
        MTH_Normalize(&dir, &dir);
        dot = -MTH_Dot(hit, &dir);
        MTH_Cross(hit, &dir, &cross);
        length = MTH_Length(&cross);
        if (cross.y > 0)
            length = -length;
        contact->z = FIX_Atan2(length, dot);

        if (abs(dir.x) >= abs(dir.z)) {
            dir.x = velocity->x;
            dir.y = velocity->y;
            dir.z = 0;
            MTH_Normalize(&dir, &dir);
            dot = -MTH_Dot(hit, &dir);
            MTH_Cross(hit, &dir, &cross);
            length = MTH_Length(&cross);
            if (cross.z > 0)
                length = -length;
            contact->x = FIX_Atan2(length, dot);
        } else {
            dir.x = 0;
            dir.y = velocity->y;
            dir.z = velocity->z;
            MTH_Normalize(&dir, &dir);
            dot = -MTH_Dot(hit, &dir);
            MTH_Cross(hit, &dir, &cross);
            length = MTH_Length(&cross);
            if (cross.x > 0)
                length = -length;
            contact->x = FIX_Atan2(length, dot);
        }
        contact->distance = distance - radius;
    } else {
        contact->hit = 0;
    }
}
