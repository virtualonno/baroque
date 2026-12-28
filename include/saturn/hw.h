#if !defined(SATURN_HW_H)
#define SATURN_HW_H

#include "saturn/types.h"
#include "saturn/sh2.h"
#include "saturn/vdp1.h"
#include "saturn/vdp2.h"
#include "saturn/scu.h"
#include "saturn/smpc.h"
#include "saturn/cdc.h"

/*
 * Sega Saturn fixed hardware memory map, Boot ROM / BIOS work slots,
 * and SCSP sound RAM / register interfaces.
 */

/* Low Work RAM (1 MiB) cached and uncached address range bounds */
#define SATURN_LWRAM_BASE            0x00200000UL
#define SATURN_LWRAM_END_ADDR        0x00300000UL
#define SATURN_LWRAM_UNCACHED_BASE   0x20200000UL
#define SATURN_LWRAM_UNCACHED_END    0x20300000UL

#define SATURN_LWRAM_START_PTR          ((Uint8 *)SATURN_LWRAM_BASE)
#define SATURN_LWRAM_END_PTR            ((Uint8 *)SATURN_LWRAM_END_ADDR)
#define SATURN_LWRAM_UNCACHED_START_PTR ((Uint8 *)SATURN_LWRAM_UNCACHED_BASE)
#define SATURN_LWRAM_UNCACHED_END_PTR   ((Uint8 *)SATURN_LWRAM_UNCACHED_END)

/* SCU B-Bus / SCSP / VDP1 / VDP2 cached and uncached bounds for SCU DMA */
#define SATURN_SCU_BUS_CACHED_START     0x05A00000UL
#define SATURN_SCU_BUS_CACHED_END       0x05FE0000UL
#define SATURN_SCU_BUS_UNCACHED_START   0x25A00000UL
#define SATURN_SCU_BUS_UNCACHED_END     0x25FE0000UL

/* Development cartridge RAM debug log range (CS0 / 0x04000000..0x047FFFF0) */
#define SATURN_CART_DEBUG_START         ((Uint8 *)0x04000000UL)
#define SATURN_CART_DEBUG_END           ((Uint8 *)0x047FFFF0UL)

/* Saturn Boot ROM / System BIOS fixed work area (0x06000250..0x06000CCE) */
#define SATURN_SLAVE_VBR_ADDR           0x06000250UL
#define SATURN_BIOS_EXIT                (*(void (**)(void))0x0600026CUL)
#define SATURN_BIOS_SET_CLOCK           (*(void (**)(Uint32))0x06000320UL)
#define SATURN_BIOS_DOT_CLOCK           (*(Uint32 *)0x06000324UL)
#define SATURN_BUP_LIB_VEC_ADDR         0x06000354UL
#define SATURN_BUP_LIB_VEC              (*(Uint32 **)SATURN_BUP_LIB_VEC_ADDR)
#define SATURN_BUP_INIT_VEC             (*(void (**)(void *, void *, void *))0x06000358UL)
#define SATURN_BOOT_OVERRIDE_FLAG       (*(Uint8 *)0x06000CCCUL)
#define SATURN_BOOT_SELECTOR_EXTRA      (*(Uint8 *)0x06000CCDUL)
#define SATURN_BOOT_DIRECTORY           (*(Uint16 *)0x06000CCEUL)

/* SCSP Sound RAM (512 KiB, 0x25A00000) and Sound Control Registers (0x25B00000) */
#define SCSP_RAM_BASE                   0x25A00000UL
#define SCSP_REG_BASE                   0x25B00000UL

#define SCSP_RAM_PTR                    ((Uint8 *)SCSP_RAM_BASE)
#define SCSP_HOST_REPLY                 (*(volatile Uint16 *)(SCSP_RAM_BASE + 0x0418UL))
#define SCSP_CMD_REQUEST                (*(volatile Uint8 *)(SCSP_RAM_BASE + 0x04E0UL))
#define SCSP_CMD_FLAG                   (*(volatile Uint8 *)(SCSP_RAM_BASE + 0x04E1UL))
#define SCSP_CMD_RING                   ((volatile Uint8 *)(SCSP_RAM_BASE + 0x0700UL))
#define SCSP_PLAY_POS_TABLE             ((Uint8 *)(SCSP_RAM_BASE + 0x07A0UL))
#define SCSP_PLAY_POS_TABLE_RO          ((const Uint8 *)(SCSP_RAM_BASE + 0x07A0UL))
#define SCSP_CPK_PCM_BUF                ((Uint8 *)(SCSP_RAM_BASE + 0x20000UL))
#define SCSP_CPK_PCM_WORK               ((Uint8 *)(SCSP_RAM_BASE + 0x67E80UL))
#define SCSP_ADX_PCM_BUF                ((Uint8 *)(SCSP_RAM_BASE + 0x70000UL))

#define SCSP_MASTER_CTRL                (*(volatile Uint16 *)(SCSP_REG_BASE + 0x0400UL))
#define SCSP_DSP_MPRO_TAIL              ((Sint8 *)(SCSP_REG_BASE + 0x0BD0UL))

/* Shared Saturn register aliases used by the title/movie overlay. */
#define SATURN_SCU_TIMER0               (*(volatile Uint32 *)(SCU_REG_BASE + 0x0090UL))
#define SATURN_SCU_TIMER1_MODE          (*(volatile Uint32 *)(SCU_REG_BASE + 0x0098UL))
#define SATURN_SCU_INTERRUPT_STATUS    (*(volatile Uint32 *)(SCU_REG_BASE + 0x00A4UL))
#define SATURN_VDP2_CYCLE_A0_LONG       (*(Uint32 *)(VDP2_REG_BASE + 0x0010UL))
#define SATURN_VDP2_CYCLE_B0_LONG       (*(Uint32 *)(VDP2_REG_BASE + 0x0018UL))

#endif /* SATURN_HW_H */
