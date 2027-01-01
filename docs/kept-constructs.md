# Kept constructs and non-C units

Baroque keeps a narrow set of assembly, data-program, and compiler-shaped C constructs because the Saturn ABI or the retail object layout requires them. A retained construct is not proof that the original source used the same spelling; it is a record of the smallest source boundary that preserves the matched bytes and hardware contract.

## Assembly-unit ledger

The tree holds 26 `.S` files on disk: 22 linked assembly translation units (11 game/SBL/middleware units plus 11 per-program Cygnus runtime wrappers recorded in the assembly-unit manifest) and 4 shared Cygnus helper files under `src/shared/cygnus/` included by those wrappers. The assembly-unit manifest is the authoritative span manifest for the 22 linked units; `docs/assembly.md` supplies the per-span provenance and classification.

### Resident startup, SBL, and game kernels

| Unit | Contract | Why it remains |
| --- | --- | --- |
| `src/AAA/start.S` | Resident entry, stack setup, section descriptors, branch to `aaa_entry` | Establishes `r15 = 0x060FC000`, preserves the boot descriptor layout, and matches the entry bytes before C begins. |
| `src/AAA/adx_unpack.S` | `_adx_unpack_mono`, `_adx_unpack_stereo` | Uses `muls`, `MACH`/`MACL`, nibble extraction, and the ADX prefix-block return convention; C has no faithful scheduling contract for this kernel. |
| `src/AAA/render_pipeline.S` | Master/Slave render workers and command-list merge | Cross-CPU worker entry, cache/task handoff, delay-slot scheduling, and opposite-end Gouraud allocation are one machine contract. |
| `src/AAA/sbl/sys/fixed.S` | Fixed-point MAC, XTRCT, rotation, divide, square-root, normalization | Requires SH-2 `mac.l`, `sts`/`lds`, `xtrct`, and the exact fixed-point register schedule. |
| `src/AAA/sbl/sys/trig.S` | Sine/cosine table and interpolation stubs | Preserves SH-2 arithmetic and table-pool placement used by the SBL math ABI. |
| `src/AAA/sbl/int/int_dispatch.S` | BIOS interrupt six-byte stubs and shared trampoline | BIOS enters the stubs with a vector-index convention; direct C callback pointers would change the protocol. |
| `src/AAA/sbl/int/int_set_vector.S` | BIOS vector installation | Uses the BIOS vector call and the retail zero halfword at the object boundary; a C trial emits a different alignment fill. |
| `src/AAA/sbl/sys/task_switch.S` | Task context switch | Saves/restores the exact SH-2 context, including the private `r7` return convention and `pr`. |
| `src/AAA/sbl/sys/task_sync.S` | Task synchronization tail | Preserves the SBL task ABI and the condition/semaphore return path across delay slots. |
| `src/AAA/cygnus/ashiftlt.S` | Cygnus arithmetic runtime | Runtime ABI and hand-scheduled shift loop; source is the period runtime implementation, not game logic. |
| `src/AAA/cygnus/ashiftrt.S` | Cygnus arithmetic runtime | Same runtime boundary; exact entry spelling and register clobbers are externally consumed. |
| `src/AAA/cygnus/ashiftrt_n.S` | Cygnus arithmetic runtime | Same runtime boundary with the non-counted shift variant. |
| `src/AAA/cygnus/lshiftrt.S` | Cygnus arithmetic runtime | Logical right shift helper with the runtime's SH-1-compatible ABI. |
| `src/AAA/cygnus/memcpy.S` | Cygnus `memcpy` | Period runtime implementation and alignment behavior are linked as an object, not replaced by a host library. |
| `src/AAA/cygnus/memset.S` | Cygnus `memset` | Same runtime provenance and exact store schedule. |
| `src/AAA/cygnus/sdivsi3.S` | Signed division helper | Handles the runtime division ABI and edge cases that ordinary C would delegate to a different helper. |
| `src/AAA/cygnus/udivsi3.S` | Unsigned division helper | Same runtime boundary for unsigned division. |
| `src/AAA/cygnus/trap.S` | Trap entry/helper | `trapa` is an SH-2 privileged instruction boundary and cannot be expressed as portable C. |

### BRQ and CPK units

| Unit | Contract | Why it remains |
| --- | --- | --- |
| `src/BRQ/cygnus/mulsi3.S` | Cygnus multiply helper | Runtime ABI and exact multiply sequence are linked as source-owned assembly. |
| `src/CPK/cpk/cpk_dsp.S` | SH-2 host wrappers plus SCU-DSP program | The wrappers touch DSP FIFO/control registers; the `.Lprogram` words are a second ISA and must not be interpreted as SH-2 C. |
| `src/CPK/cpk/cpk_decode16.S` | Three 15-bit Cinepak callbacks | The retail prologues and `xtrct` loops identify an older Hitachi SHC output, but the authentic historical compiler is unavailable; retaining assembly is more honest than a non-proven C rewrite. |
| `src/CPK/cygnus/mulsi3.S` | Cygnus multiply helper | Runtime ABI and exact output are retained. |

