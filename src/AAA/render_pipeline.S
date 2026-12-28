/* SH-2 render pipeline. Both workers share the command, lighting and clipping helpers.
 * In the pools, adding 0x20000000 selects the uncached work RAM alias. */
	.text

	.equ	UNCACHED, 0x20000000
	.equ	SH_DVSR, 0xffffff00
	.equ	FIXED_ONE, 0x10000
	.equ	DEPTH_MASK, 0x600
	.equ	DEPTH_MIDDLE, 0x200
	.equ	DEPTH_MAX, 0x400
	.equ	WORKER_FRAME_SIZE, 152
	.equ	FRAME_MATRIX, 80
	.equ	FRAME_VECTOR, 128
	.equ	FRAME_RESULT, 140
	.equ	COMMAND_BUCKET_SELECT, 0x1000
	.equ	COMMAND_PRECLIP_DISABLE, 0x800
	.equ	SHADE_CAPACITY, 768

/* Compare linked command bounds. This list walk is a C candidate, not a
 * MAC kernel. Keep both null tests: the back edge re-enters at the second. */
	.global _aaa_merge_command_bounds
_aaa_merge_command_bounds:
.Lmerge_bounds_entry:
	mov.l	@(52, r4), r1
	tst	r1, r1
	bt	.Lmerge_bounds_done
.Lmerge_bounds_loop:
	tst	r1, r1
	bt	.Lmerge_bounds_select_depth
	mov	#32, r0
	mov.w	@(r0, r1), r2
	mov.w	@(r0, r4), r3
	cmp/gt	r2, r3
	bf	.Lmerge_bounds_max_x
	mov.w	r2, @(r0, r4)
.Lmerge_bounds_max_x:
	mov	#36, r0
	mov.w	@(r0, r1), r2
	mov.w	@(r0, r4), r3
	cmp/gt	r3, r2
	bf	.Lmerge_bounds_min_y
	mov.w	r2, @(r0, r4)
.Lmerge_bounds_min_y:
	mov	#34, r0
	mov.w	@(r0, r1), r2
	mov.w	@(r0, r4), r3
	cmp/gt	r2, r3
	bf	.Lmerge_bounds_max_y
	mov.w	r2, @(r0, r4)
.Lmerge_bounds_max_y:
	mov	#38, r0
	mov.w	@(r0, r1), r2
	mov.w	@(r0, r4), r3
	cmp/gt	r3, r2
	bf	.Lmerge_bounds_min_z
	mov.w	r2, @(r0, r4)
.Lmerge_bounds_min_z:
	mov.l	@(44, r1), r2
	mov.l	@(44, r4), r3
	cmp/gt	r2, r3
	bf	.Lmerge_bounds_max_z
	mov.l	r2, @(44, r4)
.Lmerge_bounds_max_z:
	mov.l	@(48, r1), r2
	mov.l	@(48, r4), r3
	cmp/gt	r3, r2
	bf	.Lmerge_bounds_next
	mov.l	r2, @(48, r4)
.Lmerge_bounds_next:
	bra	.Lmerge_bounds_loop
	mov.l	@(52, r1), r1
.Lmerge_bounds_select_depth:
	mov.w	@(30, r4), r0
	mov.l	.Ldepth_mask, r1
	and	r0, r1
	mov.l	.Ldepth_mask, r0
	and	r0, r1
	mov	#0, r0
	cmp/eq	r1, r0
	bf	.Lmerge_bounds_depth_max
	mov.l	@(44, r4), r0
	bra	.Lmerge_bounds_done
	mov.l	r0, @(40, r4)
.Lmerge_bounds_depth_max:
	mov.l	.Ldepth_max, r0
	cmp/eq	r1, r0
	bf	.Lmerge_bounds_depth_mid
	mov.l	@(48, r4), r0
	bra	.Lmerge_bounds_done
	mov.l	r0, @(40, r4)
.Lmerge_bounds_depth_mid:
	mov.l	.Ldepth_middle, r0
	cmp/eq	r1, r0
	bf	.Lmerge_bounds_done
	mov.l	@(44, r4), r0
	mov	r0, r1
	mov.l	@(48, r4), r0
	add	r1, r0
	shar	r0
	mov.l	r0, @(40, r4)
.Lmerge_bounds_done:
	rts
	nop

/* Prepare command list */
	.global _aaa_prepare_command_list
_aaa_prepare_command_list:
.Lprepare_cmd_entry:
	mov.l	r11, @-r15
	mov.l	r12, @-r15
	mov.l	.Lmaster_buckets_b_last, r8
	mov.l	.Lslave_buckets_a_last, r9
	mov.l	.Lmerged_buckets_last, r10
	mov	#0, r11
	mov	#1, r12
	shll8	r12
.Lprepare_cmd_bucket_loop:
	mov.l	@r8, r4
	mov.l	@r9, r5
	mov	r10, r6
.Lprepare_cmd_merge_loop:
	tst	r4, r4
	bf.s	.Lprepare_cmd_pick_node
	tst	r5, r5
	bt	.Lprepare_cmd_link_bucket
.Lprepare_cmd_pick_node:
	tst	r4, r4
	bt	.Lprepare_cmd_take_slave
	tst	r5, r5
	bt	.Lprepare_cmd_take_master
	mov.l	@(40, r4), r2
	mov.l	@(40, r5), r3
	cmp/gt	r3, r2
	bt.s	.Lprepare_cmd_take_master
	cmp/eq	r2, r3
	bf	.Lprepare_cmd_take_slave
	mov	#32, r0
	mov.w	@(r0, r4), r1
	mov.w	@(r0, r5), r2
	mov	#36, r0
	mov.w	@(r0, r4), r3
	mov.w	@(r0, r5), r7
	add	r3, r1
	add	r7, r2
	cmp/gt	r1, r2
	bt.s	.Lprepare_cmd_take_master
	cmp/eq	r1, r2
	bf	.Lprepare_cmd_take_slave
	mov	#34, r0
	mov.w	@(r0, r4), r1
	mov.w	@(r0, r5), r2
	mov	#38, r0
	mov.w	@(r0, r4), r3
	mov.w	@(r0, r5), r7
	add	r3, r1
	add	r7, r2
	cmp/gt	r1, r2
	bf	.Lprepare_cmd_take_slave
.Lprepare_cmd_take_master:
	mov.l	r4, @r6
	bra	.Lprepare_cmd_advance_tail
	mov.l	@(56, r4), r4
.Lprepare_cmd_take_slave:
	mov.l	r5, @r6
	mov.l	@(56, r5), r5
.Lprepare_cmd_advance_tail:
	mov	#56, r0
	mov.l	@r6, r6
	bra	.Lprepare_cmd_merge_loop
	add	r0, r6
.Lprepare_cmd_link_bucket:
	mov.l	@r10, r1
	tst	r1, r1
	bt	.Lprepare_cmd_next_bucket
	tst	r11, r11
	bt	.Lprepare_cmd_update_prev_tail
	mov.l	r1, @r11
.Lprepare_cmd_update_prev_tail:
	mov	r6, r11
.Lprepare_cmd_next_bucket:
	add	#-4, r8
	add	#-4, r9
	add	#-4, r10
	dt	r12
	bf	.Lprepare_cmd_bucket_loop
	mov.l	@r15+, r12
	rts
	mov.l	@r15+, r11

/* Walk and order linked commands */
	.global _aaa_order_commands
_aaa_order_commands:
.Lorder_cmd_entry:
	mov.l	r11, @-r15
	mov.l	r12, @-r15
	mov.l	r13, @-r15
	mov.l	r14, @-r15
	sts.l	pr, @-r15
	mov.l	.Lmaster_buckets_a_base, r8
	mov.l	.Lslave_buckets_b_base, r9
	mov.l	.Lmerged_buckets_base, r10
	mov	#1, r12
	shll8	r12
.Lorder_cmd_bucket_loop:
	mov.l	@r8, r13
	mov.l	@r9, r14
.Lorder_cmd_list_loop:
	tst	r13, r13
	bf	.Lorder_cmd_pick_node
	tst	r14, r14
	bf	.Lorder_cmd_pick_node
	bra	.Lorder_cmd_next_bucket
	nop
.Lorder_cmd_pick_node:
	tst	r13, r13
	bt	.Lorder_cmd_take_slave
	tst	r14, r14
	bt	.Lorder_cmd_take_master
	mov.l	@(44, r13), r2
	mov.l	@(44, r14), r3
	cmp/gt	r2, r3
	bt.s	.Lorder_cmd_take_master
	cmp/eq	r2, r3
	bf	.Lorder_cmd_take_slave
	mov	#32, r0
	mov.w	@(r0, r13), r1
	mov.w	@(r0, r14), r2
	mov	#36, r0
	mov.w	@(r0, r13), r3
	mov.w	@(r0, r14), r7
	add	r3, r1
	add	r7, r2
	cmp/gt	r2, r1
	bt.s	.Lorder_cmd_take_master
	cmp/eq	r1, r2
	bf	.Lorder_cmd_take_slave
	mov	#34, r0
	mov.w	@(r0, r13), r1
	mov.w	@(r0, r14), r2
	mov	#38, r0
	mov.w	@(r0, r13), r3
	mov.w	@(r0, r14), r7
	add	r3, r1
	add	r7, r2
	cmp/gt	r2, r1
	bf	.Lorder_cmd_take_slave
.Lorder_cmd_take_master:
	mov	r13, r6
	bra	.Lorder_cmd_merge_node
	mov.l	@(56, r13), r13
.Lorder_cmd_take_slave:
	mov	r14, r6
	mov.l	@(56, r14), r14
.Lorder_cmd_merge_node:
	bsr	.Lmerge_bounds_entry
	mov	r6, r4
	mov.l	.Lmerged_buckets_last, r1
	mov	r10, r11
	cmp/gt	r11, r1
	bf	.Lorder_cmd_scan_fwd
	add	#4, r11
.Lorder_cmd_scan_fwd:
	mov.l	@r11, r2
	cmp/gt	r11, r1
	bf.s	.Lorder_cmd_check_fwd
	tst	r2, r2
	bf	.Lorder_cmd_check_fwd
	bra	.Lorder_cmd_scan_fwd
	add	#4, r11
.Lorder_cmd_check_fwd:
	tst	r2, r2
	bf	.Lorder_cmd_insert_start
	mov.l	.Lmerged_buckets_base, r1
	mov	r10, r11
.Lorder_cmd_scan_bwd:
	mov.l	@r11, r2
	cmp/gt	r1, r11
	bf	.Lorder_cmd_check_bwd
	tst	r2, r2
	bf	.Lorder_cmd_check_bwd
	bra	.Lorder_cmd_scan_bwd
	add	#-4, r11
.Lorder_cmd_check_bwd:
	tst	r2, r2
	bf	.Lorder_cmd_insert_start
	mov.l	.Lfallback_bucket, r11
.Lorder_cmd_insert_start:
	mov.l	@r11, r4
	mov	r6, r5
.Lorder_cmd_insert_loop:
	tst	r4, r4
	bt	.Lorder_cmd_link_node
	mov	#36, r0
	mov.w	@(r0, r4), r7
	mov.w	@(r0, r5), r3
	mov	#32, r0
	mov.w	@(r0, r5), r1
	mov.w	@(r0, r4), r2
	cmp/gt	r7, r1
	bt.s	.Lorder_cmd_check_overlap
	cmp/gt	r3, r2
	bt.s	.Lorder_cmd_check_overlap
	mov	#38, r0
	mov.w	@(r0, r4), r7
	mov.w	@(r0, r5), r3
	mov	#34, r0
	mov.w	@(r0, r5), r1
	mov.w	@(r0, r4), r2
	cmp/gt	r7, r1
	bt.s	.Lorder_cmd_check_overlap
	cmp/gt	r3, r2
	bt.s	.Lorder_cmd_check_overlap
	mov.l	@(48, r4), r0
	mov.l	@(40, r5), r1
	cmp/gt	r1, r0
	bt.s	.Lorder_cmd_check_overlap
	cmp/eq	r1, r0
	bf	.Lorder_cmd_link_node
	mov	#32, r0
	mov.w	@(r0, r4), r1
	mov.w	@(r0, r5), r2
	mov	#36, r0
	mov.w	@(r0, r4), r3
	mov.w	@(r0, r5), r7
	add	r3, r1
	add	r7, r2
	cmp/gt	r1, r2
	bt.s	.Lorder_cmd_check_overlap
	cmp/eq	r1, r2
	bf	.Lorder_cmd_link_node
	mov	#34, r0
	mov.w	@(r0, r4), r1
	mov.w	@(r0, r5), r2
	mov	#38, r0
	mov.w	@(r0, r4), r3
	mov.w	@(r0, r5), r7
	add	r3, r1
	add	r7, r2
	cmp/gt	r1, r2
	bf	.Lorder_cmd_link_node
.Lorder_cmd_check_overlap:
	mov.l	@(44, r4), r0
	mov.l	@(48, r5), r1
	mov.l	@(48, r4), r2
	mov.l	@(44, r5), r3
	cmp/gt	r0, r1
	bf.s	.Lorder_cmd_insert_next
	cmp/gt	r3, r2
	bf.s	.Lorder_cmd_insert_next
	cmp/gt	r2, r1
	bf.s	.Lorder_cmd_insert_next
	mov	#36, r0
	mov.w	@(r0, r4), r7
	mov.w	@(r0, r5), r3
	mov	#32, r0
	mov.w	@(r0, r5), r1
	mov.w	@(r0, r4), r2
	cmp/gt	r7, r1
	bt.s	.Lorder_cmd_insert_next
	cmp/gt	r3, r2
	bt.s	.Lorder_cmd_insert_next
	mov	#38, r0
	mov.w	@(r0, r4), r7
	mov.w	@(r0, r5), r3
	mov	#34, r0
	mov.w	@(r0, r5), r1
	mov.w	@(r0, r4), r2
	cmp/gt	r7, r1
	bt.s	.Lorder_cmd_insert_next
	cmp/gt	r3, r2
	bt	.Lorder_cmd_insert_next
	mov.l	@(48, r5), r0
	mov.l	r0, @(48, r4)
.Lorder_cmd_insert_next:
	mov	#56, r11
	add	r4, r11
	bra	.Lorder_cmd_insert_loop
	mov.l	@r11, r4
