# Building and checking the images

This repository rebuilds all four primary High-WRAM SH-2 executables plus the SCSP-DSP effect image of the May 1998 Japanese Sega Saturn release of Baroque (`T-33901G`, V1.004, mastered `1998-04-10`) from whole compiled and assembled objects with zero retail gap inputs: `BRIGHT.BIN` (14,584 B), `AAA.BIN` (137,800 B), `CPK.BIN` (121,320 B), `BRQ.BIN` (257,132 B), and `IN_OUT.EXA` (1,344 B). Compare each individual linked file against the reference sizes and SHA-256 digests in [README.md](../README.md), not against a raw disc track or ISO image.

## Three-compiler composition and pinned tool hashes

No retail binaries, Sega SDK headers or archives, CRI middleware archives, or compiler executables are committed in this repository. Reproducing all five images requires five pinned host Win32 SH COFF tools supplied locally. None of these five `.exe` files are original Sega- or Cygnus-shipped Win32 binaries: all five (`cpp-sh-96q3.exe`, `cc1-sh-96q3.exe`, `cc1-95q3.exe`, `as-sh-96q3.exe`, and `ld-sh-96q3.exe`) are source-built Win32 reconstructions of Cygnus GNU GCC `2.7-96Q3` (`SOA-960904`), Cygnus GNU `binutils cygnus-2.6-96q3`, and a `2.7-95Q3`-compatible Cygnus SH compiler:

| Tool binary | Size | SHA-256 | Role and provenance |
| --- | ---: | --- | --- |
| `cpp-sh-96q3.exe` | 115,712 B | `39f417665d396c4fc85fa35e468bc1bd90f239e136e22467866e2b2954a440e8` | Source-built Win32 reconstruction of Cygnus GNU SH-2 GCC `2.7-96Q3` (`SOA-960904`) C preprocessor |
| `cc1-sh-96q3.exe` | 1,509,376 B | `db1e6a5c2112c8709bbb97595af8fa3159a38bed7281ad6e6621e0db3936c579` | Source-built Win32 reconstruction of Cygnus GNU SH-2 GCC `2.7-96Q3` (`SOA-960904`) C compiler (all of `BRIGHT`, `AAA`, `BRQ`, `IN_OUT`, and `CPK` front end / newer units) |
| `cc1-95q3.exe` | 1,522,353 B | `9e7d37ec2126842a27ab812374fb8fa43cf112ed38d1ad3edf67e0ea9ecbc5c6` | Source-built Win32 reconstruction of a `2.7-95Q3`-compatible Cygnus SH compiler for 33 units inside `CPK.BIN` (provenance below) |
| `as-sh-96q3.exe` | 363,520 B | `e2068f67ff9dbd4d442bf16936d628a9bcdf5adf0cc3c06ff4d1d38efdde1f4f` | Source-built Win32 reconstruction of Cygnus GNU SH COFF assembler (`binutils cygnus-2.6-96q3`) |
| `ld-sh-96q3.exe` | 338,944 B | `22e4aec11e9c2e53a74e56168e5ae9bbb10ba9c89780e907f0e7c5af11f23ceb` | Source-built Win32 reconstruction of Cygnus GNU SH COFF linker (`binutils cygnus-2.6-96q3`) |

`BRIGHT.BIN`, `AAA.BIN`, `BRQ.BIN`, and `IN_OUT.EXA` compile exclusively with `cc1-sh-96q3.exe` and `as-sh-96q3.exe`. Inside `CPK.BIN`'s 25,152-byte `CPK Version 1.20 1995-10-05` block (`0x060631B8–0x060693F8`), three SH toolchains appear side by side (see [history.md](history.md)):

