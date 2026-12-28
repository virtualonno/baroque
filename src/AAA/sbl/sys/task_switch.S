/* SH-2 task queues, slave startup and register context switches. */
	.text

	.equ	SH_CCR, 0xfffffe92
	.equ	SH_FTCSR, 0xfffffe11
	.equ	SH_BCR1, 0xffffffe0
	.equ	SH_IPRA, 0xfffffee2
	.equ	SH_IPRB, 0xfffffe60
	.equ	SH_TIER, 0xfffffe10
	.equ	SR_IMASK, 0xf0
	.equ	UNCACHED, 0x20000000
	.equ	NOTIFY_SLAVE, 0x21000000
	.equ	NOTIFY_MASTER, 0x21800000
	.equ	STACK_SIZE, 2048

/* The cache reset helper shares the first register pool. */
	.global _TASK_ResetCache
_TASK_ResetCache:
.Lreset_cache:
	mov.l	.Lccr, r1
	mov.b	@r1, r0
	or	#0x11, r0
	mov.b	r0, @r1
	mov	#8, r0
.Lcache_delay:
	dt	r0
	bf	.Lcache_delay
	rts
	nop

/* Acknowledge timer capture */
	.global _TASK_WaitCapture
_TASK_WaitCapture:
.Lwait_capture_entry:
	mov.l	.Lftcsr, r2
.Lwait_capture_poll:
	mov.b	@r2, r0
	tst	#0x80, r0
	bt	.Lwait_capture_poll
	mov	#0, r0
	rts
	mov.b	r0, @r2

/* Interrupt the other processor */
	.global _TASK_NotifyPeer
_TASK_NotifyPeer:
.Lnotify_peer:
	mov.l	.Lbcr1, r0
	mov.l	@r0, r1
	mov	#-128, r0
	shll8	r0
	extu.w	r0, r0
	tst	r0, r1
	bf	.Lnotify_peer_master
	mov.l	.Lnotify_slave, r1
	mov	#-1, r0
	mov.w	r0, @r1
	rts
	mov	#0, r0
.Lnotify_peer_master:
	mov.l	.Lnotify_master, r1
	mov	#-1, r0
	mov.w	r0, @r1
	rts
	mov	#0, r0

/* Load current task into r7. The queue helpers share this private calling
 * convention, not the C ABI's r0 return register. */
	.global _TASK_LoadCurrent
_TASK_LoadCurrent:
	mov.l	.Lbcr1, r0
	mov.l	@r0, r1
	mov	#-128, r0
	shll8	r0
	extu.w	r0, r0
	tst	r0, r1
	bf	.Lload_current_slave
	mov.l	.Lmaster_task, r0
	rts
	mov.l	@r0, r7
.Lload_current_slave:
	mov.l	.Lslave_task, r0
	rts
	mov.l	@r0, r7

/* Prepare callback stack and saved context */
	.global _TASK_SetupContext
_TASK_SetupContext:
	mov	r6, r0
	tst	#0x80, r0
	bt	.Lsetup_alloc_stack
	mov.l	.Lstack_cache_ram, r1
	bra	.Lsetup_init_frame
	nop
.Lsetup_alloc_stack:
	mov.b	@(0, r7), r0
	extu.b	r0, r0
	add	#2, r0
	mov.l	.Lstack_size, r1
	mul.l	r0, r1
	sts	macl, r0
	mov.l	.Lstack_base, r1
	add	r0, r1
.Lsetup_init_frame:
	mov	#104, r0
	mov.l	r1, @(r0, r7)
	mov.l	.Lstack_size, r0
	add	r0, r1
	mov	#0, r0
	mov.l	r0, @-r1
	mov.l	r4, @-r1
	mov.l	r5, @(40, r7)
	mov	r6, r0
	mov.b	r0, @(2, r7)
	mov	#0, r0
	mov.w	r0, @(4, r7)
	mov.l	r0, @(12, r7)
	bra	.Lmake_runnable
	mov.l	r1, @(20, r7)

