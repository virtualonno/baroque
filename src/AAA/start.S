/*
 * Baroque (Japan, T-33901G, V1.004) — Resident Kernel (AAA.BIN)
 * Entry stub and section boundary descriptor table (0x06004000..0x06004030, 48 B).
 */

	.text
	.global	_start
	.global	_g_aaa_data_start
	.global	_g_aaa_data_end
	.global	_g_aaa_bss_start
	.global	_g_aaa_bss_end

_start:
	mov.l	stack_init,r0
	mov	r0,r15
	mov.l	entry_addr,r0
	jmp	@r0
	nop
	nop
	nop
	nop

	.align	2
entry_addr:
	.long	_aaa_entry
stack_init:
	.long	0x060FC000
	nop
	nop
	nop
	nop

_g_aaa_data_start:
	.long	_g_aaa_data_begin
_g_aaa_data_end:
	.long	_g_aaa_data_limit
_g_aaa_bss_start:
	.long	_g_aaa_bss_begin
_g_aaa_bss_end:
	.long	_end