.Lorder_cmd_link_node:
	mov.l	r5, @r11
	bra	.Lorder_cmd_list_loop
	mov.l	r4, @(56, r5)
.Lorder_cmd_next_bucket:
	add	#4, r8
	add	#4, r9
	add	#4, r10
	dt	r12
	bt	.Lorder_cmd_done
	bra	.Lorder_cmd_bucket_loop
	nop
.Lorder_cmd_done:
	lds.l	@r15+, pr
	mov.l	@r15+, r14
	mov.l	@r15+, r13
	mov.l	@r15+, r12
	rts
	mov.l	@r15+, r11

/* Submit the VDP1 command list */
	.global _aaa_submit_command_list
_aaa_submit_command_list:
	mov.l	r8, @-r15
	mov.l	r9, @-r15
	mov.l	r10, @-r15
	mov.l	r13, @-r15
	sts.l	pr, @-r15
	mov.l	.Lpurge, r13
	mov.l	.Lslave_buckets_a_base, r4
	mov.l	.Lbucket_bytes_a, r5
	jsr	@r13
	nop
	mov.l	.Lslave_buckets_b_base, r4
	mov.l	.Lbucket_bytes_b, r5
	jsr	@r13
	nop
	mov.l	.Lslave_command_limit, r1
	mov.l	.Lshade_limit, r5
	mov.l	@r1, r4
	sub	r4, r5
	jsr	@r13
	add	#1, r5
	mov.l	.Lslave_shade_limit, r1
	mov.l	.Lcommand_cursor, r5
	mov.l	@r1, r4
	sub	r4, r5
	jsr	@r13
	add	#1, r5
	mov.l	.Lclip, r13
	mov.l	.Lclip_priority, r4
	mov.l	.Lscreen_min_x, r2
	mov.l	.Lscreen_min_y, r3
	mov.w	@r2, r5
	mov.w	@r3, r6
	extu.w	r5, r5
	extu.w	r6, r6
	mov.l	.Lscreen_max_x, r2
	mov.l	.Lscreen_max_y, r3
	mov.w	@r2, r7
	mov.w	@r3, r0
	extu.w	r7, r7
	extu.w	r0, r0
	jsr	@r13
	mov.l	r0, @-r15
	add	#4, r15
	mov.l	.Llocal_coord, r13
	mov.l	.Lclip_priority, r4
	mov.l	.Lscreen_center_x, r2
	mov.l	.Lscreen_center_y, r3
	mov.w	@r2, r5
	jsr	@r13
	mov.w	@r3, r6
	mov.l	.Lmerged_buckets_base, r1
	mov	#0, r0
	mov	#1, r4
	shll8	r4
.Lsubmit_clear_buckets:
	mov.l	r0, @r1
	dt	r4
	bf.s	.Lsubmit_clear_buckets
	add	#4, r1
	mov.l	.Lfallback_bucket, r1
	mov.l	r0, @r1
	bsr	.Lprepare_cmd_entry
	nop
	bsr	.Lorder_cmd_entry
	nop
	mov.l	.Lmerged_buckets_last, r1
	mov	#-1, r4
	extu.b	r4, r4
.Lsubmit_find_first_bucket:
	mov.l	@r1, r0
	tst	r0, r0
	bf	.Lsubmit_drain_merged_start
	add	#-4, r1
	dt	r4
	bf	.Lsubmit_find_first_bucket
.Lsubmit_drain_merged_start:
	mov.l	.Lqueue_command, r13
	mov.l	@r1, r8
	mov	#-128, r10
	extu.b	r10, r10
.Lsubmit_merged_outer:
	tst	r8, r8
	bt	.Lsubmit_drain_fallback_start
	mov	r8, r4
	jsr	@r13
	mov	r10, r5
	mov.l	@(52, r8), r9
.Lsubmit_merged_children:
	tst	r9, r9
	bt	.Lsubmit_merged_next
	mov	r9, r4
	jsr	@r13
	mov	r10, r5
	bra	.Lsubmit_merged_children
	mov.l	@(52, r9), r9
.Lsubmit_merged_next:
	bra	.Lsubmit_merged_outer
	mov.l	@(56, r8), r8
.Lsubmit_drain_fallback_start:
	mov.l	.Lfallback_bucket, r1
	mov.l	@r1, r8
.Lsubmit_fallback_outer:
	tst	r8, r8
	bt	.Lsubmit_done
	mov	r8, r4
	jsr	@r13
	mov	r10, r5
	mov.l	@(52, r8), r9
.Lsubmit_fallback_children:
	tst	r9, r9
	bt	.Lsubmit_fallback_next
	mov	r9, r4
	jsr	@r13
	mov	r10, r5
	bra	.Lsubmit_fallback_children
	mov.l	@(52, r9), r9
.Lsubmit_fallback_next:
	bra	.Lsubmit_fallback_outer
	mov.l	@(56, r8), r8
.Lsubmit_done:
	lds.l	@r15+, pr
	mov.l	@r15+, r13
	mov.l	@r15+, r10
	mov.l	@r15+, r9
	rts
	mov.l	@r15+, r8
	nop
	nop
	nop
	nop
	nop
	nop
.Lpurge:
	.long	_CSH_Purge
.Lclip:
	.long	_SPR_2UserClip
.Llocal_coord:
	.long	_SPR_2LocalCoord
.Lqueue_command:
	.long	_SPR_2QueueCommand
.Lmerged_buckets_base:
	.long	_g_aaa_merged_buckets
.Lmerged_buckets_last:
	.long	_g_aaa_merged_buckets + 255 * 4
.Lmaster_buckets_b_last:
	.long	_g_aaa_master_buckets_b + 255 * 4
.Lslave_buckets_a_last:
	.long	_g_aaa_slave_buckets_a + 255 * 4
.Lfallback_bucket:
	.long	_g_aaa_fallback_bucket
.Lmaster_buckets_a_base:
	.long	_g_aaa_master_buckets_a
.Lslave_buckets_a_base:
	.long	_g_aaa_slave_buckets_a
.Lslave_buckets_b_base:
	.long	_g_aaa_slave_buckets_b
.Lslave_command_limit:
	.long	_g_spr_command_limit + UNCACHED
.Lslave_shade_limit:
	.long	_g_spr_shade_limit + UNCACHED
.Lshade_limit:
	.long	_g_spr_shade_limit
.Lcommand_cursor:
	.long	_g_spr_command_cursor
.Lbucket_bytes_a:
	.long	256 * 4
.Lbucket_bytes_b:
	.long	256 * 4
.Ldepth_mask:
	.long	DEPTH_MASK
.Ldepth_middle:
	.long	DEPTH_MIDDLE
.Ldepth_max:
	.long	DEPTH_MAX
.Lscreen_min_x:
	.long	_g_aaa_screen_min_x
.Lscreen_max_x:
	.long	_g_aaa_screen_max_x
.Lscreen_min_y:
	.long	_g_aaa_screen_min_y
.Lscreen_max_y:
	.long	_g_aaa_screen_max_y
.Lscreen_center_x:
	.long	_g_aaa_screen_center_x
.Lscreen_center_y:
	.long	_g_aaa_screen_center_y
.Lclip_priority:
	.long	128

/* Apply lighting to packed RGB components */
	.global _aaa_shade_rgb
_aaa_shade_rgb:
.Lshade_rgb_entry:
	extu.w	r4, r4
	mov.l	.Lshade_fixed_one, r0
	mov.l	.Lspecular_scale, r1
	add	r0, r5
	mov.l	@r1, r0
	shar	r5
	cmp/gt	r5, r0
	bf	.Lshade_rgb_scale
	mov	r0, r5
.Lshade_rgb_scale:
	dmuls.l	r5, r6
	mov.l	.Lbrightness_red, r1
	mov.l	.Lshade_fixed_one, r5
	sts	macl, r6
	mov.l	@r1, r1
	sts	mach, r0
	mov	#31, r7
	xtrct	r0, r6
	shll2	r6
	shll2	r6
	shll	r6
	mov.l	.Lbrightness_green, r2
	dmuls.l	r1, r6
	mov	#32, r5
	mov.l	@r2, r2
	sts	mach, r1
	mov.l	.Lbrightness_blue, r3
	dmuls.l	r2, r6
	sub	r5, r1
	mov.l	@r3, r3
	sts	mach, r2
	mov	r4, r0
	dmuls.l	r3, r6
	sub	r5, r2
	and	r7, r0
	sts	mach, r3
	add	r0, r1
	sub	r5, r3
	cmp/pz	r1
	bf.s	.Lshade_rgb_red_zero
	cmp/gt	r7, r1
	bf	.Lshade_rgb_green
	bra	.Lshade_rgb_green
	mov	r7, r1
.Lshade_rgb_red_zero:
	mov	#0, r1
.Lshade_rgb_green:
	mov	r4, r0
	shlr2	r0
	shlr2	r0
	shlr	r0
	and	r7, r0
	add	r0, r2
	cmp/pz	r2
	bf.s	.Lshade_rgb_green_zero
	cmp/gt	r7, r2
	bf	.Lshade_rgb_blue
	bra	.Lshade_rgb_blue
	mov	r7, r2
.Lshade_rgb_green_zero:
	mov	#0, r2
.Lshade_rgb_blue:
	mov	r4, r0
	shlr8	r0
	shlr2	r0
	and	r7, r0
	add	r0, r3
	cmp/pz	r3
	bf.s	.Lshade_rgb_blue_zero
	cmp/gt	r7, r3
	bf	.Lshade_rgb_pack
	bra	.Lshade_rgb_pack
	mov	r7, r3
.Lshade_rgb_blue_zero:
	mov	#0, r3
.Lshade_rgb_pack:
	shll8	r3
	shll2	r3
	shll2	r2
	shll2	r2
	shll	r2
	mov	r1, r0
	or	r2, r0
	rts
	or	r3, r0

/* Cache distance from the light */
	.global _aaa_cache_light_distance
_aaa_cache_light_distance:
.Lcache_light_dist_entry:
	mov.w	@(28, r4), r0
	mov.l	.Lvtx_flag_light_cached, r1
	tst	r1, r0
	bf	.Lcache_light_dist_done
	mov.l	r4, @-r15
	mov	r4, r5
	mov	#0, r0
	mov.l	.Ldistance, r1
	mov.l	.Lview_node_pos, r4
	sts.l	pr, @-r15
	jsr	@r1
	add	r0, r5
	mov.l	.Lbrightness_index_scale, r2
	lds.l	@r15+, pr
	mov.l	@r2, r3
	mov.l	@r15+, r4
	dmuls.l	r0, r3
	mov.l	r1, @(16, r4)
	mov	#-1, r1
	sts	mach, r0
	cmp/pz	r0
	bt	.Lcache_light_dist_clamp_hi
	bra	.Lcache_light_dist_store
	mov	#0, r0
.Lcache_light_dist_clamp_hi:
	extu.b	r1, r1
	cmp/hi	r1, r0
	bf	.Lcache_light_dist_scale_idx
	mov	r1, r0
.Lcache_light_dist_scale_idx:
	shll2	r0
.Lcache_light_dist_store:
	mov.l	.Ldepth_brightness_table, r2
	mov.l	.Lvtx_flag_light_cached, r5
	mov.l	@(r0, r2), r1
	mov.w	@(28, r4), r0
	mov.l	r1, @(20, r4)
	or	r5, r0
.Lcache_light_dist_done:
	rts
	mov.w	r0, @(28, r4)
	nop
	nop
	nop
	nop
	nop
.Lshade_fixed_one:
	.long	FIXED_ONE
	.long	0x00008000
.Lspecular_scale:
	.long	_g_aaa_specular_scale
.Lbrightness_red:
	.long	_g_aaa_brightness_red
.Lbrightness_green:
	.long	_g_aaa_brightness_green
.Lbrightness_blue:
	.long	_g_aaa_brightness_blue
.Lvtx_flag_light_cached:
	.long	0x00000100
	nop
	nop

/* Compute vertex intensity */
	.global _aaa_vertex_intensity
_aaa_vertex_intensity:
.Lvtx_intensity_entry:
	sts.l	pr, @-r15
	mov	#28, r1
	add	r7, r1
	mov.w	@r1, r3
	mov.l	.Lvtx_flag_intensity_cached, r2
	tst	r2, r3
	bt	.Lvtx_intensity_compute
	bra	.Lvtx_intensity_done
	mov.l	@(24, r7), r0
.Lvtx_intensity_compute:
	clrmac
	mov.l	@r5+, r0
	mov.l	@r6+, r1
	mov.l	@r5+, r2
	sub	r1, r0
	mov.l	r0, @-r15
	mac.l	@r4+, @r15+
	mov.l	@r6+, r3
	mov.l	@r5+, r1
	sub	r3, r2
	mov.l	@r6+, r3
	mov.l	r2, @-r15
	mac.l	@r4+, @r15+
	sub	r3, r1
	mov.l	r1, @-r15
	mac.l	@r4+, @r15+
	sts	mach, r1
	sts	macl, r0
	xtrct	r1, r0
	mov.l	@(16, r7), r5
	dmuls.l	r0, r5
	mov	#28, r1
	add	r7, r1
	sts	macl, r0
	mov.l	.Lvtx_flag_intensity_cached, r2
	sts	mach, r3
	mov.w	@r1, r6
	xtrct	r3, r0
	mov.l	r0, @(24, r7)
	or	r2, r6
	mov.w	r6, @r1
.Lvtx_intensity_done:
	lds.l	@r15+, pr
	rts
	nop
	nop
	nop
	nop
	nop
	nop
.Lvtx_flag_intensity_cached:
	.long	512
	nop
	nop
	nop
	nop
	nop
	nop

/* Shade a triangle */
	.global _aaa_shade_triangle
