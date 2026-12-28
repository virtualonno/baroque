/* SH-2 fixed-point vector and matrix primitives. XTRCT takes bits 47:16 of the accumulator. */
	.text

	.equ	FIXED_ONE, 0x10000
	.equ	SH_DVSR, 0xffffff00

/* Scale matrix, with zero translation. Ordinary stores, no MAC dependency.
 * The direct C initializer with -m2 -O2 saves r14 (34 bytes vs 28 here). */
	.global _MTH_SetScale
_MTH_SetScale:
	mov	#0, r0
	mov.l	r4, @(0, r7)
	mov.l	r0, @(4, r7)
	mov.l	r0, @(8, r7)
	mov.l	r0, @(12, r7)
	mov.l	r5, @(16, r7)
	mov.l	r0, @(20, r7)
	mov.l	r0, @(24, r7)
	mov.l	r0, @(28, r7)
	mov.l	r6, @(32, r7)
	mov.l	r0, @(36, r7)
	mov.l	r0, @(40, r7)
	rts
	mov.l	r0, @(44, r7)

/* Rotation from three angles */
	.global _MTH_SetRotation
_MTH_SetRotation:
	sts.l	pr, @-r15
	mov.l	r14, @-r15
	mov.l	r13, @-r15
	mov.l	r12, @-r15
	mov.l	r11, @-r15
	mov	r4, r13
	mov.l	.Lsin, r14
	jsr	@r14
	mov	r5, r4
	mov	r0, r11
	jsr	@r14
	mov	r6, r4
	mov	r0, r12
	mov.l	.Lcos, r14
	jsr	@r14
	mov	r5, r4
	mov	r0, r5
	jsr	@r14
	mov	r6, r4
	mov	r0, r6
	jsr	@r14
	mov	r13, r4
	dmuls.l	r0, r12
	sts	macl, r1
	sts	mach, r2
	xtrct	r2, r1
	mov.l	r1, @(4, r7)
	dmuls.l	r0, r6
	sts	macl, r1
	sts	mach, r2
	xtrct	r2, r1
	mov.l	r1, @(16, r7)
	dmuls.l	r0, r11
	sts	macl, r1
	sts	mach, r2
	xtrct	r2, r1
	mov.l	r1, @(24, r7)
	dmuls.l	r0, r5
	sts	macl, r1
	sts	mach, r2
	xtrct	r2, r1
	mov.l	r1, @(32, r7)
	mov.l	.Lsin, r14
	jsr	@r14
	mov	r13, r4
	mov	r0, r4
	neg	r0, r0
	mov.l	r0, @(28, r7)
	mov	#0, r2
	mov.l	r2, @(36, r7)
	mov.l	r2, @(40, r7)
	mov.l	r2, @(44, r7)
	dmuls.l	r11, r12
	sts	macl, r13
	sts	mach, r14
	dmuls.l	r5, r6
	sts	macl, r2
	sts	mach, r3
	mov	r13, r0
	xtrct	r14, r0
	dmuls.l	r4, r0
	sts	macl, r0
	sts	mach, r1
	clrt
	addc	r2, r0
	addc	r3, r1
	xtrct	r1, r0
	mov.l	r0, @(0, r7)
	xtrct	r3, r2
	dmuls.l	r4, r2
	sts	macl, r0
	sts	mach, r1
	clrt
	addc	r13, r0
	addc	r14, r1
	xtrct	r1, r0
	mov.l	r0, @(20, r7)
	dmuls.l	r5, r12
	sts	macl, r13
	sts	mach, r14
	dmuls.l	r11, r6
	sts	macl, r2
	sts	mach, r3
	mov	r13, r0
	xtrct	r14, r0
	dmuls.l	r4, r0
	sts	macl, r0
	sts	mach, r1
	clrt
	subc	r2, r0
	subc	r3, r1
	xtrct	r1, r0
	mov.l	r0, @(8, r7)
	xtrct	r3, r2
	dmuls.l	r4, r2
	sts	macl, r0
	sts	mach, r1
	clrt
	subc	r13, r0
	subc	r14, r1
	xtrct	r1, r0
	mov.l	r0, @(12, r7)
	mov.l	@r15+, r11
	mov.l	@r15+, r12
	mov.l	@r15+, r13
	mov.l	@r15+, r14
	lds.l	@r15+, pr
	rts
	nop
	sts.l	pr, @-r15
	mov.l	r14, @-r15
	mov.l	r13, @-r15
	mov.l	r12, @-r15
	mov.l	r11, @-r15
	mov.l	r10, @-r15
	mov.l	r9, @-r15
	mov.l	.Lsin, r9
	jsr	@r9
	mov.l	r4, @-r15
	mov	r0, r14
	jsr	@r9
	mov	r5, r4
	mov	r0, r13
	jsr	@r9
	mov	r6, r4
	mov	r0, r12
	mov.l	.Lcos, r9
	jsr	@r9
	mov.l	@r15+, r4
	mov	r0, r11
	jsr	@r9
	mov	r5, r4
	mov	r0, r10
	jsr	@r9
	mov	r6, r4
	mov	r0, r9
	dmuls.l	r14, r13
	sts	macl, r0
	sts	mach, r1
	xtrct	r1, r0
	dmuls.l	r14, r10
	sts	macl, r1
	sts	mach, r2
	xtrct	r2, r1
	dmuls.l	r0, r12
	sts	macl, r4
	sts	mach, r5
	dmuls.l	r10, r9
	sts	macl, r2
	sts	mach, r3
	clrt
	subc	r4, r2
	subc	r5, r3
	xtrct	r3, r2
	mov.l	r2, @(0, r7)
	dmuls.l	r11, r12
	sts	macl, r2
	sts	mach, r3
	xtrct	r3, r2
	neg	r2, r2
	mov.l	r2, @(4, r7)
	dmuls.l	r1, r12
	sts	macl, r4
	sts	mach, r5
	dmuls.l	r13, r9
	sts	macl, r2
	sts	mach, r3
	clrt
	addc	r2, r4
	addc	r3, r5
	xtrct	r5, r4
	mov.l	r4, @(8, r7)
	dmuls.l	r0, r9
	sts	macl, r4
	sts	mach, r5
	dmuls.l	r10, r12
	sts	macl, r2
	sts	mach, r3
	clrt
	addc	r2, r4
	addc	r3, r5
	xtrct	r5, r4
	mov.l	r4, @(12, r7)
	dmuls.l	r11, r9
	sts	macl, r2
	sts	mach, r3
	xtrct	r3, r2
	mov.l	r2, @(16, r7)
	dmuls.l	r1, r9
	sts	macl, r4
	sts	mach, r5
	dmuls.l	r13, r12
	sts	macl, r2
	sts	mach, r3
	clrt
	subc	r4, r2
	subc	r5, r3
	xtrct	r3, r2
	mov.l	r2, @(20, r7)
	dmuls.l	r11, r13
	sts	macl, r2
	sts	mach, r3
	xtrct	r3, r2
	neg	r2, r2
	mov.l	r2, @(24, r7)
	mov.l	r14, @(28, r7)
	dmuls.l	r11, r10
	sts	macl, r2
	sts	mach, r3
	xtrct	r3, r2
	mov.l	r2, @(32, r7)
	mov	#0, r2
	mov.l	r2, @(36, r7)
	mov.l	r2, @(40, r7)
	mov.l	r2, @(44, r7)
	mov.l	@r15+, r9
	mov.l	@r15+, r10
	mov.l	@r15+, r11
	mov.l	@r15+, r12
	mov.l	@r15+, r13
	mov.l	@r15+, r14
	lds.l	@r15+, pr
	rts
	nop
	nop
	nop
