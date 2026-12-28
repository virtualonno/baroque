/* Cinepak 15-bit color in 16-bit Saturn pixels. The descending saves and
 * instruction scheduling suggest early Hitachi SHC (v2.x/v3.x); the exact
 * compiler and the extent of hand optimization are unconfirmed. Reconstructed
 * as SH-2 assembly, not compiler output from the 32-bit callbacks.
 */
	.text

	.macro	restore_and_return
	mov.l	@r15+, r8
	mov.l	@r15+, r9
	mov.l	@r15+, r10
	mov.l	@r15+, r11
	mov.l	@r15+, r12
	mov.l	@r15+, r13
	rts
	mov.l	@r15+, r14
	.endm

/* r4 = chunk, r5 = codebook cursor, r6 = address of end pointer.
 * r11 is the last possible start of a six-byte vector. Strip the type
 * byte from the big-endian size, which includes the four-byte header.
 *
 * Full vectors: r2 = Y, r13 = 2U, r12 = 2V, r10 = (U + 2V) >> 1.
 * Pack 1:B5:G5:R5 from Y + 2U, Y - r10, Y + 2V. For each channel,
 * (channel >> 1) & -4 gives the byte offset of (channel >> 3) in the
 * longword table. Its saturated wings also cover negative indices.
 */
	.global _cpk_expand_codebook16
_cpk_expand_codebook16:
	mov.l	r14, @-r15
	mov.l	r13, @-r15
	mov.l	r12, @-r15
	mov.l	r11, @-r15
	mov.l	r10, @-r15
	mov.l	r9, @-r15
	mov.l	r8, @-r15
	mov.w	@r4, r11
	shll16	r11
	mov.w	@(2, r4), r0
	mov.l	.Lsize_mask, r2
	extu.w	r0, r1
	mov.l	.Lclamp5, r7
	or	r1, r11
	and	r2, r11
	mov.l	.Lindex_mask, r14
	add	r4, r11
	add	#-6, r11
	mov.b	@r4, r0
	bra	.Lbook_type
	extu.b	r0, r0

	.space	6, 0
.Lindex_mask:
	.long	-4
.Lsize_mask:
	.long	0x00ffffff
.Lclamp5:
	.long	_g_cpk_clamp5_mid

.Lbook_type:
	cmp/eq	#32, r0
	bt	.Lfull_book
	cmp/eq	#34, r0
	bt	.Lfull_book
	bra	.Lpartial_book
	nop
.Lfull_book:
	add	#4, r4
	mov.l	.Lopaque, r9
	cmp/hi	r11, r4
	bf	.Lfull_vector
	bra	.Lbook_done
	nop
.Lfull_vector:
	/* Y0..Y3, U, V. Fetch V before incrementing r4 past Y0. */
	mov.b	@(5, r4), r0
	mov.b	@r4+, r2
	mov	r0, r12
	extu.b	r2, r2
	mov.b	@(3, r4), r0
	shll	r12
	mov	r0, r10
	mov	r0, r13
	add	r12, r10
	add	r13, r13
	shar	r10
	/* Y0: form B in r3, G then R in r1. Carry 2U into the next pixel. */
	mov	r13, r0
	add	r2, r0
	shar	r0
	and	r14, r0
	mov.l	@(r0, r7), r3
	mov	r2, r0
	sub	r10, r0
	shll8	r3
	shar	r0
	shll2	r3
	and	r14, r0
	mov.l	@(r0, r7), r1
	mov	r12, r0
	shll2	r1
	shll2	r1
	add	r2, r0
	shll	r1
	shar	r0
	or	r1, r3
	and	r14, r0
	mov.l	@(r0, r7), r1
	mov	r13, r0
	or	r1, r3
	or	r9, r3
	mov.w	r3, @r5
	/* Y1 */
	mov.b	@r4+, r2
	add	#2, r5
	extu.b	r2, r2
	add	r2, r0
	shar	r0
	and	r14, r0
	mov.l	@(r0, r7), r3
	mov	r2, r0
	sub	r10, r0
	shll8	r3
	shll2	r3
	shar	r0
	and	r14, r0
	mov.l	@(r0, r7), r1
	mov	r12, r0
	add	r2, r0
	shll2	r1
	shar	r0
	shll2	r1
	shll	r1
	or	r1, r3
	and	r14, r0
	mov.l	@(r0, r7), r1
	mov	r13, r0
	or	r1, r3
	or	r9, r3
	mov.w	r3, @r5
	/* Y2 */
	mov.b	@r4+, r2
	add	#2, r5
	extu.b	r2, r2
	add	r2, r0
	shar	r0
	and	r14, r0
	mov.l	@(r0, r7), r3
	mov	r2, r0
	shll8	r3
	shll2	r3
	sub	r10, r0
	shar	r0
	and	r14, r0
	mov.l	@(r0, r7), r1
	mov	r12, r0
	add	r2, r0
	shll2	r1
	shar	r0
	shll2	r1
	shll	r1
	or	r1, r3
	and	r14, r0
	mov.l	@(r0, r7), r1
	mov	r13, r0
	or	r1, r3
	or	r9, r3
	mov.w	r3, @r5
	/* Y3; advance past the shared chroma pair as well. */
	mov.b	@r4, r2
	add	#2, r5
	extu.b	r2, r2
	add	r2, r0
	shar	r0
	add	#3, r4
	and	r14, r0
	mov.l	@(r0, r7), r3
	mov	r2, r0
	sub	r10, r0
	shll8	r3
	shar	r0
	shll2	r3
	and	r14, r0
	mov.l	@(r0, r7), r1
	mov	r12, r0
	add	r2, r0
	shll2	r1
	shar	r0
	shll2	r1
	shll	r1
	or	r1, r3
	and	r14, r0
	mov.l	@(r0, r7), r1
	or	r1, r3
	or	r9, r3
	extu.w	r3, r3
	mov.w	r3, @r5
	cmp/hi	r11, r4
	bf.s	.Lfull_vector
	add	#2, r5
