#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

void brq_hit_nearby_enemies(BrqObject *object);

/* 060635f8 */
void brq_spawn_at_player(void)
{
    BrqObject *object;

    object = brq_create_object(brq_hit_nearby_enemies, BRQ_OBJECT_POOL_ITEMS, 0);
    if (object) {
        object->x = g_brq_objects->x;
        object->z = g_brq_objects->z;
    }
}

/* 0606362c */
void brq_hit_nearby_enemies(BrqObject *object)
{
    BrqObject *enemy;

    brq_spawn_compound_effect(g_brq_objects);
    brq_set_object_effect(object, 100, 1);
    enemy = &g_brq_objects[1];
    do {
        if (brq_object_has_shape(enemy) && brq_target_distance(object, enemy, 0x3000000))
            brq_draw_message(g_brq_msg_hit_damage, brq_apply_hit(object, enemy, 0, 0xff000000, 0), 0);
        enemy++;
    } while (enemy < &g_brq_objects[15]);

    brq_release_object(object);
}
