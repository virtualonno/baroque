# Assembly provenance

Paths are relative to `src/`. Ranges are half-open hexadecimal VAs in the named
image; they include any internal fill. Subtract 06004000 for AAA file offsets
and 06058000 for either overlay. Entry and pool boundaries come from the labels
in the assembled SH COFF sections, checked against the link order and image.
A span here is not necessarily a C function. A shared literal pool can cover
several entry points. In particular, `.long` in `.text` is not by itself evidence
of SH instructions encoded as data.

**Machine** denotes an observable register, hardware or entry contract. **ISA**
indicates instruction-level evidence for a specialist implementation, not a
recovered original source file. **Candidate** denotes ordinary logic still in
assembly; neither an adjacent kernel nor a failed C match proves its origin.
**Data** includes tables and padding. **Runtime** denotes identified external
members, not original game code.


The origin records group contiguous entries when they implement one machine
contract. The tables below retain the finer distinction between the kernel and
ordinary operations inside it. In particular:

* Submission saves the registers clobbered by the bucket walker it calls by
  local BSR. The depth-mask loads in the bounds walk reach across both walkers
  and submission. Both workers also call the same bounds helper three times.
* The fixed-point division literal lies beyond the two conversion entries and
  the roots. Distance calls the length kernel directly. The atan2 search is an
  internal block between hardware division and interpolation.
* The synchronization initializers and trap paths use the same PC-relative lock
  and queue bases. The scheduler needs r3 to survive its local dequeue call.
* The DSP upload's MOVA reaches across all three host operations to the program
  they control. The control literals are shared. Neither these relationships nor
  the assembly representation establish authorship of the ordinary operations.

The SH PC-relative pools stay in the same section as their loads. Symbolic
hardware and work addresses, Q16 arithmetic, and the two trig record formats
identify their contents. Moving the samples to writable `.data` would change
both their placement and the reach of MOVA.

## `AAA/start.S`

| VA | Class | Evidence |
|---|---|---|
| 06004000–06004010 | Machine | Loader entry. Loads r15 before jumping to the C entry; the delay slot and following NOPs precede the literals. |
| 06004010–06004030 | Data | Entry and stack addresses, fill and section descriptors. Two pointers and four NOPs precede the four data/BSS boundaries at 06004020. |

## `AAA/adx_unpack.S`

| VA | Class | Evidence |
|---|---|---|
| 0600D6F4–0600D780 | ISA | Mono ADX unpacker. Saves both MAC halves; interleaves signed nibble multiplies with shifts and DT block counting. Output advances in r6. |
| 0600D780–0600D794 | Data | Mask, end marker and fill. NOPs bracket F000 and 8001. |
| 0600D794–0600D888 | ISA | Stereo ADX unpacker. Saves both MAC halves; interleaves signed nibble multiplies with shifts and DT block counting. Alternates r6 and r7 blocks. |
| 0600D888–0600D8A0 | Data | Mask, end marker and fill. Six NOPs precede F000 and 8001. A separate RTS at 0600D89C and zero halfword follow; no independent function inferred. |

## `AAA/sbl/int_dispatch.S`

| VA | Class | Evidence |
|---|---|---|
| 0601E2EC–0601E8EC | Machine | BIOS vector bank. 256 six-byte stubs each load an immediate, branch to one trampoline and scale the index in the delay slot. |
| 0601E8EC–0601E910 | Machine | Shared callback trampoline. Saves MACL, MACH and PR around JSR; RTS returns to the BIOS. Last word points at the handler table. |

## `AAA/sbl/int_set_vector.S`

| VA | Class | Evidence |
|---|---|---|
| 0601E29C–0601E2D8 | Candidate | SCU callback installer, not an interrupt handler. Ordinary stack frame and call through BIOS slot 06000300 with a stub from the entry table. Zero alignment before the three literals is a layout difference, not evidence of handwritten code. |

The evidence favors compiler output, **not** a handwritten trampoline. With
`-m2 -O`, the following comparison using `saturn/int.h`, the handler array and
`int_entries.c`'s table types emits the same 23 instruction operations in
order, including the delay slots and the three literals in the same order:

```c
void INT_SetScuVector(volatile Uint32 index, volatile IntHandler handler)
{
    Uint32 vector = index;
    g_scu_handlers[vector] = handler;
    INT_SET_SCU_VECTOR(vector, (IntHandler)g_scu_entry_table[vector]);
}
```

