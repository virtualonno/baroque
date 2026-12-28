#if !defined(SATURN_CSH_H)
#define SATURN_CSH_H

#include "saturn/sh2.h"

/* SH-2 on-chip 4-way, 64-line cache control register (CCR) constants. */
#define CSH_ENABLE         0x01U
#define CSH_INST_DISABLE   0x02U
#define CSH_DATA_DISABLE   0x04U
#define CSH_TWO_WAY        0x08U
#define CSH_PURGE_ALL      0x10U
#define CSH_WAY_MASK       0xC0U
#define CSH_WAY_COUNT      4U
#define CSH_LINES_PER_WAY  64U
#define CSH_LINE_BYTES     16UL
#define CSH_ADDRESS_ARRAY  0x60000000UL
#define CSH_PURGE_ARRAY    0x40000000UL

typedef volatile Uint32 CshReg;

void CSH_InitMode(Uint16 mode);
void CSH_Init(void);
void CSH_Purge(void *addr, Uint32 size);

#endif