_aaa_shade_triangle:
.Lshade_tri_entry:
	mov.l	r10, @-r15
	mov.l	r12, @-r15
	sts.l	pr, @-r15
	mov.l	@(40, r14), r1
	mov.l	@(44, r14), r2
	mov.l	@(48, r14), r3
	bsr	.Lavg_four_coords_entry
	mov.l	@(52, r14), r4
	bsr	.Lavg_four_coords_entry
	mov	r0, r9
	bsr	.Lavg_four_coords_entry
	mov	r0, r10
	mov.l	r0, @-r15
	mov.l	r10, @-r15
	mov.l	r9, @-r15
	mov.l	.Ldistance, r0
	mov.l	.Lview_node_pos, r4
	jsr	@r0
	mov	r15, r5
	add	#12, r15
	mov.l	.Lbrightness_index_scale, r2
	mov.l	@r2, r3
	dmuls.l	r3, r0
	sts	mach, r0
	exts.w	r0, r0
	cmp/pz	r0
	bt	.Lshade_tri_clamp_hi
	mov	#0, r0
.Lshade_tri_clamp_hi:
	mov	#-1, r2
	extu.b	r2, r2
	cmp/gt	r2, r0
	bf	.Lshade_tri_lookup_depth
	mov	r2, r0
.Lshade_tri_lookup_depth:
	shll2	r0
	mov.l	.Ldepth_brightness_table, r3
	mov.l	@(r0, r3), r9
	mov.w	@(12, r11), r0
	mov	#56, r2
	extu.w	r0, r0
	shll2	r0
	mov	r0, r5
	shll	r0
	add	r5, r0
	mov.l	@(4, r14), r5
	add	r14, r2
	add	r0, r5
	clrmac
	mov.l	@r2+, r3
	mov.l	@r5+, r4
	mov.l	@r2+, r6
	mov.l	@r5+, r7
	mov.l	@r2, r2
	mov.l	@r5, r5
	sub	r4, r3
	mov	#0, r4
	mov.l	r3, @-r15
	add	r11, r4
	mac.l	@r4+, @r15+
	sub	r7, r6
	mov.l	r6, @-r15
	mac.l	@r4+, @r15+
	sub	r5, r2
	mov.l	r2, @-r15
	mac.l	@r4+, @r15+
	sts	mach, r2
	sts	macl, r0
	xtrct	r2, r0
	dmuls.l	r0, r1
	sts	macl, r2
	sts	mach, r3
	xtrct	r3, r2
	dmuls.l	r2, r8
	sts	macl, r10
	sts	mach, r0
	xtrct	r0, r10
	tst	r13, r13
	bt	.Lshade_tri_flat_neutral
	mov.l	@r13, r8
	tst	r8, r8
	bt	.Lshade_tri_flat_neutral
	mov.l	@(28, r14), r1
	mov.w	@(4, r1), r0
	tst	#0x4, r0
	bt	.Lshade_tri_flat_neutral
	mov.l	@(36, r14), r12
	mov.l	@(28, r14), r0
	mov.l	.Lcmd_flag_winding_flip, r2
	mov.w	@(30, r0), r0
	tst	r2, r0
	bt	.Lshade_tri_vertex_colors
	mov.w	@r8+, r4
	mov	r10, r5
	extu.w	r4, r4
	bsr	.Lshade_rgb_entry
	mov	r9, r6
	mov.w	r0, @(4, r12)
	mov.w	@r8+, r4
	mov	r10, r5
	extu.w	r4, r4
	bsr	.Lshade_rgb_entry
	mov	r9, r6
	mov.w	r0, @(6, r12)
	mov.w	@r8+, r4
	mov	r10, r5
	extu.w	r4, r4
	bsr	.Lshade_rgb_entry
	mov	r9, r6
	mov.w	r0, @r12
	mov.w	@r8+, r4
	mov	r10, r5
	extu.w	r4, r4
	bsr	.Lshade_rgb_entry
	mov	r9, r6
	bra	.Lshade_tri_done
	mov.w	r0, @(2, r12)
.Lshade_tri_vertex_colors:
	mov.w	@r8+, r4
	mov	r10, r5
	extu.w	r4, r4
	bsr	.Lshade_rgb_entry
	mov	r9, r6
	mov.w	r0, @r12
	mov.w	@r8+, r4
	mov	r10, r5
	extu.w	r4, r4
	bsr	.Lshade_rgb_entry
	mov	r9, r6
	mov.w	r0, @(2, r12)
	mov.w	@r8+, r4
	mov	r10, r5
	extu.w	r4, r4
	bsr	.Lshade_rgb_entry
	mov	r9, r6
	mov.w	r0, @(4, r12)
	mov.w	@r8+, r4
	mov	r10, r5
	extu.w	r4, r4
	bsr	.Lshade_rgb_entry
	mov	r9, r6
	bra	.Lshade_tri_done
	mov.w	r0, @(6, r12)
.Lshade_tri_flat_neutral:
	mov.l	.Lneutral_rgb, r4
	mov	r10, r5
	bsr	.Lshade_rgb_entry
	mov	r9, r6
	mov.l	@(36, r14), r1
	add	#8, r1
	mov.w	r0, @-r1
	mov.w	r0, @-r1
	mov.w	r0, @-r1
	mov.w	r0, @-r1
.Lshade_tri_done:
	lds.l	@r15+, pr
	mov.l	@r15+, r12
	rts
	mov.l	@r15+, r10

/* Compare signed coordinates */
	.global _aaa_average_four_coordinates
_aaa_average_four_coordinates:
.Lavg_four_coords_entry:
	mov.l	@r1+, r0
	mov.l	@r2+, r6
	cmp/pz	r0
	movt	r5
	neg	r5, r5
	not	r5, r5
	cmp/pz	r6
	movt	r7
	neg	r7, r7
	not	r7, r7
	clrt
	addc	r6, r0
	mov.l	@r3+, r6
	addc	r7, r5
	cmp/pz	r6
	movt	r7
	neg	r7, r7
	not	r7, r7
	clrt
	addc	r6, r0
	mov.l	@r4+, r6
	addc	r7, r5
	cmp/pz	r6
	movt	r7
	neg	r7, r7
	not	r7, r7
	addc	r6, r0
	addc	r7, r5
	shar	r5
	rotcr	r0
	shar	r5
	rts
	rotcr	r0
	nop
	nop
	nop
	nop
	nop
.Lbrightness_index_scale:
	.long	_g_aaa_brightness_index_scale + 0x20000000
.Lview_node_pos:
	.long	_g_aaa_view_node + 44
.Ldepth_brightness_table:
	.long	_g_aaa_depth_brightness
.Ldistance:
	.long	_MTH_Distance

/* Shade four vertices */
	.global _aaa_shade_quad
_aaa_shade_quad:
.Lshade_quad_entry:
	mov.l	r10, @-r15
	mov.l	r11, @-r15
	mov.l	r12, @-r15
	sts.l	pr, @-r15
	bsr	.Lcache_light_dist_entry
	mov.l	@(40, r14), r4
	bsr	.Lcache_light_dist_entry
	mov.l	@(44, r14), r4
	bsr	.Lcache_light_dist_entry
	mov.l	@(48, r14), r4
	bsr	.Lcache_light_dist_entry
	mov.l	@(52, r14), r4
	mov.l	@(20, r14), r9
	tst	r9, r9
	bf	.Lshade_quad_gouraud_normals
	mov.w	@(12, r11), r0
	mov	#56, r2
	extu.w	r0, r0
	shll2	r0
	mov	r0, r1
	shll	r0
	add	r1, r0
	mov.l	@(4, r14), r1
	add	r14, r2
	add	r0, r1
	mov.l	@r2+, r3
	mov.l	@r1+, r4
	mov.l	@r2+, r6
	mov.l	@r1+, r7
	mov.l	@r2, r2
	mov.l	@r1, r1
	sub	r4, r3
	mov	#0, r4
	clrmac
	add	r11, r4
	mov.l	r3, @-r15
	mac.l	@r4+, @r15+
	sub	r7, r6
	mov.l	r6, @-r15
	mac.l	@r4+, @r15+
	sub	r1, r2
	mov.l	r2, @-r15
	mac.l	@r4+, @r15+
	sts	mach, r1
	sts	macl, r0
	xtrct	r1, r0
	dmuls.l	r0, r8
	mov.l	@(40, r14), r1
	sts	mach, r0
	mov.l	@(16, r1), r5
	sts	macl, r4
	xtrct	r0, r4
	dmuls.l	r4, r5
	mov.l	@(44, r14), r1
	sts	mach, r0
	mov.l	@(16, r1), r5
	sts	macl, r10
	xtrct	r0, r10
	dmuls.l	r4, r5
	mov.l	@(48, r14), r1
	sts	mach, r0
	mov.l	@(16, r1), r5
	sts	macl, r11
	xtrct	r0, r11
	dmuls.l	r4, r5
	mov.l	@(52, r14), r1
	sts	mach, r0
	mov.l	@(16, r1), r5
	sts	macl, r12
	xtrct	r0, r12
	dmuls.l	r4, r5
	sts	mach, r0
	sts	macl, r9
	bra	.Lshade_quad_apply_colors
	xtrct	r0, r9
.Lshade_quad_gouraud_normals:
	mov.w	@(12, r11), r0
	mov	#56, r5
	extu.w	r0, r0
	shll2	r0
	mov	r0, r4
	shll	r0
	add	r0, r4
	mov.l	@(4, r14), r6
	add	r4, r6
	add	r9, r4
	add	r14, r5
	bsr	.Lvtx_intensity_entry
	mov.l	@(40, r14), r7
	mov	r0, r10
	mov.w	@(16, r11), r0
	mov	#56, r5
	extu.w	r0, r0
	shll2	r0
	mov	r0, r4
	shll	r0
	add	r0, r4
	mov.l	@(4, r14), r6
	add	r4, r6
	add	r9, r4
	add	r14, r5
	bsr	.Lvtx_intensity_entry
	mov.l	@(48, r14), r7
	mov	r0, r12
	mov.w	@(14, r11), r0
	mov	#56, r5
	extu.w	r0, r0
	shll2	r0
	mov	r0, r4
	shll	r0
	add	r0, r4
	mov.l	@(4, r14), r6
	add	r4, r6
	add	r9, r4
	add	r14, r5
	bsr	.Lvtx_intensity_entry
	mov.l	@(44, r14), r7
	mov	r0, r1
	mov.w	@(18, r11), r0
	mov	r1, r11
	extu.w	r0, r0
	mov	#56, r5
	shll2	r0
	mov	r0, r4
	shll	r0
	add	r0, r4
	mov.l	@(4, r14), r6
	add	r4, r6
	add	r9, r4
	add	r14, r5
	bsr	.Lvtx_intensity_entry
	mov.l	@(52, r14), r7
	mov	r0, r9
	dmuls.l	r10, r8
	sts	mach, r0
	sts	macl, r10
	xtrct	r0, r10
	dmuls.l	r11, r8
	sts	mach, r0
	sts	macl, r11
	xtrct	r0, r11
	dmuls.l	r12, r8
	sts	mach, r0
	sts	macl, r12
	xtrct	r0, r12
	dmuls.l	r9, r8
	sts	mach, r0
	sts	macl, r9
	xtrct	r0, r9
.Lshade_quad_apply_colors:
	tst	r13, r13
	bt	.Lshade_quad_neutral_colors
	mov.l	@r13, r8
	tst	r8, r8
	bt	.Lshade_quad_neutral_colors
	mov.l	@(28, r14), r1
	mov.w	@(4, r1), r0
	tst	#0x4, r0
	bt	.Lshade_quad_neutral_colors
	mov	r10, r5
	mov.l	@(40, r14), r1
	mov.w	@r8+, r4
	bsr	.Lshade_rgb_entry
	mov.l	@(20, r1), r6
	mov	r0, r10
	mov	r11, r5
	mov.l	@(44, r14), r1
	mov.w	@r8+, r4
	bsr	.Lshade_rgb_entry
	mov.l	@(20, r1), r6
	mov	r0, r11
	mov	r12, r5
	mov.l	@(48, r14), r1
	mov.w	@r8+, r4
	bsr	.Lshade_rgb_entry
	mov.l	@(20, r1), r6
	mov	r0, r12
	mov	r9, r5
	mov.l	@(52, r14), r1
	mov.w	@r8+, r4
	bsr	.Lshade_rgb_entry
	mov.l	@(20, r1), r6
	mov	r0, r9
	mov.l	@(36, r14), r1
	add	#8, r1
	mov.l	@(28, r14), r0
	mov.l	.Lcmd_flag_winding_flip, r2
	mov.w	@(30, r0), r0
	tst	r2, r0
	bt	.Lshade_quad_store_unflipped
	mov.w	r11, @-r1
	mov.w	r10, @-r1
	mov.w	r9, @-r1
	bra	.Lshade_quad_done
	mov.w	r12, @-r1
.Lshade_quad_store_unflipped:
	mov.w	r9, @-r1
	mov.w	r12, @-r1
	mov.w	r11, @-r1
	bra	.Lshade_quad_done
	mov.w	r10, @-r1
.Lshade_quad_neutral_colors:
	mov.l	.Lneutral_rgb, r8
	mov.l	@(40, r14), r1
	mov	r8, r4
	mov.l	@(20, r1), r6
	bsr	.Lshade_rgb_entry
	mov	r10, r5
	mov	r0, r10
	mov.l	@(44, r14), r1
	mov	r8, r4
	mov.l	@(20, r1), r6
	bsr	.Lshade_rgb_entry
	mov	r11, r5
	mov	r0, r11
	mov.l	@(48, r14), r1
	mov	r8, r4
	mov.l	@(20, r1), r6
	bsr	.Lshade_rgb_entry
	mov	r12, r5
	mov	r0, r12
	mov.l	@(52, r14), r1
	mov	r8, r4
	mov.l	@(20, r1), r6
	bsr	.Lshade_rgb_entry
	mov	r9, r5
	mov	r0, r9
	mov.l	@(36, r14), r1
	add	#8, r1
	mov.l	@(28, r14), r0
	mov.l	.Lcmd_flag_winding_flip, r2
	mov.w	@(30, r0), r0
	tst	r2, r0
	bt	.Lshade_quad_neutral_unflipped
	mov.w	r11, @-r1
	mov.w	r10, @-r1
	mov.w	r9, @-r1
	bra	.Lshade_quad_done
	mov.w	r12, @-r1
.Lshade_quad_neutral_unflipped:
	mov.w	r9, @-r1
	mov.w	r12, @-r1
	mov.w	r11, @-r1
	mov.w	r10, @-r1