- Source-built Cygnus `2.7-96Q3` (`cc1-sh-96q3.exe`) compiles Sting's movie front end, backup UI, display/DMA tail, and the remaining Cinepak 1.20 units (`cpk_err.c`, `cpk_mng.c`, `cpk_snd.c`, `cpk_pcm_bridge.c`, and the 22 units using the `cpk-pools` configuration in `config/baroque/flags.tsv`).
- Reconstructed Cygnus 95Q3-compatible `cc1-95q3.exe` compiles 33 Cinepak 1.20 units under the `cpk-95q3-sh` configuration in `config/baroque/flags.tsv`. This binary is not an original Sega-distributed 1995 executable; it is a compatible period C compiler reconstructed from Cygnus `2.6-95Q2` plus Jim Wilson's pre-1995-10-05 SH patches (`1995-03-22` SH changes, `1995-07-28` `r0+rN` address-reload peepholes, `1995-08-21` `output_stack_adjust` interrupt-safety fix, GCC 2.7.0 `reload1.c` with `last_spill_reg` reset and `udivsi3`/`divsi3`/`mulsi3_call`/`block_move_real` expanders, and GCC 2.7.1 SH widening multiply and high-part patterns `mulsidi3`/`umulsidi3`/`smulsi3_highpart`/`umulsi3_highpart`).
- The three 15-bit RGB555 Cinepak decoder callbacks at `0x06068ED4–0x060693F8` (1,316 bytes: `_cpk_expand_codebook16`, `_cpk_draw_intra16`, `_cpk_draw_inter16`) exhibit Hitachi SHC-consistent codegen (descending `r14..r8` register-save prologues and `xtrct` pixel loops). Because no matching period Hitachi SHC binary is staged in this build, those three callbacks are retained as documented SH-2 assembly in `src/CPK/cpk/cpk_decode16.S` and assembled with `as-sh-96q3.exe` (see [assembly.md](assembly.md)).

## Per-unit compiler recipes and flags

The build applies per-unit flags recorded in `config/baroque/flags.tsv` rather than a single global command line. Include search order places this repository's `include/` ahead of the external Cygnus `2.7-96Q3` `INCLUDE` root (`@sdk0`).

| Recipe | Compiler | Flags | `zero_pool_fill` | Unit count and scope |
| --- | --- | --- | --- | --- |
| Default | `cc1-sh-96q3.exe` | `-m2 -O2` | No | All remaining C units across `BRIGHT`, `AAA`, `CPK`, and `BRQ` |
| `cygnus-libc` | `cc1-sh-96q3.exe` | `-O2 -fno-builtin` (SH-1, no `-m2`) | No | 7 newlib units in `src/AAA/cygnus/` (`abort`, `atexit`, `mallocr`, `strncpy`, `memcmp`, `strncmp`, `syscalls`) |
| `cygnus-sh1` | `cc1-sh-96q3.exe` | `-O2` (SH-1, no `-m2`) | No | 13 Cygnus runtime units (`AAA`: `malloc`, `main_ctors`, `raise`, `sbrkr`, `signalr`; `BRQ`: `dp_bit`, `fp_bit`, `muldi3`, `wide_integer`; `CPK`: `dp_bit`, `fp_bit`, `muldi3`, `lshrdi3`) |
| `cdc` | `cc1-sh-96q3.exe` | `-m2 -O0` | No | 7 SBL CD-Block units in `src/AAA/sbl/cdc/cdc_*.c` (`host`, `drive`, `status`, `filter`, `play`, `sector`, `file`) |
| `sound` | `cc1-sh-96q3.exe` | `-m2 -O0` | No | 2 SBL sound/DSP units (`src/AAA/sbl/snd/snd.c`, `src/AAA/sbl/dma/dsp.c`) |
| `peripheral` | `cc1-sh-96q3.exe` | `-m2 -O0` | No | 1 SBL SMPC sample unit (`src/AAA/sbl/per/per_sample.c`) |
| `cpk-display` | `cc1-sh-96q3.exe` | `-m2 -O0` | No | 3 movie display units (`src/CPK/movie/movie_display.c`, `movie_display.commands.c`, `movie_display.rotation.c`) |
| `cpk-pools` | `cc1-sh-96q3.exe` | `-m2 -O2` | Yes | 22 Cinepak 1.20 units in `src/CPK/cpk/` whose constant pools and switch tables pad with `0x0000` instead of SH `nop` (`0x0009`) |
| `cpk-95q3-sh` | `cc1-95q3.exe` | `-m2 -O2 -fno-omit-frame-pointer` | Yes | 33 Cinepak 1.20 units in `src/CPK/cpk/` (`cpk_byte_time.c` through `cpk_timer.c`) |

Many C units include initialized data tables from sibling `.inc` files (for example `src/BRQ/player/item_catalog.inc` or `src/AAA/codec/adx_data.inc`). Compile only the owning `.c` translation unit; the linker script places its `.text` and `.data` sections independently.

## Reference comparison archives

All Cygnus runtime members used by `AAA.BIN`, `CPK.BIN`, and `BRQ.BIN` are compiled or assembled from source in `src/shared/cygnus/` and per-program wrappers (`src/*/cygnus/`). The six period Cygnus `2.7-96Q3` archives listed in `config/baroque/libraries.tsv` serve only as byte-level provenance references and are never linked into the build:

