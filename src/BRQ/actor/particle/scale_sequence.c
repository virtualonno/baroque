#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"

/* 0605ffd0 */
void brq_tick_scale_sequence(BrqObject *object, BrqScaleWord *sequence)
{
    BrqObjectStats *stats = brq_object_stats(object);

    if (!--stats->scale_timer) {
        if (!sequence)
            sequence = (BrqScaleWord *)g_brq_scale_sequence;
        stats->scale_timer = sequence[stats->scale_index + 1].halves[1];
        object->scale.y = sequence[stats->scale_index + 2].scale;
        stats->scale_index += 2;
        if (stats->scale_index / 2 == sequence[0].halves[1])
            stats->scale_index = 0;
    }
}