.Lshade_quad_done:
	lds.l	@r15+, pr
	mov.l	@r15+, r12
	mov.l	@r15+, r11
	rts
	mov.l	@r15+, r10
	nop
	nop
	nop
	nop

	.global _aaa_select_shading
_aaa_select_shading:
.Lshade:
	sts.l	pr, @-r15
	mov.w	@(0, r12), r0
	mov.l	.Lshade_mode_mask, r7
	and	r0, r7
	tst	r7, r7
	bt	.Lselect_shade_unlit
	tst	r10, r10
	bt	.Lselect_shade_unit_scale
	bra	.Lselect_shade_mode
	mov.l	@r10, r8
.Lselect_shade_unit_scale:
	mov.l	.Lselect_fixed_one, r8
.Lselect_shade_mode:
	mov.l	.Lshade_mode_quad, r1
	cmp/eq	r1, r7
	bt	.Lselect_shade_quad
	bsr	.Lshade_tri_entry
	nop
	bra	.Lselect_shade_enable_gouraud
	nop
.Lselect_shade_quad:
	bsr	.Lshade_quad_entry
	nop
.Lselect_shade_enable_gouraud:
	mov.l	@(28, r14), r1
	mov.w	@(4, r1), r0
	or	#0x4, r0
	bra	.Lselect_shade_done
	mov.w	r0, @(4, r1)
.Lselect_shade_unlit:
	tst	r13, r13
	bt	.Lselect_shade_fill_neutral
	mov.l	@r13, r5
	tst	r5, r5
	bt	.Lselect_shade_fill_neutral
	mov.l	@(28, r14), r1
	mov.w	@(4, r1), r0
	tst	#0x4, r0
	bt	.Lselect_shade_fill_neutral
	mov.w	@(30, r1), r0
	mov.l	.Lcmd_flag_winding_flip, r1
	tst	r1, r0
	bt.s	.Lselect_shade_copy_colors
	mov.l	@(36, r14), r4
	mov.w	@r5+, r0
	mov.w	r0, @(4, r4)
	mov.w	@r5+, r0
	mov.w	r0, @(6, r4)
	mov.w	@r5+, r0
	mov.w	r0, @(0, r4)
	mov.w	@r5+, r0
	bra	.Lselect_shade_done
	mov.w	r0, @(2, r4)
.Lselect_shade_copy_colors:
	mov.l	.Lmemcpy, r2
	jsr	@r2
	mov	#8, r6
	bra	.Lselect_shade_done
	nop
.Lselect_shade_fill_neutral:
	mov.l	@(36, r14), r4
	mov.l	.Lneutral_rgb, r0
	mov.w	r0, @r4
	mov.w	r0, @(2, r4)
	mov.w	r0, @(4, r4)
	mov.w	r0, @(6, r4)
.Lselect_shade_done:
	lds.l	@r15+, pr
	rts
	nop
	nop
	nop
.Lneutral_rgb:
	.long	(16 << 10) | (16 << 5) | 16
.Lshade_mode_mask:
	.long	0x00000180
.Lshade_mode_quad:
	.long	0x00000100
.Lcmd_flag_winding_flip:
	.long	0x00008000
.Lselect_fixed_one:
	.long	FIXED_ONE
.Lmemcpy:
	.long	_memcpy

/* Project vertices via the SH-2 division unit. */

	.global _aaa_project_vertices
_aaa_project_vertices:
.Lproject_verts_entry:
	mov.l	@(8, r4), r1
	mov.l	r8, @-r15
	mov.w	@(8, r1), r0
	mov.l	r9, @-r15
	extu.w	r0, r8
	mov.l	r10, @-r15
	mov.l	@(4, r1), r9
	mov.l	r11, @-r15
	mov	r5, r10
	mov.l	r12, @-r15
	mov	r6, r11
	mov.l	r13, @-r15
	mov.l	.Ldvsr, r12
	mov.l	r14, @-r15
	mov.l	.Lcoord_min_clamp, r13
	sts.l	pr, @-r15
	mov.l	.Lcoord_max_clamp, r14
.Lproject_verts_loop:
	bsr	.Lproject_vtx_entry
	mov	#0, r7
	add	#12, r9
	dt	r8
	bf.s	.Lproject_verts_loop
	add	#32, r11
	lds.l	@r15+, pr
	mov.l	@r15+, r14
	mov.l	@r15+, r13
	mov.l	@r15+, r12
	mov.l	@r15+, r11
	mov.l	@r15+, r10
	mov.l	@r15+, r9
	rts
	mov.l	@r15+, r8

	.global _aaa_project_vertex
_aaa_project_vertex:
.Lproject_vtx_entry:
	mov	r9, r0
	clrmac
	mov	r10, r1
	add	#8, r1
	mov	r10, r2
	add	#20, r2
	mac.l	@r0+, @r1+
	mov	r10, r3
	add	#32, r3
	mac.l	@r0+, @r2+
	mov.l	@(12, r3), r5
	mov.l	.Lrelative_far_z, r1
	mac.l	@r0+, @r3+
	mov.l	@r1, r2
	mov.l	.Lrelative_near_z, r1
	sts	mach, r6
	mov.l	@r1, r3
	sts	macl, r0
	xtrct	r6, r0
	add	r5, r0
	cmp/gt	r2, r0
	bf.s	.Lproject_vtx_check_near
	mov	#2, r1
	or	r1, r7
.Lproject_vtx_check_near:
	cmp/ge	r3, r0
	bt.s	.Lproject_vtx_perspective
	mov	#1, r1
	mov.l	r0, @(8, r11)
	mov	r9, r0
	clrmac
	or	r1, r7
	mov	r10, r1
	mac.l	@r0+, @r1+
	mov	r10, r2
	add	#12, r2
	mac.l	@r0+, @r2+
	mov	r10, r3
	add	#24, r3
	mac.l	@r0+, @r3+
	mov.l	@(8, r3), r5
	sts	mach, r6
	sts	macl, r4
	mov	r9, r0
	clrmac
	xtrct	r6, r4
	mac.l	@r0+, @r1+
	add	r5, r4
	mov.l	r4, @r11
	mac.l	@r0+, @r2+
	mov.l	@(12, r3), r5
	mac.l	@r0+, @r3+
	sts	mach, r6
	sts	macl, r0
	xtrct	r6, r0
	add	r5, r0
	bra	.Lproject_vtx_store_flags
	mov.l	r0, @(4, r11)
.Lproject_vtx_perspective:
	mov.l	.Lcamera_z, r3
	mov.l	r0, @r12
	mov.l	@r3, r2
	swap.w	r2, r3
	exts.w	r3, r3
	mov.l	r3, @(16, r12)
	shll16	r2
	mov.l	r2, @(20, r12)
	mov.l	r0, @(8, r11)
	clrmac
	mov	r9, r0
	mov	r10, r1
	mac.l	@r0+, @r1+
	mov	r10, r2
	add	#12, r2
	mac.l	@r0+, @r2+
	mov	r10, r3
	add	#24, r3
	mac.l	@r0+, @r3+
	mov.l	@(36, r10), r5
	sts	mach, r6
	mov	r9, r0
	sts	macl, r4
	xtrct	r6, r4
	clrmac
	add	r5, r4
	mac.l	@r0+, @r1+
	mov.l	r4, @r11
	mov.l	.Lviewport_scale_x, r1
	mac.l	@r0+, @r2+
	mov.l	@(40, r10), r5
	mov.l	.Lcamera_x, r6
	mac.l	@r0+, @r3+
	mov.l	@r6, r2
	sts	mach, r3
	mov.l	@r1, r1
	sts	macl, r0
	xtrct	r3, r0
	add	r0, r5
	dmuls.l	r1, r4
	mov.l	.Lviewport_scale_y, r1
	mov.l	r5, @(4, r11)
	sts	mach, r3
	mov.l	@r1, r1
	sts	macl, r4
	mov.l	.Lcamera_y, r6
	dmuls.l	r1, r5
	xtrct	r3, r4
	sts	mach, r1
	mov.l	@r6, r3
	sts	macl, r5
	mov.l	@(20, r12), r0
	sub	r2, r4
	dmuls.l	r4, r0
	xtrct	r1, r5
	sts	mach, r1
	sub	r3, r5
	sts	macl, r4
	xtrct	r1, r4
	dmuls.l	r5, r0
	sub	r4, r2
	shlr16	r2
	sts	mach, r1
	exts.w	r2, r4
	sts	macl, r5
	xtrct	r1, r5
	sub	r5, r3
	shlr16	r3
	exts.w	r3, r0
	cmp/gt	r4, r13
	bf	.Lproject_vtx_clamp_x_hi
	bra	.Lproject_vtx_clamp_y
	mov	r13, r4
.Lproject_vtx_clamp_x_hi:
	cmp/gt	r14, r4
	bf	.Lproject_vtx_clamp_y
	mov	r14, r4
.Lproject_vtx_clamp_y:
	cmp/gt	r0, r13
	bf	.Lproject_vtx_clamp_y_hi
	bra	.Lproject_vtx_pack_xy
	mov	r13, r0
.Lproject_vtx_clamp_y_hi:
	cmp/gt	r14, r0
	bf	.Lproject_vtx_pack_xy
	mov	r14, r0
.Lproject_vtx_pack_xy:
	shll16	r0
	xtrct	r4, r0
	mov.l	r0, @(12, r11)
.Lproject_vtx_store_flags:
	mov	r7, r0
	rts
	mov.w	r0, @(28, r11)

/* Test vertex flags and clip an edge */
	.global _aaa_clip_edge
_aaa_clip_edge:
.Lclip_edge_entry:
	mov.w	@(28, r5), r0
	mov	r0, r2
	mov.w	@(28, r4), r0
	xor	r2, r0
	tst	#0x1, r0
	bt	.Lclip_edge_done
	mov.l	.Lrelative_near_z, r1
	mov.l	@(8, r4), r3
	mov.l	@r1, r2
	mov.l	@(8, r5), r0
	sub	r3, r2
	sub	r3, r0
	mov.l	.Ldvsr, r1
	swap.w	r2, r3
	exts.w	r3, r3
	shll16	r2
	mov.l	r3, @(16, r1)
	mov.l	r0, @r1
	mov.l	r2, @(20, r1)
	mov.l	@(0, r5), r6
	mov.l	.Lviewport_scale_x, r10
	mov.l	@(0, r4), r2
	mov.l	@r10, r10
	sub	r2, r6
	dmuls.l	r6, r10
	mov.l	@(4, r5), r7
	sts	macl, r6
	mov.l	@(4, r4), r3
	sts	mach, r0
	sub	r3, r7
	xtrct	r0, r6
	dmuls.l	r2, r10
	mov.l	.Lviewport_scale_y, r11
	sts	macl, r10
	mov.l	@r11, r11
	sts	mach, r0
	mov.l	.Lcamera_near_ratio, r2
	dmuls.l	r7, r11
	xtrct	r0, r10
	sts	macl, r7
	mov.l	@r2, r8
	sts	mach, r0
	xtrct	r0, r7
	dmuls.l	r3, r11
	sts	macl, r11
	sts	mach, r0
	xtrct	r0, r11
	mov.l	@(20, r1), r1
	mov.l	.Lcamera_x, r2
	dmuls.l	r1, r6
	mov.l	.Lcamera_y, r3
	mov.l	@r2, r12
	sts	macl, r6
	mov.l	@r3, r13
	sts	mach, r1
	xtrct	r1, r6
	dmuls.l	r0, r7
	add	r10, r6
	sts	macl, r7
	sts	mach, r1
	sub	r12, r6
	dmuls.l	r8, r6
	xtrct	r1, r7
	sts	macl, r0
	sts	mach, r1
	add	r11, r7
	xtrct	r1, r0
	mov.l	.Lfixed_half, r3
	sub	r0, r12
	sub	r13, r7
	dmuls.l	r8, r7
	add	r3, r12
	shlr16	r12
	sts	macl, r0
	exts.w	r12, r12
	sts	mach, r1
	xtrct	r1, r0
	sub	r0, r13
	add	r3, r13
	shlr16	r13
	exts.w	r13, r13
	mov.l	.Lcoord_min_clamp, r6
	mov.l	.Lcoord_max_clamp, r7
	cmp/gt	r12, r6
	bf	.Lclip_edge_clamp_x_hi
	bra	.Lclip_edge_clamp_y
	mov	r6, r12
.Lclip_edge_clamp_x_hi:
	cmp/gt	r7, r12
	bf	.Lclip_edge_clamp_y
	mov	r7, r12
.Lclip_edge_clamp_y:
	cmp/gt	r13, r6
	bf	.Lclip_edge_clamp_y_hi
	bra	.Lclip_edge_pack_xy
	mov	r6, r13
.Lclip_edge_clamp_y_hi:
	cmp/gt	r7, r13
	bf	.Lclip_edge_pack_xy
	mov	r7, r13
.Lclip_edge_pack_xy:
	shll16	r13
	mov.w	@(28, r4), r0
	xtrct	r12, r13
	tst	#0x1, r0
	bt	.Lclip_edge_store_v1
	bra	.Lclip_edge_done
	mov.l	r13, @(12, r4)
.Lclip_edge_store_v1:
	mov.l	r13, @(12, r5)
.Lclip_edge_done:
	rts
	nop
	nop
	nop
	nop
.Lcoord_min_clamp:
	.long	0xfffffc00
.Lcoord_max_clamp:
	.long	0x000003ff
.Lrelative_far_z:
	.long	_g_aaa_relative_far_z
.Lrelative_near_z:
	.long	_g_aaa_relative_near_z
.Lcamera_near_ratio:
	.long	_g_aaa_camera_near_ratio
.Lcamera_z:
	.long	_g_aaa_camera_z
.Lcamera_x:
	.long	_g_aaa_camera_x
.Lcamera_y:
	.long	_g_aaa_camera_y
.Lviewport_scale_x:
	.long	_g_aaa_viewport_scale_x
.Lviewport_scale_y:
	.long	_g_aaa_viewport_scale_y
.Ldvsr:
	.long	SH_DVSR
.Lfixed_half:
	.long	0x00008000

/* Build render commands */
	.global _aaa_build_render_command