.Lsin:
	.long	_MTH_Sin
.Lcos:
	.long	_MTH_Cos
	nop
	nop
	nop
	nop

/* Transform a direction */
	.global _MTH_TransformDirection
_MTH_TransformDirection:
	clrmac
	mov	r4, r0
	mov	r5, r2
	mac.l	@r0+, @r2+
	mov	r5, r3
	add	#12, r3
	mac.l	@r0+, @r3+
	add	#24, r5
	mac.l	@r0+, @r5+
	sts	macl, r0
	sts	mach, r1
	xtrct	r1, r0
	clrmac
	mov	r4, r1
	mac.l	@r1+, @r2+
	mac.l	@r1+, @r3+
	mac.l	@r1+, @r5+
	sts	macl, r1
	sts	mach, r7
	xtrct	r7, r1
	clrmac
	mac.l	@r4+, @r2+
	mov.l	r0, @r6
	mac.l	@r4+, @r3+
	mov.l	r1, @(4, r6)
	mac.l	@r4+, @r5+
	sts	macl, r0
	sts	mach, r1
	xtrct	r1, r0
	rts
	mov.l	r0, @(8, r6)

/* Compose rotations */
	.global _MTH_ComposeRotation
_MTH_ComposeRotation:
	mov	r4, r0
	clrmac
	mov	r5, r2
	mac.l	@r0+, @r2+
	mov	r5, r3
	add	#12, r3
	mac.l	@r0+, @r3+
	add	#24, r5
	mac.l	@r0+, @r5+
	sts	macl, r0
	sts	mach, r1
	xtrct	r1, r0
	clrmac
	mov	r4, r1
	mac.l	@r1+, @r2+
	mac.l	@r1+, @r3+
	mac.l	@r1+, @r5+
	sts	macl, r1
	sts	mach, r7
	xtrct	r7, r1
	clrmac
	mac.l	@r4+, @r2+
	mov.l	r0, @(0, r6)
	mac.l	@r4+, @r3+
	mov.l	r1, @(4, r6)
	mac.l	@r4+, @r5+
	sts	macl, r0
	sts	mach, r1
	xtrct	r1, r0
	mov.l	r0, @(8, r6)
	clrmac
	mov	r4, r0
	add	#-12, r2
	mac.l	@r0+, @r2+
	add	#-12, r3
	mac.l	@r0+, @r3+
	add	#-12, r5
	mac.l	@r0+, @r5+
	sts	macl, r0
	sts	mach, r1
	xtrct	r1, r0
	clrmac
	mov	r4, r1
	mac.l	@r1+, @r2+
	mac.l	@r1+, @r3+
	mac.l	@r1+, @r5+
	sts	macl, r1
	sts	mach, r7
	xtrct	r7, r1
	clrmac
	mac.l	@r4+, @r2+
	mov.l	r0, @(12, r6)
	mac.l	@r4+, @r3+
	mov.l	r1, @(16, r6)
	mac.l	@r4+, @r5+
	sts	macl, r0
	sts	mach, r1
	xtrct	r1, r0
	mov.l	r0, @(20, r6)
	clrmac
	mov	r4, r0
	add	#-12, r2
	mac.l	@r0+, @r2+
	add	#-12, r3
	mac.l	@r0+, @r3+
	add	#-12, r5
	mac.l	@r0+, @r5+
	sts	macl, r0
	sts	mach, r1
	xtrct	r1, r0
	clrmac
	mov	r4, r1
	mac.l	@r1+, @r2+
	mac.l	@r1+, @r3+
	mac.l	@r1+, @r5+
	sts	macl, r1
	sts	mach, r7
	xtrct	r7, r1
	clrmac
	mac.l	@r4+, @r2+
	mov.l	r0, @(24, r6)
	mac.l	@r4+, @r3+
	mov.l	r1, @(28, r6)
	mac.l	@r4+, @r5+
	sts	macl, r0
	sts	mach, r1
	xtrct	r1, r0
	rts
	mov.l	r0, @(32, r6)

