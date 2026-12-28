#if !defined(SATURN_SCU_DSP_ASM_H)
#define SATURN_SCU_DSP_ASM_H

/* Shared SCU-DSP instruction encodings used by the ADX and Cinepak engines. */
#define SCU_DSP_CONTROL             0x25fe0080
#define SCU_DSP_PROGRAM_LOAD        0x00008000
#define SCU_DSP_EXECUTE             0x00010000
#define SCU_DSP_PROGRAM_START       (SCU_DSP_PROGRAM_LOAD | SCU_DSP_EXECUTE)

#define SCU_DSP_D1_IMM(dst, value)  (0x1000 | ((dst) << 8) | (value))
#define SCU_DSP_D1_MOV(dst, src)    (0x3000 | ((dst) << 8) | (src))
#define SCU_DSP_MVI(dst, value)     (0x80000000 | ((dst) << 26) | (value))
#define SCU_DSP_MVI_IF(dst, condition, value) \
    (0x82000000 | ((dst) << 26) | ((condition) << 19) | (value))
#define SCU_DSP_JMP(condition, address) \
    (0xd0000000 | ((condition) << 19) | (address))

#define SCU_DSP_COND_MVI_NZ         0x01
#define SCU_DSP_COND_MVI_NS         0x02
#define SCU_DSP_COND_MVI_NZS        0x03
#define SCU_DSP_COND_MVI_NC         0x04
#define SCU_DSP_COND_MVI_NT0        0x08
#define SCU_DSP_COND_MVI_Z          0x21
#define SCU_DSP_COND_MVI_S          0x22
#define SCU_DSP_COND_MVI_ZS         0x23
#define SCU_DSP_COND_MVI_C          0x24
#define SCU_DSP_COND_MVI_T0         0x28
#define SCU_DSP_COND_JMP_ALWAYS     0x00
#define SCU_DSP_COND_JMP_NZ         0x41
#define SCU_DSP_COND_JMP_NS         0x42
#define SCU_DSP_COND_JMP_NZS        0x43
#define SCU_DSP_COND_JMP_NC         0x44
#define SCU_DSP_COND_JMP_NT0        0x48
#define SCU_DSP_COND_JMP_Z          0x61
#define SCU_DSP_COND_JMP_S          0x62
#define SCU_DSP_COND_JMP_ZS         0x63
#define SCU_DSP_COND_JMP_C          0x64
#define SCU_DSP_COND_JMP_T0         0x68

#define SCU_DSP_ALU_SUB             0x14000000UL
#define SCU_DSP_ALU_ADD             0x10000000UL
#define SCU_DSP_ALU_AND             0x04000000UL
#define SCU_DSP_ALU_OR              0x08000000UL
#define SCU_DSP_ALU_RL              (0x2c000000UL | 0x00040000UL)
#define SCU_DSP_ALU_RL8             (0x3c000000UL | 0x00040000UL)
#define SCU_DSP_SUB                 0x14000000
#define SCU_DSP_ADD                 0x10000000
#define SCU_DSP_NOP                 0x00000000
#define SCU_DSP_BTM                 0xe0000000
#define SCU_DSP_END                 0xf0000000
#define SCU_DSP_ENDI                0xf8000000
#define SCU_DSP_D1_TO_X             0x00860000
#define SCU_DSP_D1_TO_Y             0x00820000
#define SCU_DSP_D1_TO_P             0x00800000UL
#define SCU_DSP_MUL_TO_P            0x01000000UL
#define SCU_DSP_ALU_TO_A            0x00040000UL
#define SCU_DSP_LOAD_X(src)         (0x02000000 | ((src) << 20))
#define SCU_DSP_LOAD_Y(src)         (0x00080000 | ((src) << 14))
#define SCU_DSP_LOAD_A(src)         (0x00060000 | ((src) << 14))
#define SCU_DSP_DMA_STREAM          0
#define SCU_DSP_DMA_HOLD            1
#define SCU_DSP_DMA_ADD_0           0
#define SCU_DSP_DMA_ADD_1           1
#define SCU_DSP_DMA_ADD_2           2
#define SCU_DSP_DMA_ADD_4           3
#define SCU_DSP_DMA_ADD_8           4
#define SCU_DSP_DMA_ADD_16          5
#define SCU_DSP_DMA_ADD_32          6
#define SCU_DSP_DMA_ADD_64          7
#define SCU_DSP_DMA_BANK0           0
#define SCU_DSP_DMA_BANK1           1
#define SCU_DSP_DMA_BANK2           2
#define SCU_DSP_DMA_BANK3           3
#define SCU_DSP_DMA_READ(hold, add, bank, count) \
    (0xc0010000UL | ((add) << 15) | ((hold) << 13) | ((bank) << 8) | (count))
#define SCU_DSP_DMA_WRITE(hold, add, bank, count) \
    (0xc0001000UL | ((add) << 15) | ((hold) << 13) | ((bank) << 8) | (count))
#define SCU_DSP_DMA_READ_BANK3      0xc0012300
#define SCU_DSP_DMA_WRITE_BANK3     0xc000b300

/* SCU-DSP register indices. */
#define SCU_DSP_CT0                 12
#define SCU_DSP_CT1                 13
#define SCU_DSP_CT2                 14
#define SCU_DSP_CT3                 15
#define SCU_DSP_MC0                 4
#define SCU_DSP_MC1                 5
#define SCU_DSP_RA0                 6
#define SCU_DSP_WA0                 7
#define SCU_DSP_PL                  5
#define SCU_DSP_ALU_LOW             9
#define SCU_DSP_LOP                 10
#define SCU_DSP_TOP                 11

#endif /* SATURN_SCU_DSP_ASM_H */
