#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "baroque/brq_hud.h"
#include "baroque/brq_vram.h"
#include "actor_types.inc"

Uint16 g_brq_random_move_direction __attribute__((section(".b0"))) = 0;
Uint16 g_brq_vitality_accumulator __attribute__((section(".b0"))) = 0;
BrqActor *g_brq_actor_head __attribute__((section(".b0"))) = 0;
Uint32 g_brq_player_work[0x10f8 / 4] __attribute__((section(".b1"))) = { 0 };
Uint32 g_brq_equipment_effect_flags __attribute__((section(".b2"))) = 0;
BrqObject *g_brq_text_callback_object __attribute__((section(".b2"))) = 0;
Uint16 g_brq_floor_start_timer __attribute__((section(".b2"))) = 0;
Uint32 g_brq_dynamic_sprite_base __attribute__((section(".b2"))) = 0;
Uint32 g_brq_dynamic_sprite_cursor __attribute__((section(".b2"))) = 0;
BrqActor g_brq_actors[BRQ_MAX_ACTORS] __attribute__((section(".b3"))) = { 0 };
BrqEntitySlot g_brq_entity_slots[BRQ_MAX_ENTITIES] __attribute__((section(".b3"))) = { 0 };
Uint16 g_brq_starvation_accumulator __attribute__((section(".b4"))) = 0;
Uint16 g_brq_dispatch_count __attribute__((section(".b4"))) = 0;
Uint16 g_brq_text_record_index __attribute__((section(".b4"))) = 0;
Uint16 g_brq_text_command __attribute__((section(".b4"))) = 0;
BrqObject g_brq_objects[BRQ_OBJECT_COUNT] __attribute__((section(".b5"))) = { 0 };
BrqObject *g_brq_exit_marker __attribute__((section(".cbss"))) = 0;
Uint16 g_brq_protection_timer __attribute__((section(".cbss"))) = 0;
Uint32 g_brq_tile_sprite_base __attribute__((section(".cbss"))) = 0;
Uint32 g_brq_text_value __attribute__((section(".cbss"))) = 0;
BrqObjectStats g_brq_object_stats_pool[65] __attribute__((section(".cbss"))) = { 0 };
void (*g_brq_text_callback)(BrqObject *) __attribute__((section(".cbss"))) = 0;
Uint16 g_brq_recovery_accumulator __attribute__((section(".cbss"))) = 0;
BrqObject *g_brq_tilt_controller __attribute__((section(".cbss"))) = 0;
Uint16 g_brq_wave_repeat_count __attribute__((section(".cbss"))) = 0;
Uint16 g_brq_impact_cooldown __attribute__((section(".cbss"))) = 0;
BrqObject *g_brq_impact_target __attribute__((section(".cbss"))) = 0;

/* 0605ccb4 */
void brq_init_object_stats(BrqObject *object)
{
    BrqObjectStats *stats;
    BrqTypeInfo *info;

    stats = brq_object_stats(object);
    if (brq_object_type(object) <= 26) {
        info = brq_type_info(object);
        stats->hp = info->hp;
        stats->base_param = info->base_param;
    } else {
        stats->hp = 999;
    }
    object->y = 0;
    object->scale.x = object->scale.y = object->scale.z = FIXED_ONE;
    object->extra_offset.x = object->extra_offset.y = object->extra_offset.z = 0;
}

/* 0605cd3c */
Uint16 brq_object_type(BrqObject *object)
{
    BrqObjectStats *stats;

    if (object != g_brq_objects) {
        stats = brq_object_stats(object);
        if (stats != NULL) {
            return g_brq_sprite_regions[stats->type >> 8].type;
        }
    }
    return 0;
}

/* 0605cd80 */
BrqTypeInfo *brq_type_info(BrqObject *object)
{
    if (object < &g_brq_objects[1] || object >= &g_brq_objects[65]) {
        return NULL;
    }
    return &g_brq_object_types[brq_object_type(object)];
}

/* 0605cdc0 */
Uint16 brq_object_has_shape(BrqObject *object)
{
    BrqObjectStats *stats;

    stats = brq_object_stats(object);
    if (stats == NULL) {
        if (object == g_brq_objects && !(object->flags & 0x1000) && object->shape) {
            return TRUE;
        }
        return FALSE;
    }
    if (!stats->type && !stats->item) {
        return FALSE;
    }
    if (object->flags & 0x1000) {
        return FALSE;
    }
    if (stats->type && brq_object_type(object) > 26) {
        return TRUE;
    }
    if (object->shape != NULL) {
        return TRUE;
    }
    return FALSE;
}

/* 0605ce40 */
void brq_dispatch_frame(void)
{
    BrqObject *object;
    BrqEntityRecord *record;
    BrqActor *actor;
    BrqEntitySlot *slot;

    g_brq_dispatch_count = 0;
    object = g_brq_objects;
    brq_update_object(object);
    aaa_set_light_pos(g_brq_player_object->x, g_brq_player_object->y, g_brq_player_object->z);
    aaa_set_camera_rot(g_brq_player_object->angles.x, g_brq_player_object->angles.y, g_brq_player_object->angles.z);
    aaa_begin_3d_frame();
    aaa_set_camera_vectors(0, &g_brq_player_object->angles, (Vec3Fx *)&g_brq_player_object->x);
    if ((BRQ_PLAYER->flags & 0x10) && !text_get_flags()) {
        BRQ_PLAYER->flags &= ~0x10;
    }
    brq_tick_inventory();
    object++;
    do {
        brq_update_object(object);
        object++;
    } while (object < &g_brq_objects[BRQ_OBJECT_COUNT]);
    record = g_brq_effect_records;
    do {
        if (record->update) {
            record->update(record);
        }
        record++;
    } while (record < &g_brq_effect_records[BRQ_RECORD_COUNT]);
    actor = g_brq_actors;
    do {
        if (actor->update) {
            actor->update(actor);
        }
        actor++;
    } while (actor < &g_brq_actors[BRQ_MAX_ACTORS]);
    slot = g_brq_entities;
    do {
        if (slot->handler) {
            slot->handler(slot);
            if (slot->flags & 0x100) {
                slot->flags &= ~0x100;
            }
        }
        slot++;
    } while (slot < &g_brq_entities[BRQ_MAX_ENTITIES]);
    brq_update_enemy_spawns();
    brq_update_hud();
    if (g_brq_floor_start_timer == 0) {
        g_brq_floor_start_timer = 20;
    }
    g_brq_floor_start_timer--;
}

/* 0605cfa8 */
void brq_update_object(BrqObject *object)
{
    Uint32 old_flags;
    BrqObjectFn update;

    update = object->update;
    if (update != NULL && update != (BrqObjectFn)BRQ_PAIRED_SLOT) {
        old_flags = object->flags;
        update(object);
        if (object < &g_brq_objects[15]) {
            if (!(object->flags & 0x1000) && (object->flags & 0x700) &&
                !(old_flags & 0x10) && !(object->flags & 0x10)) {
                object->flags &= 0xfff8f8ff;
            }
        }
        if (object < &g_brq_objects[15]) {
            if (object->flags & 0x2000) {
                object->flags &= ~0x2000;
            }
        }
        if (object->shape != NULL) {
            brq_update_bounds(object);
        }
        brq_tick_actor_status(object);
    }
    g_brq_dispatch_count++;
}
