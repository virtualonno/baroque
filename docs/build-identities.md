# Build identities and link contracts

Baroque's matching build is a big-endian SH-2 COFF build, not a generic C build. The retail image is the authority for section boundaries, address classes, pool placement, and padding; the source and configuration reproduce those facts with the pinned Cygnus personalities.

## Identity matrix

| Component | Historical personality | Recipe | Role | Evidence |
| --- | --- | --- | --- | --- |
| Sting game code | Cygnus GNU SH `2.7-96Q3` | `-m2 -O2` unless a unit recipe overrides it | Resident `AAA`, `BRIGHT`, `BRQ`, and the game-owned part of `CPK` | the target build manifest and matched image section maps |
| Sega resident SBL | Cygnus GNU SH `2.7-95Q3`-consistent personality (rebuilt byte-exact with pinned `2.7-96Q3` tools) | SH-2 COFF ABI; the resident SBL units retain their recorded optimization level, including `-m2 -O0` driver units | CD-Block/GFS, task, interrupt, fixed/trig, DMA, SCL, SPR, PER, SND, and BIOS-facing support | `docs/history.md`, `docs/assembly.md`, `src/AAA/sbl/`, `include/saturn/` |
| Cygnus runtime | `2.7-96Q3` SH-1 multilib where recorded | `-O2`, with `-fno-builtin` for the seven newlib units | newlib and libgcc members linked into the images | the target build manifest and `src/shared/cygnus/` |
| Cinepak 1.20 body | Period-compatible Cygnus SH-2 95Q3 reconstruction for the older CPK block | `-m2 -O2 -fno-omit-frame-pointer`, zero pool fill | 33 pre-October-1995 Cinepak units | the target build manifest and `docs/history.md` |
| 15-bit Cinepak decoder callbacks | Hitachi SHC-consistent codegen, source not recovered | Retained SH-2 assembly; no claim that modern SHC reproduces the 1995 scheduler | `_cpk_expand_codebook16`, `_cpk_draw_intra16`, `_cpk_draw_inter16` | `src/CPK/cpk/cpk_decode16.S`, `docs/assembly.md` |
| SCSP-DSP effect program | 64-bit SCSP `MPRO` + `COEF` microprogram | Structured C macro data (`src/SCSP/in_out.c`, `link/in_out.ld`) | `IN_OUT.EXA` (`0x25A0B000`, pass-through + 6x CRI ADX de-emphasis) | `src/SCSP/in_out.c`, `docs/kept-constructs.md` |

The `2.7-95Q3` label belongs to Sega's resident SBL personality. It must not be silently substituted with the game-code `2.7-96Q3` label: the two personalities differ in instruction scheduling, delay-slot choices, and object padding. The reconstructed CPK 95Q3-compatible compiler is a separate, explicitly disclosed compatibility tool; it is not evidence that the SBL objects were rebuilt from the same source recipe.

## SH-2 ABI and scalar model

All five declared retail images build through the big-endian SH-2 COFF toolchain (`IN_OUT.EXA` is data-only SCSP-DSP microcode at `0x25A0B000`, while the four SH-2 executables `AAA.BIN`, `BRIGHT.BIN`, `CPK.BIN`, and `BRQ.BIN` execute under the big-endian SH-2 ABI): arguments are passed in the SH-2 register/stack convention, return values occupy the ABI-defined registers, `int`-sized game scalars are 32 bits, and pointers are 32-bit addresses. The compiler emits SH-2 delay slots and places literal pools in reachable `.text` input sections. A pool is part of the matched object span, not an optional compiler artifact: changing a branch, alignment directive, or input-object order can move a pool and change every following address.

The source therefore keeps narrow wrappers for `sts`/`lds`, `stc`/`ldc`, `trapa`, `mac.l`, cache control, BIOS vectors, and volatile hardware locations. Those contracts are declared in `include/saturn/sh2.h`, `include/saturn/hw.h`, and `include/baroque/sys.h`; ordinary C expresses the surrounding state machines.

## Compiler recipes

The default game recipe is:

```text
cpp-sh-96q3.exe -> cc1-sh-96q3.exe -m2 -O2 -> as-sh-96q3.exe -> ld-sh-96q3.exe
```

The checked-in configuration records the exceptions rather than hiding them in source:

| Recipe | Flags | Purpose |
| --- | --- | --- |
| default | `-m2 -O2` | Sting game units and ordinary SH-2 middleware |
| `cygnus-libc` | `-O2 -fno-builtin` | Seven newlib units whose original object uses the SH-1 library personality |
| `cygnus-sh1` | `-O2` | Thirteen SH-1 runtime units |
| `cdc` | `-m2 -O0` | SBL CD-Block driver units |
| `sound` | `-m2 -O0` | SBL sound and DSP bridge units |
| `peripheral` | `-m2 -O0` | SBL SMPC peripheral sample |
| `cpk-display` | `-m2 -O0` | Cinepak display bridge units |
| `cpk-pools` | `-m2 -O2`, zero pool fill | Cinepak units whose retail object has zero halfword pool padding |
| `cpk-95q3-sh` | `-m2 -O2 -fno-omit-frame-pointer`, zero pool fill | 33 older Cinepak units |

