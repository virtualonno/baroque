/* CRI ADX sound driver state and the two DSP programs. */
#include "baroque/adx.h"
#include "saturn/scu_dsp_asm.h"
#include "saturn/scsp_dsp_asm.h"

Sint32 g_adx_command_mode = 0;
Uint32 g_adx_command_reserved = 0; /* Unreferenced reserved word. */
volatile Uint8 *g_adx_command_status = (volatile Uint8 *)0x25A004E1UL;
Uint8 *g_adx_command_request = (Uint8 *)0x25A004E0UL;
Sint32 g_adx_command_lock = 0;

/* SCU DSP instructions. An operation word can run an ALU operation,
 * X/Y bus transfers and a D1 move in parallel. MCn advances CTn on
 * access; Mn reads the same bank without advancing it. */
enum {
    M0, M1, M2, M3, MC0, MC1, MC2, MC3, ALU_LOW = 9
};
enum {
    DST_MC0, DST_MC1, DST_MC2, DST_MC3, RX, P, RA0, WA0,
    LOP = 10, TOP, CT0, CT1, CT2, CT3
};
#define IMM(value, dst) SCU_DSP_D1_IMM(dst, value)
#define MOV(src, dst)   SCU_DSP_D1_MOV(dst, src)
#define MVI(value, dst) SCU_DSP_MVI(dst, value)
#define MVI_NZ(value, dst) MVI(0x02080000UL | ((value) & 0x7FFFFUL), dst)
#define LOAD_X(src)     (0x02000000UL | ((Uint32)(src) << 20))
#define LOAD_Y(src)     (0x00080000UL | ((Uint32)(src) << 14))
#define LOAD_A(src)     (0x00060000UL | ((Uint32)(src) << 14))
#define D1_TO_P         0x00800000UL
#define LOAD_P(value)   (D1_TO_P | IMM(value, P))
#define MUL_TO_P        0x01000000UL
#define ALU_TO_A        0x00040000UL
#define AND             0x04000000UL
#define OR              0x08000000UL
#define ADD             SCU_DSP_ADD
#define SUB             SCU_DSP_SUB
#define RL              (0x2C000000UL | ALU_TO_A)
#define RL8             (0x3C000000UL | ALU_TO_A)
#define NOP             SCU_DSP_NOP
#define BTM             SCU_DSP_BTM
#define ENDI            SCU_DSP_ENDI
#define JMP(pc)         SCU_DSP_JMP(0, pc)
#define JNZ(pc)         (0xD2080000UL | (pc))
#define JNS(pc)         (0xD2100000UL | (pc))
#define JZ(pc)          (0xD3080000UL | (pc))
#define JZS(pc)         (0xD3180000UL | (pc))
#define JT0(pc)         (0xD3400000UL | (pc))
#define DMA_IN(words)   (0xC0010000UL | (words)) /* RA0 to MC0 */
#define DMA_OUT(words)  (0xC0009000UL | (words)) /* MC0 to WA0 */

/* Program RAM addresses are in words, not SH-2 byte addresses. */
enum {
    COPY_SLOT = 0x03, NEXT_SLOT = 0x0B, CHECK_SLOT = 0x16,
    WAIT_INPUT = 0x22, UNPACK = 0x5D, WAIT_LEFT = 0xA4,
    WAIT_RIGHT = 0xB3, CHECK_LEFT = 0xB5, SINGLE_BLOCK = 0xC2,
    FINISH_SLOT = 0xC5, ADVANCE = 0xCB
};

/* Rotate a word one nibble at a time into bank 1. */
#define ROTATE_LOOP(count, pc) \
    IMM((count) - 1, LOP), IMM(pc, TOP), \
    RL, RL, RL, RL | MOV(ALU_LOW, DST_MC1), BTM, NOP

