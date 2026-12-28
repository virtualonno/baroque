/* Fixed-point trigonometry: one revolution is 256 units with 16 fraction bits. */
	.text

	.equ	TURN, 0x01000000
	.equ	SH_DVSR, 0xffffff00
	.equ	FIXED_ONE, 0x10000

/* Sine: fold into the first quadrant and restore sign */
	.global _MTH_Sin
_MTH_Sin:
	mov.l	r14, @-r15
	mov.l	.Lhalf_turn, r2
	mov	#0, r14
	tst	r2, r4
	bt.s	.Lsin_fold_q2
	sts.l	pr, @-r15
	mov	#1, r14
	neg	r4, r4
.Lsin_fold_q2:
	mov.l	.Langle_mask, r0
	mov.l	.Lquarter_turn, r3
	and	r0, r4
	cmp/gt	r3, r4
	bf	.Lsin_eval_q1
	sub	r4, r2
	mov	r2, r4
.Lsin_eval_q1:
	bsr	.Lsin_q1
	nop
	tst	r14, r14
	bt.s	.Lsin_done
	lds.l	@r15+, pr
	neg	r0, r0
.Lsin_done:
	rts
	mov.l	@r15+, r14

/* Cosine: reflect the second quadrant */
	.global _MTH_Cos
_MTH_Cos:
	mov.l	r14, @-r15
	mov.l	.Lhalf_turn, r2
	mov	#0, r14
	tst	r2, r4
	bt.s	.Lcos_fold_q2
	sts.l	pr, @-r15
	neg	r4, r4
.Lcos_fold_q2:
	mov.l	.Langle_mask, r0
	mov.l	.Lquarter_turn, r3
	and	r0, r4
	cmp/gt	r3, r4
	bf	.Lcos_eval_q1
	mov	#1, r14
	sub	r4, r2
	mov	r2, r4
.Lcos_eval_q1:
	bsr	.Lcos_q1
	nop
	tst	r14, r14
	bt.s	.Lcos_done
	lds.l	@r15+, pr
	neg	r0, r0
.Lcos_done:
	rts
	mov.l	@r15+, r14

/* Cosine of a first-quadrant angle */
	.global _MTH_CosQuadrant
_MTH_CosQuadrant:
.Lcos_q1:
	mov.l	.Lquarter_turn, r2
	neg	r4, r4
	add	r2, r4

/* Interpolate sine between adjacent samples */
	.global _MTH_SinQuadrant
_MTH_SinQuadrant:
.Lsin_q1:
	mova	.Lsin_table, r0
	swap.w	r4, r1
	extu.w	r1, r1
	shll2	r1
	add	r0, r1
	mov.w	@r1, r2
	mulu	r4, r2
	mov.w	@(2, r1), r0
	sts	macl, r2
	extu.w	r0, r0
	swap.w	r2, r2
	extu.w	r2, r2
	rts
	add	r2, r0
	nop
.Lhalf_turn:
	.long	TURN / 2
.Lquarter_turn:
	.long	TURN / 4
.Langle_mask:
	.long	TURN - 1

