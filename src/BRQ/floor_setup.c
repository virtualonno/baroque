#include "baroque/brq_internal.h"
#include "baroque/brq_hud.h"
#include "baroque/brq_render.h"
#include "baroque/sys.h"

void brq_setup_floor(void)
{
    BrqObject *item;
    BrqEntitySlot *marker;
    Uint16 i, *table, layout;

    /* Blank display, clear all object/entity/palette pools, and restore persistent player status flags. */
    SCL_SetFrameInterval();
    SCL_DisableDisplay(15);
    brq_reset_palette_tasks();
    brq_reset_buffer_entries();
    brq_clear_objects();
    brq_clear_records();
    brq_clear_all_actors();
    brq_clear_all_entities();
    g_brq_player_object = brq_create_player();
    if (BRQ_PLAYER->status_time[0]) g_brq_objects->flags |= 0x01000000;
    if (BRQ_PLAYER->status_time[1]) g_brq_objects->flags |= 0x02000000;
    if (BRQ_PLAYER->status_time[2]) g_brq_objects->flags |= 0x04000000;
    if (BRQ_PLAYER->status_time[3]) g_brq_objects->flags |= 0x08000000;
    if (BRQ_PLAYER->status_time[4]) g_brq_objects->flags |= 0x20000000;
    if (BRQ_PLAYER->status_time[5]) g_brq_objects->flags |= 0x40000000;
    if (BRQ_PLAYER->strength < BRQ_PLAYER->max_strength || BRQ_PLAYER->endurance < BRQ_PLAYER->max_endurance)
        g_brq_objects->flags |= 0x10000000;
    g_brq_tilt_controller = brq_create_object(brq_play_tilt_sequence, BRQ_OBJECT_POOL_EFFECTS, 0);
    brq_change_hp(g_brq_objects, 0);
    brq_setup_game_planes();
    g_brq_overlay_state.update = brq_show_first_frame;
    brq_set_dungeon(g_brq_fixtures->lighting);
    aaa_set_sound_tables((SoundTableEntry **)g_brq_fixtures->lighting, g_brq_sector_rooms);
    if (g_brq_fixtures->setup)
        g_brq_fixtures->setup();
    g_brq_exit_marker = NULL;
    /* Stage-group layout: 0x000 surface town, 0x100/0xF00 Neuro Tower, 0x200 side dungeon, 0x300 single room. */
    switch (BRQ_PLAYER->floor & 0xff00) {
    case BRQ_STAGE_SURFACE:
        brq_generate_layout(1);
        if (BRQ_PLAYER->flags & 0x40000000) {
            BRQ_PLAYER->flags &= ~0x40000000;
            g_brq_objects->angles.y = 0xc00000;
            g_brq_objects->x = -0x6000000;
            g_brq_objects->z = 0x8400000;
        } else {
            g_brq_objects->angles.y = 0;
            g_brq_objects->x = -0x6800000;
            g_brq_objects->z = 0x3000000;
        }
        brq_spawn_floor_enemies();
        brq_reset_spawn_intervals();
        item = brq_create_object(brq_update_normal_item, BRQ_OBJECT_POOL_ITEMS, 0);
        if (item) {
            brq_initialize_item(item, 0xb01);
            brq_init_floor_item(item);
            item->effect_flags = 0;
            item->x = -0x2600000;
            item->y = 0;
            item->z = 0xc000000;
        }
        item = brq_create_object(brq_update_normal_item, BRQ_OBJECT_POOL_ITEMS, 0);
        if (item) {
            brq_initialize_item(item, 0x101);
            brq_init_floor_item(item);
            item->x = -0x1200000;
            item->y = 0;
            item->z = 0xc200000;
        }
        brq_place_reserve_items();
        brq_spawn_floor_reserve();
        marker = brq_create_entity(brq_update_room_marker);
        marker->position.x = -0x1000000;
        marker->position.z = 0xcc00000;
        if (!BRQ_PLAYER->records[20].data[4]) {
            marker = brq_create_entity(brq_update_room_marker);
            marker->position.x = -0x7000000;
            marker->position.z = -0x400000;
        }
        break;
    case BRQ_STAGE_TOWER:
        if (BRQ_PLAYER->run_count)
            BRQ_PLAYER->progress_flags |= 0x1000;
        if (!(BRQ_PLAYER->floor & 255)) {
            brq_reset_layout();
            brq_place_room(brq_room(0), 0, 0);
            g_brq_objects->angles.y = 0xc00000;
            g_brq_objects->x = -0x6400000;
            g_brq_objects->z = 0xd400000;
            brq_place_room_marker();
            brq_spawn_floor_enemies();
            brq_spawn_floor_reserve();
            brq_spawn_floor_items();
            for (i = 0; i < 10 * sizeof(BrqInventorySlot); i++)
                ((Uint8 *)(g_brq_reserve_slots + 20))[i] = 0;
            for (i = 0; i < 20 * sizeof(BrqInventorySlot); i++)
                ((Uint8 *)g_brq_reserve_slots)[i] = 0;
            break;
        }
        if (BRQ_PLAYER->progress_flags & 0x40000) {
            brq_reset_layout();
            brq_place_room(brq_room(0), 0, 0);
            g_brq_objects->x = -0xd400000;
            g_brq_objects->z = 0x7400000;
            g_brq_objects->angles.y = 0;
            brq_spawn_floor_enemies();
            brq_spawn_floor_items();
            break;
        }
        /* fall through */
    case BRQ_STAGE_TOWER_ALT:
        /* Weighted 0..15 roll selects a procedural layout template for this tower depth. */
        table = g_brq_fixtures->layouts;
        i = brq_random_range(0, 15);
        for (;;) {
            layout = *table++;
            if (i < *table) break;
            i -= *table++;
        }
        brq_generate_layout(layout);
        brq_try_spawn_rooms(g_brq_objects, 255);
        if (!(BRQ_PLAYER->progress_flags & 0x20000))
            brq_place_room_marker();
        brq_spawn_fixed_actors();
        brq_spawn_floor_enemies();
        brq_reset_spawn_intervals();
        brq_spawn_floor_items();
        break;
    case BRQ_STAGE_SIDE:
        BRQ_PLAYER->progress_flags |= 0x2000;
        if (BRQ_PLAYER->progress_flags & 0x80000) {
            brq_reset_layout();
            brq_place_room(brq_room(11), 0, 0);
            brq_try_spawn_rooms(g_brq_objects, 255);
            item = brq_create_object(brq_init_floor_item, BRQ_OBJECT_POOL_ITEMS, 0);
            if (item) {
                if ((BRQ_PLAYER->floor & 255) == 4)
                    brq_initialize_item(item, 0xc18);
                else if ((BRQ_PLAYER->floor & 255) == 7)
                    brq_initialize_item(item, 0x707);
                else
                    brq_initialize_item(item, 0x11b);
                item->x = -0xe400000;
                item->z = 0xe400000;
            }
        } else {
            table = g_brq_fixtures->layouts;
            i = brq_random_range(0, 15);
            for (;;) {
                layout = *table++;
                if (i < *table) break;
                i -= *table++;
            }
            brq_generate_layout(layout);
            brq_try_spawn_rooms(g_brq_objects, 255);
            brq_place_room_marker();
            brq_spawn_floor_enemies();
            brq_reset_spawn_intervals();
            brq_spawn_floor_items();
            if (BRQ_PLAYER->floor == 0x201) {
                brq_spawn_floor_reserve();
                for (i = 0; i < 20 * sizeof(BrqInventorySlot); i++)
                    ((Uint8 *)g_brq_reserve_slots)[i] = 0;
            }
        }
        break;
    case BRQ_STAGE_RETURN:
        BRQ_PLAYER->progress_flags |= 0x4000;
        brq_reset_layout();
        brq_place_room(brq_room(0), 0, 0);
        g_brq_objects->angles.y = 0x800000;
        g_brq_objects->x = -0xdc00000;
        g_brq_objects->z = 0xdc00000;
        break;
    }
    /* Apply status tinting, condition-21 floor-entry guard (300 ticks), and reset per-floor accumulators. */
    brq_status_lighting();
    if (BRQ_PLAYER->condition == BRQ_CONDITION_PROTECTED)
        g_brq_protection_timer = 300;
    else
        g_brq_protection_timer = 0;
    if (BRQ_PLAYER->status_guard_timer || g_brq_protection_timer)
        brq_show_status_guard(g_brq_objects);
    g_brq_floor_start_timer = 20;
    g_brq_starvation_accumulator = 0;
    g_brq_vitality_accumulator = 0;
    g_brq_recovery_accumulator = 0;
    g_brq_impact_cooldown = 0;
}