.Lend_full:
	bra	.Lbook_done
	nop
.Lpartial_book:
	/* Partial book: start with an exhausted mask. Each MSB selects one
	   eight-byte destination slot; only set bits consume input vectors. */
	add	#4, r4
	cmp/hi	r11, r4
	bt	.Lend_full
	mov	#1, r8
.Lnext_flag:
	dt	r8
	bf	.Lcheck_flag
	mov.b	@r4+, r9
	mov.b	@r4+, r2
	shll8	r9
	extu.b	r2, r2
	or	r2, r9
	mov.b	@r4+, r2
	shll8	r9
	extu.b	r2, r2
	or	r2, r9
	mov.b	@r4+, r2
	shll8	r9
	extu.b	r2, r2
	or	r2, r9
	mov	#32, r8
.Lcheck_flag:
	shll	r9
	bt	.Lreplace_vector
	bra	.Lkeep_vector
	nop
.Lreplace_vector:
	/* Here r9 holds flags, so fetch the opaque bit from the pool.
	   r12 = 2U and r13 = 2V (reversed relative to the full loop). */
	mov.b	@(5, r4), r0
	mov.b	@r4+, r2
	mov	r0, r13
	extu.b	r2, r2
	mov.b	@(3, r4), r0
	shll	r13
	mov	r0, r10
	mov	r0, r12
	add	r13, r10
	add	r12, r12
	shar	r10
	/* Y0 */
	mov	r12, r0
	add	r2, r0
	shar	r0
	and	r14, r0
	mov.l	@(r0, r7), r3
	mov	r2, r0
	sub	r10, r0
	shll8	r3
	shar	r0
	shll2	r3
	and	r14, r0
	mov.l	@(r0, r7), r1
	mov	r13, r0
	shll2	r1
	shll2	r1
	add	r2, r0
	shll	r1
	shar	r0
	or	r1, r3
	and	r14, r0
	mov.l	@(r0, r7), r1
	mov.l	.Lopaque, r0
	or	r1, r3
	or	r0, r3
	mov.w	r3, @r5
	/* Y1 */
	mov.b	@r4+, r2
	add	#2, r5
	extu.b	r2, r2
	mov	r12, r0
	add	r2, r0
	shar	r0
	and	r14, r0
	mov.l	@(r0, r7), r3
	mov	r2, r0
	shll8	r3
	shll2	r3
	sub	r10, r0
	shar	r0
	and	r14, r0
	mov.l	@(r0, r7), r1
	mov	r13, r0
	add	r2, r0
	shll2	r1
	shar	r0
	shll2	r1
	shll	r1
	or	r1, r3
	and	r14, r0
	mov.l	@(r0, r7), r1
	mov.l	.Lopaque, r0
	or	r1, r3
	or	r0, r3
	mov.w	r3, @r5
	/* Y2 */
	mov.b	@r4+, r2
	add	#2, r5
	extu.b	r2, r2
	mov	r12, r0
	add	r2, r0
	shar	r0
	and	r14, r0
	mov.l	@(r0, r7), r3
	mov	r2, r0
	sub	r10, r0
	shll8	r3
	shar	r0
	shll2	r3
	and	r14, r0
	mov.l	@(r0, r7), r1
	mov	r13, r0
	add	r2, r0
	shll2	r1
	shar	r0
	shll2	r1
	shll	r1
	or	r1, r3
	and	r14, r0
	mov.l	@(r0, r7), r1
	mov.l	.Lopaque, r0
	or	r1, r3
	or	r0, r3
	mov.w	r3, @r5
	/* Y3 */
	mov.b	@r4, r2
	add	#2, r5
	extu.b	r2, r2
	mov	r12, r0
	add	r2, r0
	shar	r0
	and	r14, r0
	mov.l	@(r0, r7), r3
	mov	r2, r0
	sub	r10, r0
	shll8	r3
	shar	r0
	shll2	r3
	and	r14, r0
	mov.l	@(r0, r7), r1
	mov	r13, r0
	add	r2, r0
	shll2	r1
	shar	r0
	shll2	r1
	shll	r1
	or	r1, r3
	and	r14, r0
	mov.l	@(r0, r7), r1
	mov.l	.Lopaque, r0
	or	r1, r3
	or	r0, r3
	extu.w	r3, r3
	mov.w	r3, @r5
	add	#2, r5
	add	#3, r4
	cmp/hi	r11, r4
	bt	.Lbook_done
	bra	.Lnext_flag
	nop