/* Quarter-wave samples, stored as (slope, base) pairs. */
#define SINE_SAMPLE(slope, base) .word slope, base
.Lsin_table:
	SINE_SAMPLE(1608, 0)
	SINE_SAMPLE(1608, 1608)
	SINE_SAMPLE(1605, 3216)
	SINE_SAMPLE(1603, 4821)
	SINE_SAMPLE(1598, 6424)
	SINE_SAMPLE(1594, 8022)
	SINE_SAMPLE(1588, 9616)
	SINE_SAMPLE(1579, 11204)
	SINE_SAMPLE(1574, 12785)
	SINE_SAMPLE(1565, 14359)
	SINE_SAMPLE(1555, 15924)
	SINE_SAMPLE(1545, 17479)
	SINE_SAMPLE(1533, 19024)
	SINE_SAMPLE(1521, 20557)
	SINE_SAMPLE(1508, 22078)
	SINE_SAMPLE(1494, 23586)
	SINE_SAMPLE(1478, 25080)
	SINE_SAMPLE(1462, 26558)
	SINE_SAMPLE(1446, 28020)
	SINE_SAMPLE(1425, 29466)
	SINE_SAMPLE(1412, 30891)
	SINE_SAMPLE(1389, 32303)
	SINE_SAMPLE(1370, 33692)
	SINE_SAMPLE(1348, 35062)
	SINE_SAMPLE(1326, 36410)
	SINE_SAMPLE(1304, 37736)
	SINE_SAMPLE(1280, 39040)
	SINE_SAMPLE(1256, 40320)
	SINE_SAMPLE(1230, 41576)
	SINE_SAMPLE(1205, 42806)
	SINE_SAMPLE(1179, 44011)
	SINE_SAMPLE(1151, 45190)
	SINE_SAMPLE(1123, 46341)
	SINE_SAMPLE(1095, 47464)
	SINE_SAMPLE(1065, 48559)
	SINE_SAMPLE(1036, 49624)
	SINE_SAMPLE(1005, 50660)
	SINE_SAMPLE(974, 51665)
	SINE_SAMPLE(940, 52639)
	SINE_SAMPLE(912, 53579)
	SINE_SAMPLE(880, 54491)
	SINE_SAMPLE(841, 55371)
	SINE_SAMPLE(810, 56212)
	SINE_SAMPLE(776, 57022)
	SINE_SAMPLE(740, 57798)
	SINE_SAMPLE(706, 58538)
	SINE_SAMPLE(670, 59244)
	SINE_SAMPLE(633, 59914)
	SINE_SAMPLE(598, 60547)
	SINE_SAMPLE(560, 61145)
	SINE_SAMPLE(523, 61705)
	SINE_SAMPLE(486, 62228)
	SINE_SAMPLE(448, 62714)
	SINE_SAMPLE(410, 63162)
	SINE_SAMPLE(372, 63572)
	SINE_SAMPLE(333, 63944)
	SINE_SAMPLE(294, 64277)
	SINE_SAMPLE(256, 64571)
	SINE_SAMPLE(216, 64827)
	SINE_SAMPLE(177, 65043)
	SINE_SAMPLE(138, 65220)
	SINE_SAMPLE(99, 65358)
	SINE_SAMPLE(59, 65457)
	SINE_SAMPLE(19, 65516)
	SINE_SAMPLE(0, 65535)

/* Atan2 is a separate entry after the sine samples. Its binary search is
 * ordinary control flow between the SH divider and interpolation steps. */
	.global _FIX_Atan2
_FIX_Atan2:
	mov.l	r14, @-r15
	mov.l	r13, @-r15
	mov.l	r12, @-r15
	mov.l	r11, @-r15
	mov.l	r10, @-r15
	mov.l	r9, @-r15
	mov	r5, r10
	sts.l	pr, @-r15
	mov.l	.Ltan_base, r11
	cmp/pz	r10
	bt.s	.Latan2_abs_y
	mov	r4, r12
	neg	r10, r5
.Latan2_abs_y:
	cmp/pz	r12
	bt	.Latan2_check_x
	neg	r12, r4
.Latan2_check_x:
	mov	#0, r2
	cmp/gt	r2, r5
	bt	.Latan2_div_ratio
	mov	#0, r13
	bra	.Latan2_search_start
	nop
.Latan2_div_ratio:
	mov.l	.Ldvsr, r0
	swap.w	r4, r2
	mov.l	r5, @r0
	exts.w	r2, r2
	mov.l	r2, @(16, r0)
	shll16	r4
	mov.l	r4, @(20, r0)
	mov.l	@(20, r0), r13
	cmp/pz	r13
	bt	.Latan2_search_start
	mov.l	.Lmax_ratio, r13