/* Mark task runnable */
	.global _TASK_MakeRunnable
_TASK_MakeRunnable:
.Lmake_runnable:
	mov	#2, r0
	mov.b	r0, @(1, r7)
	mov	#0, r0
	mov.l	r0, @(12, r7)
	mov.l	r0, @(4, r7)
	mov.l	.Luncached, r0
	or	r7, r0
	mov.b	@(2, r0), r0
	and	#0x7f, r0
	cmp/eq	#1, r0
	bt	.Lrunnable_master
	cmp/eq	#2, r0
	bt	.Lrunnable_slave
	cmp/eq	#0, r0
	bt	.Lrunnable_shared
	cmp/eq	#3, r0
	bt	.Lrunnable_queue3
	mov.l	.Lfallback_lock, r1
	mov.l	.Lfallback_queue, r4
	bra	.Lrunnable_lock
	nop
.Lrunnable_master:
	mov.l	.Lmaster_lock, r1
	mov.l	.Lmaster_queue, r4
	bra	.Lrunnable_lock
	nop
.Lrunnable_slave:
	mov.l	.Lslave_lock, r1
	mov.l	.Lslave_queue, r4
	bra	.Lrunnable_lock
	nop
.Lrunnable_shared:
	mov.l	.Lshared_lock, r1
	mov.l	.Lshared_queue, r4
	bra	.Lrunnable_lock
	nop
.Lrunnable_queue3:
	mov.l	.Lqueue_three_lock, r1
	mov.l	.Lqueue_three, r4
.Lrunnable_lock:
	sts.l	pr, @-r15
.Lrunnable_lock_spin:
	tas.b	@r1
	bt	.Lrunnable_enqueue
	bsr	.Lwait_capture_entry
	nop
	bra	.Lrunnable_lock_spin
	nop
.Lrunnable_enqueue:
	bsr	.Lappend_queue
	nop
	lds.l	@r15+, pr
	mov	#0, r0
	bra	.Lnotify_peer
	mov.b	r0, @r1

/* Block current task */
	.global _TASK_BlockCurrent
_TASK_BlockCurrent:
	mov	#3, r0
	mov.b	r0, @(1, r7)
	mov	#0, r0
	bra	.Lappend_queue
	mov.l	r0, @(12, r7)

/* Update runnable state */
	.global _TASK_UpdateState
_TASK_UpdateState:
	mov.l	.Lfree_lock, r1
	sts.l	pr, @-r15
.Lupdate_lock_spin:
	tas.b	@r1
	bt	.Lupdate_push_free
	bsr	.Lwait_capture_entry
	nop
	bra	.Lupdate_lock_spin
	nop
.Lupdate_push_free:
	mov	#0, r0
	mov.l	.Lfree_queue, r4
	bsr	.Lpush_head
	mov.b	r0, @(1, r7)
	mov	#0, r0
	lds.l	@r15+, pr
	bra	.Lnotify_peer
	mov.b	r0, @r1

/* Select task */
	.global _TASK_Select
_TASK_Select:
	mov.l	.Lfree_lock, r3
	sts.l	pr, @-r15
.Lselect_lock_spin:
	tas.b	@r3
	bt	.Lselect_dequeue
	bsr	.Lwait_capture_entry
	nop
	bra	.Lselect_lock_spin
	nop
.Lselect_dequeue:
	mov.l	.Lfree_queue, r4
	bsr	.Ldequeue_head
	nop
	mov	r0, r2
	mov	#0, r0
	bsr	.Lnotify_peer
	mov.b	r0, @r3
	lds.l	@r15+, pr
	rts
	mov	r2, r0
.Lschedule_master:
	sts	pr, r14
.Lsched_m_retry:
	mov.l	.Lmaster_lock, r3
.Lsched_m_lock_master:
	tas.b	@r3
	bt	.Lsched_m_pop_master
	bsr	.Lwait_capture_entry
	nop
	bra	.Lsched_m_lock_master
	nop
