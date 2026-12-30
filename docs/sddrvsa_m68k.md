# SDDRVSA.TSK recovered M68000 listing

This is the trace-backed source-level reconstruction consumed by the native
free-form M68000 assembler. Non-code declarations live in
[`sddrvsa_data.asm`](sddrvsa_data.asm).

```asm
/* Baroque SDDRVSA.TSK Ver- 2.09, recovered M68000 source listing. */
/* Dynamic PCs are seeded from the retail boot and 0x8500 command trace. */
/* This listing is assembled by the native M68000 assembler. The retail bytes are used only */
/* as an independent byte-exact verification oracle. */
	.text

	.org 0x00001000
sddrvsa_00001000:
	/* 00001000 */	move #0x2700,SR

	.org 0x00001004
	/* 00001004 */	moveq 0x0,D0
	/* 00001006 */	move.l D0,D1
	/* 00001008 */	move.l D0,D2
	/* 0000100a */	move.l D0,D3
	/* 0000100c */	move.l D0,D4
	/* 0000100e */	move.l D0,D5
	/* 00001010 */	move.l D0,D6
	/* 00001012 */	move.l D0,D7
	/* 00001014 */	movea.l D0,A0
	/* 00001016 */	movea.l D0,A1
	/* 00001018 */	movea.l D0,A2
	/* 0000101a */	movea.l D0,A3
	/* 0000101c */	movea.l D0,A4
	/* 0000101e */	bra.b 0x1080

	.org 0x00001080
sddrvsa_00001080:
	/* 00001080 */	movea.l D0,A5
	/* 00001082 */	movea.l D0,A6
	/* 00001084 */	lea (0x7000).w,A6

	.org 0x00001088
	/* 00001088 */	lea (0xa000).l,SP

	.org 0x0000108e
	/* 0000108e */	lea (0x100000).l,A5

	.org 0x00001094
	/* 00001094 */	jsr 0x3cb0

	.org 0x00001098
	/* 00001098 */	jsr 0x3dfa

	.org 0x0000109c
	/* 0000109c */	cmpi.l #0x53454741,(0x6500).l

	.org 0x000010a6
	/* 000010a6 */	bne.w 0x1000

	.org 0x000010aa
	/* 000010aa */	move.b #0x2,(0x400,A5)

	.org 0x000010b0
	/* 000010b0 */	bsr.w 0x16d4

	.org 0x000010b4
	/* 000010b4 */	bsr.w 0x1726

	.org 0x000010b8
	/* 000010b8 */	move #0x2000,SR

	.org 0x000010bc
sddrvsa_000010bc:
	/* 000010bc */	addq.w #0x1,(0x1844,A6)

	.org 0x000010c0
sddrvsa_000010c0:
	/* 000010c0 */	moveq 0x0,D0
	/* 000010c2 */	move.b (0x1842,A6),D0b

	.org 0x000010c6
	/* 000010c6 */	cmp.b (0x1840,A6),D0b

	.org 0x000010ca
	/* 000010ca */	beq.w 0x10d6

	.org 0x000010ce
	/* 000010ce */	jsr 0x2c86

	.org 0x000010d2
	/* 000010d2 */	bra.w 0x10c0

	.org 0x000010d6
sddrvsa_000010d6:
	/* 000010d6 */	bsr.w 0x116e

	.org 0x000010da
	/* 000010da */	move.b (0x4e0).w,D0b

	.org 0x000010de
	/* 000010de */	bpl.w 0x111c
	/* 000010e0 */	ori #-0x8,CCR
	/* 000010e2 */	lea (0x700).w,A0
	/* 000010e4 */	btst.l D3,D0
	/* 000010e6 */	moveq 0x7,D7
sddrvsa_000010e8:
	/* 000010e8 */	move.b (A0),D0b
	/* 000010ea */	beq.w 0x110e

	.org 0x000010ee
	/* 000010ee */	move.l (A0),-(SP)
	/* 000010f0 */	movem.l {  A0 D7}, -(SP)

	.org 0x000010f4
	/* 000010f4 */	bsr.w 0x19cc

	.org 0x000010f8
	/* 000010f8 */	movem.l (SP)+, {  D7 A0}

	.org 0x000010fc
	/* 000010fc */	move.l (SP)+,D0
	/* 000010fe */	cmp.l (A0),D0
	/* 00001100 */	beq.b 0x110a
	/* 00001102 */	bset.b #0x3,(0x416).w

	.org 0x00001108
	/* 00001108 */	bra.b 0x110e
sddrvsa_0000110a:
	/* 0000110a */	move.w #0x0,(A0)

	.org 0x0000110e
sddrvsa_0000110e:
	/* 0000110e */	lea (0x10,A0),A0

	.org 0x00001112
	/* 00001112 */	dbf D7w,0x10e8

	.org 0x00001116
	/* 00001116 */	andi.b #0x7f,(0x4e0).w

	.org 0x0000111c
sddrvsa_0000111c:
	/* 0000111c */	move.w (0x420,A5),D0w

	.org 0x00001120
	/* 00001120 */	add.b D0b,D0b
	/* 00001122 */	bpl.w 0x10bc

	.org 0x00001126
	/* 00001126 */	move.w #0x4e,(0x418,A5)

	.org 0x0000112c
	/* 0000112c */	move.w #0x40,(0x422,A5)

	.org 0x00001132
	/* 00001132 */	addq.b #0x1,(0x1827,A6)

	.org 0x00001136
	/* 00001136 */	bsr.w 0x256e

	.org 0x0000113a
	/* 0000113a */	jsr 0x1412

	.org 0x0000113e
	/* 0000113e */	move.b (0x1827,A6),D0b

	.org 0x00001142
	/* 00001142 */	andi.b #0x1,D0b

	.org 0x00001146
	/* 00001146 */	bne.w 0x115e

	.org 0x0000114a
	/* 0000114a */	jsr 0x12f4

	.org 0x0000114e
	/* 0000114e */	move.b (0x483).w,D0b

	.org 0x00001152
	/* 00001152 */	cmp.b (0x1831,A6),D0b

	.org 0x00001156
	/* 00001156 */	beq.w 0x115e

	.org 0x0000115a
	/* 0000115a */	bsr.w 0x12a2

	.org 0x0000115e
sddrvsa_0000115e:
	/* 0000115e */	bsr.w 0x11a0

	.org 0x00001162
	/* 00001162 */	bsr.w 0x11f8

	.org 0x00001166
	/* 00001166 */	bsr.w 0x11c8

	.org 0x0000116a
	/* 0000116a */	bra.w 0x10bc

	.org 0x0000116e
sddrvsa_0000116e:
	/* 0000116e */	lea (0x2000,A6),A2

	.org 0x00001172
	/* 00001172 */	move.w (0x186a,A6),D4w

	.org 0x00001176
sddrvsa_00001176:
	/* 00001176 */	cmp.w (0x1868,A6),D4w

	.org 0x0000117a
	/* 0000117a */	beq.w 0x119e

	.org 0x0000117e
	/* 0000117e */	move.b (0x404,A5),D0b

	.org 0x00001182
	/* 00001182 */	andi.b #0x10,D0b

	.org 0x00001186
	/* 00001186 */	bne.w 0x119e

	.org 0x0000118a
	/* 0000118a */	move.b (0x0,A2,D4w*0x1),(0x407,A5)

	.org 0x00001190
	/* 00001190 */	addq.w #0x1,D4w
	/* 00001192 */	andi.w #0x3ff,D4w

	.org 0x00001196
	/* 00001196 */	move.w D4w,(0x186a,A6)

	.org 0x0000119a
	/* 0000119a */	bra.w 0x1176

	.org 0x0000119e
sddrvsa_0000119e:
	/* 0000119e */	rts
sddrvsa_000011a0:
	/* 000011a0 */	move.w (0x183c,A6),D0w

	.org 0x000011a4
	/* 000011a4 */	bpl.w 0x11c6

	.org 0x000011a8
	/* 000011a8 */	move.w #0x0,(0x183c,A6)

	.org 0x000011ae
	/* 000011ae */	move.w (0x1868,A6),D0w

	.org 0x000011b2
	/* 000011b2 */	lea (0x2000,A6),A2

	.org 0x000011b6
	/* 000011b6 */	move.b #-0x2,(0x0,A2,D0w*0x1)

	.org 0x000011bc
	/* 000011bc */	addq.w #0x1,D0w
	/* 000011be */	andi.w #0x3ff,D0w

	.org 0x000011c2
	/* 000011c2 */	move.w D0w,(0x1868,A6)

	.org 0x000011c6
sddrvsa_000011c6:
	/* 000011c6 */	rts
sddrvsa_000011c8:
	/* 000011c8 */	move.w (0x1844,A6),D0w

	.org 0x000011cc
	/* 000011cc */	subq.w #0x1,D0w
	/* 000011ce */	bne.w 0x11f0

	.org 0x000011d2
	/* 000011d2 */	clr.w D1w
	/* 000011d4 */	move.w (0x1868,A6),D1w

	.org 0x000011d8
	/* 000011d8 */	andi.w #0x3ff,D1w

	.org 0x000011dc
	/* 000011dc */	lea (0x2000,A6),A2

	.org 0x000011e0
	/* 000011e0 */	move.b #-0xc,(0x0,A2,D1w*0x1)

	.org 0x000011e6
	/* 000011e6 */	addq.w #0x1,D1w
	/* 000011e8 */	andi.w #0x3ff,D1w

	.org 0x000011ec
	/* 000011ec */	move.w D1w,(0x1868,A6)

	.org 0x000011f0
sddrvsa_000011f0:
	/* 000011f0 */	move.w #0x0,(0x1844,A6)

	.org 0x000011f6
	/* 000011f6 */	rts
sddrvsa_000011f8:
	/* 000011f8 */	move.l (0x420).w,D1

	.org 0x000011fc
	/* 000011fc */	move.w (0x416).w,D0w

	.org 0x00001200
	/* 00001200 */	bne.w 0x120a

	.org 0x00001204
	/* 00001204 */	move.l D1,D1
	/* 00001206 */	beq.w 0x125a

	.org 0x0000120a
sddrvsa_0000120a:
	/* 0000120a */	lea (0x50,PC),A0

	.org 0x0000120e
	/* 0000120e */	move.b #0x42,(0x5,A0)

	.org 0x00001214
	/* 00001214 */	andi.w #0x7f7f,D0w

	.org 0x00001218
	/* 00001218 */	move.w D0w,(0x6,A0)

	.org 0x0000121c
	/* 0000121c */	andi.l #0x7f7f7f7f,D1

	.org 0x00001222
	/* 00001222 */	move.l D1,(0x8,A0)

	.org 0x00001226
	/* 00001226 */	move.b #-0x9,(0xc,A0)

	.org 0x0000122c
	/* 0000122c */	moveq 0x0,D0
	/* 0000122e */	move.w D0w,(0x416).w

	.org 0x00001232
	/* 00001232 */	move.l D0,(0x420).w

	.org 0x00001236
	/* 00001236 */	moveq 0xc,D7
sddrvsa_00001238:
	/* 00001238 */	lea (0x22,PC),A1

	.org 0x0000123c
	/* 0000123c */	lea (0x2000,A6),A2

	.org 0x00001240
	/* 00001240 */	move.w (0x1868,A6),D0w

	.org 0x00001244
	/* 00001244 */	andi.w #0x3ff,D0w

	.org 0x00001248
sddrvsa_00001248:
	/* 00001248 */	move.b (A1)+,(0x0,A2,D0w*0x1)

	.org 0x0000124c
	/* 0000124c */	addq.w #0x1,D0w
	/* 0000124e */	andi.w #0x3ff,D0w

	.org 0x00001252
	/* 00001252 */	dbf D7w,0x1248

	.org 0x00001256
	/* 00001256 */	move.w D0w,(0x1868,A6)

	.org 0x0000125a
sddrvsa_0000125a:
	/* 0000125a */	rts

	.org 0x000012a2
sddrvsa_000012a2:
	/* 000012a2 */	move.b D0b,(0x1831,A6)

	.org 0x000012a6
	/* 000012a6 */	bmi.w 0x12d0

	.org 0x000012aa
	/* 000012aa */	jsr 0x1814

	.org 0x000012ae
	/* 000012ae */	moveq 0x0,D4
	/* 000012b0 */	lea (0x1000,A6),A4

	.org 0x000012b4
	/* 000012b4 */	moveq 0x1f,D7
sddrvsa_000012b6:
	/* 000012b6 */	move.w (0x6,A4,D4w*0x1),D5w

	.org 0x000012ba
	/* 000012ba */	move.b (0x4,A4,D4w*0x1),D6b

	.org 0x000012be
	/* 000012be */	lsr.w #0x1,D4w
	/* 000012c0 */	move.b D6b,(0x16,A5,D4w*0x1)

	.org 0x000012c4
	/* 000012c4 */	add.w D4w,D4w
	/* 000012c6 */	addi.w #0x40,D4w

	.org 0x000012ca
	/* 000012ca */	dbf D7w,0x12b6

	.org 0x000012ce
	/* 000012ce */	rts
sddrvsa_000012d0:
	/* 000012d0 */	moveq 0x0,D4
	/* 000012d2 */	moveq 0x11,D7
sddrvsa_000012d4:
	/* 000012d4 */	andi.w #-0x1f20,(0x16,A5,D4w*0x1)

	.org 0x000012da
	/* 000012da */	addi.w #0x20,D4w

	.org 0x000012de
	/* 000012de */	dbf D7w,0x12d4

	.org 0x000012e2
	/* 000012e2 */	moveq 0xd,D7
sddrvsa_000012e4:
	/* 000012e4 */	andi.b #-0x20,(0x16,A5,D4w*0x1)

	.org 0x000012ea
	/* 000012ea */	addi.w #0x20,D4w

	.org 0x000012ee
	/* 000012ee */	dbf D7w,0x12e4

	.org 0x000012f2
	/* 000012f2 */	rts
sddrvsa_000012f4:
	/* 000012f4 */	move.b (0x1827,A6),D0b

	.org 0x000012f8
	/* 000012f8 */	andi.b #0x3,D0b

	.org 0x000012fc
	/* 000012fc */	bne.w 0x1410

	.org 0x00001300
	/* 00001300 */	clr.w D7w
	/* 00001302 */	move.b (0x1830,A6),D7b

	.org 0x00001306
	/* 00001306 */	move.b (0x1832,A6),D0b

	.org 0x0000130a
	/* 0000130a */	beq.w 0x1410

	.org 0x0000130e
	/* 0000130e */	moveq 0xf,D7
	/* 00001310 */	lea (0x17,A5),A0

	.org 0x00001314
sddrvsa_00001314:
	/* 00001314 */	move.b (A0),D1b
	/* 00001316 */	andi.b #-0x20,D1b

	.org 0x0000131a
	/* 0000131a */	beq.b 0x1320
	/* 0000131c */	subi.b #0x20,(A0)

	.org 0x00001320
sddrvsa_00001320:
	/* 00001320 */	lea (0x20,A0),A0

	.org 0x00001324
	/* 00001324 */	dbf D7w,0x1314

	.org 0x00001328
	/* 00001328 */	subq.b #0x1,(0x1832,A6)

	.org 0x0000132c
	/* 0000132c */	bne.w 0x1410

	.org 0x00001330
	/* 00001330 */	lea (0x800,A5),A0

	.org 0x00001334
	/* 00001334 */	moveq 0x0,D0
	/* 00001336 */	move.w #0x17f,D7w

	.org 0x0000133a
sddrvsa_0000133a:
	/* 0000133a */	move.l D0,(A0)+
	/* 0000133c */	dbf D7w,0x133a

	.org 0x00001340
	/* 00001340 */	movea.l (0x1858,A6),A0

	.org 0x00001344
	/* 00001344 */	movea.l (0x1850,A6),A2

	.org 0x00001348
	/* 00001348 */	move.l (0x1854,A6),D3

	.org 0x0000134c
	/* 0000134c */	move.l #0x60006000,D0

	.org 0x00001352
	/* 00001352 */	lsr.l #0x4,D3
	/* 00001354 */	beq.b 0x1368
	/* 00001356 */	subq.w #0x1,D3w
	/* 00001358 */	move.w D3w,D3w
	/* 0000135a */	beq.b 0x1368
sddrvsa_0000135c:
	/* 0000135c */	move.l D0,(A2)+
	/* 0000135e */	move.l D0,(A2)+
	/* 00001360 */	move.l D0,(A2)+
	/* 00001362 */	move.l D0,(A2)+
	/* 00001364 */	dbf D3w,0x135c

	.org 0x00001368
sddrvsa_00001368:
	/* 00001368 */	move.b (0x23,A0),D0b

	.org 0x0000136c
	/* 0000136c */	move.b D0b,(0x484).w

	.org 0x00001370
	/* 00001370 */	cmpi.b #0x40,D0b

	.org 0x00001374
	/* 00001374 */	bcs.b 0x1384
	/* 00001376 */	move.b (0x24,A0),(0x486).w

	.org 0x0000137c
	/* 0000137c */	move.b (0x25,A0),(0x487).w

	.org 0x00001382
	/* 00001382 */	bra.b 0x138a
sddrvsa_00001384:
	/* 00001384 */	move.b (0x24,A0),(0x485).w

	.org 0x0000138a
sddrvsa_0000138a:
	/* 0000138a */	lea (0xec0,A5),A2

	.org 0x0000138e
	/* 0000138e */	moveq 0x0,D0
	/* 00001390 */	move.l D0,(A2)+
	/* 00001392 */	move.l D0,(A2)+
	/* 00001394 */	move.l D0,(A2)+
	/* 00001396 */	move.l D0,(A2)+
	/* 00001398 */	move.l D0,(A2)+
	/* 0000139a */	move.l D0,(A2)+
	/* 0000139c */	move.l D0,(A2)+
	/* 0000139e */	move.l D0,(A2)+
	/* 000013a0 */	move.l (0x1850,A6),D5

	.org 0x000013a4
	/* 000013a4 */	move.b (0x20,A0),D0b

	.org 0x000013a8
	/* 000013a8 */	andi.w #0x3,D0w

	.org 0x000013ac
	/* 000013ac */	lsl.w #0x7,D0w
	/* 000013ae */	lsl.l #0x3,D5
	/* 000013b0 */	swap D5
	/* 000013b2 */	or.w D5w,D0w
	/* 000013b4 */	move.w D0w,(0x402,A5)

	.org 0x000013b8
	/* 000013b8 */	move.w D0w,(0x1808,A6)

	.org 0x000013bc
	/* 000013bc */	lea (0x40,A0),A2

	.org 0x000013c0
	/* 000013c0 */	lea (0x700,A5),A3

	.org 0x000013c4
	/* 000013c4 */	move.w #0x13f,D7w

	.org 0x000013c8
sddrvsa_000013c8:
	/* 000013c8 */	move.l (A2)+,(A3)+
	/* 000013ca */	dbf D7w,0x13c8

	.org 0x000013ce
	/* 000013ce */	moveq 0x0,D4
	/* 000013d0 */	move.b (0x21,A0),D4b

	.org 0x000013d4
	/* 000013d4 */	move.b (0x20,A0),D2b

	.org 0x000013d8
	/* 000013d8 */	move.l #0x4000,D3

	.org 0x000013de
	/* 000013de */	andi.w #0x3,D2w

	.org 0x000013e2
	/* 000013e2 */	beq.b 0x13e6
	/* 000013e4 */	lsl.l D2,D3
sddrvsa_000013e6:
	/* 000013e6 */	swap D5
	/* 000013e8 */	lsr.l #0x3,D5
	/* 000013ea */	add.l D3,D5
	/* 000013ec */	move.l D5,(0x1804,A6)

	.org 0x000013f0
	/* 000013f0 */	movea.l D5,A0
	/* 000013f2 */	moveq 0x0,D0
	/* 000013f4 */	moveq 0xf,D7
sddrvsa_000013f6:
	/* 000013f6 */	move.l D0,(A0)+
	/* 000013f8 */	dbf D7w,0x13f6

	.org 0x000013fc
	/* 000013fc */	lsr.l #0x2,D4
	/* 000013fe */	beq.b 0x1408
	/* 00001400 */	subq.w #0x1,D4w
sddrvsa_00001402:
	/* 00001402 */	move.l (A2)+,(A0)+
	/* 00001404 */	dbf D4w,0x1402

	.org 0x00001408
sddrvsa_00001408:
	/* 00001408 */	move.l A2,(0x182c,A6)

	.org 0x0000140c
	/* 0000140c */	jmp 0x1814

	.org 0x00001410
sddrvsa_00001410:
	/* 00001410 */	rts
sddrvsa_00001412:
	/* 00001412 */	lea (0x1000,A6),A4

	.org 0x00001416
	/* 00001416 */	movem.l {  A5 A4}, -(SP)

	.org 0x0000141a
	/* 0000141a */	moveq 0x1f,D7
sddrvsa_0000141c:
	/* 0000141c */	move.b (0x34,A4),D0b

	.org 0x00001420
	/* 00001420 */	bmi.w 0x1472

	.org 0x00001424
	/* 00001424 */	moveq 0x0,D5
	/* 00001426 */	move.b (0x1,A4),D5b

	.org 0x0000142a
	/* 0000142a */	lsl.w #0x5,D5w
	/* 0000142c */	or.w (0x6,A4),D5w

	.org 0x00001430
	/* 00001430 */	move.w (0x8,A6,D5w*0x1),D5w

	.org 0x00001434
	/* 00001434 */	move.l (0x8,A4),D0

	.org 0x00001438
	/* 00001438 */	bne.w 0x1440

	.org 0x0000143c
	/* 0000143c */	bra.w 0x1472

	.org 0x00001440
sddrvsa_00001440:
	/* 00001440 */	movea.l D0,A2
	/* 00001442 */	btst.b #0x5,(0x0,A4)

	.org 0x00001448
	/* 00001448 */	beq.w 0x1450

	.org 0x0000144c
	/* 0000144c */	bsr.w 0x1484

	.org 0x00001450
sddrvsa_00001450:
	/* 00001450 */	btst.b #0x6,(0x0,A4)

	.org 0x00001456
	/* 00001456 */	beq.w 0x145e

	.org 0x0000145a
	/* 0000145a */	bsr.w 0x152a

	.org 0x0000145e
sddrvsa_0000145e:
	/* 0000145e */	cmp.w (0x38,A4),D5w

	.org 0x00001462
	/* 00001462 */	bne.w 0x146a

	.org 0x00001466
	/* 00001466 */	bra.w 0x1472

	.org 0x0000146a
sddrvsa_0000146a:
	/* 0000146a */	move.w D5w,(0x38,A4)

	.org 0x0000146e
	/* 0000146e */	bsr.w 0x3858

	.org 0x00001472
sddrvsa_00001472:
	/* 00001472 */	adda.w #0x40,A4

	.org 0x00001476
	/* 00001476 */	adda.w #0x20,A5

	.org 0x0000147a
	/* 0000147a */	dbf D7w,0x141c

	.org 0x0000147e
	/* 0000147e */	movem.l (SP)+, {  A4 A5}

	.org 0x00001482
	/* 00001482 */	rts
sddrvsa_00001484:
	/* 00001484 */	move.w (0x18,A4),D0w

	.org 0x00001488
	/* 00001488 */	beq.w 0x1498

	.org 0x0000148c
	/* 0000148c */	subq.w #0x4,D0w
	/* 0000148e */	bcc.b 0x1492
	/* 00001490 */	moveq 0x0,D0
sddrvsa_00001492:
	/* 00001492 */	move.w D0w,(0x18,A4)

	.org 0x00001496
	/* 00001496 */	rts
sddrvsa_00001498:
	/* 00001498 */	move.w (0x1c,A4),D0w

	.org 0x0000149c
	/* 0000149c */	subq.w #0x4,D0w
	/* 0000149e */	bpl.w 0x1514

	.org 0x000014a2
	/* 000014a2 */	move.w D0w,D2w
	/* 000014a4 */	add.w (0x1a,A4),D0w

	.org 0x000014a8
	/* 000014a8 */	move.w D0w,(0x1c,A4)

	.org 0x000014ac
	/* 000014ac */	moveq 0x0,D1
	/* 000014ae */	move.w (0x1e,A4),D0w

	.org 0x000014b2
	/* 000014b2 */	beq.b 0x14c6
	/* 000014b4 */	subq.w #0x1,D0w
	/* 000014b6 */	move.w D0w,(0x1e,A4)

	.org 0x000014ba
	/* 000014ba */	move.l (0x10,A4),D1

	.org 0x000014be
	/* 000014be */	neg.l D1
	/* 000014c0 */	move.l D1,(0x10,A4)

	.org 0x000014c4
	/* 000014c4 */	neg.l D1
sddrvsa_000014c6:
	/* 000014c6 */	move.l (0x14,A4),D6

	.org 0x000014ca
	/* 000014ca */	move.l (0xc,A4),D0

	.org 0x000014ce
	/* 000014ce */	addq.w #0x4,D2w
	/* 000014d0 */	andi.w #0x3,D2w

	.org 0x000014d4
	/* 000014d4 */	add.w D2w,D2w
	/* 000014d6 */	jmp (0x14da,PC,D2w*0x1)

	.org 0x00001514
sddrvsa_00001514:
	/* 00001514 */	move.w D0w,(0x1c,A4)

	.org 0x00001518
	/* 00001518 */	move.l (0x14,A4),D6

	.org 0x0000151c
	/* 0000151c */	add.l D6,D6
	/* 0000151e */	add.l D6,D6
	/* 00001520 */	add.l D6,(0xc,A4)

	.org 0x00001524
	/* 00001524 */	add.w (0xc,A4),D5w

	.org 0x00001528
	/* 00001528 */	rts
sddrvsa_0000152a:
	/* 0000152a */	move.l A4,-(SP)
	/* 0000152c */	adda.w D4w,A4
	/* 0000152e */	moveq 0x0,D0
	/* 00001530 */	move.b (0x2e,A4),D0b

	.org 0x00001534
	/* 00001534 */	andi.w #0x7,D0w

	.org 0x00001538
	/* 00001538 */	add.w D0w,D0w
	/* 0000153a */	add.w D0w,D0w
	/* 0000153c */	lea (0x8,PC),A1

	.org 0x00001540
	/* 00001540 */	movea.l (0x0,A1,D0w*0x1),A1

	.org 0x00001544
	/* 00001544 */	jmp (A1)

	.org 0x000016d4
sddrvsa_000016d4:
	/* 000016d4 */	move.l #0x4e714e71,D1

	.org 0x000016da
	/* 000016da */	move.b (0x4e1).w,D0b

	.org 0x000016de
	/* 000016de */	bmi.b 0x16e8
	/* 000016e0 */	lea (-0x608,PC),A0

	.org 0x000016e4
	/* 000016e4 */	move.l D1,(A0)+
	/* 000016e6 */	move.l D1,(A0)+
sddrvsa_000016e8:
	/* 000016e8 */	add.b D0b,D0b
	/* 000016ea */	bmi.b 0x16f2
	/* 000016ec */	lea (0x15a8,PC),A0

	.org 0x000016f0
	/* 000016f0 */	move.l D1,(A0)
sddrvsa_000016f2:
	/* 000016f2 */	add.b D0b,D0b
	/* 000016f4 */	bmi.b 0x16fc
	/* 000016f6 */	lea (0x322,PC),A0

	.org 0x000016fa
	/* 000016fa */	move.l D1,(A0)
sddrvsa_000016fc:
	/* 000016fc */	add.b D0b,D0b
	/* 000016fe */	bmi.b 0x1706
	/* 00001700 */	lea (-0x5a0,PC),A0

	.org 0x00001704
	/* 00001704 */	move.l D1,(A0)
sddrvsa_00001706:
	/* 00001706 */	add.b D0b,D0b
	/* 00001708 */	bmi.b 0x1710
	/* 0000170a */	lea (-0x5ae,PC),A0

	.org 0x0000170e
	/* 0000170e */	move.l D1,(A0)
sddrvsa_00001710:
	/* 00001710 */	add.b D0b,D0b
	/* 00001712 */	add.b D0b,D0b
	/* 00001714 */	bmi.b 0x171c
	/* 00001716 */	lea (-0x5b2,PC),A0

	.org 0x0000171a
	/* 0000171a */	move.l D1,(A0)
sddrvsa_0000171c:
	/* 0000171c */	move.b (0x4e1).w,D0b

	.org 0x00001720
	/* 00001720 */	andi.b #0x7f,D0b

	.org 0x00001724
	/* 00001724 */	rts
sddrvsa_00001726:
	/* 00001726 */	lea (0x3c,PC),A0

	.org 0x0000172a
	/* 0000172a */	cmpi.b #0xd,(A0)+

	.org 0x0000172e
	/* 0000172e */	bne.w 0x174a

	.org 0x00001732
	/* 00001732 */	cmpi.b #0xa,(A0)+

	.org 0x00001736
	/* 00001736 */	bne.w 0x174a

	.org 0x0000173a
	/* 0000173a */	cmpi.b #0xd,(A0)+

	.org 0x0000173e
	/* 0000173e */	bne.w 0x174a

	.org 0x00001742
	/* 00001742 */	cmpi.b #0xa,(A0)+

	.org 0x00001746
	/* 00001746 */	beq.w 0x1750

	.org 0x0000174a
sddrvsa_0000174a:
	/* 0000174a */	bset.b #0x4,(0x421).w

	.org 0x00001750
sddrvsa_00001750:
	/* 00001750 */	move.b (0x4e2).w,D0b

	.org 0x00001754
	/* 00001754 */	subq.b #0x1,D0b
	/* 00001756 */	andi.w #0x7,D0w

	.org 0x0000175a
	/* 0000175a */	lsl.b #0x5,D0b
	/* 0000175c */	move.b D0b,(0x2a31).l

	.org 0x00001762
	/* 00001762 */	rts

	.org 0x00001814
sddrvsa_00001814:
	/* 00001814 */	move.b (0x1832,A6),D0b

	.org 0x00001818
	/* 00001818 */	bne.b 0x1834
	/* 0000181a */	lea (0x187e,A6),A0

	.org 0x0000181e
	/* 0000181e */	moveq 0xf,D7
	/* 00001820 */	move.b (0x1831,A6),D4b

	.org 0x00001824
	/* 00001824 */	bmi.b 0x1836
	/* 00001826 */	clr.w D4w
sddrvsa_00001828:
	/* 00001828 */	move.b (A0)+,(0x17,A5,D4w*0x1)

	.org 0x0000182c
	/* 0000182c */	addi.w #0x20,D4w

	.org 0x00001830
	/* 00001830 */	dbf D7w,0x1828

	.org 0x00001834
sddrvsa_00001834:
	/* 00001834 */	rts
sddrvsa_00001836:
	/* 00001836 */	clr.w D4w
sddrvsa_00001838:
	/* 00001838 */	move.b (A0)+,D0b
	/* 0000183a */	andi.b #-0x20,D0b

	.org 0x0000183e
	/* 0000183e */	move.b D0b,(0x17,A5,D4w*0x1)

	.org 0x00001842
	/* 00001842 */	addi.w #0x20,D4w

	.org 0x00001846
	/* 00001846 */	dbf D7w,0x1838

	.org 0x0000184a
	/* 0000184a */	or.w D0w,D0w
	/* 0000184c */	rts

	.org 0x000019cc
sddrvsa_000019cc:
	/* 000019cc */	addq.l #0x2,A0
	/* 000019ce */	movem.l {  D0}, -(SP)

	.org 0x000019d2
	/* 000019d2 */	move.w (0x183a,A6),D0w

	.org 0x000019d6
	/* 000019d6 */	lea (0x800).w,A1

	.org 0x000019da
	/* 000019da */	andi.w #0x7f0,D0w

	.org 0x000019de
	/* 000019de */	adda.w D0w,A1
	/* 000019e0 */	move.w (-0x2,A0),(A1)+

	.org 0x000019e4
	/* 000019e4 */	move.l (0x0,A0),(A1)+

	.org 0x000019e8
	/* 000019e8 */	move.l (0x4,A0),(A1)+

	.org 0x000019ec
	/* 000019ec */	move.l (0x8,A0),(A1)+

	.org 0x000019f0
	/* 000019f0 */	addi.w #0x10,D0w

	.org 0x000019f4
	/* 000019f4 */	move.w D0w,(0x183a,A6)

	.org 0x000019f8
	/* 000019f8 */	move.w D0w,(0x41a).w

	.org 0x000019fc
	/* 000019fc */	move.w (0x1838,A6),(A1)

	.org 0x00001a00
	/* 00001a00 */	move.w #0x0,(0x1838,A6)

	.org 0x00001a06
	/* 00001a06 */	andi.w #0x7f0,D0w

	.org 0x00001a0a
	/* 00001a0a */	lea (0x800).w,A1

	.org 0x00001a0e
	/* 00001a0e */	adda.w D0w,A1
	/* 00001a10 */	moveq -0x1,D0
	/* 00001a12 */	move.l D0,(A1)+
	/* 00001a14 */	move.l D0,(A1)+
	/* 00001a16 */	move.l D0,(A1)+
	/* 00001a18 */	move.l D0,(A1)+
	/* 00001a1a */	bsr.w 0x1a8c
	/* 00001a1c */	ori.w #0x4cdf,(0x1,A0,D0w*0x1)
	/* 00001a1e */	movem.l (SP)+, { D0}

	.org 0x00001a22
	/* 00001a22 */	move.w D0w,D7w
	/* 00001a24 */	andi.w #0xff,D7w

	.org 0x00001a28
	/* 00001a28 */	move.b D7b,D7b
	/* 00001a2a */	bpl.w 0x1aba

	.org 0x00001a2e
	/* 00001a2e */	cmpi.w #0x91,D7w

	.org 0x00001a32
	/* 00001a32 */	bcc.w 0x1ad6

	.org 0x00001a36
	/* 00001a36 */	andi.w #0xf,D7w

	.org 0x00001a3a
	/* 00001a3a */	add.w D7w,D7w
	/* 00001a3c */	add.w D7w,D7w
	/* 00001a3e */	jsr (0x1a46,PC,D7w*0x1)

	.org 0x00001a42
	/* 00001a42 */	bra.w 0x1ad6

	.org 0x00001a5a
	/* 00001a5a */	jmp 0x1d22

	.org 0x00001a8c
sddrvsa_00001a8c:
	/* 00001a8c */	lea (-0x2,A0),A2

	.org 0x00001a90
	/* 00001a90 */	lea (-0x831,PC),A1

	.org 0x00001a94
	/* 00001a94 */	move.b #0x47,(A1)+

	.org 0x00001a98
	/* 00001a98 */	move.b (A2)+,D0b
	/* 00001a9a */	move.b (A2)+,D1b
	/* 00001a9c */	moveq 0xe,D7
sddrvsa_00001a9e:
	/* 00001a9e */	move.b D0b,D1b
	/* 00001aa0 */	lsr.b #0x4,D0b
	/* 00001aa2 */	andi.b #0xf,D1b

	.org 0x00001aa6
	/* 00001aa6 */	move.b D0b,(A1)+
	/* 00001aa8 */	move.b D1b,(A1)+
	/* 00001aaa */	move.b (A2)+,D0b
	/* 00001aac */	dbf D7w,0x1a9e

	.org 0x00001ab0
	/* 00001ab0 */	move.b #-0x9,(A1)

	.org 0x00001ab4
	/* 00001ab4 */	moveq 0x24,D7
	/* 00001ab6 */	bra.w 0x1238

	.org 0x00001aba
sddrvsa_00001aba:
	/* 00001aba */	cmpi.w #0x20,D7w

	.org 0x00001abe
	/* 00001abe */	bcc.w 0x1ad6

	.org 0x00001ac2
	/* 00001ac2 */	add.w D7w,D7w
	/* 00001ac4 */	add.w D7w,D7w
	/* 00001ac6 */	movea.l A6,A4
	/* 00001ac8 */	movem.l {  A6 A5}, -(SP)

	.org 0x00001acc
	/* 00001acc */	jsr (0x1ada,PC,D7w*0x1)

	.org 0x00001ad0
	/* 00001ad0 */	movem.l (SP)+, {  A5 A6}

	.org 0x00001ad4
	/* 00001ad4 */	rts
sddrvsa_00001ad6:
	/* 00001ad6 */	or.w D0w,D0w
	/* 00001ad8 */	rts

	.org 0x00001d22
sddrvsa_00001d22:
	/* 00001d22 */	lea (0x1890,A6),A3

	.org 0x00001d26
	/* 00001d26 */	lea (0x1000,A6),A2

	.org 0x00001d2a
	/* 00001d2a */	move.b (0x0,A0),D7b

	.org 0x00001d2e
	/* 00001d2e */	bpl.w 0x1e60

	.org 0x00001d32
	/* 00001d32 */	andi.w #0x7,D7w

	.org 0x00001d36
	/* 00001d36 */	add.w D7w,D7w
	/* 00001d38 */	move.b (0x0,A3,D7w*0x1),D4b

	.org 0x00001d3c
	/* 00001d3c */	bset.b #0x7,(0x0,A3,D7w*0x1)

	.org 0x00001d42
	/* 00001d42 */	andi.w #0x1f,D4w

	.org 0x00001d46
	/* 00001d46 */	lsl.w #0x6,D4w
	/* 00001d48 */	move.b (0x1,A3,D7w*0x1),D5b

	.org 0x00001d4c
	/* 00001d4c */	bset.b #0x7,(0x1,A3,D7w*0x1)

	.org 0x00001d52
	/* 00001d52 */	andi.w #0x1f,D5w

	.org 0x00001d56
	/* 00001d56 */	lsl.w #0x6,D5w
	/* 00001d58 */	move.b (0x0,A0),D0b

	.org 0x00001d5c
	/* 00001d5c */	move.b D0b,D7b
	/* 00001d5e */	andi.w #0x7,D0w

	.org 0x00001d62
	/* 00001d62 */	ori.b #-0x80,D0b

	.org 0x00001d66
	/* 00001d66 */	move.b D0b,(0x34,A2,D4w*0x1)

	.org 0x00001d6a
	/* 00001d6a */	move.b D0b,(0x34,A2,D5w*0x1)

	.org 0x00001d6e
	/* 00001d6e */	lsr.w #0x1,D4w
	/* 00001d70 */	lsr.w #0x1,D5w
	/* 00001d72 */	move.b #0x10,(0x0,A5,D4w*0x1)

	.org 0x00001d78
	/* 00001d78 */	move.b #0x10,(0x0,A5,D5w*0x1)

	.org 0x00001d7e
	/* 00001d7e */	andi.w #0x10,D7w

	.org 0x00001d82
	/* 00001d82 */	ori.w #0x20,D7w

	.org 0x00001d86
	/* 00001d86 */	swap D7
	/* 00001d88 */	clr.w D7w
	/* 00001d8a */	moveq 0x0,D0
	/* 00001d8c */	move.w D0w,(0x4,A5,D4w*0x1)

	.org 0x00001d90
	/* 00001d90 */	move.w D0w,(0x4,A5,D5w*0x1)

	.org 0x00001d94
	/* 00001d94 */	move.w (0x2,A0),D0w

	.org 0x00001d98
	/* 00001d98 */	lsl.l #0x4,D0
	/* 00001d9a */	or.l D7,D0
	/* 00001d9c */	move.l D0,(0x0,A5,D4w*0x1)

	.org 0x00001da0
	/* 00001da0 */	moveq 0x0,D1
	/* 00001da2 */	move.b D1b,(0xc,A5,D4w*0x1)

	.org 0x00001da6
	/* 00001da6 */	move.b (0xa,A0),(0xd,A5,D4w*0x1)

	.org 0x00001dac
	/* 00001dac */	move.w D1w,(0xe,A5,D4w*0x1)

	.org 0x00001db0
	/* 00001db0 */	move.b D1b,(0xc,A5,D5w*0x1)

	.org 0x00001db4
	/* 00001db4 */	move.b (0xa,A0),(0xd,A5,D5w*0x1)

	.org 0x00001dba
	/* 00001dba */	move.w D1w,(0xe,A5,D5w*0x1)

	.org 0x00001dbe
	/* 00001dbe */	move.w D1w,(0x12,A5,D4w*0x1)

	.org 0x00001dc2
	/* 00001dc2 */	move.w D1w,(0x12,A5,D5w*0x1)

	.org 0x00001dc6
	/* 00001dc6 */	move.w (0x4,A0),D1w

	.org 0x00001dca
	/* 00001dca */	subq.w #0x1,D1w
	/* 00001dcc */	move.w D1w,(0x6,A5,D4w*0x1)

	.org 0x00001dd0
	/* 00001dd0 */	move.w D1w,(0x6,A5,D5w*0x1)

	.org 0x00001dd4
	/* 00001dd4 */	addq.l #0x1,D1
	/* 00001dd6 */	movem.l {  D2 D1}, -(SP)

	.org 0x00001dda
	/* 00001dda */	moveq 0x0,D2
	/* 00001ddc */	move.b (0xb,A0),D2b

	.org 0x00001de0
	/* 00001de0 */	add.w D2w,D1w
	/* 00001de2 */	add.l D1,D0
	/* 00001de4 */	btst.l #0x14,D7

	.org 0x00001de8
	/* 00001de8 */	bne.b 0x1dec
	/* 00001dea */	add.l D1,D0
sddrvsa_00001dec:
	/* 00001dec */	move.l D0,(0x0,A5,D5w*0x1)

	.org 0x00001df0
	/* 00001df0 */	movem.l (SP)+, {  D1 D2}

	.org 0x00001df4
	/* 00001df4 */	move.b (0x1,A0),D0b

	.org 0x00001df8
	/* 00001df8 */	andi.b #-0x20,D0b

	.org 0x00001dfc
	/* 00001dfc */	ori.b #0xf,D0b

	.org 0x00001e00
	/* 00001e00 */	btst.b #0x7,(0x1831,A6)

	.org 0x00001e06
	/* 00001e06 */	beq.b 0x1e0c
	/* 00001e08 */	andi.b #-0x10,D0b

	.org 0x00001e0c
sddrvsa_00001e0c:
	/* 00001e0c */	move.b D0b,(0x16,A5,D4w*0x1)

	.org 0x00001e10
	/* 00001e10 */	add.w D4w,D4w
	/* 00001e12 */	move.b D0b,(0x4,A2,D4w*0x1)

	.org 0x00001e16
	/* 00001e16 */	lsr.w #0x1,D4w
	/* 00001e18 */	ori.b #0x10,D0b

	.org 0x00001e1c
	/* 00001e1c */	move.b D0b,(0x16,A5,D5w*0x1)

	.org 0x00001e20
	/* 00001e20 */	add.w D5w,D5w
	/* 00001e22 */	move.b D0b,(0x4,A2,D5w*0x1)

	.org 0x00001e26
	/* 00001e26 */	lsr.w #0x1,D5w
	/* 00001e28 */	move.l #0x1f001f,D0

	.org 0x00001e2e
	/* 00001e2e */	move.l D0,(0x8,A5,D4w*0x1)

	.org 0x00001e32
	/* 00001e32 */	move.l D0,(0x8,A5,D5w*0x1)

	.org 0x00001e36
	/* 00001e36 */	move.b (0x8,A0),D0b

	.org 0x00001e3a
	/* 00001e3a */	move.b D0b,(0x15,A5,D4w*0x1)

	.org 0x00001e3e
	/* 00001e3e */	move.b (0x9,A0),D0b

	.org 0x00001e42
	/* 00001e42 */	move.b D0b,(0x15,A5,D5w*0x1)

	.org 0x00001e46
	/* 00001e46 */	move.w (0x6,A0),D0w

	.org 0x00001e4a
	/* 00001e4a */	move.w D0w,(0x10,A5,D4w*0x1)

	.org 0x00001e4e
	/* 00001e4e */	move.w D0w,(0x10,A5,D5w*0x1)

	.org 0x00001e52
	/* 00001e52 */	move.b #0x8,(0x0,A5,D4w*0x1)

	.org 0x00001e58
	/* 00001e58 */	move.b #0x18,(0x0,A5,D5w*0x1)

	.org 0x00001e5e
	/* 00001e5e */	rts
sddrvsa_00001e60:
	/* 00001e60 */	andi.w #0x7,D7w

	.org 0x00001e64
	/* 00001e64 */	add.w D7w,D7w
	/* 00001e66 */	move.b (0x0,A3,D7w*0x1),D4b

	.org 0x00001e6a
	/* 00001e6a */	bset.b #0x7,(0x0,A3,D7w*0x1)

	.org 0x00001e70
	/* 00001e70 */	andi.w #0x1f,D4w

	.org 0x00001e74
	/* 00001e74 */	lsl.w #0x6,D4w
	/* 00001e76 */	move.b (0x1,A3,D7w*0x1),D5b

	.org 0x00001e7a
	/* 00001e7a */	bclr.b #0x7,(0x1,A3,D7w*0x1)

	.org 0x00001e80
	/* 00001e80 */	andi.w #0x1f,D5w

	.org 0x00001e84
	/* 00001e84 */	lsl.w #0x6,D5w
	/* 00001e86 */	move.b (0x0,A0),D0b

	.org 0x00001e8a
	/* 00001e8a */	move.b D0b,D7b
	/* 00001e8c */	andi.w #0x7,D0w

	.org 0x00001e90
	/* 00001e90 */	ori.b #-0x80,D0b

	.org 0x00001e94
	/* 00001e94 */	move.b D0b,(0x34,A2,D4w*0x1)

	.org 0x00001e98
	/* 00001e98 */	move.b (0x34,A2,D5w*0x1),D0b

	.org 0x00001e9c
	/* 00001e9c */	move.b #0x0,(0x34,A2,D5w*0x1)

	.org 0x00001ea2
	/* 00001ea2 */	lsr.w #0x1,D4w
	/* 00001ea4 */	lsr.w #0x1,D5w
	/* 00001ea6 */	move.b #0x10,(0x0,A5,D4w*0x1)

	.org 0x00001eac
	/* 00001eac */	move.b #0x10,(0x0,A5,D5w*0x1)

	.org 0x00001eb2
	/* 00001eb2 */	andi.w #0x10,D7w

	.org 0x00001eb6
	/* 00001eb6 */	ori.w #0x20,D7w

	.org 0x00001eba
	/* 00001eba */	swap D7
	/* 00001ebc */	clr.w D7w
	/* 00001ebe */	moveq 0x0,D0
	/* 00001ec0 */	move.w D0w,(0x4,A5,D4w*0x1)

	.org 0x00001ec4
	/* 00001ec4 */	move.w (0x2,A0),D0w

	.org 0x00001ec8
	/* 00001ec8 */	lsl.l #0x4,D0
	/* 00001eca */	or.l D7,D0
	/* 00001ecc */	move.l D0,(0x0,A5,D4w*0x1)

	.org 0x00001ed0
	/* 00001ed0 */	moveq 0x0,D1
	/* 00001ed2 */	move.b D1b,(0xc,A5,D4w*0x1)

	.org 0x00001ed6
	/* 00001ed6 */	move.b (0xa,A0),(0xd,A5,D4w*0x1)

	.org 0x00001edc
	/* 00001edc */	move.w D1w,(0xe,A5,D4w*0x1)

	.org 0x00001ee0
	/* 00001ee0 */	move.w D1w,(0x12,A5,D4w*0x1)

	.org 0x00001ee4
	/* 00001ee4 */	move.w (0x4,A0),D1w

	.org 0x00001ee8
	/* 00001ee8 */	subq.w #0x1,D1w
	/* 00001eea */	move.w D1w,(0x6,A5,D4w*0x1)

	.org 0x00001eee
	/* 00001eee */	move.b (0x1,A0),D0b

	.org 0x00001ef2
	/* 00001ef2 */	btst.b #0x7,(0x1831,A6)

	.org 0x00001ef8
	/* 00001ef8 */	beq.b 0x1efe
	/* 00001efa */	andi.b #-0x10,D0b

	.org 0x00001efe
sddrvsa_00001efe:
	/* 00001efe */	move.b D0b,(0x16,A5,D4w*0x1)

	.org 0x00001f02
	/* 00001f02 */	move.l #0x1f001f,(0x8,A5,D4w*0x1)

	.org 0x00001f0a
	/* 00001f0a */	move.b (0x8,A0),(0x15,A5,D4w*0x1)

	.org 0x00001f10
	/* 00001f10 */	move.w (0x6,A0),(0x10,A5,D4w*0x1)

	.org 0x00001f16
	/* 00001f16 */	move.b #0x18,(0x0,A5,D4w*0x1)

	.org 0x00001f1c
	/* 00001f1c */	add.w D4w,D4w
	/* 00001f1e */	move.b D0b,(0x4,A2,D4w*0x1)

	.org 0x00001f22
	/* 00001f22 */	rts

	.org 0x0000256e
sddrvsa_0000256e:
	/* 0000256e */	moveq 0x0,D0
	/* 00002570 */	moveq 0x0,D4
	/* 00002572 */	moveq 0x7,D7
	/* 00002574 */	movea.l #0x9900,A1

	.org 0x0000257a
	/* 0000257a */	move.l A2,-(SP)
	/* 0000257c */	movea.w #0x780,A2

	.org 0x00002580
sddrvsa_00002580:
	/* 00002580 */	tst.b (0x4c,A1)

	.org 0x00002584
	/* 00002584 */	bne.b 0x25d2
	/* 00002586 */	move.w (0x40,A1),D1w

	.org 0x0000258a
	/* 0000258a */	beq.b 0x25d2
	/* 0000258c */	tst.b (A2)
	/* 0000258e */	beq.b 0x2594
	/* 00002590 */	bset.b #0x2,(A2)

	.org 0x00002594
sddrvsa_00002594:
	/* 00002594 */	subq.w #0x1,(0x46,A1)

	.org 0x00002598
	/* 00002598 */	bne.b 0x25d2
	/* 0000259a */	cmpi.w #-0x8000,D1w

	.org 0x0000259e
	/* 0000259e */	beq.b 0x25d2
	/* 000025a0 */	tst.b (0x4c,A1)

	.org 0x000025a4
	/* 000025a4 */	bne.b 0x25d2
	/* 000025a6 */	add.w (0x48,A1),D1w

	.org 0x000025aa
	/* 000025aa */	move.w D1w,(0x48,A1)

	.org 0x000025ae
	/* 000025ae */	cmp.w (0x42,A1),D1w

	.org 0x000025b2
	/* 000025b2 */	bne.b 0x25c8
	/* 000025b4 */	clr.w (0x40,A1)

	.org 0x000025b8
	/* 000025b8 */	bclr.b #0x2,(A2)

	.org 0x000025bc
	/* 000025bc */	tst.w D1w
	/* 000025be */	bne.b 0x25c8
	/* 000025c0 */	move.w #-0x8000,(0x4a,A1)

	.org 0x000025c6
	/* 000025c6 */	bra.b 0x25d2
sddrvsa_000025c8:
	/* 000025c8 */	bsr.w 0x25e4

	.org 0x000025cc
	/* 000025cc */	move.w (0x44,A1),(0x46,A1)

	.org 0x000025d2
sddrvsa_000025d2:
	/* 000025d2 */	addi.w #0x200,D0w

	.org 0x000025d6
	/* 000025d6 */	adda.w #0x60,A1

	.org 0x000025da
	/* 000025da */	addq.w #0x2,A2
	/* 000025dc */	dbf D7w,0x2580

	.org 0x000025e0
	/* 000025e0 */	movea.l (SP)+,A2
	/* 000025e2 */	rts
sddrvsa_000025e4:
	/* 000025e4 */	movem.l {  A1 A0 D7 D6 D5 D4 D3 D2 D1 D0}, -(SP)

	.org 0x000025e8
	/* 000025e8 */	move.l D0,D1
	/* 000025ea */	moveq 0x0,D2
	/* 000025ec */	moveq 0xf,D3
sddrvsa_000025ee:
	/* 000025ee */	move.w (0x1a,A6,D0w*0x1),D6w

	.org 0x000025f2
	/* 000025f2 */	move.w (0x48,A1),D5w

	.org 0x000025f6
	/* 000025f6 */	eori.w #0x80,D5w

	.org 0x000025fa
	/* 000025fa */	ext.w D5w
	/* 000025fc */	add.w D5w,D6w
	/* 000025fe */	bmi.b 0x2608
	/* 00002600 */	cmpi.w #0x100,D6w

	.org 0x00002604
	/* 00002604 */	bcc.b 0x2608
	/* 00002606 */	bra.b 0x260c
sddrvsa_00002608:
	/* 00002608 */	tst.w D6w
	/* 0000260a */	spl D6b
sddrvsa_0000260c:
	/* 0000260c */	not.b D6b
	/* 0000260e */	moveq 0x1f,D7
	/* 00002610 */	moveq 0x0,D4
	/* 00002612 */	lea (0x1000,A6),A0

	.org 0x00002616
sddrvsa_00002616:
	/* 00002616 */	cmp.w (0x6,A0,D4w*0x1),D1w

	.org 0x0000261a
	/* 0000261a */	bne.b 0x263a
	/* 0000261c */	cmp.b (0x1,A0,D4w*0x1),D2b

	.org 0x00002620
	/* 00002620 */	bne.b 0x263a
	/* 00002622 */	btst.b #0x7,(0x34,A0,D4w*0x1)

	.org 0x00002628
	/* 00002628 */	bne.b 0x263a
	/* 0000262a */	btst.b #0x0,(0x5,A0,D4w*0x1)

	.org 0x00002630
	/* 00002630 */	beq.b 0x263a
	/* 00002632 */	lsr.w #0x1,D4w
	/* 00002634 */	move.b D6b,(0xd,A5,D4w*0x1)

	.org 0x00002638
	/* 00002638 */	add.w D4w,D4w
sddrvsa_0000263a:
	/* 0000263a */	addi.w #0x40,D4w

	.org 0x0000263e
	/* 0000263e */	dbf D7w,0x2616

	.org 0x00002642
	/* 00002642 */	addi.w #0x20,D0w

	.org 0x00002646
	/* 00002646 */	addq.w #0x1,D2w
	/* 00002648 */	dbf D3w,0x25ee

	.org 0x0000264c
	/* 0000264c */	movem.l (SP)+, { D0 D1 D2 D3 D4 D5 D6 D7 A0 A1}

	.org 0x00002650
	/* 00002650 */	rts

	.org 0x00002c86
sddrvsa_00002c86:
	/* 00002c86 */	addq.b #0x1,(0x1842,A6)

	.org 0x00002c8a
	/* 00002c8a */	movea.l #0x8a00,A1

	.org 0x00002c90
	/* 00002c90 */	add.w D0w,D0w
	/* 00002c92 */	add.w D0w,D0w
	/* 00002c94 */	adda.w D0w,A1
	/* 00002c96 */	bsr.w 0x2cec

	.org 0x00002c9a
	/* 00002c9a */	move.b (A1)+,D0b
	/* 00002c9c */	move.b (A1)+,D1b
	/* 00002c9e */	move.b D1b,D2b
	/* 00002ca0 */	andi.w #0xe0,D2w

	.org 0x00002ca4
	/* 00002ca4 */	add.w D2w,D2w
	/* 00002ca6 */	add.w D2w,D2w
	/* 00002ca8 */	add.w D2w,D2w
	/* 00002caa */	add.w D2w,D2w
	/* 00002cac */	move.w D2w,(0x1800,A6)

	.org 0x00002cb0
	/* 00002cb0 */	andi.w #0x1f,D1w

	.org 0x00002cb4
	/* 00002cb4 */	cmpi.w #0x10,D1w

	.org 0x00002cb8
	/* 00002cb8 */	bcc.b 0x2cda
	/* 00002cba */	move.w D1w,D2w
	/* 00002cbc */	lsl.w #0x5,D2w
	/* 00002cbe */	add.w (0x1800,A6),D2w

	.org 0x00002cc2
	/* 00002cc2 */	move.w D2w,(0x180a,A6)

	.org 0x00002cc6
	/* 00002cc6 */	move.w D1w,(0x1802,A6)

	.org 0x00002cca
	/* 00002cca */	move.b (A1)+,D2b
	/* 00002ccc */	move.b (A1),D3b
	/* 00002cce */	andi.w #0x7,D0w

	.org 0x00002cd2
	/* 00002cd2 */	add.w D0w,D0w
	/* 00002cd4 */	movea.w (0x2cdc,PC,D0w*0x1),A1

	.org 0x00002cd8
	/* 00002cd8 */	jsr (A1)
sddrvsa_00002cda:
	/* 00002cda */	rts

	.org 0x00002cec
sddrvsa_00002cec:
	/* 00002cec */	lea (0x2000,A6),A2

	.org 0x00002cf0
	/* 00002cf0 */	move.w (0x1868,A6),D4w

	.org 0x00002cf4
	/* 00002cf4 */	andi.w #0x3ff,D4w

	.org 0x00002cf8
	/* 00002cf8 */	move.b (A1),D0b
	/* 00002cfa */	lsl.b #0x4,D0b
	/* 00002cfc */	ori.b #-0x80,D0b

	.org 0x00002d00
	/* 00002d00 */	move.b (0x1,A1),D1b

	.org 0x00002d04
	/* 00002d04 */	andi.b #0xf,D1b

	.org 0x00002d08
	/* 00002d08 */	or.b D1b,D0b
	/* 00002d0a */	move.b D0b,(0x0,A2,D4w*0x1)

	.org 0x00002d0e
	/* 00002d0e */	addq.w #0x1,D4w
	/* 00002d10 */	andi.w #0x3ff,D4w

	.org 0x00002d14
	/* 00002d14 */	cmpi.b #-0x40,D0b

	.org 0x00002d18
	/* 00002d18 */	bcs.w 0x2d2e

	.org 0x00002d1c
	/* 00002d1c */	cmpi.b #-0x20,D0b

	.org 0x00002d20
	/* 00002d20 */	bcc.w 0x2d2e

	.org 0x00002d24
	/* 00002d24 */	move.b (0x2,A1),(0x0,A2,D4w*0x1)

	.org 0x00002d2a
	/* 00002d2a */	bra.w 0x2d40

	.org 0x00002d2e
sddrvsa_00002d2e:
	/* 00002d2e */	move.b (0x2,A1),(0x0,A2,D4w*0x1)

	.org 0x00002d34
	/* 00002d34 */	addq.w #0x1,D4w
	/* 00002d36 */	andi.w #0x3ff,D4w

	.org 0x00002d3a
	/* 00002d3a */	move.b (0x3,A1),(0x0,A2,D4w*0x1)

	.org 0x00002d40
sddrvsa_00002d40:
	/* 00002d40 */	addq.w #0x1,D4w
	/* 00002d42 */	andi.w #0x3ff,D4w

	.org 0x00002d46
	/* 00002d46 */	move.w D4w,(0x1868,A6)

	.org 0x00002d4a
	/* 00002d4a */	rts

	.org 0x00003858
sddrvsa_00003858:
	/* 00003858 */	moveq 0x0,D6
	/* 0000385a */	moveq 0x0,D2
	/* 0000385c */	move.b (0x1a,A2),D6b

	.org 0x00003860
	/* 00003860 */	ext.w D6w
	/* 00003862 */	add.w D6w,D5w
	/* 00003864 */	move.w D5w,D6w
	/* 00003866 */	lsr.w #0x8,D6w
	/* 00003868 */	move.b (0x2,A4),D2b

	.org 0x0000386c
	/* 0000386c */	add.w D2w,D6w
	/* 0000386e */	addi.w #0x60,D6w

	.org 0x00003872
	/* 00003872 */	move.b (0x19,A2),D2b

	.org 0x00003876
	/* 00003876 */	andi.w #0x7f,D2w

	.org 0x0000387a
	/* 0000387a */	sub.w D2w,D6w
	/* 0000387c */	andi.w #0xff,D6w

	.org 0x00003880
	/* 00003880 */	lea (0x5d4,PC),A2

	.org 0x00003884
	/* 00003884 */	move.b (0x0,A2,D6w*0x1),D6b

	.org 0x00003888
	/* 00003888 */	lsl.w #0x7,D6w
	/* 0000388a */	move.w D6w,D2w
	/* 0000388c */	andi.w #0x7800,D6w

	.org 0x00003890
	/* 00003890 */	add.w D2w,D2w
	/* 00003892 */	move.b D5b,D2b
	/* 00003894 */	andi.w #0xffe,D2w

	.org 0x00003898
	/* 00003898 */	lsr.w #0x1,D2w
	/* 0000389a */	lea (0x67a,PC),A2

	.org 0x0000389e
	/* 0000389e */	moveq 0x0,D5
	/* 000038a0 */	move.b (0x0,A2,D2w*0x1),D5b

	.org 0x000038a4
	/* 000038a4 */	cmpi.w #0x1ef,D2w

	.org 0x000038a8
	/* 000038a8 */	bcs.b 0x38c2
	/* 000038aa */	cmpi.w #0x383,D2w

	.org 0x000038ae
	/* 000038ae */	bcs.b 0x38be
	/* 000038b0 */	cmpi.w #0x4d9,D2w

	.org 0x000038b4
	/* 000038b4 */	bcs.b 0x38ba
	/* 000038b6 */	addi.w #0x100,D5w

	.org 0x000038ba
sddrvsa_000038ba:
	/* 000038ba */	addi.w #0x100,D5w

	.org 0x000038be
sddrvsa_000038be:
	/* 000038be */	addi.w #0x100,D5w

	.org 0x000038c2
sddrvsa_000038c2:
	/* 000038c2 */	or.w D5w,D6w
	/* 000038c4 */	cmp.w (0x10,A5),D6w

	.org 0x000038c8
	/* 000038c8 */	beq.b 0x38ce
	/* 000038ca */	move.w D6w,(0x10,A5)

	.org 0x000038ce
sddrvsa_000038ce:
	/* 000038ce */	rts

	.org 0x00003cb0
sddrvsa_00003cb0:
	/* 00003cb0 */	move.b #0x2,(0x400,A5)

	.org 0x00003cb6
	/* 00003cb6 */	move.b (0x405,A5),D0b

	.org 0x00003cba
	/* 00003cba */	move.b (0x405,A5),D0b

	.org 0x00003cbe
	/* 00003cbe */	move.b (0x405,A5),D0b

	.org 0x00003cc2
	/* 00003cc2 */	move.b (0x405,A5),D0b

	.org 0x00003cc6
	/* 00003cc6 */	jsr 0x3dae

	.org 0x00003cca
	/* 00003cca */	jsr 0x3db8

	.org 0x00003cce
	/* 00003cce */	jsr 0x3dc0

	.org 0x00003cd2
	/* 00003cd2 */	jsr 0x3dc8

	.org 0x00003cd6
	/* 00003cd6 */	jsr 0x3d3c

	.org 0x00003cda
	/* 00003cda */	jsr 0x3d20

	.org 0x00003cde
	/* 00003cde */	jsr 0x3d2a

	.org 0x00003ce2
	/* 00003ce2 */	move.b #0xf,(0x401,A5)

	.org 0x00003ce8
	/* 00003ce8 */	lea (0x22,PC),A0

	.org 0x00003cec
	/* 00003cec */	move.w (A0)+,D0w
	/* 00003cee */	adda.w D0w,A5
	/* 00003cf0 */	move.w (A0)+,D7w
sddrvsa_00003cf2:
	/* 00003cf2 */	move.b (A0)+,(A5)+
	/* 00003cf4 */	dbf D7w,0x3cf2

	.org 0x00003cf8
	/* 00003cf8 */	lea (0x100000).l,A5

	.org 0x00003cfe
	/* 00003cfe */	move.w #0x4e,(0x418,A5)

	.org 0x00003d04
	/* 00003d04 */	move.w #0x40,(0x422,A5)

	.org 0x00003d0a
	/* 00003d0a */	rts

	.org 0x00003d20
sddrvsa_00003d20:
	/* 00003d20 */	lea (0xd,A5),A0

	.org 0x00003d24
	/* 00003d24 */	move.b #-0x1,D0b

	.org 0x00003d28
	/* 00003d28 */	bra.b 0x3d2e
sddrvsa_00003d2a:
	/* 00003d2a */	movea.l A5,A0
	/* 00003d2c */	moveq 0x10,D0
sddrvsa_00003d2e:
	/* 00003d2e */	moveq 0x1f,D7
sddrvsa_00003d30:
	/* 00003d30 */	move.b D0b,(A0)
	/* 00003d32 */	lea (0x20,A0),A0

	.org 0x00003d36
	/* 00003d36 */	dbf D7w,0x3d30

	.org 0x00003d3a
	/* 00003d3a */	rts
sddrvsa_00003d3c:
	/* 00003d3c */	movea.l A5,A0
	/* 00003d3e */	moveq 0x0,D0
	/* 00003d40 */	move.w #0xff,D7w

	.org 0x00003d44
sddrvsa_00003d44:
	/* 00003d44 */	move.l D0,(A0)+
	/* 00003d46 */	dbf D7w,0x3d44

	.org 0x00003d4a
	/* 00003d4a */	rts

	.org 0x00003dae
sddrvsa_00003dae:
	/* 00003dae */	lea (0x800,A5),A1

	.org 0x00003db2
	/* 00003db2 */	move.w #0xff,D7w

	.org 0x00003db6
	/* 00003db6 */	bra.b 0x3dce
sddrvsa_00003db8:
	/* 00003db8 */	lea (0x780,A5),A1

	.org 0x00003dbc
	/* 00003dbc */	moveq 0x1f,D7
	/* 00003dbe */	bra.b 0x3dce
sddrvsa_00003dc0:
	/* 00003dc0 */	lea (0x700,A5),A1

	.org 0x00003dc4
	/* 00003dc4 */	moveq 0x1f,D7
	/* 00003dc6 */	bra.b 0x3dce
sddrvsa_00003dc8:
	/* 00003dc8 */	lea (0xc00,A5),A1

	.org 0x00003dcc
	/* 00003dcc */	moveq 0x7f,D7
sddrvsa_00003dce:
	/* 00003dce */	moveq 0x0,D0
sddrvsa_00003dd0:
	/* 00003dd0 */	move.l D0,(A1)+
	/* 00003dd2 */	dbf D7w,0x3dd0

	.org 0x00003dd6
	/* 00003dd6 */	rts

	.org 0x00003dfa
sddrvsa_00003dfa:
	/* 00003dfa */	move.l #0xbf0,D7

	.org 0x00003e00
	/* 00003e00 */	moveq 0x0,D0
	/* 00003e02 */	movea.l A6,A0
sddrvsa_00003e04:
	/* 00003e04 */	move.l D0,(A0)+
	/* 00003e06 */	dbf D7w,0x3e04

	.org 0x00003e0a
	/* 00003e0a */	moveq 0x0,D2
	/* 00003e0c */	lea (0x18c0,A6),A1

	.org 0x00003e10
	/* 00003e10 */	moveq 0x3,D7
sddrvsa_00003e12:
	/* 00003e12 */	moveq 0x7,D6
sddrvsa_00003e14:
	/* 00003e14 */	andi.w #0x3e,D2w

	.org 0x00003e18
	/* 00003e18 */	move.w D0w,(0x0,A1,D2w*0x1)

	.org 0x00003e1c
	/* 00003e1c */	addi.w #0x40,D0w

	.org 0x00003e20
	/* 00003e20 */	addq.w #0x8,D2w
	/* 00003e22 */	dbf D6w,0x3e14

	.org 0x00003e26
	/* 00003e26 */	subi.w #0x3e,D2w

	.org 0x00003e2a
	/* 00003e2a */	dbf D7w,0x3e12

	.org 0x00003e2e
	/* 00003e2e */	move.w #0x20,(0x182a,A6)

	.org 0x00003e34
	/* 00003e34 */	lea (0x1890,A6),A3

	.org 0x00003e38
	/* 00003e38 */	moveq 0x0,D0
	/* 00003e3a */	moveq 0xf,D7
sddrvsa_00003e3c:
	/* 00003e3c */	move.b D0b,(A3)+
	/* 00003e3e */	addq.b #0x1,D0b
	/* 00003e40 */	dbf D7w,0x3e3c

	.org 0x00003e44
	/* 00003e44 */	lea (0x2000,A6),A2

	.org 0x00003e48
	/* 00003e48 */	move.w #0xff,D7w

	.org 0x00003e4c
	/* 00003e4c */	moveq 0x0,D0
sddrvsa_00003e4e:
	/* 00003e4e */	move.l D0,(A2)+
	/* 00003e50 */	dbf D7w,0x3e4e

	.org 0x00003e54
	/* 00003e54 */	rts

/* dynamic_instructions=600000 dynamic_pcs=283 static_pcs=851 faults=[] */

```