/* Transform a point */
	.global _MTH_TransformPoint
_MTH_TransformPoint:
	mov	r4, r0
	clrmac
	mov	r5, r2
	mac.l	@r0+, @r2+
	mov	r5, r3
	add	#12, r3
	mac.l	@r0+, @r3+
	add	#24, r5
	mac.l	@r0+, @r5+
	sts	macl, r0
	sts	mach, r1
	xtrct	r1, r0
	clrmac
	mov	r4, r1
	mac.l	@r1+, @r2+
	mov.l	@(28, r2), r7
	mac.l	@r1+, @r3+
	add	r7, r0
	mac.l	@r1+, @r5+
	sts	macl, r1
	sts	mach, r7
	xtrct	r7, r1
	clrmac
	mov.l	@(32, r2), r7
	mac.l	@r4+, @r2+
	add	r7, r1
	mac.l	@r4+, @r3+
	mov.l	r0, @(0, r6)
	mac.l	@r4+, @r5+
	mov.l	r1, @(4, r6)
	sts	macl, r0
	mov.l	@(32, r2), r7
	sts	mach, r1
	xtrct	r1, r0
	add	r7, r0
	rts
	mov.l	r0, @(8, r6)

/* Compose affine transforms */
	.global _MTH_ComposeAffine
_MTH_ComposeAffine:
	mov	r4, r0
	clrmac
	mov	r5, r2
	mac.l	@r0+, @r2+
	mov	r5, r3
	add	#12, r3
	mac.l	@r0+, @r3+
	add	#24, r5
	mac.l	@r0+, @r5+
	sts	macl, r0
	sts	mach, r1
	xtrct	r1, r0
	clrmac
	mov	r4, r1
	mac.l	@r1+, @r2+
	mac.l	@r1+, @r3+
	mac.l	@r1+, @r5+
	sts	macl, r1
	sts	mach, r7
	xtrct	r7, r1
	clrmac
	mac.l	@r4+, @r2+
	mov.l	r0, @(0, r6)
	mac.l	@r4+, @r3+
	mov.l	r1, @(4, r6)
	mac.l	@r4+, @r5+
	sts	macl, r0
	sts	mach, r1
	xtrct	r1, r0
	mov.l	r0, @(8, r6)
	clrmac
	mov	r4, r0
	add	#-12, r2
	mac.l	@r0+, @r2+
	add	#-12, r3
	mac.l	@r0+, @r3+
	add	#-12, r5
	mac.l	@r0+, @r5+
	sts	macl, r0
	sts	mach, r1
	xtrct	r1, r0
	clrmac
	mov	r4, r1
	mac.l	@r1+, @r2+
	mac.l	@r1+, @r3+
	mac.l	@r1+, @r5+
	sts	macl, r1
	sts	mach, r7
	xtrct	r7, r1
	clrmac
	mac.l	@r4+, @r2+
	mov.l	r0, @(12, r6)
	mac.l	@r4+, @r3+
	mov.l	r1, @(16, r6)
	mac.l	@r4+, @r5+
	sts	macl, r0
	sts	mach, r1
	xtrct	r1, r0
	mov.l	r0, @(20, r6)
	clrmac
	mov	r4, r0
	add	#-12, r2
	mac.l	@r0+, @r2+
	add	#-12, r3
	mac.l	@r0+, @r3+
	add	#-12, r5
	mac.l	@r0+, @r5+
	sts	macl, r0
	sts	mach, r1
	xtrct	r1, r0
	clrmac
	mov	r4, r1
	mac.l	@r1+, @r2+
	mac.l	@r1+, @r3+
	mac.l	@r1+, @r5+
	sts	macl, r1
	sts	mach, r7
	xtrct	r7, r1
	clrmac
	mac.l	@r4+, @r2+
	mov.l	r0, @(24, r6)
	mac.l	@r4+, @r3+
	mov.l	r1, @(28, r6)
	mac.l	@r4+, @r5+
	sts	macl, r0
	sts	mach, r1
	xtrct	r1, r0
	mov.l	r0, @(32, r6)
	clrmac
	mov	r4, r0
	add	#-12, r2
	mac.l	@r0+, @r2+
	add	#-12, r3
	mac.l	@r0+, @r3+
	add	#-12, r5
	mac.l	@r0+, @r5+
	sts	macl, r0
	sts	mach, r1
	xtrct	r1, r0
	clrmac
	mov	r4, r1
	mac.l	@r1+, @r2+
	mov.l	@(28, r2), r7
	mac.l	@r1+, @r3+
	add	r7, r0
	mac.l	@r1+, @r5+
	sts	macl, r1
	sts	mach, r7
	xtrct	r7, r1
	clrmac
	mov.l	@(32, r2), r7
	mac.l	@r4+, @r2+
	add	r7, r1
	mac.l	@r4+, @r3+
	mov.l	r0, @(36, r6)
	mac.l	@r4+, @r5+
	mov.l	r1, @(40, r6)
	sts	macl, r0
	mov.l	@(32, r2), r7
	sts	mach, r1
	xtrct	r1, r0
	add	r7, r0
	rts
	mov.l	r0, @(44, r6)