| Archive ID | Cygnus `2.7-96Q3` path | SHA-256 |
| --- | --- | --- |
| `cygnus-libc-default` | `LIB/LIBC.A` (SH-1) | `57803cfb07f28a8b2cd5c7ff549a34985d2012d3b8a843151034ac72d2aab309` |
| `cygnus-libm-default` | `LIB/LIBM.A` (SH-1) | `555e9990c71a96770ff1d88634a10be61354eaf5895a26a24fba7c06f194c48a` |
| `cygnus-libgcc-default` | `LIB/LIBGCC.A` (SH-1) | `23fffdf1889387b0622fc640c63a5e527cf6b4f979a87bca40dfa2c19a7b6a81` |
| `cygnus-libc-m2` | `LIB/M2/LIBC.A` (SH-2) | `b28a96e547beb0e4afda38c9f5154f6534f421687990e9243f8e7e64513aca7c` |
| `cygnus-libm-m2` | `LIB/M2/LIBM.A` (SH-2) | `5b878100d155c3102716ada9dc7228edd3e9cf5257b2164c2faca7605159969a` |
| `cygnus-libgcc-m2` | `LIB/M2/LIBGCC.A` (SH-2) | `a14ebd01aeae6884c32ff8bdc66f285587a7839b9ae78c563916c6a5bc8cc669` |

## Link order, cross-overlay symbol bridge, and BRQ object boundaries

Six linker scripts under `link/` establish exact COFF object placement and section alignment:

- `link/aaa.ld`: places 120 `.text` objects from `0x06004000`, `.data` from `0x06023900`, and C-owned relocatable `.bss` from `0x06025A50` through `_end = 0x06056D9C`, with 14 relocatable section/interior-entry assignments and only one fixed absolute hardware binding (`_g_spr_dma_table = 0x060FC000`).
- `link/aaa_syms.ld`: exports 943 absolute SH COFF symbols (`_aaa_*`, `_GFS_*`, `_SCL_*`, `_SPR_*`, `_SND_*`, `_adx*`, resident globals) included by all three primary overlay linker scripts (`INCLUDE "link/aaa_syms.ld"`).
- `link/bright.ld`: places 4 `.text` objects at `0x06058000` (`bright_main.o`, `text_renderer.o`, `scl_color.o`, `dma_cpu.o`), `.data` at `0x0605ABF0`, `.bss` at `0x0605B900`.
- `link/cpk.ld`: places 94 `.text` objects at `0x06058000`, `.data` at `0x06074D60`, C-owned relocatable `.bss` at `0x060759F0–0x060ED140`, plus the uncached slave-mailbox alias `_g_cpk_slv_func_uc = ABSOLUTE(_g_cpk_slv_func + 0x20000000)`.
- `link/brq.ld`: places 277 `.text` objects at `0x06058000`, `.data` at `0x0608B860`, C-owned relocatable `.bss` at `0x06096C70–0x060A36B4`, plus 32 relocatable symbol assignments.
- `link/in_out.ld`: places `in_out.o(.data)` at SCSP Sound RAM `0x25A0B000` (`1,344 B`, zero SH-2 code partition).

Two BRQ object boundaries illustrate how COFF alignment and cross-routine literal pools interact with `ld-sh-96q3.exe`:

- The palette sequence ends with halfword `0x8000` at `0x06087B84` (330 bytes from its input section start); `ld-sh-96q3.exe` pads the following input section with two zero bytes to restore longword alignment.
- The line-window code ends at `0x06089C08`, immediately followed by 16 bytes of big-endian quiet-NaN and fraction masks emitted before the `dp_bit.o` `FP_PACK` (`_pack_d`) helper. Similarly, division by ten in `brq_u32_to_digits()` loads the constant `0xCCCCCCCD` at `0x06058C24`, four bytes before its own entry label. Verifying object `.text` sections whole rather than routine-by-routine preserves these cross-boundary pool constants.

## Standalone public verification (`build.sh`)

`build.sh`, the shared ISO C99 helper `config/baroque/build_tool.c`, the declarative link tables under `config/baroque/link/` (`programs.tsv`, `<PROGRAM>.ld`, `<PROGRAM>.units.tsv`), and the build tables `config/baroque/{builds.tsv,sections.tsv,flags.tsv,tools.tsv,headers.sha256,libraries.tsv}` reproduce all five retail images directly from the committed source tree. In a POSIX shell with `sha256sum` (or `shasum`) and a C99 host compiler (`cc`, `gcc`, `clang`, `zig cc`, or `cl`; override via `HOST_CC`), point environment variables at your local pinned tools and external Cygnus `2.7-96Q3` `INCLUDE` directory (`@sdk0` in `config/baroque/headers.sha256`):