This tests stack-resident arguments, not the original qualifiers. The compiler
uses r2/r1 instead of r1/r3 for the handler table and callback, and gas inserts
`0009` rather than `0000` before the literals. The assembly transcription is
still needed; the toolchain attribution is an inference, not an exact C match.

## `AAA/render_pipeline.S`

The 6,176-byte object includes **both** worker entries. Command sorting is not a MAC operation.

| VA | Class | Evidence |
|---|---|---|
| 0600551C–060055A6 | Candidate | Linked command bounds. Two null tests have different exits. The back edge targets the second; the depth choice loads masks from 060058E4–060058F0. |
| 060055A6–060057AA | ISA | Bucket walks at 060055A6 and 06005634. Both use r8–r10 as cursors without the usual callee saves. The latter saves PR for local calls. List logic itself is ordinary. |
| 060057AA–0600589C | Candidate | VDP1 submission. Calls cache, clip, local-coordinate and queue routines via the following shared pool. |
| 0600589C–0600590C | Data | Command pool. Function pointers, bucket and clip addresses, sizes and depth masks; no instruction stream. |
| 0600590C–06005BC0 | ISA | Packed lighting, distance, intensity and triangle shading. Entries at 590C, 59A8, 5A1C and 5A8C (low 16 bits); multiply results and private register inputs. Pools at 59FC–5A1C and 5A7C–5A80. |
| 06005BC0–06005EA4 | Machine | Coordinate comparison and shading. 06005BC0 reads through r1–r3 and chains ADDC; 06005C1C and 06005E0C share worker state. Pools at 5C0C–5C1C and 5E8C–5EA4. |
| 06005EA4–06006114 | Machine | Projection loop, kernel and edge clip. 06005EE4 consumes r9–r14 from its caller, using MAC.L and the divider. Clip starts at 06006008; constants and divider address at 60E4–6114. |
| 06006114–060061E8 | Machine | Command builder. Reads four vertex pointers from offsets 40–52 of the persistent r14 frame. |
| 060061E8–06006224 | Candidate | Bounds updates. Signed halfword comparisons and stores; local branch target in the builder object. |
| 06006224–06006384 | Machine | Command fields. Reads through r12 and r14, uses r8 and r9 for current records. Clip and mode pool at 6354–6384. |
| 06006384–060066C4 | Machine | First worker. Reserves 152 bytes in r15, anchors them at r14 and loops back to 0600638A. Pool starts at 06006654. |
| 060066C4–06006A14 | Machine | Second worker. Separate persistent frame and back edge to 060066CA. Its pool at 6994–6A08 precedes six NOPs. |
| 06006A14–06006D3C | Machine | Depth and two opposing allocation paths. r14 supplies vertex references. Entries 06006AB8 and 06006BCE adjust cursors by +8 and -8 respectively. Last pool at 6CF4–6D3C. |

## `AAA/sbl/fixed.S`

| VA | Class | Evidence |
|---|---|---|
| 0601545C–06015478 | Candidate | Scale initializer. Twelve long stores including zero translation. No MAC instructions. |
| 06015478–0601564C | ISA | Three-angle rotation. Uses r5–r7 across local trig calls and extracts the middle 32 product bits with XTRCT. Trig pointers at 1563C–15644. |
| 0601564C–0601587E | ISA | Direction, rotation, point and affine products. Entries 1564C, 1568A, 1573C and 15786 use paired post-increment operands for MAC.L. |
| 0601587E–060158A4 | Candidate | Transpose. Loads all six off-diagonal elements before overwriting them, permitting in-place use. |
| 060158A4–060158FA | ISA | Dot and cross products. Dot clears MAC; cross at 158B4 arranges signed pairs on the stack for MAC.L. |
| 060158FA–06015920 | Candidate | Point difference. Pushes three differences and calls the length entry with the stack pointer. |
| 06015920–06015A3C | Machine | Length, basis, normalization and reciprocal helpers. Length accumulates squares; normalization at 1598E uses both r0 and r1 after the call. Reciprocal path at 159FA; root pointers at 15A2C–15A3C. |
| 06015A3C–06015A58 | Machine | Fixed multiply and divide. DMULS.L and XTRCT for product; at 15A46 the two dividend halves are written to the on-chip division unit. |
| 06015A58–06015A64 | Candidate | Integer conversions. Two six-byte shift/extend leaves, second at 15A5E. No divider access. |
| 06015A64–06015C6C | ISA | Square root and reciprocal paths. Entries at 15A64, 15AD4, 15B36 and 15BD0. Repeated signed wide products and XTRCT; Q16 constants and divider pointer at 15C5C–15C6C. |