`-m2 -O2` is therefore the dominant identity, not a universal switch. The recipe table in the target build manifest is the authoritative per-unit list.

## Section architecture

The five flat images (`AAA.BIN`, `BRIGHT.BIN`, `CPK.BIN`, `BRQ.BIN`, and data-only `IN_OUT.EXA`) occupy up to three address classes:

| Image | Load origin | `.text` end | `.data` | `.bss` contract |
| --- | --- | --- | --- | --- |
| `AAA.BIN` | `0x06004000` | `0x06023900` | `0x06023900..0x06025A48` | `0x06025A50..0x06056D9C` |
| `BRIGHT.BIN` | `0x06058000` | `0x0605ABF0` | `0x0605ABF0..0x0605B8F8` | `0x0605B900..0x0605BE20` |
| `CPK.BIN` | `0x06058000` | `0x06074D60` | `0x06074D60..0x060759E8` | `0x060759F0..0x060ED140` |
| `BRQ.BIN` | `0x06058000` | `0x0608B860` | `0x0608B860..0x06096C6C` | `0x06096C70..0x060A36B4` |
| `IN_OUT.EXA` | `0x25A0B000` | `0x25A0B540` (data-only) | `0x25A0B000..0x25A0B540` | none |

`link/aaa.ld`, `link/bright.ld`, `link/cpk.ld`, `link/brq.ld`, and `link/in_out.ld` preserve this order. `link/aaa_syms.ld` is the frozen resident export bridge consumed by all three primary overlays. The primary overlay origin is `0x06058000`; the secondary stage-overlay origin is `0x060B8000` after decompression.

All resident and overlay `.bss` storage is C-owned and relocatable (`+0x100` shift-check passes all five executables); `link/aaa.ld` retains only `_g_spr_dma_table = 0x060FC000` for the fixed hardware DMA arena, and `link/cpk.ld` derives `_g_cpk_slv_func_uc` relatively from `_g_cpk_slv_func + 0x20000000`. BSS ordering and alignment gaps preserve retail layout.

## Literal pools, alignment, and zero fill

SH-2 `mova` and PC-relative loads constrain literal-pool reach. The pool remains in the same input `.text` object as the referencing routine when the retail object does so. Halfword-ending object boundaries use zero fill where the retail COFF object uses `0x0000`; ordinary GNU SH alignment otherwise emits the SH `nop` halfword `0x0009`. The documented `.balignw 4, 0` sites and CPK zero-pool recipes are therefore byte-identity controls, not style preferences.

The same rule applies to embedded SCU-DSP words: `g_adx_dsp_program` is initialized data in `src/AAA/codec/adx_data.inc`, while the CPK DSP program is a `.text` payload in `src/CPK/cpk/cpk_dsp.S`. Their word order, endianness, and trailing zero words are part of the executable identity.

## BSS shiftability contract

The `+0x100` test is an origin-only verification, not a source rewrite and not a permission to edit a linker script. For each of the five images, a verification harness may relink a private copy with the image origin shifted by `0x100`, then classify every changed address:

1. C-owned `.text`, `.data`, `.bss`, local pools, and internal relocations must move by exactly `+0x100`.
2. Hardware, BIOS, MMIO, uncached aliases, and deliberately shared work arenas must remain fixed.
3. Resident imports in an overlay must remain at the resident `AAA` addresses; only the overlay-owned sections shift.
4. Startup descriptors, section ends, alignment gaps, and BSS ordering must move consistently with the shifted image.
5. Any old C-owned address, unexplained absolute relocation, changed gap, or stale descriptor fails the check.

This test verifies relocation classification and storage ownership. It does not authorize changing `link/aaa.ld`, `link/cpk.ld`, `link/brq.ld`, `link/bright.ld`, `link/in_out.ld`, or the BSS anchors in `link/aaa_syms.ld`.

## Modern-compiler soundness

The modern compiler pass is a host-side soundness check, not a replacement build. Clang runs natively via the `saturn` provider's 32-bit big-endian `cygnus-sh2` profile across all 474 C translation units in `BRIGHT`, `AAA`, `CPK`, `BRQ`, and `IN_OUT` with zero compile errors and zero `strict_aliasing` findings; it must not be used to claim SH-2 bytes, delay slots, or volatile ordering.

The soundness review covers:

- C syntax and declarations under the modern compiler profile;
- explicit 32-bit address conversions and function-pointer tables;
- volatile MMIO and uncached aliases;
- inline SH-2 wrappers in `include/saturn/sh2.h`;
- `-Werror` only for diagnostics that describe a genuine source defect, never for a deliberate Saturn-width contract.

A successful modern pass proves that the documented C model is reviewable by a current compiler. The pinned Cygnus build remains the only byte-identity authority.

**Proof:** the target build manifest records all five origins, section ends, compiler personality, and modern-compiler profile; the assembly-unit manifest records the assembly spans; `link/aaa.ld`, `link/bright.ld`, `link/cpk.ld`, `link/brq.ld`, and `link/in_out.ld` record the section order and BSS cursors; `src/AAA/start.S` consumes the resident descriptors.