.Latan2_search_start:
	mov	#0, r4
	mov	#64, r5
.Lbisect:
	mov	r4, r14
	add	r5, r14
	shar	r14
	mov	r14, r0
	shll2	r0
	shll	r0
	mov.l	@(r0, r11), r2
	cmp/gt	r13, r2
	bt	.Latan2_bisect_hi
	mov	r14, r4
	add	#1, r4
	mov	r4, r0
	shll2	r0
	shll	r0
	mov.l	@(r0, r11), r3
	cmp/ge	r3, r13
	bt	.Latan2_bisect_next
	bra	.Linterpolate
	nop
.Latan2_bisect_hi:
	mov	r14, r5
.Latan2_bisect_next:
	cmp/ge	r5, r4
	bf	.Lbisect
.Linterpolate:
	mov	r14, r0
	mov	r13, r4
	shll2	r0
	shll	r0
	mov.l	@(r0, r11), r3
	sub	r3, r4
	add	#4, r0
	mov.l	@(r0, r11), r5
	dmuls.l	r4, r5
	sts	mach, r3
	sts	macl, r4
	xtrct	r3, r4
	mov.l	.Lunit_interval, r2
	cmp/gt	r2, r4
	bf	.Latan2_clamp_done
	mov.l	.Lunit_interval, r4
.Latan2_clamp_done:
	mov	r14, r0
	shll16	r0
	cmp/pz	r12
	bt.s	.Latan2_apply_y_sign
	add	r0, r4
	neg	r4, r4
.Latan2_apply_y_sign:
	cmp/pz	r10
	bt	.Latan2_done
	cmp/pz	r12
	bf	.Latan2_neg_half_turn
	mov.l	.Lpositive_half_turn, r2
	bra	.Latan2_reflect
	nop
.Latan2_neg_half_turn:
	mov.l	.Lnegative_half_turn, r2
.Latan2_reflect:
	sub	r4, r2
	mov	r2, r4
.Latan2_done:
	mov	r4, r0
	lds.l	@r15+, pr
	mov.l	@r15+, r9
	mov.l	@r15+, r10
	mov.l	@r15+, r11
	mov.l	@r15+, r12
	mov.l	@r15+, r13
	rts
	mov.l	@r15+, r14
	nop
	nop
	nop
	nop
	nop
	nop
.Ldvsr:
	.long	SH_DVSR
.Ltan_base:
	.long	.Ltan_table
.Lmax_ratio:
	.long	32767 * FIXED_ONE
.Lunit_interval:
	.long	FIXED_ONE
.Lpositive_half_turn:
	.long	TURN / 2
.Lnegative_half_turn:
	.long	-TURN / 2