_aaa_build_render_command:
.Lbuild_cmd_entry:
	mov.l	r8, @-r15
	mov.l	r9, @-r15
	mov.l	r10, @-r15
	mov.l	r11, @-r15
	mov.l	r12, @-r15
	mov.l	r13, @-r15
	sts.l	pr, @-r15
	mov.l	@(40, r14), r5
	mov	#28, r0
	mov.w	@(r0, r5), r1
	mov.l	@(44, r14), r6
	mov.l	@(48, r14), r5
	mov.w	@(r0, r6), r2
	mov.l	@(52, r14), r6
	mov.w	@(r0, r5), r3
	mov	#1, r5
	mov.w	@(r0, r6), r4
	mov	#0, r0
	tst	r1, r5
	bt	.Lbuild_cmd_flag_v1
	or	#0x1, r0
.Lbuild_cmd_flag_v1:
	tst	r2, r5
	bt	.Lbuild_cmd_flag_v2
	or	#0x2, r0
.Lbuild_cmd_flag_v2:
	tst	r3, r5
	bt	.Lbuild_cmd_flag_v3
	or	#0x4, r0
.Lbuild_cmd_flag_v3:
	tst	r4, r5
	bt	.Lbuild_cmd_clip_v0
	or	#0x8, r0
.Lbuild_cmd_clip_v0:
	mov	r0, r9
	tst	#0x1, r0
	bt	.Lbuild_cmd_clip_v1
	and	#0xa, r0
	cmp/eq	#10, r0
	bt	.Lbuild_cmd_v0_use_v2
	tst	#0x8, r0
	bt	.Lbuild_cmd_v0_check_v1
	bra	.Lbuild_cmd_v0_clip_call
	mov.l	@(44, r14), r5
.Lbuild_cmd_v0_check_v1:
	tst	#0x2, r0
	bt	.Lbuild_cmd_v0_use_v2
	bra	.Lbuild_cmd_v0_clip_call
	mov.l	@(52, r14), r5
.Lbuild_cmd_v0_use_v2:
	mov.l	@(48, r14), r5
.Lbuild_cmd_v0_clip_call:
	bsr	.Lclip_edge_entry
	mov.l	@(40, r14), r4
	mov	r9, r0
.Lbuild_cmd_clip_v1:
	tst	#0x2, r0
	bt	.Lbuild_cmd_clip_v2
	and	#0x5, r0
	cmp/eq	#5, r0
	bt	.Lbuild_cmd_v1_use_v3
	tst	#0x1, r0
	bt	.Lbuild_cmd_v1_check_v2
	bra	.Lbuild_cmd_v1_clip_call
	mov.l	@(48, r14), r5
.Lbuild_cmd_v1_check_v2:
	tst	#0x4, r0
	bt	.Lbuild_cmd_v1_use_v3
	bra	.Lbuild_cmd_v1_clip_call
	mov.l	@(40, r14), r5
.Lbuild_cmd_v1_use_v3:
	mov.l	@(52, r14), r5
.Lbuild_cmd_v1_clip_call:
	bsr	.Lclip_edge_entry
	mov.l	@(44, r14), r4
	mov	r9, r0
.Lbuild_cmd_clip_v2:
	tst	#0x4, r0
	bt	.Lbuild_cmd_clip_v3
	and	#0xa, r0
	cmp/eq	#10, r0
	bt	.Lbuild_cmd_v2_use_v0
	tst	#0x2, r0
	bt	.Lbuild_cmd_v2_check_v3
	bra	.Lbuild_cmd_v2_clip_call
	mov.l	@(52, r14), r5
.Lbuild_cmd_v2_check_v3:
	tst	#0x8, r0
	bt	.Lbuild_cmd_v2_use_v0
	bra	.Lbuild_cmd_v2_clip_call
	mov.l	@(44, r14), r5
.Lbuild_cmd_v2_use_v0:
	mov.l	@(40, r14), r5
.Lbuild_cmd_v2_clip_call:
	bsr	.Lclip_edge_entry
	mov.l	@(48, r14), r4
	mov	r9, r0
.Lbuild_cmd_clip_v3:
	tst	#0x8, r0
	bt	.Lbuild_cmd_done
	and	#0x5, r0
	cmp/eq	#5, r0
	bt	.Lbuild_cmd_v3_use_v1
	tst	#0x4, r0
	bt	.Lbuild_cmd_v3_check_v0
	bra	.Lbuild_cmd_v3_clip_call
	mov.l	@(40, r14), r5
.Lbuild_cmd_v3_check_v0:
	tst	#0x1, r0
	bt	.Lbuild_cmd_v3_use_v1
	bra	.Lbuild_cmd_v3_clip_call
	mov.l	@(48, r14), r5
.Lbuild_cmd_v3_use_v1:
	mov.l	@(44, r14), r5
.Lbuild_cmd_v3_clip_call:
	bsr	.Lclip_edge_entry
	mov.l	@(52, r14), r4
.Lbuild_cmd_done:
	lds.l	@r15+, pr
	mov.l	@r15+, r13
	mov.l	@r15+, r12
	mov.l	@r15+, r11
	mov.l	@r15+, r10
	mov.l	@r15+, r9
	rts
	mov.l	@r15+, r8

	.global _aaa_update_vertex_bounds
_aaa_update_vertex_bounds:
.Lupdate_bounds_entry:
	mov.w	@r4+, r0
	mov.w	@r5, r1
	cmp/gt	r0, r1
	bt	.Lupdate_bounds_set_min_x
	mov.w	@r6, r2
	cmp/gt	r2, r0
	bf	.Lupdate_bounds_check_y
	bra	.Lupdate_bounds_check_y
	mov.w	r0, @r6
.Lupdate_bounds_set_min_x:
	mov.w	r0, @r5
.Lupdate_bounds_check_y:
	add	#2, r5
	add	#2, r6
	mov.w	@r4, r0
	mov.w	@r5, r1
	cmp/gt	r0, r1
	bt	.Lupdate_bounds_set_min_y
	mov.w	@r6, r2
	cmp/gt	r2, r0
	bf	.Lupdate_bounds_done
	bra	.Lupdate_bounds_done
	mov.w	r0, @r6
.Lupdate_bounds_set_min_y:
	mov.w	r0, @r5
.Lupdate_bounds_done:
	rts
	nop
	nop
	nop
	nop
	nop
	nop
	nop

	.global _aaa_write_command_fields
_aaa_write_command_fields:
.Lwrite_cmd_entry:
	mov.w	@(0, r12), r0
	mov.l	@(0, r14), r8
	mov.l	@(28, r14), r9
	and	#0xf, r0
	tst	r0, r0
	bt	.Lwrite_cmd_textured
	mov	#2, r1
	cmp/eq	r1, r0
	bt	.Lwrite_cmd_textured
	mov.w	r0, @(0, r9)
	mov.w	@(2, r12), r0
	mov.l	.Lpoly_default_draw_mode, r1
	or	r0, r1
	mov.l	.Lwrite_bucket_select, r0
	mov	#56, r2
	or	r0, r2
	mov.w	@(6, r8), r0
	not	r2, r2
	or	r1, r0
	and	r2, r0
	mov.w	r0, @(4, r9)
	mov.w	@(4, r12), r0
	mov	r0, r1
	mov.w	@(4, r8), r0
	add	r1, r0
	bra	.Lwrite_cmd_common_fields
	mov.w	r0, @(6, r9)
.Lwrite_cmd_textured:
	mov.w	@(6, r12), r0
	mov.l	.Lspr_characters_uncached, r7
	mov	r0, r6
	mov.w	@(2, r8), r0
	add	r0, r6
	shll	r6
	add	r6, r7
	shll	r6
	add	r6, r7
	mov.w	@(2, r12), r0
	mov.l	.Lcolor_mode_clear_mask, r2
	mov.w	@r7+, r1
	and	r2, r0
	mov.l	.Lwrite_bucket_select, r6
	or	r0, r1
	mov.w	@(6, r8), r0
	or	r6, r1
	or	r0, r1
	mov.w	@(4, r12), r0
	mov	r0, r2
	mov.w	@(4, r8), r0
	add	r0, r2
	mov	r1, r0
	and	#0x38, r0
	cmp/eq	#8, r0
	bf	.Lwrite_cmd_store_header
	mov.l	.Lpalette_link, r3
	shll2	r2
	mov.w	@r3, r0
	add	r0, r2
.Lwrite_cmd_store_header:
	mov.w	@(0, r12), r0
	mov	#2, r3
	and	#0x30, r0
	or	r0, r3
	mov.w	@r7+, r4
	mov.w	@r7+, r5
	mov	#12, r6
	add	r9, r6
	mov.w	r5, @-r6
	mov.w	r4, @-r6
	mov.w	r2, @-r6
	mov.w	r1, @-r6
	add	#-2, r6
	mov.w	r3, @-r6
	mov.l	.Lwrite_clip_min_x, r2
	mov.l	.Lwrite_clip_max_x, r3
	mov.w	@r2, r2
	mov.w	@r3, r3
	mov.l	@(40, r14), r0
	add	#12, r0
	mov.w	@r0, r1
	mov.w	@(2, r0), r0
	cmp/gt	r1, r2
	bt.s	.Lwrite_cmd_flip_winding
	cmp/gt	r3, r1
	bt.s	.Lwrite_cmd_flip_winding
	mov.l	.Lwrite_clip_min_y, r2
	mov.l	.Lwrite_clip_max_y, r3
	mov.w	@r2, r2
	mov.w	@r3, r3
	cmp/gt	r0, r2
	bt.s	.Lwrite_cmd_flip_winding
	cmp/gt	r3, r0
	bf	.Lwrite_cmd_common_fields
.Lwrite_cmd_flip_winding:
	mov.w	@(30, r9), r0
	mov.l	.Lwrite_winding_flip_flag, r1
	or	r1, r0
	mov.w	r0, @(30, r9)
	mov.w	@(0, r9), r0
	xor	#0x30, r0
	mov.w	r0, @(0, r9)
.Lwrite_cmd_common_fields:
	mov	#0, r0
	mov.w	r0, @(2, r9)
	mov.l	r0, @(52, r9)
	mov	#72, r7
	add	r14, r7
	mov.l	@r7, r1
	mov	#68, r7
	add	r14, r7
	mov.l	@r7, r2
	mov.l	r1, @(32, r9)
	mov.l	r2, @(36, r9)
	mov.w	@(30, r9), r0
	mov.l	.Lwrite_winding_flip_flag, r1
	tst	r0, r1
	bt	.Lwrite_cmd_coords_unflipped
	mov.l	@(40, r14), r7
	mov	#12, r0
	add	r0, r7
	mov.l	@r7, r1
	mov.l	@(44, r14), r7
	mov.l	r1, @(20, r9)
	add	r0, r7
	mov.l	@r7, r1
	mov.l	@(48, r14), r7
	mov.l	r1, @(24, r9)
	add	r0, r7
	mov.l	@r7, r1
	mov.l	@(52, r14), r7
	mov.l	r1, @(12, r9)
	add	r0, r7
	mov.l	@r7, r1
	rts
	mov.l	r1, @(16, r9)
.Lwrite_cmd_coords_unflipped:
	mov.l	@(40, r14), r7
	mov	#12, r0
	add	r0, r7
	mov.l	@r7, r1
	mov.l	@(44, r14), r7
	mov.l	r1, @(12, r9)
	add	r0, r7
	mov.l	@r7, r1
	mov.l	@(48, r14), r7
	mov.l	r1, @(16, r9)
	add	r0, r7
	mov.l	@r7, r1
	mov.l	@(52, r14), r7
	mov.l	r1, @(20, r9)
	add	r0, r7
	mov.l	@r7, r1
	rts
	mov.l	r1, @(24, r9)
	nop
	nop
	nop
.Lspr_characters_uncached:
	.long	_g_spr_characters + 0x20000000
.Lpalette_link:
	.long	_g_spr_palette_link
.Lwrite_clip_min_x:
	.long	_g_aaa_clip_min_x
.Lwrite_clip_max_x:
	.long	_g_aaa_clip_max_x
.Lwrite_clip_min_y:
	.long	_g_aaa_clip_min_y
.Lwrite_clip_max_y:
	.long	_g_aaa_clip_max_y
.Lpoly_default_draw_mode:
	.long	0x000000c0
.Lwrite_bucket_select:
	.long	COMMAND_BUCKET_SELECT
	.long	COMMAND_PRECLIP_DISABLE
	.long	~COMMAND_PRECLIP_DISABLE
.Lcolor_mode_clear_mask:
	.long	~0x38
.Lwrite_winding_flip_flag:
	.long	0x00008000

/* First render worker entry. Both workers allocate a persistent frame
 * and use r14 to pass it to the shared command builder. */
	.global _aaa_render_worker_a
_aaa_render_worker_a:
	mov.l	.Lworker_a_frame_size, r0
	sub	r0, r15
	mov	r15, r14
.Lworker_a:
	mov.l	.Lworker_a_wait_sem, r0
	jsr	@r0
	mov	#3, r4
	mov.l	.Lworker_a_lock, r0
	mov	#127, r5
	mov	#1, r13
	jsr	@r0
	mov	r13, r4
	mov.l	.Lworker_a_cmd_cursor, r1
	mov.l	.Lworker_a_uncached, r2
	mov.l	@r1, r0
	mov	r0, r9
	or	r2, r9
	add	#80, r0
	mov.l	r0, @r1
	mov.l	.Lworker_a_unlock, r0
	mov.l	@(8, r9), r10
	jsr	@r0
	mov	r13, r4
	tst	r10, r10
	bf	.Lworker_a_process_node
	bra	.Lworker_a_finish_job
	nop
