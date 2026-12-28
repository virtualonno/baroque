#if !defined(BAROQUE_BRQ_MOVIE_H)
#define BAROQUE_BRQ_MOVIE_H

#include "baroque/brq_input.h"
#include "baroque/sys.h"

typedef void (*BrqScriptOpFn)(void);

/*
 * Cutscene and movie playback hooks and controller polling.
 */

extern void (*g_brq_sequence_callback)(void);
extern void (*g_brq_movie_wait_callback)(void);

void brq_movie_noop(void);
void brq_run_post_callback(void);
void brq_run_pre_callback(void);
void brq_poll_movie_pad(void);


extern Uint32 g_brq_selected_sequence;
extern LoadListEntry *g_brq_sequence_cursor;
extern LoadListEntry g_brq_sequence_a[];
extern LoadListEntry g_brq_sequence_b[];
extern BrqScriptOpFn g_brq_event_opcodes[];
extern BrqScriptOpFn g_brq_movie_opcodes[];
extern GfsHandle *g_brq_movie_file;
extern Sint16 g_brq_movie_fade_offset;
extern Sint32 g_brq_sequence_bytes_read;
extern Sint32 g_brq_sequence_file_size;
extern Uint16 g_brq_movie_done;
extern Uint16 g_brq_movie_script_yield;
extern Uint16 g_brq_movie_wait_flag;
extern Uint16 g_brq_movie_waiting;
extern Uint16 g_brq_sequence_phase;
extern Uint16 g_brq_sequence_started;
extern Uint32 *g_brq_movie_script_pc;
extern Uint32 brq_select_floor_data(void);
extern Uint32 brq_select_surface_data(void);
extern Uint32 g_brq_movie_choice_script[];
extern Uint32 g_brq_movie_intro_choice_script[];
extern Uint32 g_brq_movie_intro_script[];
extern Uint8 *g_brq_sequence_destination;
extern Uint8 g_brq_depth_four_route_flags;
extern Uint8 g_brq_movie_file_open;
extern Uint8 g_brq_surface_route_flags;
extern Uint8 g_brq_surface_route_state;
extern void brq_draw_movie_stats(void);
extern void brq_init_fixture_sprites(void);
extern void brq_load_initial_sprites(void);
extern void brq_script_update(void);
extern void brq_update_sequence(void);
extern void brq_vblank_in(void);

#endif /* BAROQUE_BRQ_MOVIE_H */
