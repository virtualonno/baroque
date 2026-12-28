#if !defined(SATURN_INT_H)
#define SATURN_INT_H

#include "saturn/sh2.h"

/* BIOS service vectors in the system work area. */
typedef void (*IntHandler)(void);
typedef union IntHandlerSlot {
    IntHandler handler;
    Uint8 bytes[sizeof(IntHandler)];
} IntHandlerSlot __attribute__((__may_alias__));
typedef void (*IntSetVector)(Uint32 vector, IntHandler handler);
typedef IntHandler (*IntGetVector)(Uint32 vector);
typedef void (*IntChangeMask)(Uint32 keep, Uint32 set);

#define INT_SET_SCU_VECTOR  (*(IntSetVector *)0x06000300UL)
#define INT_SET_CPU_VECTOR  (*(IntSetVector *)0x06000310UL)
#define INT_GET_CPU_VECTOR  (*(IntGetVector *)0x06000314UL)
#define INT_CHANGE_SCU_MASK (*(IntChangeMask *)0x06000344UL)

/* Standard Saturn SCU interrupt vector numbers. */
#define INT_VEC_VBLANK_IN   0x40U
#define INT_VEC_VBLANK_OUT  0x41U
#define INT_VEC_SMPC        0x47U

extern const Uint16 INT_ScuEntries[256][3];

IntHandler INT_GetScuVector(Uint32 vector);
void INT_SetScuVector(Uint32 vector, IntHandler handler);
void INT_InitScu(void);

static __inline__ void sh2_restore_imask(Uint32 mask)
{
    Uint32 sr = sh2_get_sr() & ~0xF0UL;

    sh2_set_sr((mask << 4) | sr);
}

#endif