.Lkeep_vector:
	add	#8, r5
	cmp/hi	r11, r4
	bt	.Lbook_done
	bra	.Lnext_flag
	nop
.Lbook_done:
	mov.l	r5, @r6
	restore_and_return

	.space	12, 0
.Lopaque:
	.long	0x8000

/* Both blitters take dst, stride (bytes), width and height in r4..r7.
 * After saving seven registers and reserving 16 bytes, stack arguments
 * are: +44 stream, +48 detail book, +52 smooth book, +56 mixed (intra).
 * r4/r12/r13/r11 point to four successive scanlines, r14 to the stream,
 * r10 to detail vectors. r6 and r7 count blocks across and down. After
 * drawing 2 * width bytes, add r9 = 4 * (stride - width / 2) to each row.
 */
	.macro	setup_rows
	mov.l	r14, @-r15
	mov	r6, r2
	mov.l	r13, @-r15
	mov.l	r12, @-r15
	mov.l	r11, @-r15
	mov	r4, r12
	mov.l	r10, @-r15
	add	r5, r12
	mov.l	r9, @-r15
	mov	r12, r13
	mov.l	r8, @-r15
	add	r5, r13
	add	#-16, r15
	mov	r13, r11
	mov.l	@(48, r15), r10
	mov.l	@(44, r15), r14
	add	r5, r11
	shlr	r2
	sub	r2, r5
	shlr2	r7
	shlr2	r6
	.endm

/* Shift the next flag into T, refilling r2 from unaligned bytes if r3
 * is zero. BF.S tests the old T before SHLL replaces it in the slot. */
	.macro	next_bit ready

	tst	r3, r3
	bf.s	\ready
	shll	r2
	mov.b	@r14+, r2
	shll8	r2
	mov.b	@r14+, r5
	extu.b	r5, r5
	or	r5, r2
	shll8	r2
	mov.b	@r14+, r5
	extu.b	r5, r5
	or	r5, r2
	shll8	r2
	mov.b	@r14+, r5
	extu.b	r5, r5
	or	r5, r2
	mov	#32, r3
	shll	r2
	.endm

/* The first index was fetched in the type branch's delay slot.
 * Four detail indices select TL, TR, BL, BR. Each vector consists of
 * two longwords, one pair of pixels per line of a 2x2 quadrant. */
	.macro	draw_detail next
	extu.b	r5, r5
	shll2	r5
	shll	r5
	add	r10, r5
	mov.l	@r5+, r1
	mov.l	r1, @r4
	mov.l	@r5, r0
	mov.l	r0, @r12
	mov.b	@r14+, r5
	extu.b	r5, r5
	shll2	r5
	shll	r5
	add	r10, r5
	mov.l	@r5+, r1
	mov.l	r1, @(4, r4)
	add	#8, r4
	mov.l	@r5, r0
	mov.l	r0, @(4, r12)
	add	#8, r12
	mov.b	@r14+, r5
	extu.b	r5, r5
	shll2	r5
	shll	r5
	add	r10, r5
	mov.l	@r5+, r1
	mov.l	r1, @r13
	mov.l	@r5, r0
	mov.l	r0, @r11
	mov.b	@r14+, r5
	extu.b	r5, r5
	shll2	r5
	shll	r5
	add	r10, r5
	mov.l	@r5+, r1
	mov.l	r1, @(4, r13)
	add	#8, r13
	mov.l	@r5, r0
	add	#-1, r8
	add	#-1, r3
	mov.l	r0, @(4, r11)
	bra	\next
	add	#8, r11
	.endm

