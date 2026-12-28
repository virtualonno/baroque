/* Dual SH-2 task synchronization. TAS.B claims uncached locks; TRAPA #63 switches context. */
	.text

	.equ	SH_FTCSR, 0xfffffe11
	.equ	UNCACHED, 0x20000000

/* Schedule a callback, sleeping if there is no free task */
	.global _TASK_Schedule
_TASK_Schedule:
	sts.l	pr, @-r15
.Lsched_try_lock:
	mov.l	.Ltask_lock, r3
	tas.b	@r3
	bt	.Lsched_locked
	mov.l	.Lftcsr, r1
.Lsched_wait_ftcsr:
	mov.b	@r1, r0
	tst	#0x80, r0
	bt	.Lsched_wait_ftcsr
	mov	#0, r0
	bra	.Lsched_try_lock
	mov.b	r0, @r1
.Lsched_locked:
	mov.l	r4, @-r15
	mov.l	.Lcurrent, r0
	jsr	@r0
	nop
	mov.l	.Lallocate, r0
	jsr	@r0
	nop
	cmp/eq	#0, r0
	bf	.Lsched_setup_task
	mov	#6, r0
	mov.w	r0, @(4, r7)
	mov.l	.Lsleep, r0
	mov.l	.Lwaiting, r4
	jsr	@r0
	nop
	mov.l	.Ltask_lock, r0
	trapa	#0x3f
	mov.l	@r15+, r4
	bra	.Lsched_try_lock
	nop
.Lsched_setup_task:
	mov.l	@r15+, r4
	mov.l	.Lsetup, r1
	jsr	@r1
	mov	r0, r7
	lds.l	@r15+, pr
	mov.l	.Ltask_lock, r3
	mov.l	.Lnotify, r1
	mov	#0, r0
	jmp	@r1
	mov.b	r0, @r3
.Ldispatch:
	mov.l	.Ldispatch_lock, r1
	tas.b	@r1
	bt	.Ldispatch_locked
	mov.l	.Lftcsr, r1
.Ldispatch_wait_ftcsr:
	mov.b	@r1, r0
	tst	#0x80, r0
	bt	.Ldispatch_wait_ftcsr
	mov	#0, r0
	bra	.Ldispatch
	mov.b	r0, @r1
.Ldispatch_locked:
	sts.l	pr, @-r15
	mov.l	.Lcurrent, r0
	jsr	@r0
	nop
	mov.l	.Lwake, r0
	jsr	@r0
	nop
	lds.l	@r15+, pr
	mov.l	.Ldispatch_lock, r0
	trapa	#0x3f
	rts
	nop

/* Retire the current task */
	.global _TASK_Retire
_TASK_Retire:
	mov.l	.Ltask_lock, r3
.Lretire_try_lock:
	tas.b	@r3
	bt	.Lretire_locked
	mov.l	.Lftcsr, r1
.Lretire_wait_ftcsr:
	mov.b	@r1, r0
	tst	#0x80, r0
	bt	.Lretire_wait_ftcsr
	mov	#0, r0
	bra	.Lretire_try_lock
	mov.b	r0, @r1
.Lretire_locked:
	mov.l	.Lcurrent, r0
	jsr	@r0
	nop
	mov.l	.Lupdate_state, r0
	jsr	@r0
	nop
	mov.l	.Lwaiting, r4
	mov.l	.Ldequeue, r0
	jsr	@r0
	nop
	cmp/eq	#0, r0
	bt	.Lretire_switch
	mov.l	.Lwake, r1
	jsr	@r1
	mov	r0, r7
.Lretire_switch:
	mov	#0, r7
	mov.l	.Ltask_lock, r0
	trapa	#0x3f

/* Clear lock and wait queue. This and the condition initializer below are
 * ordinary stores, candidates for C if the shared lock/queue pool permits. */
	.global _TASK_InitLock
_TASK_InitLock:
	mov.l	.Llocks, r1
	shll	r4
	add	r4, r1
	mov	#0, r0
	mov.b	r0, @(0, r1)
	mov.b	r0, @(1, r1)
	shll2	r4
	mov.l	.Lqueues, r1
	add	r4, r1
	mov.l	r0, @(0, r1)
	rts
	mov.l	r0, @(4, r1)

/* Acquire lock */
	.global _TASK_Lock
_TASK_Lock:
.Ltask_lock_entry:
	mov	r4, r3
	mov.l	.Llocks, r1
	shll	r3
	add	r1, r3
.Llock_try_spin:
	tas.b	@r3
	bt	.Llock_try_owner
	mov.l	.Lftcsr, r1
.Llock_wait_ftcsr:
	mov.b	@r1, r0
	tst	#0x80, r0
	bt	.Llock_wait_ftcsr
	mov	#0, r0
	bra	.Llock_try_spin
	mov.b	r0, @r1