## `AAA/sbl/trig.S`

| VA | Class | Evidence |
|---|---|---|
| 06015C6C–06015CC8 | Machine | Sine and cosine quadrant folding. Entries at 15C6C and 15C9A preserve the rotation caller’s live r5–r7 across their internal BSRs. Folding itself is ordinary arithmetic. |
| 06015CC8–06015CEC | ISA | First-quadrant cosine and sine. Cosine falls through into sine at 15CCE; MOVA addresses the local table and MULU supplies the interpolation fraction via MACL. |
| 06015CEC–06015DFC | Data | Three angle constants and 65 sample pairs. At 15CF8 each record contains a 16-bit slope followed by an unsigned base. |
| 06015DFC–06015E3E | Machine | Atan2 entry and ratio. Writes divisor and split dividend through FFFFFF00; reads the hardware quotient. |
| 06015E3E–06015E6E | Candidate | Interval search inside atan2. Bisects 0–64 over eight-byte records, carrying the index in r14. Not a separately called routine. |
| 06015E6E–06015ECC | ISA | Interpolation and quadrant restoration. DMULS.L followed by MACH/MACL extraction and XTRCT; clamps the fraction before applying signs. |
| 06015ECC–060160EC | Data | Six literals and 65 tangent records. At 15EE4 each pair holds a tangent and reciprocal interval width; last pair is 7FFFFFFF and zero. |

## `AAA/sbl/task_sync.S`

| VA | Class | Evidence |
|---|---|---|
| 0600EBC4–0600EC7A | Machine | Schedule, dispatch and retire. TAS.B lock attempts, timer polling and TRAPA 63. Separate dispatch entry at EC16 and retire at EC42. |
| 0600EC7A–0600EC92 | Candidate | Lock initializer. Clears the lock and both queue links; second byte receives zero. PC-relative bases are shared at EF80 and EF84. |
| 0600EC92–0600ED84 | Machine | Acquire, bounded try and release. EC92 and ECE0 claim bytes with TAS.B; ED48 hands a dequeued task to the wake routine in r7. |
| 0600ED84–0600EDA0 | Candidate | Condition initializer. Clears the lock and both queue links; second byte receives 80 hex. PC-relative bases are shared at EF80 and EF84. |
| 0600EDA0–0600EEC0 | Machine | Wait, wake one and wake all. EDA0 sleeps through the trap path; EE40 and EE7C wake via the private r7 convention. |
| 0600EEC0–0600EEDC | Candidate | Semaphore initializer. Clears the lock and both queue links; second byte receives the supplied count. PC-relative bases are shared at EF80 and EF84. |
| 0600EEDC–0600EF74 | Machine | Wait and signal. EEDC and EF2C serialize count and queue updates with TAS.B. |
| 0600EF74–0600EFB0 | Data | Synchronization pool. Timer and uncached work addresses followed by cross-object task helper pointers. |

## `AAA/sbl/task_switch.S`

| VA | Class | Evidence |
|---|---|---|
| 0600F258–0600F29A | Machine | Cache reset, timer acknowledgement and peer notification. CCR write and DT delay; F26A polls FTCSR; F278 tests BCR1 to select a notification port. |
| 0600F29A–0600F378 | Machine | Current task, setup, ready, block and state update. F29A returns the task in r7. F2B4 builds the saved stack; F2EE, F34E and F358 share task state in r7. |
| 0600F378–0600F47C | Machine | Select runnable task. Master and slave loops at F39C and F40C retain the lock address in r3 over dequeue and return the task in r7. |
| 0600F47C–0600F498 | Machine | Push and append. Queue in r4 but node in r7, including the append entry at F488. No intervening C argument setup. |
| 0600F498–0600F4B8 | Candidate | Dequeue and fill. Reads next through the uncached alias; returns the old head in r0. Must preserve the scheduler’s live r3. |
| 0600F4B8–0600F514 | Data | First pool. CCR, timer, notification, task, lock and queue addresses plus stack constants. |
| 0600F514–0600F5B4 | Machine | Slave startup. Replaces SR and stack, enters polling loop. Pool at F584–F5B4 includes dispatch and timer entries. |
| 0600F5B4–0600F6DC | Machine | Master and slave context switches. F5B4 and F648 save and restore GPRs, GBR, MAC halves and PR; return with RTE and reload r7 in the delay slot. |
| 0600F6DC–0600F73C | Machine | Cache purge and pool. Walks 16-byte lines using restored stack state. Notification, mask and task literals start at F714. |

