#include "saturn/int.h"

IntHandler g_scu_handlers[256] __attribute__((section(".xbss"))) = { 0 };

extern IntHandler g_scu_handlers[];

IntHandler INT_GetScuVector(Uint32 vector)
{
    Uint8 *table;
    Uint32 offset = vector * sizeof(IntHandler);

    table = (Uint8 *)g_scu_handlers;
    table += offset;
    return ((IntHandlerSlot *)table)->handler;
}