/* Tangent and reciprocal interval width in Q16.16. */
#define TANGENT_INTERVAL(tangent, reciprocal) .long tangent, reciprocal
.Ltan_table:
	TANGENT_INTERVAL(0x00000000, 0x0028bc48)
	TANGENT_INTERVAL(0x00000648, 0x0028afb9)
	TANGENT_INTERVAL(0x00000686, 0x002896a1)
	TANGENT_INTERVAL(0x000012e1, 0x00287111)
	TANGENT_INTERVAL(0x00001936, 0x00283f1f)
	TANGENT_INTERVAL(0x00001f93, 0x002800f1)
	TANGENT_INTERVAL(0x000025f9, 0x0027b784)
	TANGENT_INTERVAL(0x00002c6b, 0x0027605d)
	TANGENT_INTERVAL(0x000032eb, 0x0026fe65)
	TANGENT_INTERVAL(0x0000397c, 0x002690f1)
	TANGENT_INTERVAL(0x0000401f, 0x00261844)
	TANGENT_INTERVAL(0x000046d8, 0x002594a7)
	TANGENT_INTERVAL(0x00004da8, 0x0025066d)
	TANGENT_INTERVAL(0x00005492, 0x00246dee)
	TANGENT_INTERVAL(0x00005b99, 0x0023cb86)
	TANGENT_INTERVAL(0x000062c0, 0x00231f9b)
	TANGENT_INTERVAL(0x00006a09, 0x00226a96)
	TANGENT_INTERVAL(0x0000717a, 0x0021ace7)
	TANGENT_INTERVAL(0x00007914, 0x0020e703)
	TANGENT_INTERVAL(0x000080dc, 0x00201964)
	TANGENT_INTERVAL(0x000088d5, 0x001f4489)
	TANGENT_INTERVAL(0x00009105, 0x001e68f5)
	TANGENT_INTERVAL(0x00009970, 0x001d872f)
	TANGENT_INTERVAL(0x0000a21c, 0x001c9fc3)
	TANGENT_INTERVAL(0x0000ab0d, 0x001bb340)
	TANGENT_INTERVAL(0x0000b44b, 0x001ac237)
	TANGENT_INTERVAL(0x0000bddc, 0x0019cd3d)
	TANGENT_INTERVAL(0x0000c7c8, 0x0018d4e9)
	TANGENT_INTERVAL(0x0000d218, 0x0017d9d4)
	TANGENT_INTERVAL(0x0000dcd3, 0x0016dc99)
	TANGENT_INTERVAL(0x0000e806, 0x0015ddd5)
	TANGENT_INTERVAL(0x0000f3bb, 0x0014de24)
	.long	FIXED_ONE, 0x0013de24
	TANGENT_INTERVAL(0x00010ce2, 0x0012de73)
	TANGENT_INTERVAL(0x00011a73, 0x0011dfae)
	TANGENT_INTERVAL(0x000128c6, 0x0010e274)
	TANGENT_INTERVAL(0x000137ef, 0x000fe75f)
	TANGENT_INTERVAL(0x00014808, 0x000eef0b)
	TANGENT_INTERVAL(0x0001592d, 0x000dfa11)
	TANGENT_INTERVAL(0x00016b7d, 0x000d0908)
	TANGENT_INTERVAL(0x00017f21, 0x000cac85)
	TANGENT_INTERVAL(0x00019444, 0x000b3519)
	TANGENT_INTERVAL(0x0001ab1c, 0x000a5353)
	TANGENT_INTERVAL(0x0001c3e7, 0x000977bf)
	TANGENT_INTERVAL(0x0001def1, 0x0008a2e4)
	TANGENT_INTERVAL(0x0001fc95, 0x0007d545)
	TANGENT_INTERVAL(0x00021d44, 0x00070fcd)
	TANGENT_INTERVAL(0x00024186, 0x000651b2)
	TANGENT_INTERVAL(0x00026a09, 0x00059cad)
	TANGENT_INTERVAL(0x000297a7, 0x0004f0c2)
	TANGENT_INTERVAL(0x0002cb78, 0x00044e5a)
	TANGENT_INTERVAL(0x000306ec, 0x0003b5da)
	TANGENT_INTERVAL(0x00034beb, 0x000327a0)
	TANGENT_INTERVAL(0x00039d10, 0x0002a404)
	TANGENT_INTERVAL(0x0003fe02, 0x00022b57)
	TANGENT_INTERVAL(0x00047405, 0x0001bde2)
	TANGENT_INTERVAL(0x000506ff, 0x00015beb)
	TANGENT_INTERVAL(0x0005c35d, 0x000105ac)
	TANGENT_INTERVAL(0x0006bdcf, 0x0000bb5c)
	TANGENT_INTERVAL(0x00081b97, 0x00007d28)
	TANGENT_INTERVAL(0x000a2736, 0x00004b37)
	TANGENT_INTERVAL(0x000d8e81, 0x000025a7)
	TANGENT_INTERVAL(0x00145aff, 0x00000c8f)
	TANGENT_INTERVAL(0x0028bc48, 0x0000000b)
	TANGENT_INTERVAL(0x7fffffff, 0x00000000)
