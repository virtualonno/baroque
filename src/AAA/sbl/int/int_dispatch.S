/* BIOS SCU interrupt entry bank. The BIOS calls one six-byte stub per
 * vector. The shared trampoline preserves both MAC registers and PR across
 * the user callback; the BIOS, not this trampoline, performs the RTE. */
	.text
	.global _INT_ScuEntries
_INT_ScuEntries:
	.set vector, 0
	.rept 256
	mov	#vector, r0
	bra	.Ldispatch
	shll2	r0
	.set vector, vector + 1
	.endr

.Ldispatch:
	mov.l	.Lhandlers, r1
	mov.l	@(r0,r1), r2
	tst	r2, r2
	bt	.Ldone
	sts.l	macl, @-r15
	sts.l	mach, @-r15
	sts.l	pr, @-r15
	jsr	@r2
	nop
	lds.l	@r15+, pr
	lds.l	@r15+, mach
	lds.l	@r15+, macl
.Ldone:
	rts
	nop
	nop
	nop
.Lhandlers:
	.long	_g_scu_handlers
