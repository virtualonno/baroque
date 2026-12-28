/* CRI ADX hand-coded SH-2 sample unpackers. Both preserve MACH/MACL and
 * count blocks in r5 with DT. r4 advances through the compressed stream;
 * the stereo entry alternates blocks between r6 (left) and r7 (right). */
	.text

	.macro adx_sample bits, dst
	mov	\bits,r3
	and	r14,r3
	muls	r0,r3
	shll8	\bits
	sts	macl,r3
	shlr16	r3
	add	r3,r3
	mov.w	r3,@\dst
	add	#2,\dst
	.endm

/* One scale word followed by eight groups of four signed nibbles.
 * Interleave the even and odd nibbles to cover the multiply latency. */
	.macro adx_block dst, done
	mov.w	@r4+,r0
	extu.w	r0,r0
	cmp/eq	r13,r0
	bt	\done
	shll2	r0
	shll	r0
	or	#7,r0
	mov	#8,r12
1:
	mov.w	@r4+,r2
	mov	r2,r1
	shll2	r1
	shll2	r1
	adx_sample r2,\dst
	adx_sample r1,\dst
	adx_sample r2,\dst
	adx_sample r1,\dst
	dt	r12
	bf	1b
	dt	r5
	.endm

	.macro adx_begin endmark, mask, done
	mov.l	r5,@-r15
	mov.l	r14,@-r15
	mov.l	r13,@-r15
	mov.l	r12,@-r15
	sts.l	mach,@-r15
	sts.l	macl,@-r15
	mov.l	\endmark,r13
	mov.l	\mask,r14
	tst	r5,r5
	bt	\done
	.endm

	.macro adx_return
	lds.l	@r15+,macl
	lds.l	@r15+,mach
	mov.l	@r15+,r12
	mov.l	@r15+,r13
	mov.l	@r15+,r14
	mov.l	@r15+,r0
	rts
	sub	r5,r0
	.endm

	.global _adx_unpack_mono
_adx_unpack_mono:
	adx_begin .Lmono_endmark,.Lmono_mask,.Lmono_done
.Lmono:
	adx_block r6,.Lmono_done
	bf	.Lmono
.Lmono_done:
	adx_return
	nop
	nop
.Lmono_mask:
	.long	0xf000
.Lmono_endmark:
	.long	0x8001
	.rept 4
	nop
	.endr

	.global _adx_unpack_stereo
_adx_unpack_stereo:
	adx_begin .Lstereo_endmark,.Lstereo_mask,.Lstereo_done
.Lstereo:
	adx_block r6,.Lstereo_done
	bt	.Lstereo_done
	adx_block r7,.Lstereo_done
	bf	.Lstereo
.Lstereo_done:
	adx_return
	.rept 6
	nop
	.endr
.Lstereo_mask:
	.long	0xf000
.Lstereo_endmark:
	.long	0x8001
	rts
	.balignw 4,0x0000
