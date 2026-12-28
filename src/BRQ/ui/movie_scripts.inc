/* Movie and save sequence programs for brq_script_update. */
#include "saturn/types.h"

typedef void (*MovieOp)(void);

extern void SCL_DisplayFrame(void);
extern void brq_load_initial_sprites(void);
extern void brq_setup_movie_plane(void);
extern void brq_draw_movie_choice_dialog(void);
extern void brq_draw_movie_notice_b(void);
extern void brq_draw_movie_notice_c(void);
extern void brq_start_sequence_a(void);
extern void brq_start_sequence_b(void);
extern void brq_start_selected_sequence(void);
extern void brq_start_sequence_chain(void);
extern void brq_script_brighten(void);
extern void brq_script_darken(void);
extern void brq_update_movie_choice(void);
extern void brq_wait_script_frames(void);
extern void brq_finish_save_script(void);
extern void brq_wait_script_last_record(void);
extern void brq_wait_script_terminator(void);
extern void brq_script_check_clear_wait(void);
extern void brq_script_noop(void);
extern void brq_script_op_call(void);
extern void brq_script_op_jump(void);
extern void brq_script_op_branch(void);
extern void brq_script_op_wait(void);
extern void brq_script_op_end(void);
extern Uint16 g_brq_movie_choice;

MovieOp g_brq_movie_opcodes[5] = {
    brq_script_op_call, brq_script_op_jump,
    brq_script_op_branch, brq_script_op_wait,
    brq_script_op_end
};

/* The VM advances by one longword per opcode or operand. */
#define CALL(fn) 0, (Uint32)(fn)
#define JUMP(pc) 1, (Uint32)(pc)
#define BRANCH(sel) 2, (Uint32)&(sel)
#define WAIT(fn) 3, (Uint32)(fn)
#define END 4

extern Uint32 g_brq_movie_intro_script[];
extern Uint32 g_brq_movie_choice_script[];
extern Uint32 g_brq_movie_intro_choice_script[];
extern Uint32 g_brq_movie_wait_clear[];
extern Uint32 g_brq_movie_wait_last[];
extern Uint32 g_brq_movie_save_script[];
extern Uint32 g_brq_movie_wait_frames[];
extern Uint32 g_brq_movie_fade_out[];

Uint32 g_brq_movie_intro_script[] = {
    CALL(brq_start_sequence_a),
    WAIT(brq_wait_script_terminator),
    CALL(brq_setup_movie_plane),
    CALL(brq_draw_movie_notice_c),
    CALL(SCL_DisplayFrame),
    CALL(brq_start_sequence_b),
    WAIT(brq_script_brighten),
    WAIT(brq_wait_script_terminator),
    CALL(brq_load_initial_sprites),
    CALL(brq_start_selected_sequence),
    JUMP(g_brq_movie_wait_last)
};

Uint32 g_brq_movie_choice_script[] = {
    CALL(brq_setup_movie_plane),
    CALL(brq_draw_movie_choice_dialog),
    CALL(SCL_DisplayFrame),
    CALL(brq_start_selected_sequence),
    WAIT(brq_script_brighten),
    WAIT(brq_update_movie_choice),
    BRANCH(g_brq_movie_choice),
        (Uint32)g_brq_movie_wait_last,
        (Uint32)g_brq_movie_save_script,
        (Uint32)g_brq_movie_wait_frames
};

Uint32 g_brq_movie_intro_choice_script[] = {
    CALL(brq_start_sequence_a),
    WAIT(brq_wait_script_terminator),
    CALL(brq_setup_movie_plane),
    CALL(brq_draw_movie_choice_dialog),
    CALL(SCL_DisplayFrame),
    CALL(brq_start_sequence_chain),
    WAIT(brq_script_brighten),
    WAIT(brq_update_movie_choice),
    BRANCH(g_brq_movie_choice),
        (Uint32)g_brq_movie_wait_clear,
        (Uint32)g_brq_movie_save_script,
        (Uint32)g_brq_movie_wait_frames
};

Uint32 g_brq_movie_wait_clear[] = {
    WAIT(brq_script_check_clear_wait),
    JUMP(g_brq_movie_wait_last)
};

Uint32 g_brq_movie_wait_last[] = {
    WAIT(brq_wait_script_last_record),
    JUMP(g_brq_movie_fade_out)
};

Uint32 g_brq_movie_save_script[] = {
    CALL(brq_finish_save_script),
    WAIT(brq_wait_script_frames),
    CALL(brq_draw_movie_notice_b),
    WAIT(brq_script_noop),
    JUMP(g_brq_movie_wait_frames)
};

Uint32 g_brq_movie_wait_frames[] = {
    WAIT(brq_wait_script_frames),
    JUMP(g_brq_movie_fade_out)
};

Uint32 g_brq_movie_fade_out[] = {
    WAIT(brq_script_darken),
    WAIT(brq_wait_script_terminator),
    END
};