### Shared runtime unit

| Unit | Contract | Why it remains |
| --- | --- | --- |
| `src/shared/cygnus/ashiftlt.S` | Shared Cygnus shift helper | Period runtime member shared by more than one image. |
| `src/shared/cygnus/ashiftrt.S` | Shared Cygnus shift helper | Period runtime member shared by more than one image. |
| `src/shared/cygnus/lib1funcs.S` | Shared Cygnus low-level runtime family | Contains the compiler's SH helper bodies and exact symbol spellings; it is not a game-code placeholder. |
| `src/shared/cygnus/mulsi3.S` | Shared Cygnus multiply helper | Period runtime member shared by more than one image. |

Across `src/`, 26 `.S` files exist on disk: 22 linked assembly translation units recorded in the assembly-unit manifest (11 game/SBL/middleware units and 11 per-program Cygnus runtime wrappers, paired with 474 linked C units for 496 linked units total, alongside 13 included C helpers under `src/shared/` for 487 `.c` files on disk) plus the 4 shared Cygnus helper files in `src/shared/cygnus/` included by the per-program wrappers. A source move of C units under `src/AAA/` or `src/BRQ/` does not change this assembly contract; update the assembly-unit manifest only when an assembly source or span actually moves.

## Data programs and include fragments

These are retained program/data units rather than SH-2 instruction sources. They are listed here because their bytes participate in the matching image and because treating them as arbitrary hex obscures the hardware ISA.

| Unit family | Payload | Contract |
| --- | --- | --- |
| `src/AAA/codec/adx_data.inc` | `g_adx_dsp_program[256]` and SCSP filter template | Macro-encoded SCU-DSP words and six 64-bit SCSP `MPRO` templates; word order, zero tail, and patch slots are fixed. |
| `src/CPK/cpk/cpk_dsp.S` | 32 SCU-DSP words | Program RAM for the Cinepak DMA path; its macro dialect is distinct from the ADX program and is not SH-2 code. |
| `src/SCSP/in_out.c` | `IN_OUT.EXA` (1,344 B at `0x25A0B000`) | Semantic C macro encoding of the 64-byte header, 64 `COEF` halfwords, 32 zero `MADRS` halfwords, and 128 64-bit SCSP `MPRO` steps (4 pass-through + 6x 6-step CRI ADX de-emphasis filters); links byte-exact via `link/in_out.ld` and passes `+0x100` shift-check. |
| `src/AAA/audio_banks.inc`, `src/AAA/audio_scenes.inc` | Sound-bank and ambient tables | `.data` tables consumed by the resident audio state machine; no code generator may reorder their records. |
| `src/AAA/sbl/scl/video_data.inc` | Resident video/VDP data | Fixed table order and alignment are consumed by SBL upload routines. |
| `src/AAA/sys/impure.inc` | Cygnus reentrancy storage | Exact newlib storage layout used by the resident runtime. |
| `src/BRIGHT/bright_models.inc` | Brightness calibration models | Initialized model data for the `BRIGHT` overlay; it is linked with its owner translation unit. |
| `src/CPK/cpk/pcm_data.inc` | Cinepak PCM tables | Decoder table layout and byte order are part of the CPK object. |
| `src/CPK/movie/display_data.inc`, `menu_art.inc`, `menu_data.inc`, `movie_data.inc`, `record_art.inc`, `video_data.inc` | UI, movie, and backup-RAM tables | Structured initialized data used by the CPK movie front end; these are not opaque executable gaps. |
| BRQ data-bearing include units under `src/BRQ/` | Actor, effect, floor, HUD, inventory, item, movie, room, save, and sprite tables | The directory-neutral source layout is intentional: the current source reorganization may subdivide these units, while the owning C records and assembly-unit manifest preserve the evidence. |

The BRQ family includes the retained actor-model, actor-type, effect-model, effect-motion, floor-load, HUD-tile, inventory-action/art/script/VM, item-catalog/effect/handler/message/model, movie-script/tile, room-geometry, save-slot, and sprite-pack records. Their meaning is documented by the typed consumers in `src/BRQ/`, especially `BrqFixtureSet` consumers, rather than by a guessed binary blob name.

### External disc payloads

`SDDRVSA.TSK` (25,860 B) is Sega's generic Motorola 68000 `Ver- 2.09` sound driver. Its reachable paths have a trace-backed source-level reconstruction in [`sddrvsa_m68k.md`](sddrvsa_m68k.md), and the native assembler links it with semantic declarations in [`sddrvsa_data.asm`](sddrvsa_data.asm) to the exact retail SHA-256 without a retail input. The authenticated retail payload remains an independent execution oracle. (`IN_OUT.EXA` is reconstructed as structured SCSP-DSP C macro data in `src/SCSP/in_out.c` above.)