.Lworker_a_process_node:
	mov.l	.Lworker_a_frame_matrix, r11
	add	r14, r11
	mov.l	.Lworker_a_set_scale, r0
	mov	#60, r1
	add	r9, r1
	mov.l	@(0, r1), r4
	mov.l	@(4, r1), r5
	mov.l	@(8, r1), r6
	jsr	@r0
	mov	r11, r7
	mov	#12, r5
	mov.l	.Lworker_a_compose_affine, r0
	add	r9, r5
	mov	r11, r4
	jsr	@r0
	mov	r4, r6
	mov	r9, r4
	mov.l	.Lworker_a_projected_verts, r6
	bsr	.Lproject_verts_entry
	mov	r11, r5
	mov	#12, r4
	add	r9, r4
	mov.l	@r4, r0
	mov.l	@(16, r4), r1
	mov.l	r0, @r11
	mov.l	r1, @(16, r11)
	mov.l	@(32, r4), r0
	mov.l	r0, @(32, r11)
	mov.l	@(12, r4), r0
	mov.l	@(24, r4), r1
	mov.l	@(4, r4), r2
	mov.l	@(28, r4), r3
	mov.l	@(8, r4), r6
	mov.l	@(20, r4), r7
	mov.l	r0, @(4, r11)
	mov.l	r1, @(8, r11)
	mov.l	r2, @(12, r11)
	mov.l	r3, @(20, r11)
	mov.l	r6, @(24, r11)
	mov.l	r7, @(28, r11)
	mov	#56, r4
	mov.l	.Lworker_a_view_node, r5
	mov	#12, r6
	mov.l	.Lworker_a_frame_result, r12
	add	r14, r4
	add	r6, r5
	add	r9, r6
	add	r14, r12
	mov.l	@(36, r6), r1
	mov.l	@(36, r5), r0
	neg	r1, r1
	mov.l	r1, @(0, r12)
	add	r1, r0
	mov.l	r0, @(0, r4)
	mov.l	@(40, r6), r1
	mov.l	@(40, r5), r0
	neg	r1, r1
	mov.l	r1, @(4, r12)
	add	r1, r0
	mov.l	r0, @(4, r4)
	mov.l	@(44, r6), r1
	mov.l	@(44, r5), r0
	neg	r1, r1
	mov.l	r1, @(8, r12)
	add	r1, r0
	mov.l	r0, @(8, r4)
	mov.l	.Lworker_a_transform_dir, r13
	mov	r4, r6
	jsr	@r13
	mov	r11, r5
	mov	r12, r4
	mov	r11, r5
	jsr	@r13
	mov	r4, r6
	mov.l	r9, @(0, r14)
	mov.l	@(8, r9), r1
	mov.l	@(4, r1), r0
	mov.l	@(12, r1), r11
	mov.l	r0, @(4, r14)
	mov.l	@(20, r1), r12
	mov	#72, r0
	mov.l	@(r0, r9), r2
	tst	r2, r2
	bt	.Lworker_a_mesh_colors
	bra	.Lworker_a_setup_gouraud
	mov	r2, r13
.Lworker_a_mesh_colors:
	mov.l	@(24, r1), r13
.Lworker_a_setup_gouraud:
	mov	#78, r0
	mov	#0, r2
	mov.l	.Lworker_a_default_depth_mode, r3
	mov.l	r2, @(32, r14)
	mov.w	r3, @(r0, r14)
	mov.l	.Lworker_a_preclip_disable, r2
	mov.w	@(0, r12), r0
	tst	r2, r0
	bf	.Lworker_a_load_normals
	mov	#0, r0
	bra	.Lworker_a_start_polys
	mov	r0, r10
.Lworker_a_load_normals:
	mov.l	@(28, r1), r0
	mov.l	@(32, r1), r10
.Lworker_a_start_polys:
	mov.l	r0, @(20, r14)
	mov.w	@(16, r1), r0
	mov	r0, r8
.Ltransform_a:
	mov.l	r8, @-r15
	mov.w	@(0, r12), r0
	mov.l	.Lworker_a_double_sided_flag, r3
	tst	r3, r0
	bf	.Lworker_a_fetch_verts
	mov.l	.Lworker_a_frame_vector, r1
	mov.l	.Lworker_a_frame_result, r2
	add	r14, r1
	add	r14, r2
	mov.w	@(12, r11), r0
	mov.l	@(4, r14), r3
	shll2	r0
	mov	r0, r4
	shll	r0
	add	r4, r0
	add	r0, r3
	clrmac
	mov	#0, r6
	add	r11, r6
	mov.l	@r2, r4
	mov.l	@r3, r0
	mov.l	@(4, r2), r5
	sub	r0, r4
	mov.l	r4, @r1
	mac.l	@r6+, @r1+
	mov.l	@(4, r3), r0
	mov.l	@(8, r2), r4
	sub	r0, r5
	mov.l	@(8, r3), r0
	mov.l	r5, @r1
	mac.l	@r6+, @r1+
	sub	r0, r4
	mov.l	r4, @r1
	mac.l	@r6+, @r1+
	sts	mach, r1
	sts	mach, r0
	xtrct	r1, r0
	cmp/pz	r0
	bt	.Lworker_a_fetch_verts
	bra	.Lworker_a_next_poly
	nop
.Lworker_a_fetch_verts:
	mov	#12, r0
	add	r11, r0
	mov.w	@r0+, r1
	mov.w	@r0+, r2
	mov.w	@r0+, r3
	mov.w	@r0+, r4
	mov.l	.Lworker_a_projected_verts, r5
	shll2	r1
	shll2	r1
	shll	r1
	shll2	r2
	shll2	r2
	shll	r2
	shll2	r3
	shll2	r3
	shll	r3
	shll2	r4
	shll2	r4
	shll	r4
	add	r5, r1
	add	r5, r2
	add	r5, r3
	add	r5, r4
	mov.l	r1, @(40, r14)
	mov.l	r2, @(44, r14)
	mov.l	r3, @(48, r14)
	mov.l	r4, @(52, r14)
	mov	#28, r0
	mov.w	@(r0, r1), r5
	mov.w	@(r0, r2), r6
	mov.w	@(r0, r3), r7
	mov.w	@(r0, r4), r1
	mov	r5, r2
	and	r6, r2
	and	r7, r2
	mov	#63, r3
	and	r1, r2
	tst	r3, r2
	bt	.Lworker_a_check_near_clip
	bra	.Lworker_a_next_poly
	nop
.Lworker_a_check_near_clip:
	mov	r5, r2
	or	r6, r2
	or	r7, r2
	mov	#1, r3
	or	r1, r2
	tst	r3, r2
	bt	.Lworker_a_compute_bounds
	bsr	.Lbuild_cmd_entry
	nop
.Lworker_a_compute_bounds:
	mov.l	@(40, r14), r1
	add	#12, r1
	mov.w	@r1+, r2
	mov.w	@r1, r0
	mov	#72, r1
	add	r14, r1
	mov.w	r2, @r1
	mov.w	r0, @(2, r1)
	mov	#68, r1
	add	r14, r1
	mov.w	r2, @r1
	mov.w	r0, @(2, r1)
	mov.l	@(44, r14), r1
	mov	#12, r4
	mov	#72, r5
	mov	#68, r6
	add	r14, r5
	add	r14, r6
	bsr	.Lupdate_bounds_entry
	add	r1, r4
	mov.l	@(48, r14), r1
	mov	#12, r4
	mov	#72, r5
	mov	#68, r6
	add	r14, r5
	add	r14, r6
	bsr	.Lupdate_bounds_entry
	add	r1, r4
	mov.l	@(52, r14), r1
	mov	#12, r4
	mov	#72, r5
	mov	#68, r6
	add	r14, r5
	add	r14, r6
	bsr	.Lupdate_bounds_entry
	add	r1, r4
	mov	#72, r0
	mov.w	@(r0, r14), r1
	mov	#68, r0
	mov.w	@(r0, r14), r2
	mov	#74, r0
	mov.w	@(r0, r14), r3
	mov	#70, r0
	mov.w	@(r0, r14), r4
	mov.l	.Lworker_a_clip_min_x, r0
	mov.l	.Lworker_a_clip_max_x, r7
	mov.w	@r0, r5
	mov.w	@r7, r6
	cmp/gt	r2, r5
	bt	.Lworker_a_next_poly
	cmp/gt	r6, r1
	bt	.Lworker_a_next_poly
	mov.l	.Lworker_a_clip_min_y, r0
	mov.l	.Lworker_a_clip_max_y, r7
	mov.w	@r0, r5
	mov.w	@r7, r6
	cmp/gt	r4, r5
	bt	.Lworker_a_next_poly
	cmp/gt	r6, r3
	bt	.Lworker_a_next_poly
	mov.l	.Lworker_a_lock, r0
	mov	#6, r4
	jsr	@r0
	mov	#127, r5
	mov.l	.Lworker_a_spr_cmd_cursor, r0
	mov.l	.Lworker_a_spr_cmd_limit, r1
	mov.l	@r0, r2
	mov.l	@r1, r3
	cmp/hs	r2, r3
	bf	.Lworker_a_cmd_pool_full
	mov.l	r2, @(28, r14)
	add	#60, r2
	mov.l	r2, @r0
	mov.l	.Lworker_a_unlock, r0
	jsr	@r0
	mov	#6, r4
	mov.w	@(0, r12), r0
	mov.l	.Lworker_a_depth_mask, r2
	and	r0, r2
	mov	#76, r0
	mov.w	r2, @(r0, r14)
	bsr	.Lqueue_master_entry
	nop
	bsr	.Lwrite_cmd_entry
	nop
	mov.l	.Lworker_b_select_shading, r0
	jsr	@r0
	mov	r14, r4
	mov.l	@(28, r14), r1
	mov	#76, r0
	mov.l	r1, @(32, r14)
	mov.w	@(r0, r14), r1
	mov	#78, r0
	bra	.Lworker_a_next_poly
	mov.w	r1, @(r0, r14)
.Lworker_a_cmd_pool_full:
	mov.l	.Lworker_a_unlock, r0
	jsr	@r0
	mov	#6, r4
.Lworker_a_next_poly:
	add	#20, r11
	add	#8, r12
	tst	r13, r13
	bt	.Lworker_a_advance_intensity
	add	#4, r13
.Lworker_a_advance_intensity:
	tst	r10, r10
	bt	.Lworker_a_poly_loop_tail
	add	#4, r10
.Lworker_a_poly_loop_tail:
	mov.l	@r15+, r8
	dt	r8
	bt	.Lworker_a_finish_job
	mov.l	.Lworker_a_transform_target, r0
	jmp	@r0
	nop
.Lworker_a_finish_job:
	mov.l	.Lworker_a_lock, r0
	mov	#4, r4
	jsr	@r0
	mov	#127, r5
	mov.l	.Lworker_b_render_sync, r1
	mov.w	@r1, r0
	add	#-1, r0
	extu.w	r0, r0
	cmp/pl	r0
	bt.s	.Lworker_a_release_sync
	mov.w	r0, @r1
	mov.l	.Lworker_a_wake_one, r1
	jsr	@r1
	mov	#5, r4
.Lworker_a_release_sync:
	mov.l	.Lworker_a_unlock, r1
	jsr	@r1
	mov	#4, r4
	mov.l	.Lworker_b_signal_sem, r1
	jsr	@r1
	mov	#2, r4
	mov.l	.Lworker_a_loop_target, r0
	jmp	@r0
	nop
	nop
	nop
	nop
	nop
.Lworker_a_clip_min_x:
	.long	_g_aaa_clip_min_x
.Lworker_a_clip_max_x:
	.long	_g_aaa_clip_max_x
.Lworker_a_clip_min_y:
	.long	_g_aaa_clip_min_y
.Lworker_a_clip_max_y:
	.long	_g_aaa_clip_max_y
.Lworker_a_uncached:
	.long	UNCACHED
.Lworker_a_cmd_cursor:
	.long	_g_aaa_command_cursor + 0x20000000
.Lworker_a_frame_size:
	.long	WORKER_FRAME_SIZE
.Lworker_a_view_node:
	.long	_g_aaa_view_node
.Lworker_a_spr_cmd_cursor:
	.long	_g_spr_command_cursor + UNCACHED
.Lworker_a_spr_cmd_limit:
	.long	_g_spr_command_limit + UNCACHED
.Lworker_a_default_depth_mode:
	.long	512
.Lworker_a_preclip_disable:
	.long	COMMAND_PRECLIP_DISABLE
.Lworker_a_double_sided_flag:
	.long	0x00000040
.Lworker_a_depth_mask:
	.long	DEPTH_MASK
.Lworker_a_projected_verts:
	.long	_g_aaa_master_projected_vertices
.Lworker_a_frame_matrix:
	.long	FRAME_MATRIX
.Lworker_a_frame_vector:
	.long	FRAME_VECTOR
.Lworker_a_frame_result:
	.long	FRAME_RESULT
.Lworker_a_transform_target:
	.long	.Ltransform_a
.Lworker_a_loop_target:
	.long	.Lworker_a
.Lworker_a_wait_sem:
	.long	_TASK_WaitSemaphore
.Lworker_a_lock:
	.long	_TASK_Lock
.Lworker_a_unlock:
	.long	_TASK_Unlock
.Lworker_a_wake_one:
	.long	_TASK_WakeOne
	.long	_TASK_Dispatch
.Lworker_a_set_scale:
	.long	_MTH_SetScale
.Lworker_a_compose_affine:
	.long	_MTH_ComposeAffine
.Lworker_a_transform_dir:
	.long	_MTH_TransformDirection

/* Second render worker entry. */
	.global _aaa_render_worker_b
_aaa_render_worker_b:
	mov.l	.Lworker_b_frame_size, r0
	sub	r0, r15
	mov	r15, r14
.Lworker_b:
	mov.l	.Lworker_b_wait_sem, r0
	jsr	@r0
	mov	#3, r4
	mov.l	.Lworker_b_lock_retry, r0
	mov	#127, r5
	mov	#1, r13
	jsr	@r0
	mov	r13, r4
	mov.l	.Lworker_b_cmd_cursor, r1
	mov.l	.Lworker_b_uncached, r2
	mov.l	@r1, r0
	mov	r0, r9
	or	r2, r9
	add	#80, r0
	mov.l	r0, @r1
	mov.l	.Lworker_b_unlock, r0
	mov.l	@(8, r9), r10
	jsr	@r0
	mov	r13, r4
	tst	r10, r10
	bf	.Lworker_b_process_node
	bra	.Lworker_b_finish_job
	nop