/* Transpose rotation. Like the scale initializer, a C candidate. */
	.global _MTH_TransposeRotation
_MTH_TransposeRotation:
	mov.l	@r4, r0
	mov.l	@(16, r4), r1
	mov.l	r0, @r5
	mov.l	r1, @(16, r5)
	mov.l	@(32, r4), r0
	mov.l	r0, @(32, r5)
	mov.l	@(12, r4), r0
	mov.l	@(24, r4), r1
	mov.l	@(4, r4), r2
	mov.l	@(28, r4), r3
	mov.l	@(8, r4), r6
	mov.l	@(20, r4), r7
	mov.l	r0, @(4, r5)
	mov.l	r1, @(8, r5)
	mov.l	r2, @(12, r5)
	mov.l	r3, @(20, r5)
	mov.l	r6, @(24, r5)
	rts
	mov.l	r7, @(28, r5)

/* Dot product */
	.global _MTH_Dot
_MTH_Dot:
	clrmac
	mac.l	@r4+, @r5+
	mac.l	@r4+, @r5+
	mac.l	@r4+, @r5+
	sts	mach, r1
	sts	macl, r0
	rts
	xtrct	r1, r0

/* Cross product: arrange signed pairs on the stack for MAC.L. */
.Lcross:
	mov.l	@r4+, r0
	mov.l	@r4+, r1
	mov.l	@r4+, r2
	mov.l	r1, @-r15
	neg	r2, r7
	mov.l	r7, @-r15
	mov.l	r2, @-r15
	neg	r0, r7
	mov.l	r7, @-r15
	mov.l	r0, @-r15
	neg	r1, r7
	mov.l	r7, @-r15
	mov	r5, r3
	clrmac
	mac.l	@r15+, @r3+
	mac.l	@r15+, @r3+
	sts	macl, r0
	sts	mach, r1
	xtrct	r1, r0
	clrmac
	mac.l	@r15+, @r3+
	mac.l	@r15+, @r5+
	sts	macl, r1
	sts	mach, r2
	xtrct	r2, r1
	clrmac
	mac.l	@r15+, @r5+
	mac.l	@r15+, @r5+
	sts	macl, r2
	sts	mach, r3
	xtrct	r3, r2
	mov.l	r2, @r6
	mov.l	r1, @(4, r6)
	rts
	mov.l	r0, @(8, r6)

