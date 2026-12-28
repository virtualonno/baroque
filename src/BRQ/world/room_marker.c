#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"
#include "baroque/brq_render.h"
#include "baroque/render.h"

void brq_update_room_marker(BrqEntitySlot *slot)
{
    Vec3Fx scale;

    if (!brq_in_view((BrqObject *)slot))
        return;
    if (!(slot->flags & 1)) {
        slot->work.marker.frame = 0;
        slot->work.marker.phase = 1;
        slot->work.marker.timer = 3;
        slot->work.marker.shade = 11;
        slot->work.marker.height = 0x18000;
        slot->flags |= 1;
    }
    slot->angles.y -= 0x20000;
    if (brq_ground_distance((BrqObject *)slot, g_brq_objects) < 200 * FIXED_ONE) {
        if (slot->work.marker.height != 0x4000)
            slot->work.marker.height -= 0x1000;
        if (slot->work.marker.shade)
            slot->work.marker.shade--;
    } else {
        if (slot->work.marker.height != 0x18000)
            slot->work.marker.height += 0x1000;
        if (slot->work.marker.shade != 11)
            slot->work.marker.shade++;
    }
    scale.y = slot->work.marker.height;
    scale.x = scale.z = 0x18000;
    slot->angles.x = slot->position.y = 0;
    aaa_submit_mesh_node(NULL, (const RenderMesh *)&g_brqRoomMeshes[slot->work.marker.frame], &slot->angles,
                         &slot->position, &scale, 0, 0, &g_brq_room_marker_shades[slot->work.marker.shade * 9], 0);
    slot->position.y = -160 * FIXED_ONE;
    slot->angles.x = 0x800000;
    aaa_submit_mesh_node(NULL, (const RenderMesh *)&g_brqRoomMeshes[slot->work.marker.frame], &slot->angles,
                         &slot->position, &scale, 0, 0, &g_brq_room_marker_shades[slot->work.marker.shade * 9], 0);
    if (!--slot->work.marker.timer) {
        slot->work.marker.timer = 2;
        slot->work.marker.frame = (slot->work.marker.frame + 1) & 3;
    }
}