.Lworker_b_process_node:
	mov.l	.Lworker_b_frame_matrix, r11
	add	r14, r11
	mov.l	.Lworker_b_set_scale, r0
	mov	#60, r1
	add	r9, r1
	mov.l	@(0, r1), r4
	mov.l	@(4, r1), r5
	mov.l	@(8, r1), r6
	jsr	@r0
	mov	r11, r7
	mov	#12, r5
	mov.l	.Lworker_b_compose_affine, r0
	add	r9, r5
	mov	r11, r4
	jsr	@r0
	mov	r4, r6
	mov	r9, r4
	mov.l	.Lworker_b_projected_verts, r6
	bsr	.Lproject_verts_entry
	mov	r11, r5
	mov	#12, r4
	add	r9, r4
	mov.l	@r4, r0
	mov.l	@(16, r4), r1
	mov.l	r0, @r11
	mov.l	r1, @(16, r11)
	mov.l	@(32, r4), r0
	mov.l	r0, @(32, r11)
	mov.l	@(12, r4), r0
	mov.l	@(24, r4), r1
	mov.l	@(4, r4), r2
	mov.l	@(28, r4), r3
	mov.l	@(8, r4), r6
	mov.l	@(20, r4), r7
	mov.l	r0, @(4, r11)
	mov.l	r1, @(8, r11)
	mov.l	r2, @(12, r11)
	mov.l	r3, @(20, r11)
	mov.l	r6, @(24, r11)
	mov.l	r7, @(28, r11)
	mov	#56, r4
	mov.l	.Lworker_b_view_node, r5
	mov	#12, r6
	mov.l	.Lworker_b_frame_result, r12
	add	r14, r4
	add	r6, r5
	add	r9, r6
	add	r14, r12
	mov.l	@(36, r6), r1
	mov.l	@(36, r5), r0
	neg	r1, r1
	mov.l	r1, @(0, r12)
	add	r1, r0
	mov.l	r0, @(0, r4)
	mov.l	@(40, r6), r1
	mov.l	@(40, r5), r0
	neg	r1, r1
	mov.l	r1, @(4, r12)
	add	r1, r0
	mov.l	r0, @(4, r4)
	mov.l	@(44, r6), r1
	mov.l	@(44, r5), r0
	neg	r1, r1
	mov.l	r1, @(8, r12)
	add	r1, r0
	mov.l	r0, @(8, r4)
	mov.l	.Lworker_b_transform_dir, r13
	mov	r4, r6
	jsr	@r13
	mov	r11, r5
	mov	r12, r4
	mov	r11, r5
	jsr	@r13
	mov	r4, r6
	mov.l	r9, @(0, r14)
	mov.l	@(8, r9), r1
	mov.l	@(4, r1), r0
	mov.l	@(12, r1), r11
	mov.l	r0, @(4, r14)
	mov.l	@(20, r1), r12
	mov	#72, r0
	mov.l	@(r0, r9), r2
	tst	r2, r2
	bt	.Lworker_b_mesh_colors
	bra	.Lworker_b_setup_gouraud
	mov	r2, r13
.Lworker_b_mesh_colors:
	mov.l	@(24, r1), r13
.Lworker_b_setup_gouraud:
	mov	#78, r0
	mov	#0, r2
	mov.l	.Lworker_b_default_depth_mode, r3
	mov.l	r2, @(32, r14)
	mov.w	r3, @(r0, r14)
	mov.l	.Lworker_b_preclip_disable, r2
	mov.w	@(0, r12), r0
	tst	r2, r0
	bf	.Lworker_b_load_normals
	mov	#0, r0
	bra	.Lworker_b_start_polys
	mov	r0, r10
.Lworker_b_load_normals:
	mov.l	@(28, r1), r0
	mov.l	@(32, r1), r10
.Lworker_b_start_polys:
	mov.l	r0, @(20, r14)
	mov.w	@(16, r1), r0
	mov	r0, r8
.Ltransform_b:
	mov.l	r8, @-r15
	mov.w	@(0, r12), r0
	mov.l	.Lworker_b_double_sided_flag, r3
	tst	r3, r0
	bf	.Lworker_b_fetch_verts
	mov.l	.Lworker_b_frame_vector, r1
	mov.l	.Lworker_b_frame_result, r2
	add	r14, r1
	add	r14, r2
	mov.w	@(12, r11), r0
	mov.l	@(4, r14), r3
	shll2	r0
	mov	r0, r4
	shll	r0
	add	r4, r0
	add	r0, r3
	clrmac
	mov	#0, r6
	add	r11, r6
	mov.l	@r2, r4
	mov.l	@r3, r0
	mov.l	@(4, r2), r5
	sub	r0, r4
	mov.l	r4, @r1
	mac.l	@r6+, @r1+
	mov.l	@(4, r3), r0
	mov.l	@(8, r2), r4
	sub	r0, r5
	mov.l	@(8, r3), r0
	mov.l	r5, @r1
	mac.l	@r6+, @r1+
	sub	r0, r4
	mov.l	r4, @r1
	mac.l	@r6+, @r1+
	sts	mach, r1
	sts	mach, r0
	xtrct	r1, r0
	cmp/pz	r0
	bt	.Lworker_b_fetch_verts
	bra	.Lworker_b_next_poly
	nop
.Lworker_b_fetch_verts:
	mov	#12, r0
	add	r11, r0
	mov.w	@r0+, r1
	mov.w	@r0+, r2
	mov.w	@r0+, r3
	mov.w	@r0+, r4
	mov.l	.Lworker_b_projected_verts, r5
	shll2	r1
	shll2	r1
	shll	r1
	shll2	r2
	shll2	r2
	shll	r2
	shll2	r3
	shll2	r3
	shll	r3
	shll2	r4
	shll2	r4
	shll	r4
	add	r5, r1
	add	r5, r2
	add	r5, r3
	add	r5, r4
	mov.l	r1, @(40, r14)
	mov.l	r2, @(44, r14)
	mov.l	r3, @(48, r14)
	mov.l	r4, @(52, r14)
	mov	#28, r0
	mov.w	@(r0, r1), r5
	mov.w	@(r0, r2), r6
	mov.w	@(r0, r3), r7
	mov.w	@(r0, r4), r1
	mov	r5, r2
	and	r6, r2
	and	r7, r2
	mov.l	.Lworker_b_clip_flag_mask, r3
	and	r1, r2
	tst	r3, r2
	bt	.Lworker_b_check_near_clip
	bra	.Lworker_b_next_poly
	nop
.Lworker_b_check_near_clip:
	mov	r5, r2
	or	r6, r2
	or	r7, r2
	mov	#1, r3
	or	r1, r2
	tst	r3, r2
	bt	.Lworker_b_compute_bounds
	bsr	.Lbuild_cmd_entry
	nop
.Lworker_b_compute_bounds:
	mov.l	@(40, r14), r1
	add	#12, r1
	mov.w	@r1+, r2
	mov.w	@r1, r0
	mov	#72, r1
	add	r14, r1
	mov.w	r2, @r1
	mov.w	r0, @(2, r1)
	mov	#68, r1
	add	r14, r1
	mov.w	r2, @r1
	mov.w	r0, @(2, r1)
	mov.l	@(44, r14), r1
	mov	#12, r4
	mov	#72, r5
	mov	#68, r6
	add	r14, r5
	add	r14, r6
	bsr	.Lupdate_bounds_entry
	add	r1, r4
	mov.l	@(48, r14), r1
	mov	#12, r4
	mov	#72, r5
	mov	#68, r6
	add	r14, r5
	add	r14, r6
	bsr	.Lupdate_bounds_entry
	add	r1, r4
	mov.l	@(52, r14), r1
	mov	#12, r4
	mov	#72, r5
	mov	#68, r6
	add	r14, r5
	add	r14, r6
	bsr	.Lupdate_bounds_entry
	add	r1, r4
	mov	#72, r0
	mov.w	@(r0, r14), r1
	mov	#68, r0
	mov.w	@(r0, r14), r2
	mov	#74, r0
	mov.w	@(r0, r14), r3
	mov	#70, r0
	mov.w	@(r0, r14), r4
	mov.l	.Lworker_b_clip_min_x, r0
	mov.l	.Lworker_b_clip_max_x, r7
	mov.w	@r0, r5
	mov.w	@r7, r6
	cmp/gt	r2, r5
	bt	.Lworker_b_next_poly
	cmp/gt	r6, r1
	bt	.Lworker_b_next_poly
	mov.l	.Lworker_b_clip_min_y, r0
	mov.l	.Lworker_b_clip_max_y, r7
	mov.w	@r0, r5
	mov.w	@r7, r6
	cmp/gt	r4, r5
	bt	.Lworker_b_next_poly
	cmp/gt	r6, r3
	bt	.Lworker_b_next_poly
	mov.l	.Lworker_b_lock_retry, r0
	mov	#6, r4
	jsr	@r0
	mov	#127, r5
	mov.l	.Lqueue_spr_cmd_cursor, r0
	mov.l	.Lqueue_spr_cmd_limit, r1
	mov.l	@r0, r2
	mov.l	@r1, r3
	cmp/hs	r2, r3
	bf	.Lworker_b_cmd_pool_full
	mov.l	r3, @(28, r14)
	add	#-60, r3
	mov.l	r3, @r1
	mov.l	.Lworker_b_unlock, r0
	jsr	@r0
	mov	#6, r4
	mov.w	@(0, r12), r0
	mov.l	.Lworker_b_depth_mask, r2
	and	r0, r2
	mov	#76, r0
	mov.w	r2, @(r0, r14)
	bsr	.Lqueue_slave_entry
	nop
	bsr	.Lwrite_cmd_entry
	nop
	mov.l	.Lworker_b_select_shading, r0
	jsr	@r0
	mov	r14, r4
	mov.l	@(28, r14), r1
	mov	#76, r0
	mov.l	r1, @(32, r14)
	mov.w	@(r0, r14), r1
	mov	#78, r0
	bra	.Lworker_b_next_poly
	mov.w	r1, @(r0, r14)
.Lworker_b_cmd_pool_full:
	mov.l	.Lworker_b_unlock, r0
	jsr	@r0
	mov	#6, r4
.Lworker_b_next_poly:
	add	#20, r11
	add	#8, r12
	tst	r13, r13
	bt	.Lworker_b_advance_intensity
	add	#4, r13
.Lworker_b_advance_intensity:
	tst	r10, r10
	bt	.Lworker_b_poly_loop_tail
	add	#4, r10
.Lworker_b_poly_loop_tail:
	mov.l	@r15+, r8
	dt	r8
	bt	.Lworker_b_finish_job
	mov.l	.Lworker_b_transform_target, r0
	jmp	@r0
	nop
.Lworker_b_finish_job:
	mov.l	.Lworker_b_lock_retry, r0
	mov	#4, r4
	jsr	@r0
	mov	#127, r5
	mov.l	.Lworker_b_render_sync, r1
	mov.w	@r1, r0
	add	#-1, r0
	extu.w	r0, r0
	cmp/pl	r0
	bt.s	.Lworker_b_release_sync
	mov.w	r0, @r1
	mov.l	.Lworker_b_wake_one, r1
	jsr	@r1
	mov	#5, r4
.Lworker_b_release_sync:
	mov.l	.Lworker_b_unlock, r1
	jsr	@r1
	mov	#4, r4
	mov.l	.Lworker_b_signal_sem, r1
	jsr	@r1
	mov	#2, r4
	mov.l	.Lworker_b_loop_target, r0
	jmp	@r0
	nop
	nop
	nop
	nop
	nop
.Lworker_b_cmd_cursor:
	.long	_g_aaa_command_cursor + 0x20000000
.Lworker_b_frame_size:
	.long	WORKER_FRAME_SIZE
.Lworker_b_view_node:
	.long	_g_aaa_view_node
.Lworker_b_render_sync:
	.long	_g_aaa_render_sync + 0x20000000
.Lworker_b_select_shading:
	.long	.Lshade
.Lworker_b_clip_min_x:
	.long	_g_aaa_clip_min_x
.Lworker_b_clip_max_x:
	.long	_g_aaa_clip_max_x
.Lworker_b_clip_min_y:
	.long	_g_aaa_clip_min_y
.Lworker_b_clip_max_y:
	.long	_g_aaa_clip_max_y
.Lworker_b_uncached:
	.long	UNCACHED
.Lworker_b_default_depth_mode:
	.long	512
.Lworker_b_preclip_disable:
	.long	COMMAND_PRECLIP_DISABLE
.Lworker_b_double_sided_flag:
	.long	0x00000040
.Lworker_b_clip_flag_mask:
	.long	0x0000003f
.Lworker_b_depth_mask:
	.long	DEPTH_MASK
.Lworker_b_projected_verts:
	.long	_g_aaa_slave_projected_vertices
.Lworker_b_frame_matrix:
	.long	FRAME_MATRIX
.Lworker_b_frame_vector:
	.long	FRAME_VECTOR
.Lworker_b_frame_result:
	.long	FRAME_RESULT
.Lworker_b_transform_target:
	.long	.Ltransform_b
.Lworker_b_loop_target:
	.long	.Lworker_b
.Lworker_b_lock_retry:
	.long	_TASK_LockWithRetry
.Lworker_b_unlock:
	.long	_TASK_Unlock
.Lworker_b_wake_one:
	.long	_TASK_WakeOne
.Lworker_b_wait_sem:
	.long	_TASK_WaitSemaphore
.Lworker_b_signal_sem:
	.long	_TASK_SignalSemaphore
.Lworker_b_set_scale:
	.long	_MTH_SetScale
.Lworker_b_compose_affine:
	.long	_MTH_ComposeAffine
.Lworker_b_transform_dir:
	.long	_MTH_TransformDirection
	nop
	nop
	nop
	nop
	nop
	nop

	.global _aaa_set_command_depth
_aaa_set_command_depth:
.Lset_depth_entry:
	mov	#76, r0
	mov.w	@(r0, r14), r1
	mov.l	.Lqueue_depth_mode_mask, r0
	extu.w	r1, r1
	mov.l	@(40, r14), r2
	mov.l	@(44, r14), r3
	mov.l	@(48, r14), r4
	mov.l	@(52, r14), r5
	mov.l	@(8, r2), r2
	mov.l	@(8, r3), r3
	mov.l	@(8, r4), r4
	mov.l	@(8, r5), r5
	cmp/eq	r0, r1
	bf	.Lset_depth_find_min
	mov	#78, r0
	mov.w	@(r0, r14), r1
	extu.w	r1, r1
.Lset_depth_find_min:
	mov	r2, r0
	cmp/gt	r3, r0
	bf	.Lset_depth_min_v2
	mov	r3, r0
