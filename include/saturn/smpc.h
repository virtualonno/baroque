#if !defined(SATURN_SMPC_H)
#define SATURN_SMPC_H

#include "saturn/types.h"

/*
 * Sega Saturn System Manager & Peripheral Control (SMPC) register map
 * at 0x20100000 (odd byte addresses) and standard Saturn controller bits.
 */

#define SMPC_REG_BASE  0x20100000UL

typedef volatile Uint8 SmpcReg;

#define SMPC_IREG(n)   (*(volatile Uint8 *)(SMPC_REG_BASE + 0x01UL + ((Uint32)(n) * 2UL)))
#define SMPC_COMREG    (*(volatile Uint8 *)(SMPC_REG_BASE + 0x1FUL))
#define SMPC_OREG(n)   (*(volatile Uint8 *)(SMPC_REG_BASE + 0x21UL + ((Uint32)(n) * 2UL)))
#define SMPC_SR        (*(volatile Uint8 *)(SMPC_REG_BASE + 0x61UL))
#define SMPC_SF        (*(volatile Uint8 *)(SMPC_REG_BASE + 0x63UL))
#define SMPC_PDR1      (*(volatile Uint8 *)(SMPC_REG_BASE + 0x75UL))
#define SMPC_PDR2      (*(volatile Uint8 *)(SMPC_REG_BASE + 0x77UL))
#define SMPC_DDR1      (*(volatile Uint8 *)(SMPC_REG_BASE + 0x79UL))
#define SMPC_DDR2      (*(volatile Uint8 *)(SMPC_REG_BASE + 0x7BUL))
#define SMPC_IOSEL     (*(volatile Uint8 *)(SMPC_REG_BASE + 0x7DUL))
#define SMPC_EXLE      (*(volatile Uint8 *)(SMPC_REG_BASE + 0x7FUL))

/* SMPC Commands */
#define SMPC_CMD_MSHON    0x00U
#define SMPC_CMD_SSHON    0x02U
#define SMPC_CMD_SSHOFF   0x03U
#define SMPC_CMD_SNDON    0x06U
#define SMPC_CMD_SNDOFF   0x07U
#define SMPC_CMD_CDON     0x08U
#define SMPC_CMD_CDOFF    0x09U
#define SMPC_CMD_SYSRES   0x0DU
#define SMPC_CMD_CKCHG352 0x0EU
#define SMPC_CMD_CKCHG320 0x0FU
#define SMPC_CMD_INTBACK  0x10U
#define SMPC_CMD_SETTIME  0x16U
#define SMPC_CMD_SETSMEM  0x17U
#define SMPC_CMD_NMIREQ   0x18U
#define SMPC_CMD_RESENAB  0x19U
#define SMPC_CMD_RESDISA  0x1AU

/* Peripheral IDs */
#define PER_ID_DIGITAL    0x02U  /* Standard Sega Saturn Digital Pad */
#define PER_ID_ANALOG     0x16U  /* Sega Saturn 3D Control Pad (Analog) */

/* Active-high decoded Sega Saturn controller button bitmasks (as returned by Baroque pad reader) */
#define PAD_RIGHT         0x8000U
#define PAD_LEFT          0x4000U
#define PAD_DOWN          0x2000U
#define PAD_UP            0x1000U
#define PAD_START         0x0800U
#define PAD_A             0x0400U
#define PAD_C             0x0200U
#define PAD_B             0x0100U
#define PAD_R             0x0080U
#define PAD_X             0x0040U
#define PAD_Y             0x0020U
#define PAD_Z             0x0010U
#define PAD_L             0x0008U

#define PAD_ABC_MASK      (PAD_A | PAD_B | PAD_C)         /* 0x0700 */
#define PAD_CONFIRM_MASK  (PAD_A | PAD_C | PAD_START)     /* 0x0E00 */
#define PAD_LR_MASK       (PAD_LEFT | PAD_RIGHT)          /* 0xC000 */

#endif /* SATURN_SMPC_H */
