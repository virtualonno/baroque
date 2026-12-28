#include "baroque/brq_internal.h"
#include "baroque/brq_render.h"
#include "baroque/brq_vram.h"

/* 0605cb74 */
void brq_assign_sprite_region(BrqObject *object, Uint16 type)
{
    Uint16 alias, i, index;
    BrqSpriteRegion *region;
    BrqObjectStats *stats;

    alias = 0;
    if (type == 24)
        alias = 3;
    else if (type == 25)
        alias = 9;
    else if (type == 26)
        alias = 18;
    if (alias) {
        for (i = 0; i < 8; i++) {
            if (g_brq_sprite_regions[i].type == type)
                break;
        }
        if (i == 8) {
            for (i = 0; i < 8; i++) {
                if (g_brq_sprite_regions[i].type == alias) {
                    alias = i;
                    for (; i < 8; i++) {
                        if (!g_brq_sprite_regions[i].start) {
                            g_brq_sprite_regions[i].start = g_brq_sprite_regions[alias].start;
                            g_brq_sprite_regions[i].end = g_brq_sprite_regions[alias].end;
                            g_brq_sprite_regions[i].type = type;
                            break;
                        }
                    }
                    break;
                }
            }
        }
    }
    region = g_brq_sprite_regions;
    for (alias = 8; alias; alias--, region++) {
        if (region->type == type)
            break;
    }
    if (alias) {
        index = 8 - alias;
        stats = brq_object_stats(object);
        i = brq_object_index(object) - 1;
        stats->type = (119 + i * 8) | (index << 8);
        stats->sprite_addr = g_brq_dynamic_sprite_base + i * 8192;
        stats->state = 0;
    }
}