/* Distance between two points */
	.global _MTH_Distance
_MTH_Distance:
	sts.l	pr, @-r15
	mov.l	@(8, r4), r0
	mov.l	@(8, r5), r1
	sub	r0, r1
	mov.l	r1, @-r15
	mov.l	@(4, r4), r0
	mov.l	@(4, r5), r1
	sub	r0, r1
	mov.l	r1, @-r15
	mov.l	@(0, r4), r0
	mov.l	@(0, r5), r1
	sub	r0, r1
	mov.l	r1, @-r15
	bsr	.Llength
	mov	r15, r4
	add	#12, r15
	lds.l	@r15+, pr
	rts
	nop

/* Vector length */
	.global _MTH_Length
_MTH_Length:
.Llength:
	clrmac
	mov	r4, r5
	mac.l	@r4+, @r5+
	mac.l	@r4+, @r5+
	mac.l	@r4+, @r5+
	sts	macl, r4
	sts	mach, r5
	xtrct	r5, r4
	shlr16	r5
	cmp/pl	r5
	bt.s	.Llength_wide
	nop
	cmp/pl	r4
	bf.s	.Llength_wide
	nop
	mov.l	.Lsqrt_ptr, r0
	bra	.Llength_call_sqrt
	nop
.Llength_wide:
	mov.l	.Lwide_sqrt_ptr, r0
.Llength_call_sqrt:
	sts.l	pr, @-r15
	jsr	@r0
	nop
	lds.l	@r15+, pr
	rts
	nop
	sts.l	pr, @-r15
	mov.l	r5, @-r15
	add	#12, r5
	mov.l	r5, @-r15
	add	#12, r5
	mov.l	r5, @-r15
	mov.l	r4, @-r15
	bsr	.Lnormalize
	add	#24, r4
	mov.l	@r15+, r4
	bsr	.Lnormalize
	mov.l	@(8, r15), r5
	mov.l	@r15, r4
	mov.l	@(8, r15), r5
	bsr	.Lcross
	mov.l	@(4, r15), r6
	mov.l	@(4, r15), r4
	bsr	.Lnormalize
	mov	r4, r5
	mov.l	@(8, r15), r4
	mov.l	@(4, r15), r5
	bsr	.Lcross
	mov.l	@r15, r6
	mov.l	@r15, r4
	bsr	.Lnormalize
	mov	r4, r5
	add	#12, r15
	lds.l	@r15+, pr
	rts
	nop

/* Normalize a vector */
	.global _MTH_Normalize