/* One smooth vector supplies all four quadrants. For packed A:B,
 * SWAP.W and XTRCT produce A:A and B:B; store each on two lines. */
	.macro	draw_smooth
	mov.l	@(52, r15), r0
	extu.b	r5, r5
	shll2	r5
	shll	r5
	add	r0, r5
	mov.l	@r5+, r1
	swap.w	r1, r0
	xtrct	r0, r1
	mov.l	r1, @r4
	mov.l	r1, @r12
	swap.w	r0, r1
	xtrct	r1, r0
	mov.l	r0, @(4, r4)
	mov.l	r0, @(4, r12)
	add	#8, r4
	add	#8, r12
	mov.l	@r5+, r1
	swap.w	r1, r0
	xtrct	r0, r1
	mov.l	r1, @r13
	mov.l	r1, @r11
	swap.w	r0, r1
	xtrct	r1, r0
	mov.l	r0, @(4, r13)
	add	#-1, r8
	add	#8, r13
	add	#-1, r3
	mov.l	r0, @(4, r11)
	.endm

/* Intra: 0 = smooth, 1 = detail. r8 counts remaining blocks in the row. */
	.global _cpk_draw_intra16
_cpk_draw_intra16:
	setup_rows
	mov.l	@(56, r15), r3
	tst	r3, r3
	bt	.Lsmooth_only
	bra	.Lintra_begin
	mov	#0, r3
.Lsmooth_only:
	/* No flag words in a smooth-only chunk. Shift out zeroes forever. */
	mov	#-1, r3
	mov	#0, r2
.Lintra_begin:
	mov	r5, r9
	bra	.Lintra_rows_left
	shll2	r9
.Lintra_row:
	mov	r6, r8
	cmp/pl	r8
	bt	.Lintra_block
	bra	.Lintra_advance
	nop

.Lintra_block:
	next_bit .Lintra_type
.Lintra_type:
	bf.s	.Lintra_smooth
	mov.b	@r14+, r5
	draw_detail .Lintra_next
.Lintra_smooth:
	draw_smooth
	add	#8, r11
.Lintra_next:
	cmp/pl	r8
	bf	.Lintra_advance
	bra	.Lintra_block
	nop
.Lintra_advance:
	add	r9, r4
	add	r9, r12
	add	r9, r13
	add	r9, r11
	add	#-1, r7
.Lintra_rows_left:
	cmp/pl	r7
	bf	.Lintra_done
	bra	.Lintra_row
	nop
.Lintra_done:
	add	#16, r15
	restore_and_return
	.balignw 4, 0

/* Inter: 0 = unchanged, 10 = smooth, 11 = detail. */
	.global _cpk_draw_inter16
_cpk_draw_inter16:
	setup_rows
	mov	#0, r3
	mov	r5, r9
	bra	.Linter_rows_left
	shll2	r9
.Linter_row:
	mov	r6, r8
	cmp/pl	r8
	bt	.Linter_block
	bra	.Linter_advance
	nop
.Linter_block:
	next_bit .Linter_update
.Linter_update:
	bf.s	.Linter_skip
	add	#-1, r3
	/* The second bit can belong to a new flag word. */
	next_bit .Linter_type
.Linter_type:
	bf.s	.Linter_smooth
	mov.b	@r14+, r5
	draw_detail .Linter_next
.Linter_smooth:
	draw_smooth
	bra	.Linter_next
	add	#8, r11
.Linter_skip:
	/* Leave the previous frame in place. No index byte is consumed. */
	add	#8, r4
	add	#8, r12
	add	#8, r13
	add	#8, r11
	add	#-1, r8
.Linter_next:
	cmp/pl	r8
	bf	.Linter_advance
	bra	.Linter_block
	nop
.Linter_advance:
	add	r9, r4
	add	r9, r12
	add	r9, r13
	add	r9, r11
	add	#-1, r7
.Linter_rows_left:
	cmp/pl	r7
	bf	.Linter_done
	bra	.Linter_row
	nop
.Linter_done:
	add	#16, r15
	restore_and_return
	.balignw 4, 0