```sh
export SATURN_CPP="$tools/cpp-sh-96q3.exe"
export SATURN_CC1="$tools/cc1-sh-96q3.exe"
export SATURN_CC1_95Q3="$tools/cc1-95q3.exe"
export SATURN_AS="$tools/as-sh-96q3.exe"
export SATURN_LD="$tools/ld-sh-96q3.exe"
export SATURN_SDK0="$headers"
sh build.sh
```

Run `sh build.sh --help` for the complete list of flags and environment variables (`--build-dir DIR` / `SATURN_OUT`, `-j N` / `JOBS`, `--report DIR`, `HOST_CC`, and optional `[PROGRAM...]` filtering). The script compiles `config/baroque/build_tool.c` once into the build directory, preprocesses `.S` units, runs C units through `cpp` and `cc1` (using `SATURN_CC1_95Q3` for the 33 `cpk-95q3-sh` units in `CPK.BIN`), applies `zero-pool-fill` and multi-section GAS 2.7 `split-asm` / `rewrite-split-ld` through `build_tool` where needed, links SH COFF images and extracts flat binaries via `build_tool coff-to-bin` to `${SATURN_OUT:-build}/<COMPONENT>/linked.bin`, and verifies each SHA-256 digest before advancing. `.github/workflows/verify.yml` publishes the committed objdiff match reports from verified local builds without compiling in CI. If a linked image diverges, verify tool hashes, include order (`include/` before `@sdk0`), and per-unit flags first, then inspect object order and alignment at the first differing byte.

## Verification boundaries

| Artifact or behaviour | Verified status | Scope |
| --- | --- | --- |
| `BRIGHT.BIN`, `AAA.BIN`, `CPK.BIN`, `BRQ.BIN`, `IN_OUT.EXA` (including `g_adx_dsp_program`, `cpk_dsp.S`, and `src/SCSP/in_out.c`) | Byte-exact SHA-256 match + `+0x100` shift-check PASS (`5/5`) | Whole-object link from `src/` with zero retail gap inputs under the pinned tools above |
| `IP.BIN` (32,768 B; 7,724 B active) | Not rebuilt | Documented from retail disc LBA 0–15 ([formats.md](formats.md)); remains on reader's media |
| `SDDRVSA.TSK` (25,860 B) | Native source assembly and execution verified | [`sddrvsa_m68k.md`](sddrvsa_m68k.md) plus semantic declarations in [`sddrvsa_data.asm`](sddrvsa_data.asm) assemble without a retail input to SHA-256 `bb8e3c2ec245cab025250af606266716f92f220745939f71d694b38bfd2663e0`; the installed Baroque engine repeats the exact comparison and sound-bank playback, while retail remains an independent oracle ([`docs/sddrvsa.md`](sddrvsa.md)) |
| 42 secondary SH-2 stage overlays (`BF*.BIN`, `TOWN*.BIN`, `LAB.BIN`, `TRAIN.BIN`, `TURO.BIN`) | Not rebuilt | LZSS-compressed `0x060B8000` stage bundles (`BrqFixtureSet` + stage callbacks) on retail media |
| Unreferenced `ENE00.BIN` (162 B) and `MENU.SLB` (2,575 B) | Not rebuilt | Documented from retail media ([findings.md](findings.md)) |
| Deterministic dual-SH2 Sega Saturn emulator execution | Verified (`4/4` scenarios equal, `0` UB) | Deterministic side-by-side parity over `605,861,825` SH-2 instructions across `boot_aaa_cpk` (350 frames), `title_skip_menu` (1,250 frames), `brightness_calibration` (2,500 frames), and `new_game_brq` (2,600 frames) with all five rebuilt images (`AAA`, `CPK`, `BRIGHT`, `BRQ`, `IN_OUT`) mounted; 1-byte mutation probes verified divergence detection in `BRIGHT.BIN`, `BRQ.BIN`, and `IN_OUT.EXA` ([hardware-and-runtime.md](hardware-and-runtime.md)) |
| Real Sega Saturn console hardware execution | Not verified | No physical Saturn console trace has been recorded; byte-exact linking and deterministic dual-SH2 emulator parity establish exact equivalence under the pinned tools and emulator |