_MTH_Normalize:
.Lnormalize:
	sts.l	pr, @-r15
	mov.l	r4, @-r15
	mov.l	r5, @-r15
	bsr	.Llength
	nop
	mov.l	@r15+, r5
	mov.l	@r15+, r4
	cmp/pl	r0
	bt	.Lnormalize_scale
	mov	#0, r0
	mov.l	r0, @r5
	mov.l	r0, @(4, r5)
	bra	.Lnormalize_done
	mov.l	r0, @(8, r5)
.Lnormalize_scale:
	mov.l	@r4, r3
	dmuls.l	r1, r3
	sts	macl, r2
	sts	mach, r3
	xtrct	r3, r2
	mov.l	r2, @r5
	mov.l	@(4, r4), r3
	dmuls.l	r1, r3
	sts	macl, r2
	sts	mach, r3
	xtrct	r3, r2
	mov.l	r2, @(4, r5)
	mov.l	@(8, r4), r3
	dmuls.l	r1, r3
	sts	macl, r2
	sts	mach, r3
	xtrct	r3, r2
	mov.l	r2, @(8, r5)
.Lnormalize_done:
	lds.l	@r15+, pr
	rts
	nop
	sts.l	pr, @-r15
	mov.l	@(0, r4), r0
	mov.l	@(0, r5), r1
	sub	r0, r1
	mov.l	r1, @-r15
	mov.l	@(4, r4), r0
	mov.l	@(4, r5), r1
	sub	r0, r1
	mov.l	r1, @-r15
	mov.l	@(8, r4), r0
	mov.l	@(8, r5), r1
	sub	r0, r1
	mov.l	r1, @-r15
	bsr	.Linv_length
	mov	r15, r4
	add	#12, r15
	lds.l	@r15+, pr
	rts
	nop
.Linv_length:
	sts.l	pr, @-r15
	mov	r4, r5
	clrmac
	mac.l	@r4+, @r5+
	mac.l	@r4+, @r5+
	mac.l	@r4+, @r5+
	sts	macl, r4
	sts	mach, r5
	xtrct	r5, r4
	shlr16	r5
	cmp/pl	r5
	bt.s	.Linv_length_wide
	nop
	cmp/pl	r4
	bf.s	.Linv_length_wide
	nop
	mov.l	.Lrsqrt_ptr, r0
	bra	.Linv_length_call
	nop
.Linv_length_wide:
	mov.l	.Lwide_rsqrt_ptr, r0
.Linv_length_call:
	jsr	@r0
	nop
	lds.l	@r15+, pr
	rts
	nop
.Lsqrt_ptr:
	.long	.Lsqrt
.Lwide_sqrt_ptr:
	.long	_MTH_WideSqrt
.Lrsqrt_ptr:
	.long	.Lrsqrt
.Lwide_rsqrt_ptr:
	.long	.Lwide_rsqrt

/* Q16.16 product */
	.global _MTH_Mul
_MTH_Mul:
	dmuls.l	r4, r5
	sts	mach, r3
	sts	macl, r0
	rts
	xtrct	r3, r0

/* Q16.16 quotient via the on-chip division unit */
	.global _MTH_Div
_MTH_Div:
	mov.l	.Ldvsr, r0
	swap.w	r4, r2
	mov.l	r5, @r0
	exts.w	r2, r2
	mov.l	r2, @(16, r0)
	shll16	r4
	mov.l	r4, @(20, r0)
	rts
	mov.l	@(20, r0), r0

/* Leaf conversions, independent of the divider. */
	.global _FIX_ToInt
_FIX_ToInt:
	shlr16	r4
	rts
	exts.w	r4, r0
	.global _MTH_IntToFixed
_MTH_IntToFixed:
	mov	r4, r0
	rts
	shll16	r0
	.global _FIX_Sqrt
_FIX_Sqrt:
.Lsqrt:
	xor	r0, r0
	cmp/pl	r4
	bf	.Lsqrt_done
	mov.l	r4, @-r15
	mov.l	.Lone, r0
	xor	r1, r1
	mov.l	.Lquarter, r2
.Lsqrt_shift_down:
	cmp/ge	r0, r4
	bf	.Lsqrt_shift_up
	add	#1, r1
	bra	.Lsqrt_shift_down
	shlr2	r4
.Lsqrt_shift_up:
	cmp/ge	r4, r2
	bf	.Lsqrt_newton_init
	add	#-1, r1
	bra	.Lsqrt_shift_up
	shll2	r4
