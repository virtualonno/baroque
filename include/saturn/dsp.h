#if !defined(SATURN_DSP_H)
#define SATURN_DSP_H

#include "saturn/types.h"

/* SCU DSP memory-mapped control, program, and data-RAM registers. */
#define SCU_DSP_CONTROL (*(volatile Uint32 *)0x25FE0080UL)
#define SCU_DSP_PROGRAM (*(volatile Uint32 *)0x25FE0084UL)
#define SCU_DSP_ADDRESS (*(volatile Uint32 *)0x25FE0088UL)
#define SCU_DSP_DATA    (*(volatile Uint32 *)0x25FE008CUL)
#define SCU_DSP_STATUS  (*(volatile Uint32 *)0x25FE00A4UL)

#define SCU_DSP_CTRL_LE       0x00008000UL /* Program RAM load enable */
#define SCU_DSP_CTRL_EX       0x00010000UL /* Program execution enable */
#define SCU_DSP_CTRL_DMA_BUSY 0x00800000UL /* SCU-DSP DMA in progress */

void DSP_LoadProgram(Uint8 address, const Uint32 *src, Uint16 words);
void DSP_WriteData(Uint8 address, const Uint32 *src, Uint16 words);
void DSP_ReadData(Uint32 *dst, Uint8 address, Uint16 words);
void DSP_Start(Uint8 address);
void DSP_Stop(void);
Bool DSP_CheckEnd(void);

#endif