## `CPK/cpk/cpk_dsp.S`

The SH host instructions and SCU program are different ISAs. The host interface is C-expressible; MMIO alone does not establish original authorship.

| VA | Class | Evidence |
|---|---|---|
| 060687D0–060687EC | ISA | Upload. Readback after clearing control, PC-relative MOVA of program, 32 post-increment loads with DT and writes to the fixed program port. |
| 060687EC–06068802 | Candidate | Submit copy. Writes source and destination shifted right by two, then count, then starts execution in the RTS delay slot. |
| 06068802–06068810 | Candidate | Local idle wait. Polls execution bit 16. No call inferred from proximity to the submit entry. |
| 06068810–06068822 | Candidate | Idle test. Returns one when bit 16 is clear, zero otherwise. |
| 06068822–06068840 | Data | 14 zero bytes then four 32-bit literals. Control port 25FE0080, load, start and execution masks at 68830–68840. |
| 06068840–060688C0 | Machine | 32 SCU DSP instructions. Program RAM indices, not SH addresses: initializes RA0 and WA0, loops at word 3, waits for DMA through bank 3 and ends at word 31. |

## `CPK/cpk/cpk_decode16.S`

Three 15-bit RGB555 Cinepak decoder callbacks exhibiting Hitachi SHC-consistent codegen (descending `r14..r8` register-save prologues and `xtrct` pixel loops), retained as documented SH-2 assembly because the build stages Cygnus GNU SH tools rather than a matching period Hitachi SHC binary.

Across all 26 `.S` files on disk (22 linked assembly translation units plus 4 included helpers under `src/shared/cygnus/`), `UnitOrigin` classification records 14 `identified_external_member` Cygnus runtime files (10 linked per-program wrappers plus the 4 shared helpers under `src/shared/cygnus/`), 2 `machine_contract` hardware/DSP units (`src/AAA/start.S`, `src/CPK/cpk/cpk_dsp.S`), 1 `toolchain_generated` unit (`src/CPK/cpk/cpk_decode16.S`), and 9 `documented_asm` SBL/kernel/trap units (`adx_unpack.S`, `render_pipeline.S`, `fixed.S`, `trig.S`, `int_dispatch.S`, `int_set_vector.S`, `task_sync.S`, `task_switch.S`, and `trap.S`, which is the 11th linked Cygnus runtime wrapper).

| VA | Class | Evidence |
|---|---|---|
| 06068ED4–06069178 | Candidate | `_cpk_expand_codebook16` (676 B). Expands 15-bit YUV Cinepak codebook entries into RGB555 lookup quads using Hitachi SHC callee-save ordering and `xtrct` packing. |
| 06069178–060692A4 | Candidate | `_cpk_draw_intra16` (300 B). Draws 15-bit RGB555 intraframe strips from expanded codebook entries. |
| 060692A4–060693F8 | Candidate | `_cpk_draw_inter16` (340 B). Draws 15-bit RGB555 interframe strips with skip-mask bit tests. |

## Resident addresses

The former `AAA/resident.S` provided 258 absolute `.equ` definitions and no
instructions or storage. These bindings now live in the resident linker script
with the other absolute symbols; there is no corresponding file extent.

## C90 comparison trials

These are observations with Cygnus 2.7-96Q3, **not** proof that C is impossible.
With `-m2 -O2` the twelve explicit scale stores take 34 bytes plus alignment,
including a frame save. Adding `-fomit-frame-pointer` yields 28 bytes but writes
X before loading zero into r1; the image sets r0 to zero first. The same frameless
trial gave these results (sizes include local pools and alignment to the next entry):