.Lsqrt_newton_init:
	mov	#4, r5
.Lsqrt_newton_loop:
	dmuls.l	r0, r0
	mov.l	.Lthree, r6
	sts	macl, r2
	sts	mach, r3
	xtrct	r3, r2
	dmuls.l	r4, r2
	mov	r0, r7
	sts	macl, r2
	sts	mach, r3
	xtrct	r3, r2
	sub	r2, r6
	dmuls.l	r0, r6
	sts	macl, r0
	sts	mach, r3
	xtrct	r3, r0
	shar	r0
	cmp/ge	r0, r7
	bt	.Lsqrt_rescale
	dt	r5
	bf	.Lsqrt_newton_loop
.Lsqrt_rescale:
	tst	r1, r1
	bt	.Lsqrt_finish
	cmp/pl	r1
	bf	.Lsqrt_rescale_up
	add	#-1, r1
	bra	.Lsqrt_rescale
	shlr	r0
.Lsqrt_rescale_up:
	add	#1, r1
	bra	.Lsqrt_rescale
	shll	r0
.Lsqrt_finish:
	mov.l	@r15+, r4
	dmuls.l	r0, r4
	mov	r0, r1
	sts	macl, r0
	sts	mach, r2
	xtrct	r2, r0
.Lsqrt_done:
	rts
	nop
.Lrsqrt:
	xor	r0, r0
	cmp/pl	r4
	bf	.Lrsqrt_done
	xor	r1, r1
	mov.l	.Lone, r0
	mov.l	.Lquarter, r2
.Lrsqrt_shift_down:
	cmp/ge	r0, r4
	bf	.Lrsqrt_shift_up
	add	#1, r1
	bra	.Lrsqrt_shift_down
	shlr2	r4
.Lrsqrt_shift_up:
	cmp/ge	r4, r2
	bf	.Lrsqrt_newton_init
	add	#-1, r1
	bra	.Lrsqrt_shift_up
	shll2	r4
.Lrsqrt_newton_init:
	mov	#4, r5
.Lrsqrt_newton_loop:
	dmuls.l	r0, r0
	mov.l	.Lthree, r6
	sts	macl, r2
	sts	mach, r3
	xtrct	r3, r2
	dmuls.l	r4, r2
	mov	r0, r7
	sts	macl, r2
	sts	mach, r3
	xtrct	r3, r2
	sub	r2, r6
	dmuls.l	r0, r6
	sts	macl, r0
	sts	mach, r3
	xtrct	r3, r0
	shar	r0
	cmp/ge	r0, r7
	bt	.Lrsqrt_rescale
	dt	r5
	bf	.Lrsqrt_newton_loop
.Lrsqrt_rescale:
	tst	r1, r1
	bt	.Lrsqrt_done
	cmp/pl	r1
	bf	.Lrsqrt_rescale_up
	add	#-1, r1
	bra	.Lrsqrt_rescale
	shlr	r0
.Lrsqrt_rescale_up:
	add	#1, r1
	bra	.Lrsqrt_rescale
	shll	r0
.Lrsqrt_done:
	rts
	nop

/* Wide square root and reciprocal square root */
	.global _MTH_WideSqrt
_MTH_WideSqrt:
	xor	r0, r0
	cmp/pz	r5
	bf	.Lwsqrt_done
	mov	r4, r1
	or	r5, r1
	tst	r1, r1
	bt	.Lwsqrt_done
	mov.l	r4, @-r15
	mov.l	r5, @-r15
	xor	r1, r1
.Lwsqrt_shift_hi:
	tst	r5, r5
	bt	.Lwsqrt_sign_norm
	add	#1, r1
	shlr	r5
	rotcr	r4
	shlr	r5
	bra	.Lwsqrt_shift_hi
	rotcr	r4
.Lwsqrt_sign_norm:
	cmp/pl	r4
	bt	.Lwsqrt_load_bounds
	add	#1, r1
	shlr2	r4
.Lwsqrt_load_bounds:
	mov.l	.Lone, r0
	mov.l	.Lquarter, r2
.Lwsqrt_shift_down:
	cmp/ge	r0, r4
	bf	.Lwsqrt_shift_up
	add	#1, r1
	bra	.Lwsqrt_shift_down
	shlr2	r4
