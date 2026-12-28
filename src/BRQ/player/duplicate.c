#include "baroque/brq_internal.h"
#include "baroque/brq_render.h"
#include "baroque/sys.h"

/* Interleaved X and Z offsets for the 24 candidate spawn positions. */

typedef BrqObject *(*BrqTraceFn)(BrqObject *, BrqObject *, Uint16);

/* 060859a8 */
void brq_duplicate_enemy(BrqObject *item, BrqObject *target)
{
    BrqObject *copy;
    Vec3Fx center;
    Uint16 i, index, tile;
    Uint32 mode;
    Uint16 type;
    Fixed32 *dz;
    BrqTraceFn trace;
    void (*play)(Uint16, Uint32, const void *);
    Fixed32 *dx;
    Uint16 sound;

    index = brq_object_type(target);
    i = 0;
    if (index > 26)
        return;
    type = g_brq_fixtures->spawns[i].type;
    while (index != type) {
        i++;
        type = g_brq_fixtures->spawns[i].type;
    }
    copy = g_brq_fixtures->spawns[i].create();
    if (!copy)
        return;

    dz = g_brq_spawn_z_offsets;
    center.x = (target->x & 0xff800000) + 0x400000;
    center.y = target->y;
    center.z = (target->z & 0xff800000) + 0x400000;
    index = brq_random_range(0, 23);
    i = 0;
    dx = &g_brq_spawn_offsets[0][0];
    do {
        mode = 0;
        trace = brq_trace_actors;
        sound = 0xaa0c;
        play = aaa_play_sfx;
        copy->x = center.x + dx[index * 2];
        copy->z = center.z + dz[index * 2];
        tile = brq_object_tile(copy) & 255;
        if (tile <= 235) {
            if (g_brq_fixtures->tile_properties[tile] &&
                g_brq_fixtures->tile_properties[tile]->radius)
                goto next;
        } else if (tile == 255) {
            goto next;
        }
        if (!trace(copy, g_brq_objects, 0)) {
            play(sound, mode, NULL);
            return;
        }
    next:
        if (++index > 23)
            index = 0;
    } while (++i < 24);
    brq_release_object(copy);
}