.Llock_try_owner:
	mov	r3, r1
	add	#1, r1
	tas.b	@r1
	bt	.Llock_acquired
	mov.l	.Lcurrent, r0
	sts.l	pr, @-r15
	jsr	@r0
	mov.l	r4, @-r15
	mov	r4, r0
	shll	r4
	mov.w	r0, @(4, r7)
	shll2	r4
	mov.l	.Lsleep, r0
	mov.l	.Lqueues, r1
	jsr	@r0
	add	r1, r4
	mov.l	@r15+, r4
	lds.l	@r15+, pr
	mov	r3, r0
	trapa	#0x3f
	bra	.Llock_try_spin
	nop
.Llock_acquired:
	mov.l	.Lnotify, r1
	mov	#0, r0
	jmp	@r1
	mov.b	r0, @(0, r3)

/* Try lock with a bounded wait */
	.global _TASK_LockWithRetry
_TASK_LockWithRetry:
	extu.w	r5, r5
	mov	r4, r3
	mov	r5, r2
	mov.l	.Llocks, r1
	shll	r3
	add	r1, r3
.Lretry_try_spin:
	tas.b	@r3
	bt	.Lretry_try_owner
	mov.l	.Lftcsr, r1
.Lretry_wait_ftcsr:
	mov.b	@r1, r0
	tst	#0x80, r0
	bt	.Lretry_wait_ftcsr
	mov	#0, r0
	bra	.Lretry_try_spin
	mov.b	r0, @r1
.Lretry_try_owner:
	mov	r3, r1
	add	#1, r1
	tas.b	@r1
	bt	.Lretry_acquired
	add	#-1, r2
	cmp/pl	r2
	bf	.Lretry_sleep
	mov	#0, r0
	mov.b	r0, @(0, r3)
	mov.l	.Lnotify, r1
	sts.l	pr, @-r15
	jsr	@r1
	nop
	bra	.Lretry_try_spin
	lds.l	@r15+, pr
.Lretry_sleep:
	mov.l	.Lcurrent, r0
	sts.l	pr, @-r15
	jsr	@r0
	mov.l	r4, @-r15
	mov	r4, r0
	shll	r4
	mov.w	r0, @(4, r7)
	shll2	r4
	mov.l	.Lsleep, r0
	mov.l	.Lqueues, r1
	jsr	@r0
	add	r1, r4
	mov.l	@r15+, r4
	lds.l	@r15+, pr
	mov	r3, r0
	trapa	#0x3f
	bra	.Lretry_try_spin
	mov	r5, r2
.Lretry_acquired:
	mov.l	.Lnotify, r1
	mov	#0, r0
	jmp	@r1
	mov.b	r0, @(0, r3)

/* Release lock and wake a waiter */
	.global _TASK_Unlock
_TASK_Unlock:
	sts.l	pr, @-r15
	mov.l	.Llocks, r3
	shll	r4
	add	r4, r3
.Lunlock_try_spin:
	tas.b	@r3
	bt	.Lunlock_locked
	mov.l	.Lftcsr, r1
.Lunlock_wait_ftcsr:
	mov.b	@r1, r0
	tst	#0x80, r0
	bt	.Lunlock_wait_ftcsr
	mov	#0, r0
	bra	.Lunlock_try_spin
	mov.b	r0, @r1
.Lunlock_locked:
	mov	#0, r0
	mov.b	r0, @(1, r3)
	shll2	r4
	mov.l	.Lqueues, r1
	mov.l	.Ldequeue, r0
	jsr	@r0
	add	r1, r4
	cmp/eq	#0, r0
	bt	.Lunlock_release
	mov.l	.Lwake, r1
	jsr	@r1
	mov	r0, r7
.Lunlock_release:
	lds.l	@r15+, pr
	mov.l	.Lnotify, r1
	mov	#0, r0
	jmp	@r1
	mov.b	r0, @(0, r3)

/* Reset condition queue */
	.global _TASK_InitCondition
_TASK_InitCondition:
	shll	r4
	mov.l	.Llocks, r1
	add	r4, r1
	mov	#0, r0
	mov.b	r0, @(0, r1)
	mov	#-128, r0
	mov.b	r0, @(1, r1)
	shll2	r4
	mov.l	.Lqueues, r1
	add	r1, r4
	mov	#0, r1
	mov.l	r1, @(0, r4)
	rts
	mov.l	r1, @(4, r4)

/* Wait on a condition and reacquire lock */
	.global _TASK_WaitCondition
_TASK_WaitCondition:
	sts.l	pr, @-r15
	mov	r4, r3
	shll	r3
	mov.l	.Llocks, r1
	add	r1, r3
