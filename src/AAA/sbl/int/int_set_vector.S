/* Install the user's callback, then give the BIOS the corresponding SCU
 * dispatch stub, not the callback itself. Reconstructed in SH-2 assembly:
 * the retail pool has zero alignment fill, unlike 96Q3 cc1/gas .text. */
	.text
	.align 2
	.global _INT_SetScuVector
_INT_SetScuVector:
	mov.l	r14, @-r15
	sts.l	pr, @-r15
	add	#-8, r15
	mov	r15, r14
	mov.l	r4, @r14
	mov.l	r5, @(4,r14)

	mov.l	@r14, r4
	mov	r4, r0
	shll2	r0
	mov.l	.Lhandlers, r1
	mov.l	@(4,r14), r3
	mov.l	r3, @(r0,r1)

	mov.l	.Lbios_set_vector, r2
	mov.l	.Lentries, r1
	mov.l	@(r0,r1), r5
	mov.l	@r2, r1
	jsr	@r1
	nop
	add	#8, r14
	mov	r14, r15
	lds.l	@r15+, pr
	rts
	mov.l	@r15+, r14

	.balignw 4, 0
.Lhandlers:
	.long	_g_scu_handlers
.Lbios_set_vector:
	.long	0x06000300
.Lentries:
	.long	_g_scu_entry_table
