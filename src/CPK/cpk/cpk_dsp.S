/* Cinepak SCU DSP copy engine. Addresses passed to the DSP are in longs. */
#include "saturn/scu_dsp_asm.h"
	.text

	.global _cpk_dsp_load_copy_program
_cpk_dsp_load_copy_program:
	mov.l	.Lcontrol, r1
	xor	r0, r0
	mov.l	.Lload, r2
	mov.l	r0, @r1
	mov.l	@r1, r0
	mova	.Lprogram, r0
	mov.l	r2, @r1
	mov	#32, r4
.Lupload:
	mov.l	@r0+, r3
	dt	r4
	mov.l	r3, @(4, r1)
	bf	.Lupload
	rts
	nop

/* Set the data RAM address, then queue source, destination and count. */
	.global _cpk_dsp_start_copy
_cpk_dsp_start_copy:
	mov.l	.Lcontrol, r1
	shlr2	r4
	mov.l	.Lstart, r3
	xor	r0, r0
	mov.l	r0, @(8, r1)
	shlr2	r5
	mov.l	r5, @(12, r1)
	mov.l	r4, @(12, r1)
	mov.l	r6, @(12, r1)
	rts
	mov.l	r3, @r1

.Lwait_idle:
	mov.l	.Lcontrol, r1
	mov.l	.Lexecute, r2
.Lpoll:
	mov.l	@r1, r0
	tst	r0, r2
	bf	.Lpoll
	rts
	nop

	.global _cpk_dsp_is_idle
_cpk_dsp_is_idle:
	mov.l	.Lcontrol, r1
	mov.l	.Lexecute, r2
	mov.l	@r1, r1
	tst	r1, r2
	bt.s	.Lidle
	mov	#1, r0
	mov	#0, r0
.Lidle:
	rts
	nop
	.space	14	/* align the control constants to 16 bytes */
.Lcontrol:
	.long	SCU_DSP_CONTROL
.Lload:
	.long	SCU_DSP_PROGRAM_LOAD
.Lstart:
	.long	SCU_DSP_PROGRAM_START
.Lexecute:
	.long	SCU_DSP_EXECUTE

/* SCU-DSP instruction encodings are shared with the ADX microcode. */
#define WAIT_DMA SCU_DSP_JMP(SCU_DSP_COND_JMP_T0, (. - .Lprogram) / 4)

.Lprogram:
	.long	SCU_DSP_D1_IMM(SCU_DSP_CT0, 0)
	.long	SCU_DSP_D1_MOV(SCU_DSP_RA0, SCU_DSP_MC0)
	.long	SCU_DSP_D1_MOV(SCU_DSP_WA0, SCU_DSP_MC0)
.Lchunk:
	.long	SCU_DSP_D1_IMM(SCU_DSP_CT0, 2)
	.long	SCU_DSP_D1_IMM(SCU_DSP_CT1, 0)
	.long	SCU_DSP_D1_TO_X | SCU_DSP_D1_IMM(SCU_DSP_PL, 64)
	.long	SCU_DSP_SUB | SCU_DSP_D1_MOV(1, SCU_DSP_ALU_LOW)
	.long	SCU_DSP_D1_MOV(1, 0)
	.long	SCU_DSP_D1_IMM(SCU_DSP_CT1, 0)
	.long	SCU_DSP_D1_MOV(0, SCU_DSP_MC1)
	.long	SCU_DSP_D1_IMM(SCU_DSP_CT0, 3)
	.long	SCU_DSP_D1_MOV(0, SCU_DSP_MC1)
	.long	SCU_DSP_D1_IMM(SCU_DSP_CT0, 2)
	.long	SCU_DSP_MVI_IF(0, SCU_DSP_COND_MVI_S, 0)
	.long	SCU_DSP_D1_IMM(SCU_DSP_CT0, 3)
	.long	SCU_DSP_MVI_IF(0, SCU_DSP_COND_MVI_NS, 64)
	.long	SCU_DSP_D1_IMM(SCU_DSP_CT0, 3)
	.long	SCU_DSP_D1_TO_Y | SCU_DSP_D1_MOV(SCU_DSP_PL, 0)
	.long	SCU_DSP_ADD
	.long	SCU_DSP_JMP(SCU_DSP_COND_JMP_Z, 31)	/* branch to .Ldone */
	.long	SCU_DSP_NOP
	.long	WAIT_DMA
	.long	SCU_DSP_D1_IMM(SCU_DSP_CT3, 0)
	.long	SCU_DSP_DMA_READ_BANK3	/* DMA from external memory into bank 3 */
	.long	WAIT_DMA
	.long	SCU_DSP_D1_IMM(SCU_DSP_CT3, 0)
	.long	SCU_DSP_DMA_WRITE_BANK3	/* DMA from bank 3 to external memory */
	.long	WAIT_DMA
	.long	SCU_DSP_NOP
	.long	SCU_DSP_JMP(SCU_DSP_COND_JMP_ALWAYS, (.Lchunk - .Lprogram) / 4)
	.long	SCU_DSP_NOP
.Ldone:
	.long	SCU_DSP_END