.Lcond_try_spin:
	tas.b	@r3
	bt	.Lcond_try_signal
	mov.l	.Lftcsr, r1
.Lcond_wait_ftcsr:
	mov.b	@r1, r0
	tst	#0x80, r0
	bt	.Lcond_wait_ftcsr
	mov	#0, r0
	bra	.Lcond_try_spin
	mov.b	r0, @r1
.Lcond_try_signal:
	mov	r3, r1
	add	#1, r1
	tas.b	@r1
	bt	.Lcond_acquired
	mov.l	r3, @-r15
	mov.l	r4, @-r15
	mov.l	r5, @-r15
	mov.l	r4, @-r15
	mov	r5, r4
	shll	r4
	mov.l	.Llocks, r2
	add	r4, r2
.Lcond_unlock_try:
	tas.b	@r2
	bt	.Lcond_unlock_locked
	mov.l	.Lftcsr, r1
.Lcond_unlock_wait:
	mov.b	@r1, r0
	tst	#0x80, r0
	bt	.Lcond_unlock_wait
	mov	#0, r0
	bra	.Lcond_unlock_try
	mov.b	r0, @r1
.Lcond_unlock_locked:
	mov	r2, r1
	mov	#0, r0
	mov.b	r0, @(1, r1)
	shll2	r4
	mov.l	.Ldequeue, r0
	mov.l	.Lqueues, r1
	jsr	@r0
	add	r1, r4
	cmp/eq	#0, r0
	bt	.Lcond_unlock_release
	mov.l	.Lwake, r1
	jsr	@r1
	mov	r0, r7
.Lcond_unlock_release:
	mov	r5, r4
	shll	r4
	mov.l	.Llocks, r2
	add	r4, r2
	mov.l	.Lnotify, r1
	mov	#0, r0
	jsr	@r1
	mov.b	r0, @(0, r2)
	mov.l	.Lcurrent, r0
	jsr	@r0
	mov.l	@r15+, r4
	mov	r4, r0
	shll	r4
	mov.w	r0, @(4, r7)
	shll2	r4
	mov.l	.Lsleep, r0
	mov.l	.Lqueues, r1
	jsr	@r0
	add	r1, r4
	mov	r3, r0
	trapa	#0x3f
	bsr	.Ltask_lock_entry
	mov	r5, r4
	mov.l	@r15+, r5
	mov.l	@r15+, r4
	bra	.Lcond_try_spin
	mov.l	@r15+, r3
.Lcond_acquired:
	lds.l	@r15+, pr
	mov.l	.Lnotify, r1
	mov	#0, r0
	jmp	@r1
	mov.b	r0, @(0, r3)

	.global _TASK_WakeOne
_TASK_WakeOne:
	shll	r4
	mov.l	.Llocks, r3
	add	r4, r3
.Lwake1_try_spin:
	tas.b	@r3
	bt	.Lwake1_locked
	mov.l	.Lftcsr, r1
.Lwake1_wait_ftcsr:
	mov.b	@r1, r0
	tst	#0x80, r0
	bt	.Lwake1_wait_ftcsr
	mov	#0, r0
	bra	.Lwake1_try_spin
	mov.b	r0, @r1
.Lwake1_locked:
	mov	#0, r0
	mov.b	r0, @(1, r3)
	sts.l	pr, @-r15
	shll2	r4
	mov.l	.Ldequeue, r0
	mov.l	.Lqueues, r1
	jsr	@r0
	add	r1, r4
	cmp/eq	#0, r0
	bt	.Lwake1_release
	mov.l	.Lwake, r1
	jsr	@r1
	mov	r0, r7
.Lwake1_release:
	lds.l	@r15+, pr
	mov.l	.Lnotify, r1
	mov	#0, r0
	jmp	@r1
	mov.b	r0, @(0, r3)

	.global _TASK_WakeAll
_TASK_WakeAll:
	shll	r4
	mov.l	.Llocks, r3
	add	r4, r3
.Lwakeall_try_spin:
	tas.b	@r1
	bt	.Lwakeall_locked
	mov.l	.Lftcsr, r1
.Lwakeall_wait_ftcsr:
	mov.b	@r1, r0
	tst	#0x80, r0
	bt	.Lwakeall_wait_ftcsr
	mov	#0, r0
	bra	.Lwakeall_try_spin
	mov.b	r0, @r1
.Lwakeall_locked:
	mov	#0, r0
	mov.b	r0, @(1, r3)
	sts.l	pr, @-r15
	shll2	r4
	mov.l	.Lqueues, r1
	add	r1, r4
.Lwakeall_loop:
	mov.l	.Ldequeue, r0
	jsr	@r0
	mov.l	r4, @-r15
	cmp/eq	#0, r0
	bt	.Lwakeall_release
	mov.l	.Lwake, r1
	jsr	@r1
	mov	r0, r7
	bra	.Lwakeall_loop
	mov.l	@r15+, r4
