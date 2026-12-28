#if !defined(BAROQUE_BRQ_INPUT_H)
#define BAROQUE_BRQ_INPUT_H

#include "baroque/sys.h"
#include "baroque/brq_player.h"
#include "baroque/brq_dungeon.h"

/*
 * Controller polling, frame synchronization, and game-loop state interface.
 */

/* Resident audio tick helpers */
extern void aaa_audio_tick_heartbeat(Uint16 stage_id);
extern void aaa_audio_update_pcm_channels(void);

/* Gameplay input and frame state globals */
extern PadState g_brq_pads[2];
extern Uint16   g_brq_stage_key;
extern Uint16   g_brq_pad_trigger;
extern Uint16   g_brq_cancel_button;
extern Uint8    g_brq_event_suspended;


extern BrqInventorySlot g_brq_reserve_slots[30];
extern BrqObject *brq_create_player(void);
extern Uint16 brq_floor_result(void);
extern Uint16 brq_run_movie_sequence(void);
extern Uint16 brq_save_options(BrqPlayerWork *player);
extern Uint16 brq_save_player(BrqPlayerWork *player);
extern Uint16 g_brq_floor_result;
extern Uint16 g_brq_floor_sounds[];
extern Uint16 g_brq_game_frame_count;
extern Uint16 g_brq_initial_sequence;
extern Uint32 brq_rng_get_seed(void);
extern Uint32 brq_select_work_data(void);
extern Uint8 *g_brq_seed_rtc;
extern void brq_clear_all_actors(void);
extern void brq_clear_all_entities(void);
extern void brq_clear_objects(void);
extern void brq_clear_records(void);
extern void brq_event_script_update(void);
extern void brq_generate_layout(Uint16 floor);
extern void brq_load_player_state(void);
extern void brq_place_reserve_items(void);
extern void brq_place_room_marker(void);
extern void brq_play_tilt_sequence(BrqObject *object);
extern void brq_poll_pads(void);
extern void brq_reset_buffer_entries(void);
extern void brq_reset_palette_tasks(void);
extern void brq_reset_spawn_intervals(void);
extern void brq_rng_set_seed(Uint32 seed);
extern void brq_run_game_loop(void);
extern void brq_seed_rng_from_rtc(void);
extern void brq_set_dungeon(BrqDungeon *dungeon);
extern void brq_setup_floor(void);
extern void brq_show_first_frame(void);
extern void brq_spawn_fixed_actors(void);
extern void brq_spawn_floor_enemies(void);
extern void brq_spawn_floor_items(void);
extern void brq_spawn_floor_reserve(void);
extern void brq_sync_frame(void);
extern void brq_tick_text(void);
extern void brq_update_palettes(void);

#endif /* BAROQUE_BRQ_INPUT_H */