.Lsched_m_pop_master:
	mov.l	.Lmaster_queue, r4
	bsr	.Ldequeue_head
	nop
	cmp/eq	#0, r0
	bf	.Lsched_m_found
	mov	#0, r1
	bsr	.Lnotify_peer
	mov.b	r1, @r3
	mov.l	.Lshared_lock, r3
.Lsched_m_lock_shared:
	tas.b	@r3
	bt	.Lsched_m_pop_shared
	bsr	.Lwait_capture_entry
	nop
	bra	.Lsched_m_lock_shared
	nop
.Lsched_m_pop_shared:
	mov.l	.Lshared_queue, r4
	bsr	.Ldequeue_head
	nop
	cmp/eq	#0, r0
	bf	.Lsched_m_found
	mov	#0, r1
	bsr	.Lnotify_peer
	mov.b	r1, @r3
	mov.l	.Lqueue_three_lock, r3
.Lsched_m_lock_q3:
	tas.b	@r3
	bt	.Lsched_m_pop_q3
	bsr	.Lwait_capture_entry
	nop
	bra	.Lsched_m_lock_q3
	nop
.Lsched_m_pop_q3:
	mov.l	.Lqueue_three, r4
	bsr	.Ldequeue_head
	nop
	cmp/eq	#0, r0
	bf	.Lsched_m_found
	mov	#0, r1
	bsr	.Lnotify_peer
	mov.b	r1, @r3
	bra	.Lsched_m_retry
	nop
.Lsched_m_found:
	mov	r0, r7
	mov	#0, r1
	bsr	.Lnotify_peer
	mov.b	r1, @r3
	mov	#1, r0
	lds	r14, pr
	rts
	mov.b	r0, @(1, r7)
.Lschedule_slave:
	sts	pr, r14
.Lsched_s_retry:
	mov.l	.Lslave_lock, r3
.Lsched_s_lock_slave:
	tas.b	@r3
	bt	.Lsched_s_pop_slave
	bsr	.Lwait_capture_entry
	nop
	bra	.Lsched_s_lock_slave
	nop
.Lsched_s_pop_slave:
	mov.l	.Lslave_queue, r4
	bsr	.Ldequeue_head
	nop
	cmp/eq	#0, r0
	bf	.Lsched_s_found
	mov	#0, r1
	bsr	.Lnotify_peer
	mov.b	r1, @r3
	mov.l	.Lshared_lock, r3
.Lsched_s_lock_shared:
	tas.b	@r3
	bt	.Lsched_s_pop_shared
	bsr	.Lwait_capture_entry
	nop
	bra	.Lsched_s_lock_shared
	nop
.Lsched_s_pop_shared:
	mov.l	.Lshared_queue, r4
	bsr	.Ldequeue_head
	nop
	cmp/eq	#0, r0
	bf	.Lsched_s_found
	mov	#0, r1
	bsr	.Lnotify_peer
	mov.b	r1, @r3
	mov.l	.Lfallback_lock, r3
.Lsched_s_lock_fb:
	tas.b	@r3
	bt	.Lsched_s_pop_fb
	bsr	.Lwait_capture_entry
	nop
	bra	.Lsched_s_lock_fb
	nop
.Lsched_s_pop_fb:
	mov.l	.Lfallback_queue, r4
	bsr	.Ldequeue_head
	nop
	cmp/eq	#0, r0
	bf	.Lsched_s_found
	mov	#0, r1
	bsr	.Lnotify_peer
	mov.b	r1, @r3
	bra	.Lsched_s_retry
	nop
.Lsched_s_found:
	mov	r0, r7
	mov	#0, r1
	bsr	.Lnotify_peer
	mov.b	r1, @r3
	mov	#1, r0
	lds	r14, pr
	rts
	mov.b	r0, @(1, r7)

/* Push at queue head */
	.global _TASK_PushHead
_TASK_PushHead:
.Lpush_head:
	mov.l	@(0, r4), r0
	cmp/eq	#0, r0
	bt	.Lpush_head_store
	mov.l	r0, @(12, r7)
.Lpush_head_store:
	rts
	mov.l	r7, @(0, r4)