## C and compiler-shaped constructs

### Alignment and pool controls

| Construct | Sites or family | Technical reason |
| --- | --- | --- |
| `__asm__(".balignw 4, 0")` | 13 file-scope units in `src/AAA/` (`adx_command.c`, `audio.c`, `cygnus/memcmp.c`, `sbl/cdc/{cdc_drive,cdc_host,cdc_status}.c`, `sbl/dma/{dma,dma_copy,dma_halfword}.c`, `sbl/gfs/{gfs_buffer,gfs_reader}.c`, `sbl/per/{per_frame,per_sample}.c`) | GNU SH gas normally fills the halfword with `0x0009`; the retail COFF object uses `0x0000`. |
| File-scope `.align 2` | The resident GFS volume unit | Preserves the leading `.text` alignment before the first exported routine. |
| `__asm__` name alias for `memcpy` | Resident DMA copy unit | Calls the Cygnus `_memcpy` symbol without allowing the compiler to replace the call with a different builtin expansion. |
| `zero_pool_fill` | CPK pool recipes | Switch tables and literal pools use zero halfwords in the older CPK objects. |
| Include-fragment ownership | Every `.inc` table above | Only the owning C translation unit includes each table; compiling an include directly would duplicate or reorder `.data`. |

### Control-flow and register-allocation fences

| Construct | Site/family | Why it is deliberate |
| --- | --- | --- |
| Bare `do { ... } while (0)` scopes | None (0 bare non-macro scopes remain; only standard statement-safety macros use `do { ... } while (0)`) | Earlier compiler-shaped bare scopes were simplified to ordinary C without changing emitted SH-2 bytes. |
| Four single-field struct locals | Resident audio angle code, BRQ motion/render code | Forces the recorded scalar load/store boundary and prevents an otherwise byte-changing register lifetime. |
| C callback tables with explicit `Uint32` address fields | Shared work and overlay headers | Saturn callback tables store 32-bit addresses; widening them on a host changes the representation and is not a sound portability “fix.” |
| Deliberate fall-through in SBL state machines | CD-Block, GFS, SCL, and task units | The next state and its side effects are part of the matched control flow; adding a modern defensive `break` changes behavior. |
| Packed hardware/data records | `include/saturn/` and `include/baroque/` ABI headers | Field order and width match MMIO and disc records. Replacing them with host-native structs is prohibited unless a byte trial proves the same accesses. |

### Hardware and volatile boundaries

- SH-2 special registers use the wrappers in `include/saturn/sh2.h`: `sts`/`lds` for `MACH` and `MACL`, `stc`/`ldc` for control registers, and `trapa` only at the BIOS/runtime boundary.
- MMIO and interrupt-visible state is volatile where the compiler must issue each access. Volatile alone does not make cached High-WRAM coherent: cross-CPU flags use the uncached `0x26000000` mirror as documented in `include/saturn/hw.h` and `include/baroque/sys.h`.
- SCU DMA descriptors, VDP1 command words, VDP2 shadow registers, SMPC mailboxes, and SCSP command slots are written in their hardware-defined order. A portable aggregate assignment is not substituted for those sequences.
- The SCU-DSP and SCSP-DSP instruction words remain data/program payloads. They are not represented by SH-2 inline assembly, and their macro encodings must state destination, condition, DMA bank, and step fields.

## Rejected substitutions

The following tempting substitutions are explicitly rejected:

1. Replacing `int_set_vector.S` with ordinary C: the BIOS call and zero alignment halfword do not match the trial object.
2. Replacing `fixed.S` with mathematically equivalent C: `mac.l`, `xtrct`, divider, square-root, and normalization schedules differ even when numeric results agree.
3. Replacing `render_pipeline.S` with a C linked-list walk: the dual-worker/cache protocol and object-level pool placement differ.
4. Replacing `cpk_decode16.S` with a modern C implementation: without the historical Hitachi SHC personality, equal algorithmic output is not compiler provenance or byte proof.
5. Treating `SDDRVSA.TSK` as SH-2 source (it targets the Motorola 68000 sound CPU) or representing `IN_OUT.EXA`'s SCSP-DSP instructions as SH-2 assembly.
6. Changing pointer widths, packed fields, volatile qualifiers, or address aliases for host aesthetics: each is an ABI trial, not a cleanup.

**Proof:** the assembly-unit manifest binds every retained `.S` span; `docs/assembly.md` records the machine contracts; `src/AAA/start.S`, `src/AAA/adx_unpack.S`, `src/AAA/render_pipeline.S`, `src/CPK/cpk/cpk_dsp.S`, and `src/CPK/cpk/cpk_decode16.S` contain the non-portable instruction boundaries; `include/saturn/sh2.h`, `include/saturn/hw.h`, and `include/baroque/sys.h` contain the ABI and hardware wrappers.
