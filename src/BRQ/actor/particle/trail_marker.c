#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"
#include "baroque/render.h"

/* The actor ring uses its last 24 bytes as scale and marker state here. */
typedef struct BrqTrailMarker {
    void (*update)(BrqActor *actor);
    Vec3Fx angles, position, velocity, scale;
    Uint8 variant, emitted;
    Uint16 timer;
    Fixed32 growth;
    Uint16 state, type;
} BrqTrailMarker;

/* 06065a90 */
void brq_update_trail_marker(BrqActor *actor)
{
    BrqTrailMarker *marker = (BrqTrailMarker *)actor;

    if (!(marker->state & 1)) {
        marker->angles.z = brq_effect_random() & 0xf80000;
        marker->angles.x = 0x400000;
        marker->growth = g_brq_trail_growth[marker->type] / 32;
        marker->variant = brq_effect_random() & 8;
        marker->emitted = 0;
        marker->timer = 200;
        marker->state |= 1;
    }
    if (marker->timer && !marker->emitted) {
        marker->timer--;
        if (brq_shared_room((BrqObject *)marker, g_brq_objects) != 0xffff &&
            brq_ground_distance((BrqObject *)marker, g_brq_objects) < 0x200000 &&
            brq_attach_record((BrqObject *)marker, brq_emit_player_trail))
            marker->emitted++;
    }
    if (marker->scale.z != g_brq_trail_growth[marker->type]) {
        marker->scale.x = marker->scale.y = marker->scale.z += marker->growth;
        if (marker->scale.x > g_brq_trail_growth[marker->type])
            marker->scale.x = marker->scale.y = marker->scale.z = g_brq_trail_growth[marker->type];
    }
    aaa_submit_mesh_node(NULL, (const RenderMesh *)g_brqImpactMesh4, &marker->angles, &marker->position,
                         &marker->scale, 40, 2, NULL, 0);
}
