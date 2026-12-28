#include "baroque/brq_internal.h"
#include "saturn/types.h"
#include "baroque/brq_hud.h"
#include "ui/movie_scripts.inc"

void brq_script_check_clear_wait(void)
{
    if (g_brq_sequence_callback == NULL || g_brq_sequence_callback == brq_update_sequence) {
        g_brq_movie_wait_flag = 0U;
    }
}

void brq_script_noop(void)
{
}

void brq_script_update(void)
{
    Uint32 op;

    if (g_brq_movie_wait_flag == 0U) {
        while (g_brq_movie_script_yield == 0U) {
            op = *g_brq_movie_script_pc;
            g_brq_movie_script_pc++;
            g_brq_movie_opcodes[op]();
        }
        g_brq_movie_script_yield = 0U;
    }
}

void brq_script_op_call(void)
{
    void (*fn)(void);

    fn = (void (*)(void))*g_brq_movie_script_pc;
    g_brq_movie_script_pc++;
    fn();
}

void brq_script_op_jump(void)
{
    g_brq_movie_script_pc = (Uint32 *)*g_brq_movie_script_pc;
}

void brq_script_op_branch(void)
{
    Uint16 *sel;

    sel = (Uint16 *)*g_brq_movie_script_pc;
    g_brq_movie_script_pc++;
    g_brq_movie_script_pc = (Uint32 *)g_brq_movie_script_pc[*sel];
}

void brq_script_op_wait(void)
{
    g_brq_movie_wait_callback = (void (*)(void))*g_brq_movie_script_pc;
    g_brq_movie_script_pc++;
    g_brq_movie_wait_flag = 1U;
    g_brq_movie_script_yield = 1U;
}

void brq_script_op_end(void)
{
    g_brq_movie_wait_flag = 1U;
    g_brq_movie_script_yield = 1U;
    g_brq_movie_done = 1U;
}