| Direct C expression | Result compared with the image |
|---|---|
| Walk `next` while non-null, update six bounds, switch on depth mask | 196 bytes vs 138; hoisted field addresses and a saved r8 instead of two entry tests. |
| Load six off-diagonal elements before transpose stores | 40-byte slot vs 38; the original starts on a halfword boundary. |
| Slope times low half of angle plus base | 40 bytes including table pointer; MUL.L and an external address instead of MULU and MOVA. |
| Clear two volatile bytes and both queue links | 52 bytes including local literals vs 24 with shared bases. |
| Remove queue head via uncached `next` | 32 bytes including its own literal; TST and a delayed branch instead of CMP/EQ and the shared pool. |
| Upload, submit, poll and test via volatile DSP ports | 48, 44, 32 and 20 bytes vs 28, 22, 14 and 18 before the common pool. Idle test used SWAP.W and XOR rather than a masked branch. |

A separate six-byte integer-to-fixed leaf can emit the right instructions,
but it starts at 06015A5E. Splitting there would break longword input alignment
and separate the preceding divide from its forward literal. No object slicing,
register pins or inline opcode substitutes were used to force these trials.

## Cygnus runtime

Compared the assembled `.text` bytes against the default (not M2) Cygnus
2.7-96Q3 archives before relocation. Sizes below exclude any following zero fill.
The trap member has a relocation for errno at offset 16. For the SH-1 selectors,
`shared/cygnus/lib1funcs.S` supplies the conditional bodies, not another placed
copy. `shared/cygnus/ashiftlt.S`, `shared/cygnus/ashiftrt.S` and
`shared/cygnus/mulsi3.S` select the respective `L_` blocks. The AAA right-shift
wrapper restricts exported fall-through labels. The other AAA arithmetic selectors
include the body file directly.

| Wrapper or source | Start VA | Archive member | Bytes | Explicit zero fill in wrapper |
|---|---|---|---:|---:|
| `AAA/cygnus/ashiftrt.S` | 06022D8C | `LIBGCC.A:_ashiftrt.o` | 82 | 2 |
| `AAA/cygnus/sdivsi3.S` | 06022DE0 | `LIBGCC.A:_sdivsi3.o` | 158 | 2 |
| `AAA/cygnus/ashiftrt_n.S` | 06022E80 | `LIBGCC.A:_ashiftrt_n.o` | 130 | 2 |
| `AAA/cygnus/lshiftrt.S` | 06022F04 | `LIBGCC.A:_lshiftrt.o` | 144 | 0 |
| `AAA/cygnus/udivsi3.S` | 06022F94 | `LIBGCC.A:_udivsi3.o` | 138 | 2 |
| `AAA/cygnus/memcpy.S` | 06023020 | `LIBC.A:memcpy.o` | 154 | 2 |
| `AAA/cygnus/memset.S` | 060230BC | `LIBC.A:memset.o` | 84 | 0 |
| `AAA/cygnus/trap.S` | 06023790 | `LIBC.A:trap.o` | 20 | 0 |
| `AAA/cygnus/ashiftlt.S` | 0602386C | `LIBGCC.A:_ashiftlt.o` | 144 | 0 |
| `BRQ/cygnus/mulsi3.S` | 0608B830 | `LIBGCC.A:_mulsi3.o` | 34 | 2 |
| `CPK/cygnus/mulsi3.S` | 06074D30 | `LIBGCC.A:_mulsi3.o` | 34 | 0 |

After line-ending normalization the `memset` and `trap` sources match the
Cygnus `GCCSH/SRC/MACHINE/MEMSET.S` and `GCCSH/SRC/SYS/TRAP.S` files. `memcpy`
retains all 152 lines of `MACHINE/MEMCPY.S` and appends a blank line and a zero
halfword. This is source provenance, not a grant of distribution rights.

The FSF notice in [lib1funcs.S](../src/shared/cygnus/lib1funcs.S) states GPL
version 2 or later and gives additional permissions concerning compiled code
and linking. Do not treat these as permission to strip notices or relicense
source. See also the notice in [fp_bit.c](../src/shared/cygnus/fp_bit.c),
included by both the BRQ and CPK wrappers. Material authored in this repository
is licensed separately under [LICENSE-VPL](../LICENSE-VPL) and
[LICENSE-SSL](../LICENSE-SSL) (see [README.md](../README.md)).