/* Append to queue */
	.global _TASK_Append
_TASK_Append:
.Lappend_queue:
	mov.l	@(4, r4), r0
	cmp/eq	#0, r0
	bt.s	.Lappend_empty
	mov.l	r7, @(4, r4)
	rts
	mov.l	r7, @(12, r0)
.Lappend_empty:
	rts
	mov.l	r7, @(0, r4)

/* Remove queue head */
	.global _TASK_Dequeue
_TASK_Dequeue:
.Ldequeue_head:
	mov.l	@(0, r4), r0
	cmp/eq	#0, r0
	bt	.Ldequeue_done
	mov.l	.Luncached, r1
	or	r0, r1
	mov.l	@(12, r1), r1
	mov	#0, r2
	mov.l	r1, @(0, r4)
	cmp/eq	r2, r1
	bf	.Ldequeue_done
	mov.l	r1, @(4, r4)
.Ldequeue_done:
	rts
	nop
	nop
	nop
	nop
.Lccr:
	.long	SH_CCR
.Lstack_base:
	.long	_g_task_stack_base
.Lstack_size:
	.long	STACK_SIZE
.Lstack_cache_ram:
	.long	0xc0000000
.Lftcsr:
	.long	SH_FTCSR
.Lnotify_slave:
	.long	NOTIFY_SLAVE
.Lnotify_master:
	.long	NOTIFY_MASTER
.Lbcr1:
	.long	SH_BCR1
.Luncached:
	.long	UNCACHED
.Lmaster_task:
	.long	_g_task_master_current
.Lslave_task:
	.long	_g_task_slave_current
.Lfree_queue:
	.long	_g_task_queues + UNCACHED
.Lmaster_queue:
	.long	_g_task_queues + UNCACHED + 8
.Lslave_queue:
	.long	_g_task_queues + UNCACHED + 24
.Lshared_queue:
	.long	_g_task_queues + UNCACHED + 40
.Lqueue_three:
	.long	_g_task_queues + UNCACHED + 16
.Lfallback_queue:
	.long	_g_task_queues + UNCACHED + 32
.Lfree_lock:
	.long	_g_task_free_lock + UNCACHED
.Lmaster_lock:
	.long	_g_task_master_lock + UNCACHED
.Lslave_lock:
	.long	_g_task_slave_lock + UNCACHED
.Lshared_lock:
	.long	_g_task_shared_lock + UNCACHED
.Lqueue_three_lock:
	.long	_g_task_queue_three_lock + UNCACHED
.Lfallback_lock:
	.long	_g_task_fallback_lock + UNCACHED
	.global _TASK_SlaveEntry
_TASK_SlaveEntry:
.Lslave_entry:
	mov.l	.Linterrupt_mask, r1
	stc	sr, r0
	or	r1, r0
	ldc	r0, sr
	mov.l	.Lipra, r1
	mov	#0, r0
	mov.w	r0, @r1
	mov.l	.Liprb, r1
	mov	#0, r0
	mov.w	r0, @r1
	mov.l	.Ltier, r1
	mov.b	r0, @r1
	mov.l	.Lslave_stack, r0
	mov.l	@r0, r15
	mov.l	.Lslave_ccr, r1
	mov.l	.Lcache_reset, r2
	mov	#0, r0
	jsr	@r2
	mov.b	r0, @r1
	bra	.Lslave_idle_loop
	nop
.Lmaster_idle_loop:
	mov.l	.Lmaster_tail, r1
	mov.l	.Ldispatch, r3
	mov.l	@r1, r0
	cmp/eq	#0, r0
	bf	.Lmaster_idle_call
	mov.l	.Lshared_tail, r1
	mov.l	@r1, r0
	cmp/eq	#0, r0
	bf	.Lmaster_idle_call
	mov.l	.Lwait_capture, r3
.Lmaster_idle_call:
	jsr	@r3
	nop
	bra	.Lmaster_idle_loop
	nop