Uint32 g_adx_dsp_program[256] = {
    /* Load five fields of each of the eight AdxDspSlot records from
     * bank 2. The sixth receives the remaining block count. */
    IMM(16, CT3), IMM(8, DST_MC3), IMM(0, CT2),
    IMM(0, CT3), MOV(MC2, DST_MC3), MOV(MC2, DST_MC3), MOV(MC2, DST_MC3),
    MOV(MC2, DST_MC3), MOV(MC2, DST_MC3), JMP(CHECK_SLOT), NOP,
    IMM(1, CT3), MOV(MC3, DST_MC2), IMM(16, CT3), LOAD_A(M3) | LOAD_P(1),
    SUB | MOV(ALU_LOW, DST_MC3), JNZ(COPY_SLOT), NOP, ENDI,
    NOP, NOP, NOP,

    /* 16: Skip inactive slots, otherwise fetch two 18-byte blocks. */
    IMM(7, CT3), MVI(0xFFFF, DST_MC3), IMM(1, CT3), LOAD_A(M3) | LOAD_P(0),
    ADD, JZS(FINISH_SLOT), IMM(0, CT3), MOV(M3, RA0), IMM(0, CT0),
    DMA_IN(9), LOAD_A(M3) | LOAD_P(9), ADD | MOV(ALU_LOW, DST_MC3),
    JT0(WAIT_INPUT), NOP,

    /* 24: Extract the two scale factors and rotate out the samples. */
    IMM(0, CT0), IMM(0, CT1), LOAD_A(MC0), IMM(8, CT3), MVI(0xFFFF, P),
    RL8, RL8, AND | MOV(ALU_LOW, DST_MC3), ROTATE_LOOP(4, 0x2E),
    MVI(0xF000, P), LOAD_A(MC0), ROTATE_LOOP(8, 0x38),
    LOAD_A(MC0), ROTATE_LOOP(8, 0x41),
    LOAD_A(MC0), ROTATE_LOOP(8, 0x4A),
    LOAD_A(MC0), MVI(0xFFFF, P), AND | MOV(ALU_LOW, DST_MC3),
    ROTATE_LOOP(4, 0x55),
    IMM(5, CT3), IMM(4, DST_MC3), LOAD_A(MC0), ROTATE_LOOP(8, 0x60),
    IMM(5, CT3), LOAD_A(M3) | LOAD_P(1), SUB | MOV(ALU_LOW, DST_MC3),
    JNZ(UNPACK), NOP,

    /* 6B: Sign-extend 64 four-bit values, testing bit 3 for the sign. */
    IMM(0, CT1), IMM(63, LOP), IMM(0x6E, TOP),
    LOAD_A(M1), MVI(15, P), AND | ALU_TO_A, MVI(8, P),
    AND | LOAD_P(0), MVI_NZ(-16, P), OR | MOV(ALU_LOW, DST_MC1), BTM, NOP,

    /* 77: Scale each half of bank 1, then pack pairs into bank 0. */
    IMM(8, CT3), LOAD_A(M3) | LOAD_P(1), ADD | MOV(ALU_LOW, DST_MC3),
    LOAD_A(M3) | LOAD_P(1), ADD | MOV(ALU_LOW, DST_MC3),
    IMM(0, CT1), IMM(7, CT3), LOAD_A(MC3),
    IMM(8, CT3), LOAD_X(MC3), IMM(31, LOP), IMM(0x83, TOP),
    LOAD_Y(M1), MUL_TO_P, AND | MOV(ALU_LOW, DST_MC1), BTM, NOP,
    IMM(9, CT3), LOAD_X(MC3), IMM(31, LOP), IMM(0x8C, TOP),
    LOAD_Y(M1), MUL_TO_P, AND | MOV(ALU_LOW, DST_MC1), BTM, NOP,
    IMM(0, CT0), IMM(0, CT1), MVI(0x10000, RX), IMM(31, LOP), IMM(0x96, TOP),
    LOAD_Y(MC1), MUL_TO_P | LOAD_A(MC1), OR | MOV(ALU_LOW, DST_MC0), BTM, NOP,

    /* 9B: Transfer the left and (if present) right output blocks.
     * Advance each destination by the stride in slot word 4. */
    IMM(2, CT3), MOV(M3, WA0), IMM(0, CT0), DMA_OUT(16),
    IMM(4, CT3), D1_TO_P | MOV(M3, P), IMM(2, CT3), LOAD_A(M3),
    ADD | MOV(ALU_LOW, DST_MC3), JT0(WAIT_LEFT), NOP,
    IMM(1, CT3), LOAD_A(M3) | LOAD_P(1), SUB, JZ(CHECK_LEFT), NOP,
    IMM(3, CT3), MOV(M3, WA0), DMA_OUT(16),
    IMM(4, CT3), D1_TO_P | MOV(M3, P), IMM(3, CT3), LOAD_A(M3),
    ADD | MOV(ALU_LOW, DST_MC3), JT0(WAIT_RIGHT), NOP,

    /* B5: Check for the end marker and consume one or two blocks. */
    MVI(0x8002, P), IMM(8, CT3), LOAD_A(M3), SUB, JZ(FINISH_SLOT),
    IMM(9, CT3), LOAD_A(M3), SUB, JZ(SINGLE_BLOCK),
    IMM(1, CT3), LOAD_A(M3) | LOAD_P(2), SUB | MOV(ALU_LOW, DST_MC3), JMP(CHECK_SLOT),
    IMM(1, CT3), LOAD_A(M3) | LOAD_P(1), SUB | MOV(ALU_LOW, DST_MC3),
    IMM(1, CT3), LOAD_A(M3) | LOAD_P(0), ADD, JNS(ADVANCE), NOP,
    IMM(0, DST_MC3), JMP(NEXT_SLOT)
    /* Trailing words in program RAM stay zero-filled (NOP, including trailing branch slot). */
};
Sint32 g_adx_dsp_complete = 0;

