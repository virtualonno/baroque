#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "baroque/brq_render.h"

enum {
    BRQ_PULSE_PHASE_IDLE = 0,
    BRQ_PULSE_PHASE_GROW = 10,
    BRQ_PULSE_PHASE_SHRINK = 11
};

void brq_update_pulsing_fixture(BrqEntitySlot *entity)
{
    Vec3Fx scale;
    RenderTransform *parent;

    if (!entity->work.pulse.initialized) {
        entity->work.pulse.scale.z = entity->work.pulse.scale.y = entity->work.pulse.scale.x = 0x10000;
        entity->work.pulse.initialized = 1;
        entity->work.pulse.phase = BRQ_PULSE_PHASE_GROW;
    }
    switch (entity->work.pulse.phase) {
    case BRQ_PULSE_PHASE_IDLE:
        if (++entity->work.pulse.timer > 6) {
            entity->work.pulse.phase = BRQ_PULSE_PHASE_GROW;
            entity->work.pulse.timer = 0;
        }
        break;
    case BRQ_PULSE_PHASE_GROW:
        entity->work.pulse.scale.z += 0x51e;
        entity->work.pulse.scale.y += 0xccc;
        entity->position.y += 0x20000;
        entity->position.z += 0x30000;
        if (entity->work.pulse.scale.y > 0x11998) entity->work.pulse.phase = BRQ_PULSE_PHASE_SHRINK;
        break;
    case BRQ_PULSE_PHASE_SHRINK:
        entity->work.pulse.scale.z -= 0x51e;
        entity->work.pulse.scale.y -= 0xccc;
        entity->position.y -= 0x20000;
        entity->position.z -= 0x30000;
        if (entity->work.pulse.scale.y == 0x10000) entity->work.pulse.phase = BRQ_PULSE_PHASE_IDLE;
        break;
    }
    scale.x = entity->work.pulse.scale.x;
    scale.y = entity->work.pulse.scale.y;
    scale.z = entity->work.pulse.scale.z;
    switch (entity->flags & 0xc000) {
    case BRQ_FIXTURE_NORTH:
        g_brq_tile_angles.y = 0;
        break;
    case BRQ_FIXTURE_EAST:
        g_brq_tile_angles.y = 0x400000;
        break;
    case BRQ_FIXTURE_SOUTH:
        g_brq_tile_angles.y = 0x800000;
        break;
    case BRQ_FIXTURE_WEST:
        g_brq_tile_angles.y = 0xc00000;
        break;
    }
    parent = aaa_submit_mesh_node(0, NULL, &g_brq_tile_angles, &entity->position, NULL, 231, 133, 0, 0);
    aaa_submit_scene(parent, &g_brq_fixtures->models[entity->flags & 255], &entity->angles, NULL,
                     &scale, 231, 133, NULL);
    g_brq_tile_angles.y = 0;
}