.Lwakeall_release:
	mov.l	@r15+, r4
	lds.l	@r15+, pr
	mov.l	.Lnotify, r1
	mov	#0, r0
	jmp	@r1
	mov.b	r0, @(0, r3)

/* Set semaphore count */
	.global _TASK_InitSemaphore
_TASK_InitSemaphore:
	shll	r4
	mov.l	.Llocks, r1
	add	r4, r1
	mov	#0, r0
	mov.b	r0, @(0, r1)
	mov	r5, r0
	mov.b	r0, @(1, r1)
	mov.l	.Lqueues, r1
	shll2	r4
	add	r1, r4
	mov	#0, r1
	mov.l	r1, @(0, r4)
	rts
	mov.l	r1, @(4, r4)

/* Wait on semaphore */
	.global _TASK_WaitSemaphore
_TASK_WaitSemaphore:
	mov	r4, r3
	shll	r3
	mov.l	.Llocks, r1
	add	r1, r3
.Lsem_wait_try_spin:
	tas.b	@r3
	bt	.Lsem_wait_locked
	mov.l	.Lftcsr, r1
.Lsem_wait_ftcsr:
	mov.b	@r1, r0
	tst	#0x80, r0
	bt	.Lsem_wait_ftcsr
	mov	#0, r0
	bra	.Lsem_wait_try_spin
	mov.b	r0, @r1
.Lsem_wait_locked:
	mov.b	@(1, r3), r0
	extu.b	r0, r0
	cmp/pl	r0
	bt	.Lsem_wait_acquire
	sts.l	pr, @-r15
	mov.l	.Lcurrent, r0
	jsr	@r0
	nop
	mov	r4, r0
	shll	r4
	mov.w	r0, @(4, r7)
	shll2	r4
	mov.l	.Lsleep, r0
	mov.l	.Lqueues, r1
	jsr	@r0
	add	r1, r4
	lds.l	@r15+, pr
	mov	r3, r0
	trapa	#0x3f
	rts
	nop
.Lsem_wait_acquire:
	add	#-1, r0
	mov.b	r0, @(1, r3)
	mov.l	.Lnotify, r1
	mov	#0, r0
	jmp	@r1
	mov.b	r0, @(0, r3)

/* Signal semaphore */
	.global _TASK_SignalSemaphore
_TASK_SignalSemaphore:
	shll	r4
	mov.l	.Llocks, r3
	add	r4, r3
.Lsem_sig_try_spin:
	tas.b	@r3
	bt	.Lsem_sig_locked
	mov.l	.Lftcsr, r1
.Lsem_sig_ftcsr:
	mov.b	@r1, r0
	tst	#0x80, r0
	bt	.Lsem_sig_ftcsr
	mov	#0, r0
	bra	.Lsem_sig_try_spin
	mov.b	r0, @r1
.Lsem_sig_locked:
	sts.l	pr, @-r15
	mov.l	.Lqueues, r1
	shll2	r4
	mov.l	.Ldequeue, r0
	jsr	@r0
	add	r1, r4
	cmp/eq	#0, r0
	bf	.Lsem_sig_wake
	mov.b	@(1, r3), r0
	add	#1, r0
	bra	.Lsem_sig_release
	mov.b	r0, @(1, r3)
.Lsem_sig_wake:
	mov.l	.Lwake, r1
	jsr	@r1
	mov	r0, r7
.Lsem_sig_release:
	lds.l	@r15+, pr
	mov.l	.Lnotify, r1
	mov	#0, r0
	jmp	@r1
	mov.b	r0, @(0, r3)
	nop
	nop
	nop
	nop
.Lftcsr:
	.long	SH_FTCSR
.Ltask_lock:
	.long	_g_task_schedule_lock + UNCACHED
.Ldispatch_lock:
	.long	_g_task_dispatch_lock + UNCACHED
.Llocks:
	.long	_g_task_locks + UNCACHED
.Lqueues:
	.long	_g_task_wait_queues + UNCACHED
.Lwaiting:
	.long	_g_task_waiting + UNCACHED
.Lcurrent:
	.long	_TASK_LoadCurrent
	.long	_TASK_WaitCapture
.Lnotify:
	.long	_TASK_NotifyPeer
.Lsetup:
	.long	_TASK_SetupContext
.Lsleep:
	.long	_TASK_BlockCurrent
.Lwake:
	.long	_TASK_MakeRunnable
.Lupdate_state:
	.long	_TASK_UpdateState
.Lallocate:
	.long	_TASK_Select
.Ldequeue:
	.long	_TASK_Dequeue
