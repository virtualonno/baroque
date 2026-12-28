#include "baroque/brq_internal.h"
#include "baroque/brq_render.h"
#include "baroque/brq_vram.h"

/* 060584d8 */
void brq_init_fixture_sprites(void)
{
    Uint16 i, count;
    BrqSpawnEntry *entry;

    for (i = 0; i < 8; i++) {
        g_brq_sprite_regions[i].start = 0;
        g_brq_sprite_regions[i].end = 0;
        g_brq_sprite_regions[i].type = 0;
    }
    if (g_brq_fixtures->spawns) {
        entry = g_brq_fixtures->spawns;
        count = g_brq_fixtures->spawn_count;
        do {
            brq_reserve_sprite_region(entry->type, *entry->data);
            entry++;
        } while (--count);
    }
    brq_stage_sprite_pack(&g_brq_fixtures->sprite_pack);
}