.Lwsqrt_shift_up:
	cmp/ge	r4, r2
	bf	.Lwsqrt_newton_init
	add	#-1, r1
	bra	.Lwsqrt_shift_up
	shll2	r4
.Lwsqrt_newton_init:
	mov	#4, r5
.Lwsqrt_newton_loop:
	dmuls.l	r0, r0
	mov.l	.Lthree, r6
	sts	macl, r2
	sts	mach, r3
	xtrct	r3, r2
	dmuls.l	r4, r2
	mov	r0, r7
	sts	macl, r2
	sts	mach, r3
	xtrct	r3, r2
	sub	r2, r6
	dmuls.l	r0, r6
	sts	macl, r0
	sts	mach, r3
	xtrct	r3, r0
	shar	r0
	cmp/ge	r0, r7
	bt	.Lwsqrt_rescale
	dt	r5
	bf	.Lwsqrt_newton_loop
.Lwsqrt_rescale:
	tst	r1, r1
	bt	.Lwsqrt_finish
	cmp/pl	r1
	bf	.Lwsqrt_rescale_up
	add	#-1, r1
	bra	.Lwsqrt_rescale
	shlr	r0
.Lwsqrt_rescale_up:
	add	#1, r1
	bra	.Lwsqrt_rescale
	shll	r0
.Lwsqrt_finish:
	mov.l	@r15+, r5
	dmuls.l	r0, r5
	mov.l	@r15+, r4
	sts	macl, r3
	mov	r0, r1
	dmulu.l	r0, r4
	sts	macl, r0
	sts	mach, r2
	add	r3, r2
	xtrct	r2, r0
.Lwsqrt_done:
	rts
	nop
.Lwide_rsqrt:
	xor	r0, r0
	cmp/pz	r5
	bf	.Lwrsqrt_done
	mov	r4, r1
	or	r5, r1
	tst	r1, r1
	bt	.Lwrsqrt_done
	xor	r1, r1
.Lwrsqrt_shift_hi:
	tst	r5, r5
	bt	.Lwrsqrt_sign_norm
	add	#1, r1
	shlr	r5
	rotcr	r4
	shlr	r5
	bra	.Lwrsqrt_shift_hi
	rotcr	r4
.Lwrsqrt_sign_norm:
	cmp/pl	r4
	bt	.Lwrsqrt_load_bounds
	add	#1, r1
	shlr2	r4
.Lwrsqrt_load_bounds:
	mov.l	.Lone, r0
	mov.l	.Lquarter, r2
.Lwrsqrt_shift_down:
	cmp/ge	r0, r4
	bf	.Lwrsqrt_shift_up
	add	#1, r1
	bra	.Lwrsqrt_shift_down
	shlr2	r4
.Lwrsqrt_shift_up:
	cmp/ge	r4, r2
	bf	.Lwrsqrt_newton_init
	add	#-1, r1
	bra	.Lwrsqrt_shift_up
	shll2	r4
.Lwrsqrt_newton_init:
	mov	#4, r5
.Lwrsqrt_newton_loop:
	dmuls.l	r0, r0
	mov.l	.Lthree, r6
	sts	macl, r2
	sts	mach, r3
	xtrct	r3, r2
	dmuls.l	r4, r2
	mov	r0, r7
	sts	macl, r2
	sts	mach, r3
	xtrct	r3, r2
	sub	r2, r6
	dmuls.l	r0, r6
	sts	macl, r0
	sts	mach, r3
	xtrct	r3, r0
	shar	r0
	cmp/ge	r0, r7
	bt	.Lwrsqrt_rescale
	dt	r5
	bf	.Lwrsqrt_newton_loop
.Lwrsqrt_rescale:
	tst	r1, r1
	bt	.Lwrsqrt_done
	cmp/pl	r1
	bf	.Lwrsqrt_rescale_up
	add	#-1, r1
	bra	.Lwrsqrt_rescale
	shlr	r0
.Lwrsqrt_rescale_up:
	add	#1, r1
	bra	.Lwrsqrt_rescale
	shll	r0
.Lwrsqrt_done:
	rts
	nop
	nop
	nop
	nop
	nop
	nop
.Lone:
	.long	FIXED_ONE
.Lthree:
	.long	3 * FIXED_ONE
.Lquarter:
	.long	FIXED_ONE / 4
.Ldvsr:
	.long	SH_DVSR