.Lslave_idle_loop:
	mov.l	.Lslave_tail, r1
	mov.l	.Ldispatch, r3
	mov.l	@r1, r0
	cmp/eq	#0, r0
	bf	.Lslave_idle_call
	mov.l	.Lshared_tail, r1
	mov.l	@r1, r0
	cmp/eq	#0, r0
	bf	.Lslave_idle_call
	mov.l	.Lwait_capture, r3
.Lslave_idle_call:
	jsr	@r3
	nop
	bra	.Lslave_idle_loop
	nop
	nop
	nop
	nop
	nop
	nop
	nop
	nop
.Linterrupt_mask:
	.long	SR_IMASK
.Lipra:
	.long	SH_IPRA
.Liprb:
	.long	SH_IPRB
.Ltier:
	.long	SH_TIER
.Lslave_ccr:
	.long	SH_CCR
.Lcache_reset:
	.long	.Lreset_cache
.Ldispatch:
	.long	_TASK_Dispatch
.Lwait_capture:
	.long	_TASK_WaitCapture
.Lmaster_tail:
	.long	_g_task_queues + UNCACHED + 12
.Lslave_tail:
	.long	_g_task_queues + UNCACHED + 28
.Lshared_tail:
	.long	_g_task_queues + UNCACHED + 44
.Lslave_stack:
	.long	_g_task_slave_context + 104
.Lswitch_master:
	tst	r7, r7
	bf	.Lswitch_m_save
	bra	.Lswitch_m_pick
	mov	r0, r1
.Lswitch_m_save:
	mov.l	r0, @-r15
	mov.l	r1, @-r15
	mov	#104, r0
	add	r7, r0
	mov.l	.Lpool_uncached, r1
	or	r1, r0
	sts.l	pr, @-r0
	sts.l	macl, @-r0
	sts.l	mach, @-r0
	add	#-4, r0
	stc.l	gbr, @-r0
	mov.l	r14, @-r0
	mov.l	r13, @-r0
	mov.l	r12, @-r0
	mov.l	r11, @-r0
	mov.l	r10, @-r0
	mov.l	r9, @-r0
	mov.l	r8, @-r0
	mov.l	r7, @-r0
	mov.l	r6, @-r0
	mov.l	r5, @-r0
	mov.l	r4, @-r0
	mov.l	r3, @-r0
	mov.l	r2, @-r0
	mov.l	@r15+, r1
	mov.l	r1, @-r0
	mov.l	@r15+, r1
	mov.l	r1, @-r0
	mov.l	r15, @-r0
.Lswitch_m_pick:
	mov.l	.Lpool_schedule_master, r13
	jsr	@r13
	mov	r1, r12
	mov	#0, r0
	mov.b	r0, @r12
	mov.l	.Lpool_notify_slave, r1
	mov	#-1, r0
	mov.w	r0, @r1
	mov.l	.Lpool_master_task, r0
	mov.l	r7, @r0
	mov.l	.Lpool_uncached, r0
	or	r0, r7
	mov	r7, r4
	mov	#20, r0
	add	r0, r7
	bsr	.Lpurge
	mov.l	@r7+, r15
	mov.l	@r7+, r0
	mov.l	@r7+, r1
	mov.l	@r7+, r2
	mov.l	@r7+, r3
	mov.l	@r7+, r4
	mov.l	@r7+, r5
	mov.l	@r7+, r6
	mov.l	r7, @-r15
	add	#4, r7
	mov.l	@r7+, r8
	mov.l	@r7+, r9
	mov.l	@r7+, r10
	mov.l	@r7+, r11
	mov.l	@r7+, r12
	mov.l	@r7+, r13
	mov.l	@r7+, r14
	ldc.l	@r7+, gbr
	add	#4, r7
	lds.l	@r7+, mach
	lds.l	@r7+, macl
	lds.l	@r7+, pr
	mov.l	@r15+, r7
	rte
	mov.l	@r7, r7
.Lswitch_slave:
	tst	r7, r7
	bf	.Lswitch_s_save
	bra	.Lswitch_s_pick
	mov	r0, r1