.Lset_depth_min_v2:
	cmp/gt	r4, r0
	bf	.Lset_depth_min_v3
	mov	r4, r0
.Lset_depth_min_v3:
	cmp/gt	r5, r0
	bf	.Lset_depth_find_max
	mov	r5, r0
.Lset_depth_find_max:
	mov.l	r0, @(44, r8)
	mov	r2, r0
	cmp/gt	r0, r3
	bf	.Lset_depth_max_v2
	mov	r3, r0
.Lset_depth_max_v2:
	cmp/gt	r0, r4
	bf	.Lset_depth_max_v3
	mov	r4, r0
.Lset_depth_max_v3:
	cmp/gt	r0, r5
	bf	.Lset_depth_select_mode
	mov	r5, r0
.Lset_depth_select_mode:
	mov.l	r0, @(48, r8)
	mov.l	.Lqueue_depth_mode_min, r0
	cmp/eq	r0, r1
	bf	.Lset_depth_check_max
	bra	.Lset_depth_store
	mov.l	@(44, r8), r2
.Lset_depth_check_max:
	mov.l	.Lqueue_depth_mode_max, r0
	cmp/eq	r0, r1
	bf	.Lset_depth_average_four
	bra	.Lset_depth_store
	mov.l	@(48, r8), r2
.Lset_depth_average_four:
	cmp/pz	r2
	movt	r1
	neg	r1, r1
	not	r1, r1
	cmp/pz	r3
	movt	r0
	neg	r0, r0
	not	r0, r0
	clrt
	addc	r3, r2
	addc	r0, r1
	cmp/pz	r4
	movt	r0
	neg	r0, r0
	not	r0, r0
	clrt
	addc	r4, r2
	addc	r0, r1
	cmp/pz	r5
	movt	r0
	neg	r0, r0
	not	r0, r0
	clrt
	addc	r5, r2
	addc	r0, r1
	shar	r1
	rotcr	r2
	shar	r1
	rotcr	r2
.Lset_depth_store:
	mov.w	@(0, r12), r0
	mov.l	r2, @(40, r8)
	rts
	mov.w	r0, @(30, r8)

	.global _aaa_queue_master_shaded_command
_aaa_queue_master_shaded_command:
.Lqueue_master_entry:
	mov.l	.Lmaster_shade_cursor, r1
	mov.l	@(28, r14), r8
	mov.l	@r1, r3
	mov.l	.Lshade_link, r2
	mov.l	r3, @(36, r14)
	add	#8, r3
	mov.l	.Lmaster_shade_count, r6
	mov.l	r3, @r1
	mov.w	@r6, r7
	mov.w	@r2, r0
	add	r7, r0
	mov.w	r0, @(28, r8)
	add	#1, r7
	mov.w	r7, @r6
	mov.l	.Lqueue_far_depth_scale, r1
	sts.l	pr, @-r15
	bsr	.Lset_depth_entry
	mov.l	@r1, r9
	lds.l	@r15+, pr
	mov	#76, r0
	mov.w	@(r0, r14), r1
	extu.w	r1, r1
	mov.l	.Lqueue_depth_mode_mask, r3
	cmp/eq	r1, r3
	bf.s	.Lqueue_master_bucket_index
	mov.l	@(32, r14), r1
	tst	r1, r1
	bt	.Lqueue_master_bucket_index
	rts
	mov.l	r8, @(52, r1)
.Lqueue_master_bucket_index:
	dmuls.l	r9, r2
	mov.w	@(30, r8), r0
	sts	mach, r1
	mov	r0, r2
	exts.w	r1, r0
	cmp/pz	r0
	bt	.Lqueue_master_clamp_hi
	bra	.Lqueue_master_select_table
	mov	#0, r0
.Lqueue_master_clamp_hi:
	mov.l	.Lqueue_bucket_max_index, r1
	cmp/gt	r1, r0
	bf	.Lqueue_master_select_table
	mov	r1, r0
.Lqueue_master_select_table:
	mov.l	.Lqueue_bucket_select_flag, r1
	tst	r1, r2
	bt	.Lqueue_master_select_b
	mov.l	.Lqueue_master_buckets_a, r7
	mov	#44, r5
	shll2	r0
	add	r0, r7
	mov	r5, r0
	mov.l	@(r0, r8), r9
.Lqueue_master_insert_a_loop:
	mov.l	@r7, r6
	mov	r5, r0
	tst	r6, r6
	bt	.Lqueue_master_link_node
	mov.l	@(r0, r6), r1
	cmp/gt	r1, r9
	bt.s	.Lqueue_master_insert_a_next
	cmp/eq	r1, r9
	bf.s	.Lqueue_master_link_node
	mov	#72, r2
	add	r14, r2
	mov.w	@r2+, r1
	mov	#68, r3
	add	r14, r3
	mov.w	@r3+, r0
	add	r0, r1
	mov	#32, r0
	mov.w	@(r0, r6), r4
	mov	#36, r0
	mov.w	@(r0, r6), r0
	add	r4, r0
	cmp/gt	r1, r0
	bt.s	.Lqueue_master_insert_a_next
	cmp/eq	r0, r1
	bf.s	.Lqueue_master_link_node
	mov.w	@r2, r1
	mov.w	@r3, r0
	add	r0, r1
	mov	#34, r0
	mov.w	@(r0, r6), r4
	mov	#38, r0
	mov.w	@(r0, r6), r0
	add	r4, r0
	cmp/gt	r1, r0
	bf.s	.Lqueue_master_link_node
.Lqueue_master_insert_a_next:
	mov	#56, r0
	add	r6, r0
	bra	.Lqueue_master_insert_a_loop
	mov	r0, r7
.Lqueue_master_select_b:
	mov.l	.Lqueue_master_buckets_b, r7
	mov	#40, r5
	shll2	r0
	add	r0, r7
	mov	r5, r0
	mov.l	@(r0, r8), r9
.Lqueue_master_insert_b_loop:
	mov.l	@r7, r6
	mov	r5, r0
	tst	r6, r6
	bt	.Lqueue_master_link_node
	mov.l	@(r0, r6), r1
	cmp/gt	r9, r1
	bt.s	.Lqueue_master_insert_b_next
	cmp/eq	r1, r9
	bf.s	.Lqueue_master_link_node
	mov	#72, r2
	add	r14, r2
	mov.w	@r2+, r1
	mov	#68, r3
	add	r14, r3
	mov.w	@r3+, r0
	add	r0, r1
	mov	#32, r0
	mov.w	@(r0, r6), r4
	mov	#36, r0
	mov.w	@(r0, r6), r0
	add	r4, r0
	cmp/gt	r0, r1
	bt.s	.Lqueue_master_insert_b_next
	cmp/eq	r0, r1
	bf.s	.Lqueue_master_link_node
	mov.w	@r2, r1
	mov.w	@r3, r0
	add	r0, r1
	mov	#34, r0
	mov.w	@(r0, r6), r4
	mov	#38, r0
	mov.w	@(r0, r6), r0
	add	r4, r0
	cmp/gt	r0, r1
	bf.s	.Lqueue_master_link_node
.Lqueue_master_insert_b_next:
	mov	#56, r0
	add	r6, r0
	bra	.Lqueue_master_insert_b_loop
	mov	r0, r7
.Lqueue_master_link_node:
	mov.l	r6, @(56, r8)
	rts
	mov.l	r8, @r7

	.global _aaa_queue_slave_shaded_command
_aaa_queue_slave_shaded_command:
.Lqueue_slave_entry:
	mov.l	.Lslave_shade_cursor, r1
	mov.l	@(28, r14), r8
	mov.l	@r1, r3
	mov.l	.Lshade_link, r2
	mov.l	r3, @(36, r14)
	add	#-8, r3
	mov.l	.Lslave_shade_count, r6
	mov.l	r3, @r1
	mov.w	@r6, r7
	mov.w	@r2, r0
	mov.l	.Lqueue_shade_capacity, r1
	sub	r7, r0
	add	r1, r0
	add	#-1, r0
	mov.w	r0, @(28, r8)
	add	#1, r7
	mov.w	r7, @r6
	mov.l	.Lqueue_far_depth_scale, r1
	sts.l	pr, @-r15
	bsr	.Lset_depth_entry
	mov.l	@r1, r9
	lds.l	@r15+, pr
	mov	#76, r0
	mov.w	@(r0, r14), r1
	extu.w	r1, r1
	mov.l	.Lqueue_depth_mode_mask, r3
	cmp/eq	r1, r3
	bf.s	.Lqueue_slave_bucket_index
	mov.l	@(32, r14), r1
	tst	r1, r1
	bt	.Lqueue_slave_bucket_index
	rts
	mov.l	r8, @(52, r1)
.Lqueue_slave_bucket_index:
	dmuls.l	r9, r2
	mov.w	@(30, r8), r0
	sts	mach, r1
	mov	r0, r2
	exts.w	r1, r0
	cmp/pz	r0
	bt	.Lqueue_slave_clamp_hi
	bra	.Lqueue_slave_select_table
	mov	#0, r0
.Lqueue_slave_clamp_hi:
	mov.l	.Lqueue_bucket_max_index, r1
	cmp/gt	r1, r0
	bf	.Lqueue_slave_select_table
	mov	r1, r0
.Lqueue_slave_select_table:
	mov.l	.Lqueue_bucket_select_flag, r1
	tst	r1, r2
	bt	.Lqueue_slave_select_a
	mov.l	.Lqueue_slave_buckets_b, r7
	mov	#44, r5
	shll2	r0
	add	r0, r7
	mov	r5, r0
	mov.l	@(r0, r8), r9
.Lqueue_slave_insert_b_loop:
	mov.l	@r7, r6
	mov	r5, r0
	tst	r6, r6
	bt	.Lqueue_slave_link_node
	mov.l	@(r0, r6), r1
	cmp/gt	r1, r9
	bt.s	.Lqueue_slave_insert_b_next
	cmp/eq	r1, r9
	bf.s	.Lqueue_slave_link_node
	mov	#72, r2
	add	r14, r2
	mov.w	@r2+, r1
	mov	#68, r3
	add	r14, r3
	mov.w	@r3+, r0
	add	r0, r1
	mov	#32, r0
	mov.w	@(r0, r6), r4
	mov	#36, r0
	mov.w	@(r0, r6), r0
	add	r4, r0
	cmp/gt	r1, r0
	bt.s	.Lqueue_slave_insert_b_next
	cmp/eq	r0, r1
	bf.s	.Lqueue_slave_link_node
	mov.w	@r2, r1
	mov.w	@r3, r0
	add	r0, r1
	mov	#34, r0
	mov.w	@(r0, r6), r4
	mov	#38, r0
	mov.w	@(r0, r6), r0
	add	r4, r0
	cmp/gt	r1, r0
	bf.s	.Lqueue_slave_link_node
.Lqueue_slave_insert_b_next:
	mov	#56, r0
	add	r6, r0
	bra	.Lqueue_slave_insert_b_loop
	mov	r0, r7
.Lqueue_slave_select_a:
	mov.l	.Lqueue_slave_buckets_a, r7
	mov	#40, r5
	shll2	r0
	add	r0, r7
	mov	r5, r0
	mov.l	@(r0, r8), r9
.Lqueue_slave_insert_a_loop:
	mov.l	@r7, r6
	mov	r5, r0
	tst	r6, r6
	bt	.Lqueue_slave_link_node
	mov.l	@(r0, r6), r1
	cmp/gt	r9, r1
	bt.s	.Lqueue_slave_insert_a_next
	cmp/eq	r9, r1
	bf.s	.Lqueue_slave_link_node
	mov	#72, r2
	add	r14, r2
	mov.w	@r2+, r1
	mov	#68, r3
	add	r14, r3
	mov.w	@r3+, r0
	add	r0, r1
	mov	#32, r0
	mov.w	@(r0, r6), r4
	mov	#36, r0
	mov.w	@(r0, r6), r0
	add	r4, r0
	cmp/gt	r0, r1
	bt.s	.Lqueue_slave_insert_a_next
	cmp/eq	r0, r1
	bf.s	.Lqueue_slave_link_node
	mov.w	@r2, r1
	mov.w	@r3, r0
	add	r0, r1
	mov	#34, r0
	mov.w	@(r0, r6), r4
	mov	#38, r0
	mov.w	@(r0, r6), r0
	add	r4, r0
	cmp/gt	r0, r1
	bf.s	.Lqueue_slave_link_node
.Lqueue_slave_insert_a_next:
	mov	#56, r0
	add	r6, r0
	bra	.Lqueue_slave_insert_a_loop
	mov	r0, r7
.Lqueue_slave_link_node:
	mov.l	r6, @(56, r8)
	rts
	mov.l	r8, @r7
	nop
	nop
	nop
	nop
	nop
.Lqueue_spr_cmd_cursor:
	.long	_g_spr_command_cursor + UNCACHED
.Lqueue_spr_cmd_limit:
	.long	_g_spr_command_limit + UNCACHED
.Lqueue_bucket_max_index:
	.long	0x000000ff
.Lqueue_depth_mode_min:
	.long	0x00000000
.Lqueue_depth_mode_max:
	.long	DEPTH_MAX
.Lqueue_depth_mode_mask:
	.long	DEPTH_MASK
.Lqueue_bucket_select_flag:
	.long	COMMAND_BUCKET_SELECT
.Lqueue_shade_capacity:
	.long	SHADE_CAPACITY
.Lshade_link:
	.long	_g_spr_shade_link
.Lqueue_far_depth_scale:
	.long	_g_aaa_far_depth_scale
.Lmaster_shade_cursor:
	.long	_g_spr_shade_cursor
.Lmaster_shade_count:
	.long	_g_spr_shade_count
.Lqueue_master_buckets_b:
	.long	_g_aaa_master_buckets_b
.Lqueue_master_buckets_a:
	.long	_g_aaa_master_buckets_a
.Lslave_shade_cursor:
	.long	_g_spr_shade_limit
.Lslave_shade_count:
	.long	_g_spr_slave_shade_count
.Lqueue_slave_buckets_a:
	.long	_g_aaa_slave_buckets_a
.Lqueue_slave_buckets_b:
	.long	_g_aaa_slave_buckets_b