/* SCSP MPRO: six 64-bit steps, each stored as four big-endian words.
 * adx_scsp_patch_filter substitutes TEMP, COEF, MIXS and EFREG fields. */
ScspDspFilterStep g_adx_filter_template[SCSP_DSP_FILTER_STEPS] = {
    /* TRA=delay C; Y=COEF[4]; clear B before the multiply. */
    SCSP_DSP_MPRO_STEP(0x68, 0, 0x00, 0, 1, 0x00, 0, 0x00,
                       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 4, 0, 0, 0),
    /* TRA=delay B; Y=COEF[3]; feed the previous accumulator into B. */
    SCSP_DSP_MPRO_STEP(0x67, 0, 0x00, 0, 1, 0x00, 0, 0x00,
                       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 3, 0, 0, 0),
    /* X=MIXS[10], Y=COEF[2], then feed the accumulator into B. */
    SCSP_DSP_MPRO_STEP(0x00, 0, 0x00, 1, 1, 0x2a, 0, 0x00,
                       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 2, 0, 0, 0),
    /* Write the filtered result to delay C+102, with a left shift. */
    SCSP_DSP_MPRO_STEP(0x03, 1, 0x66, 0, 1, 0x00, 0, 0x00,
                       0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0),
    /* TRA=delay A; Y=COEF[1]; clear B before the multiply. */
    SCSP_DSP_MPRO_STEP(0x66, 0, 0x00, 0, 1, 0x00, 0, 0x00,
                       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0),
    /* TRA=delay A; emit the final result through EFREG[10]. */
    SCSP_DSP_MPRO_STEP(0x05, 0, 0x00, 0, 1, 0x00, 0, 0x00,
                       0, 0, 0, 1, 0x0a, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0)
};

Sint32 g_adx_next_stream_id = 0;
Sint32 g_adx_cd_error = 0;
Sint32 g_adx_cd_trace_cursor = 0;
Sint32 g_adx_cd_transfer_active = 0;