.Lswitch_s_save:
	mov.l	r0, @-r15
	mov.l	r1, @-r15
	mov	#104, r0
	add	r7, r0
	mov.l	.Lpool_uncached, r1
	or	r1, r0
	sts.l	pr, @-r0
	sts.l	macl, @-r0
	sts.l	mach, @-r0
	add	#-4, r0
	stc.l	gbr, @-r0
	mov.l	r14, @-r0
	mov.l	r13, @-r0
	mov.l	r12, @-r0
	mov.l	r11, @-r0
	mov.l	r10, @-r0
	mov.l	r9, @-r0
	mov.l	r8, @-r0
	mov.l	r7, @-r0
	mov.l	r6, @-r0
	mov.l	r5, @-r0
	mov.l	r4, @-r0
	mov.l	r3, @-r0
	mov.l	r2, @-r0
	mov.l	@r15+, r1
	mov.l	r1, @-r0
	mov.l	@r15+, r1
	mov.l	r1, @-r0
	mov.l	r15, @-r0
.Lswitch_s_pick:
	mov.l	.Lpool_schedule_slave, r13
	jsr	@r13
	mov	r1, r12
	mov	#0, r0
	mov.b	r0, @r12
	mov.l	.Lpool_notify_master, r1
	mov	#-1, r0
	mov.w	r0, @r1
	mov.l	.Lpool_slave_task, r0
	mov.l	r7, @r0
	mov.l	.Lpool_uncached, r0
	or	r0, r7
	mov	r7, r4
	mov	#20, r0
	add	r0, r7
	bsr	.Lpurge
	mov.l	@r7+, r15
	mov.l	@r7+, r0
	mov.l	@r7+, r1
	mov.l	@r7+, r2
	mov.l	@r7+, r3
	mov.l	@r7+, r4
	mov.l	@r7+, r5
	mov.l	@r7+, r6
	mov.l	r7, @-r15
	add	#4, r7
	mov.l	@r7+, r8
	mov.l	@r7+, r9
	mov.l	@r7+, r10
	mov.l	@r7+, r11
	mov.l	@r7+, r12
	mov.l	@r7+, r13
	mov.l	@r7+, r14
	ldc.l	@r7+, gbr
	add	#4, r7
	lds.l	@r7+, mach
	lds.l	@r7+, macl
	lds.l	@r7+, pr
	mov.l	@r15+, r7
	rte
	mov.l	@r7, r7

/* Invalidate cache lines covering the shared range. */
.Lpurge:
	mov.b	@(2, r4), r0
	mov.l	.Lpool_purge_base, r3
	tst	#0x80, r0
	bf	.Lpurge_done
	mov	r0, r1
	mov	r3, r0
	or	r15, r0
	tst	r1, r1
	bf	.Lpurge_local_frame
	add	#104, r4
	mov.l	@r4, r2
	mov.l	.Lpool_stack_size, r1
	or	r3, r2
	bra	.Lpurge_align
	add	r1, r2
.Lpurge_local_frame:
	mov	r0, r2
	add	#8, r2
.Lpurge_align:
	mov.l	.Lpool_line_mask, r3
	mov	#0, r1
	and	r3, r0
.Lpurge_line_loop:
	mov.l	r1, @r0
	add	#16, r0
	cmp/hi	r0, r2
	bt	.Lpurge_line_loop
.Lpurge_done:
	rts
	nop
	nop
	nop
.Lpool_notify_slave:
	.long	NOTIFY_SLAVE
.Lpool_notify_master:
	.long	NOTIFY_MASTER
.Lpool_uncached:
	.long	UNCACHED
.Lpool_stack_size:
	.long	STACK_SIZE
.Lpool_line_mask:
	.long	0xfffffff0
.Lpool_purge_base:
	.long	0x40000000
.Lpool_master_task:
	.long	_g_task_master_current
.Lpool_slave_task:
	.long	_g_task_slave_current
.Lpool_schedule_master:
	.long	.Lschedule_master
.Lpool_schedule_slave:
	.long	.Lschedule_slave
