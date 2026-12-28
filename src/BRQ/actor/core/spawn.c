#include "baroque/brq_internal.h"
#include "baroque/brq_render.h"
#include "baroque/brq_items.h"

/* 0606109c */
void brq_spawn_fixed_actors(void)
{
    BrqSpawnEntry *entry = g_brq_fixtures->spawns;
    Uint16 count = g_brq_fixtures->spawn_count;
    BrqObject *object;

    do {
        if (entry->flags & 1) {
            object = entry->create();
            if (object && !brq_try_spawn_rooms(object, 255)) {
                brq_release_object(object);
            }
        }
        entry++;
    } while (--count);
}

/* 06061118 */
void brq_spawn_floor_enemies(void)
{
    Uint16 *table = g_brq_fixtures->enemy_counts;
    Uint16 roll, count;
    BrqObject *object;

    if (!table) {
        return;
    }
    roll = brq_random_range(0, 15);
    count = *table++;
    while (roll >= *table) {
        roll -= *table++;
        count = *table++;
    }
    if (!(g_brq_stage_key & 0xff00)) {
        do {
            object = brq_random_enemy();
            if (object) {
                brq_place_surface_enemy(object);
            }
        } while (--count);
    } else {
        do {
            object = brq_random_enemy();
            if (object && !brq_place_on_floor(object, 255)) {
                brq_release_object(object);
            }
        } while (--count);
    }
}

/* 060611e0 */
BrqObject *brq_random_enemy(void)
{
    Uint16 *weight = g_brq_fixtures->weights;
    Uint16 roll, i;
    BrqCreateFn create;
    BrqObject *object;

    roll = brq_random_range(0, 255);
    i = 0;
    for (;;) {
        if (g_brq_fixtures->spawns[i].type <= 26 && roll < *weight) {
            create = g_brq_fixtures->spawns[i].create;
            object = create();
            if (object) {
                return object;
            }
            /* If the selected type is exhausted, try entries in table order. */
            weight = g_brq_fixtures->weights;
            roll = 255;
            i = 0;
            for (;;) {
                if (g_brq_fixtures->spawns[i].type <= 26) {
                    create = g_brq_fixtures->spawns[i].create;
                    object = create();
                    if (object) {
                        return object;
                    }
                }
                roll -= *weight;
                if ((Sint16)roll <= 0) {
                    return NULL;
                }
                weight++;
                i++;
            }
        }
        roll -= *weight;
        if ((Sint16)roll <= 0) {
            return NULL;
        }
        weight++;
        i++;
    }
}

/* 060612a0 */
void brq_reset_spawn_intervals(void)
{
    g_brq_spawn_interval_index = 0;
    brq_next_spawn_interval();
}

/* 060612c0 */
void brq_next_spawn_interval(void)
{
    g_brq_spawn_timer = g_brq_fixtures->intervals[g_brq_spawn_interval_index];
    if (g_brq_spawn_timer) {
        g_brq_spawn_interval_index++;
    } else {
        g_brq_spawn_timer = g_brq_fixtures->intervals[g_brq_spawn_interval_index - 1];
    }
}

/* 06061308 */
void brq_update_enemy_spawns(void)
{
    BrqObject *object;
    Uint16 room;

    if (g_brq_fixtures->intervals && !--g_brq_spawn_timer) {
        if (!(g_brq_stage_key & 0xff00)) {
            object = brq_random_enemy();
            if (object) {
                brq_place_surface_enemy(object);
            }
        } else {
            room = brq_object_sector_room(g_brq_objects);
            object = brq_random_enemy();
            if (object) {
                if (!brq_place_on_floor(object, room) ||
                    brq_target_distance(g_brq_objects, object, 640 * FIXED_ONE)) {
                    brq_release_object(object);
                }
            }
        }
        brq_next_spawn_interval();
    }
}

/* 060613cc */
void brq_place_surface_enemy(BrqObject *object)
{
    object->x = (brq_rng_next() & 0x1800000) + 0x400000;
    object->z = (brq_rng_next() & 0x1800000) + 0x400000;
    if (brq_random_range(0, 3)) {
        object->x += 0x400000;
        object->z += 0xa800000;
    } else {
        object->x -= 0xc400000;
        object->z += 0x3000000;
    }
    if (brq_trace_actors(object, g_brq_objects, 0) ||
        brq_target_distance(g_brq_objects, object, 640 * FIXED_ONE)) {
        brq_release_object(object);
    }
}

/* 06061480 */
void brq_spawn_floor_items(void)
{
    Uint16 *table = g_brq_fixtures->item_counts;
    Uint16 roll, count;
    BrqObject *item;

    if (!table) {
        return;
    }
    roll = brq_random_range(0, 15);
    count = *table++;
    while (roll >= *table) {
        roll -= *table++;
        count = *table++;
    }
    do {
        item = brq_create_object(brq_init_floor_item, BRQ_OBJECT_POOL_ITEMS, 0);
        if (item) {
            brq_initialize_item(item, brq_random_item());
            brq_init_floor_item(item);
            if (!brq_place_on_floor(item, 255)) {
                brq_release_object(item);
            }
        }
    } while (--count);
}
