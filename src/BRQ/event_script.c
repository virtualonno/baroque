#include "baroque/brq_internal.h"
#include "saturn/types.h"
#include "baroque/brq_hud.h"
#include "ui/inventory_vm.inc"

Uint8 *g_brq_text_operand __attribute__((section(".b0"))) = 0;
BrqSpriteRegion g_brq_sprite_regions[8] __attribute__((section(".b1"))) = { 0 };
Uint32 g_brq_text_command_address __attribute__((section(".b2"))) = 0;
BrqEntityRecord g_brq_effect_records[BRQ_RECORD_COUNT] __attribute__((section(".b3"))) = { 0 };
Uint8 g_brq_event_yield __attribute__((section(".b4"))) = 0;
Uint8 g_brq_item_script_result __attribute__((section(".b4"))) = 0;
Uint32 g_brq_attribute_backup[8] __attribute__((section(".b5"))) = { 0 };
Uint16 g_brq_condition_all __attribute__((section(".b5"))) = 0;
Uint16 g_brq_item_cursor __attribute__((section(".b5"))) = 0;
Uint8 g_brq_item_script_selection __attribute__((section(".b5"))) = 0;
Uint16 g_brq_previous_attribute __attribute__((section(".b5"))) = 0;
Uint32 g_brq_saved_object_flags __attribute__((section(".b5"))) = 0;
Uint8 g_brq_item_identified __attribute__((section(".b5"))) = 0;
Uint8 g_brq_item_use_mode __attribute__((section(".b5"))) = 0;

void brq_event_script_update(void)
{
    Uint32 op;

    if (g_brq_event_suspended == 0U) {
        while (g_brq_event_yield == 0U) {
            op = *g_brq_event_pc;
            g_brq_event_pc++;
            g_brq_event_opcodes[op]();
        }
        g_brq_event_yield = 0U;
    }
}

void brq_event_script_op_call(void)
{
    void (*fn)(void);

    fn = (void (*)(void))*g_brq_event_pc;
    g_brq_event_pc++;
    fn();
}

void brq_event_script_op_jump(void)
{
    g_brq_event_pc = (Uint32 *)*g_brq_event_pc;
}

void brq_event_script_op_branch(void)
{
    Uint8 *sel;

    sel = (Uint8 *)*g_brq_event_pc;
    g_brq_event_pc++;
    g_brq_event_pc = (Uint32 *)g_brq_event_pc[*sel];
}

void brq_event_script_op_wait(void)
{
    g_brq_overlay_state.update = (BrqScriptOpFn)*g_brq_event_pc;
    g_brq_event_pc++;
    g_brq_event_suspended = 1U;
    g_brq_event_yield = 1U;
}

/* 060751bc */
void brq_event_script_op_end(void)
{
    g_brq_overlay_state.update = NULL;
    g_brq_event_pc = NULL;
    g_brq_event_suspended = 1;
    g_brq_event_yield = 1;
}

/* 060751e8 */
void brq_event_script_op_select(void)
{
    Uint8 *selector;
    Uint32 count;

    selector = (Uint8 *)*g_brq_event_pc++;
    count = *g_brq_event_pc++;
    if (*selector < count) {
        ((BrqScriptOpFn)g_brq_event_pc[*selector])();
    }
    g_brq_event_pc += count;
}
