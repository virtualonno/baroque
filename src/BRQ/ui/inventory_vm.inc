/* Inventory event interpreter state and dispatch. */
#include "saturn/types.h"

typedef void (*EventOp)(void);

extern void brq_event_script_op_call(void);
extern void brq_event_script_op_jump(void);
extern void brq_event_script_op_branch(void);
extern void brq_event_script_op_wait(void);
extern void brq_event_script_op_end(void);
extern void brq_event_script_op_select(void);

Uint32 *g_brq_event_pc = NULL;
Uint8 g_brq_event_suspended = 1;
EventOp g_brq_event_opcodes[6] = {
    brq_event_script_op_call, brq_event_script_op_jump,
    brq_event_script_op_branch, brq_event_script_op_wait,
    brq_event_script_op_end, brq_event_script_op_select
};
