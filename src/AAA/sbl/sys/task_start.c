#include "saturn/csh.h"
#include "saturn/int.h"
#include "saturn/smpc.h"
#include "saturn/spr.h"

Uint8 g_task_free_lock __attribute__((section(".xbss"))) = 0;
TaskQueue g_task_queues[6] __attribute__((section(".b0"))) = { 0 };
TaskQueue g_task_waiting[2] __attribute__((section(".b0"))) = { 0 };
Task g_task_slave_context __attribute__((section(".b0"))) = { 0 };
Uint32 g_task_stack_base[0x800 / sizeof(Uint32)] __attribute__((section(".b1"))) = { 0 };
Uint32 g_task_idle_stack_top[0x800 / sizeof(Uint32)] __attribute__((section(".b1"))) = { 0 };
Uint32 g_task_slave_stack_top[0x8000 / sizeof(Uint32)] __attribute__((section(".b1"))) = { 0 };
Uint8 g_task_queue_three_lock __attribute__((section(".b1"))) = 0;
Uint8 g_aaa_task_start_flag __attribute__((section(".b1"))) = 0;
Uint8 g_task_schedule_lock __attribute__((section(".b1"))) = 0;
Uint8 g_task_locks[0x200] __attribute__((section(".b2"))) = { 0 };
Uint8 g_task_master_lock __attribute__((section(".b2"))) = 0;
Task *g_task_master_current __attribute__((section(".b2"))) = 0;
TaskQueue g_task_wait_queues[256] __attribute__((section(".b3"))) = { 0 };
Task g_task_idle_context __attribute__((section(".b3"))) = { 0 };
Uint8 g_task_dispatch_lock __attribute__((section(".b3"))) = 0;
Task g_task_master_context __attribute__((section(".b3"))) = { 0 };
Uint8 g_task_shared_lock __attribute__((section(".b3"))) = 0;
Task g_task_pool[16] __attribute__((section(".b3"))) = { 0 };
Uint8 g_task_slave_lock __attribute__((section(".b3"))) = 0;
Uint8 g_task_fallback_lock __attribute__((section(".b3"))) = 0;
Task *g_task_slave_current __attribute__((section(".b3"))) = 0;

void TASK_RestartSlave(void)
{
    volatile Uint16 delay[1];

    for (delay[0] = 0; delay[0] < 20000; delay[0]++) {
    }
    SH2_FRT->tier = 1;
    while (SMPC_SF & 1) {
    }
    SMPC_SF = 1;
    SMPC_COMREG = SMPC_CMD_SSHOFF;
    while (SMPC_SF & 1) {
    }
    for (delay[0] = 0; delay[0] < 20000; delay[0]++) {
    }
    INT_SET_CPU_VECTOR(0x94, TASK_SlaveEntry);
    SMPC_SF = 1;
    SMPC_COMREG = SMPC_CMD_SSHON;
    while (SMPC_SF & 1) {
    }
    for (delay[0] = 0; delay[0] < 20000; delay[0]++) {
    }
}

#define MASTER_TASK    g_task_master_current
#define SLAVE_TASK     g_task_slave_current
#define MASTER_CONTEXT (&g_task_master_context)
#define IDLE_CONTEXT   (&g_task_idle_context)
#define SLAVE_CONTEXT  (&g_task_slave_context)

void SPR_Initial(void)
{
    Uint16 i;
    Task *task, *next;
    Uint32 *sp;

    for (i = 0; i < 2000; i++) {
    }
    SH2_FRT->tier = 1;
    while (SMPC_SF & 1) {
    }
    SMPC_SF = 1;
    SMPC_COMREG = SMPC_CMD_SSHOFF;
    while (SMPC_SF & 1) {
    }
    for (i = 0; i < 20000; i++) {
    }
    g_task_schedule_lock = g_task_dispatch_lock = g_aaa_task_start_flag = 0;
    g_task_master_lock = g_task_slave_lock = g_task_shared_lock = 0;
    g_task_queue_three_lock = g_task_fallback_lock = g_task_free_lock = 0;
    CSH_InitMode(0);

    /* Link the sixteen available task records into the free list. */
    task = g_task_pool;
    g_task_queues[0].head = task;
    task->prev = NULL;
    task->id = 0;
    for (i = 1; i < 16; i++) {
        next = task + 1;
        task->next = next;
        next->prev = task;
        task = next;
        task->id = i;
    }
    task->next = NULL;

    MASTER_TASK = MASTER_CONTEXT;
    MASTER_CONTEXT->id = 0;
    MASTER_CONTEXT->state = 1;
    MASTER_CONTEXT->queue = 1;
    MASTER_CONTEXT->next = NULL;
    g_task_queues[1].head = NULL;
    g_task_queues[1].tail = NULL;

    /* The first restore returns through the SR/PC pair into the idle loop. */
    IDLE_CONTEXT->id = 0;
    IDLE_CONTEXT->state = 2;
    IDLE_CONTEXT->queue = 3;
    IDLE_CONTEXT->next = NULL;
    sp = g_task_idle_stack_top;
    IDLE_CONTEXT->stack = sp;
    *--sp = sh2_get_sr();
    *--sp = (Uint32)TASK_MasterIdleLoop;
    IDLE_CONTEXT->sp = sp;
    IDLE_CONTEXT->gbr = sh2_get_gbr();
    IDLE_CONTEXT->vbr = sh2_get_vbr();
    IDLE_CONTEXT->mach = 0;
    IDLE_CONTEXT->macl = 0;
    g_task_queues[2].head = IDLE_CONTEXT;
    g_task_queues[2].tail = IDLE_CONTEXT;

    SLAVE_TASK = SLAVE_CONTEXT;
    SLAVE_CONTEXT->id = 0;
    SLAVE_CONTEXT->state = 1;
    SLAVE_CONTEXT->queue = 4;
    SLAVE_CONTEXT->next = NULL;
    SLAVE_CONTEXT->sp = g_task_slave_stack_top;
    SLAVE_CONTEXT->stack = g_task_slave_stack_top;
    g_task_queues[3].head = NULL;
    g_task_queues[3].tail = NULL;
    g_task_queues[4].head = NULL;
    g_task_queues[4].tail = NULL;
    g_task_queues[5].head = NULL;
    g_task_queues[5].tail = NULL;

    /* Master and slave context switches in task_switch.S. */
    INT_SET_CPU_VECTOR(0x3F, TASK_SwitchMaster);
    INT_SET_CPU_VECTOR(0x13F, TASK_SwitchSlave);
}
