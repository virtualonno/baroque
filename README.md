# Baroque

A matching decompilation and disassembly of **Baroque** (*バロック*, Sting, May 1998, Sega Saturn, `T-33901G` V1.004) in C and Hitachi SH-2 assembly. One source tree targets all four High-WRAM SH-2 executables (the resident core `AAA.BIN` and the three runtime overlays `BRIGHT.BIN`, `CPK.BIN`, and `BRQ.BIN`) plus the SCSP-DSP effect program (`IN_OUT.EXA`), together with their linked Sega Basic Library, CRI ADX/Cinepak middleware, and Cygnus GNU C runtime units.

Read the technical book and interactive progress reports at [virtualonno.github.io/baroque](https://virtualonno.github.io/baroque/) ([single-page print edition](https://virtualonno.github.io/baroque/book/complete.html)).

![Matching progress](https://github.com/virtualonno/baroque/blob/pages/assets/progress.png?raw=true)

![Naming progress](https://github.com/virtualonno/baroque/blob/pages/assets/naming.png?raw=true)

## Source composition and verification

| Measure | Result |
| --- | --- |
| Compiled C source units | 474 / 496 (95.6%), including `src/SCSP/in_out.c` |
| Retained game and middleware `.S` units | 11; classified per span in [docs/assembly.md](docs/assembly.md) |
| Cygnus GNU C runtime `.S` units | 11 built wrappers backed by `src/shared/cygnus/`; listed in [docs/assembly.md](docs/assembly.md) |
| Data-only assembly units | 0; synthetic `src/data/` splits: 0 |
| Hardware intrinsic headers | `include/saturn/sh2.h`, `include/saturn/hw.h`, `include/baroque/sys.h`; retained C directives ledgered in [docs/kept-constructs.md](docs/kept-constructs.md) |

Cold builds reproduce all five declared retail binaries (`BRIGHT.BIN`, `AAA.BIN`, `CPK.BIN`, `BRQ.BIN`, and `IN_OUT.EXA`) byte-exactly with zero differing bytes, and all five pass `+0x100` origin shift verification (5/5 pass; [docs/building.md](docs/building.md), [docs/history.md](docs/history.md)). Deterministic dual-SH2 Sega Saturn emulator parity covers four scenarios (605,861,825 SH-2 instructions, zero undefined-behavior events, exact register/WRAM/VDP1/VDP2/CRAM/SCSP state against the retail disc) exercising all five rebuilt images, with one-byte mutation probes confirming live execution sensitivity in `BRIGHT.BIN`, `BRQ.BIN`, and `IN_OUT.EXA` ([docs/hardware-and-runtime.md](docs/hardware-and-runtime.md)). The retail SDDRVSA.TSK now has a trace-backed M68000 source-level reconstruction and the native Saturn runtime has exercised its real reset and PCM path ([docs/sddrvsa.md](docs/sddrvsa.md)). No original Saturn console hardware capture has been recorded, and `IP.BIN` plus the raw SDDRVSA.TSK payload remain outside the linked build on the retail disc.

## Builds

| Component | Disc file | Size | Routines | Load address | Entry | Role | SHA-256 |
| --- | --- | ---: | ---: | --- | --- | --- | --- |
| `BRIGHT` | `BRIGHT.BIN` | 14,584 B | 72 | `0x06058000` | `0x06058000` | Brightness calibration overlay | `120eab50d9bdc1d038f86c3ec73030d6541f6b55932bb5c1baac13e9144e0d70` |
| `AAA` | `AAA.BIN` | 137,800 B | 1,062 | `0x06004000` | `0x06004030` | Resident core (SBL, CRI ADX, DMA/SMPC/CD, 3D and audio core) | `9c5cbe6dbaf3ff7a530af9b5bff22d4e82eb8e2996739f74087c8f6c17f528e5` |
| `CPK` | `CPK.BIN` | 121,320 B | 462 | `0x06058000` | `0x06058000` | Cinepak FMV playback and backup-RAM overlay | `8787af79ea6b35430b550b39c8455ca2de1733ab612985773b3a726525c30468` |
| `BRQ` | `BRQ.BIN` | 257,132 B | 938 | `0x06058000` | `0x06058000` | Main gameplay overlay (Neuro Tower, actors, combat, UI) | `6376e643a57b431739fee95d260df26074ee5171534902038bc4879a75002d57` |
| `IN_OUT` | `IN_OUT.EXA` | 1,344 B | 0 | `0x25A0B000` | `0x25A0B540` | SCSP-DSP effect program (pass-through + 6x ADX de-emphasis) | `cdb32dd3e6604928bb988d7e7a1f3b6a1432a4a33d032df28cb3b9302c180141` |

## State

- Linked Sega Basic Library, CRI ADX, Cinepak 1.20, and Cygnus runtime modules are decompiled in `src/AAA/`, `src/CPK/`, `src/BRQ/`, and `src/shared/`, with the retained SH-2 assembly units (`start.S`, `render_pipeline.S`, `adx_unpack.S`, `fixed.S`, `trig.S`, `task_sync.S`, `task_switch.S`, `int_dispatch.S`, `int_set_vector.S`, `cpk_dsp.S`, the three Hitachi SHC-consistent 15-bit decoder callbacks in `cpk_decode16.S`, and Cygnus arithmetic stubs) inventoried in [docs/assembly.md](docs/assembly.md).
- Modern-compiler static soundness runs natively under Clang (`saturn` / `cygnus-sh2` 32-bit profile) across all 474 C translation units with zero compile errors and zero `strict_aliasing` findings ([docs/build-identities.md](docs/build-identities.md)).
- Matching is a claim about output bytes under the pinned tools, not recovery of original source spelling: where the compiler does not uniquely decide a construct, the C is a reconstruction and descriptive names are chosen here ([docs/names.md](docs/names.md)).
- `IP.BIN`, the raw Motorola 68000 SCSP sound driver payload (`SDDRVSA.TSK`), the 42 LZSS-compressed secondary SH-2 stage overlays (`BF*.BIN`, `TOWN*.BIN`, `LAB.BIN`, `TRAIN.BIN`, `TURO.BIN` loaded at `0x060B8000`), fonts, sound banks, and `.CAK`/`.ADX` media remain on the reader's retail disc and are catalogued in [docs/formats.md](docs/formats.md). The recovered M68000 listing and native overlay verifier are documented in [docs/sddrvsa.md](docs/sddrvsa.md), [docs/sddrvsa_m68k.md](docs/sddrvsa_m68k.md), and [docs/town-overlay-verification.md](docs/town-overlay-verification.md).

## Architecture

- Resident `AAA.BIN` stays mapped at `0x06004000–0x06056D9C` and swaps `CPK.BIN`, `BRIGHT.BIN`, and `BRQ.BIN` into the shared 608 KiB arena at `0x06058000` via the `0x06003FFE` selector and `CSH_Init()` cache invalidation ([docs/systems/boot-and-overlays.md](docs/systems/boot-and-overlays.md)).
- 3D scenes execute across both SH-2 CPUs from a 256-node `RenderTransform` command buffer (`0x06030000`) into opposite-end Gouraud staging buffers and double-buffered VDP1 tables (`0x25C00000`), paired with VBlank-flushed VDP2 scroll planes ([docs/systems/rendering-and-vdp.md](docs/systems/rendering-and-vdp.md)).
- Neuro Tower floors synthesize onto a 64×64 tile grid (`g_brq_floor_grid`) and 8×8 sector map (`g_brq_sector_rooms`) via room chaining, three-pass corridor linking, and junction merging ([docs/systems/dungeon-generation.md](docs/systems/dungeon-generation.md)), driving six static actor/entity/inventory pools and integer combat formulas ([docs/systems/actors-and-combat.md](docs/systems/actors-and-combat.md)).
- Audio combines Sting's 9-channel spatial SFX/ambient controller (`src/AAA/audio.c`), Sega's 68000 mailbox (`src/AAA/sbl/snd/snd.c`), and CRI ADX streaming decoded by SCU-DSP microcode (`g_adx_dsp_program`) or SH-2 assembly (`adx_unpack.S`) with SCSP DSP de-emphasis filters ([docs/systems/audio-and-adx.md](docs/systems/audio-and-adx.md)).
- Full-motion video and backup-RAM management run inside `CPK.BIN`, repurposing 512 KiB of VDP1 VRAM (`0x05C00000`) as a Cinepak 1.20 FILM ring buffer, bridging `.CAK` audio into `AAA.BIN`'s CRI ADX stream engine (`0x25A67E80`), and presenting 352×224 24-bit frames across a scanline-114 Timer0/VBlank two-bank VDP2 split ([docs/systems/cinepak-and-movies.md](docs/systems/cinepak-and-movies.md)).

## The build

No original disc images, executables, Sega SDK or CRI middleware archives or headers, or third-party compilers are committed in this repository. Building uses source-built Win32 reconstructions of Cygnus GNU SH-2 GCC `2.7-96Q3` (`cpp-sh-96q3.exe`, `cc1-sh-96q3.exe`; `-m2 -O2` by default, `-O0` for SBL CDC, sound, DSP, peripheral sample, and movie display units, and SH-1 `-O2` without `-m2` for Cygnus runtime units), Cygnus GNU SH COFF `binutils cygnus-2.6-96q3` (`as-sh-96q3.exe`, `ld-sh-96q3.exe`), and a source-built `2.7-95Q3`-compatible Cygnus SH compiler (`cc1-95q3.exe`, Cygnus `2.6-95Q2` plus Jim Wilson's pre-October-1995 SH patches) for 33 Cinepak 1.20 units inside `CPK.BIN` — not original Sega- or Cygnus-shipped Win32 binaries. See `config/baroque/` and [docs/building.md](docs/building.md) for exact tool SHA-256 digests, per-unit flags, and verification bounds.

### Verifying with `build.sh`

In a public distribution checkout, supply local source-built Win32 Cygnus `2.7-96Q3` / `binutils cygnus-2.6-96q3` tools (`SATURN_CPP`, `SATURN_CC1`, `SATURN_AS`, `SATURN_LD`) and source-built `2.7-95Q3`-compatible `cc1-95q3.exe` (`SATURN_CC1_95Q3`) for the 33 `cpk-95q3-sh` units in `CPK.BIN` matching the pinned digests in [docs/building.md](docs/building.md), along with period Cygnus `2.7-96Q3` headers (`SATURN_SDK0`) and a C99 host compiler (`HOST_CC`, auto-detected from `cc`, `gcc`, `clang`, `zig cc`, or `cl`) to build `config/baroque/build_tool.c`, then run `sh build.sh` (or `sh build.sh --help`, `-j N` / `JOBS=N`) from the root; see [docs/building.md](docs/building.md) for the full environment-variable block, tool SHA-256 digests, and verification limits. `.github/workflows/verify.yml` publishes the committed objdiff match reports from verified local builds without compiling in CI.

## Layout

| Path | Holds |
| --- | --- |
| `src/BRIGHT/` | Brightness calibration overlay C units (`bright_main.c` with `bright_models.inc`, `text_renderer.c`). |
| `src/AAA/` | Resident core C and SH-2 assembly units (Sting core, SBL 6.01, CRI ADX/SCSP, Cygnus runtime). |
| `src/CPK/` | Cinepak FMV playback and backup-RAM overlay C and assembly units. |
| `src/BRQ/` | Main gameplay overlay C units (dungeon generation, actors, combat, rendering, HUD, save). |
| `src/SCSP/` | SCSP-DSP effect program (`in_out.c`, semantic C macro encoding for `IN_OUT.EXA`). |
| `src/shared/` | Shared SBL and Cygnus runtime units compiled across multiple overlays. |
| `include/` | Shared game, hardware, SBL, middleware, and Cygnus headers. |
| `config/baroque/` | Per-program build metadata and verification tables. |
| `docs/` | Architecture chapters, subsystem references, binary formats, findings, and forensic appendices. |

## Technical Book & Documentation

Browse the 17-chapter technical book at [virtualonno.github.io/baroque](https://virtualonno.github.io/baroque/) ([single-page print edition](https://virtualonno.github.io/baroque/book/complete.html)), or read the Markdown chapters directly in this repository:

- [docs/program-map.md](docs/program-map.md): multi-CPU Saturn memory map, boot chain, overlay dispatch, executable inventory, and the subsystem index.
- [docs/building.md](docs/building.md): pinned toolchain hashes (including `cc1-95q3.exe`), per-unit flags, linker scripts, and verification limits.
- [docs/build-identities.md](docs/build-identities.md): compiler personalities, SH-2 ABI, literal pools, BSS shiftability, and modern-compiler soundness.
- [docs/stage-overlays.md](docs/stage-overlays.md): the three-tier load chain, all 42 compressed stage packs, LZSS framing, and secondary-image layout; [docs/town-overlay-verification.md](docs/town-overlay-verification.md) preserves the measured town-overlay verification report.
- [docs/hardware-and-runtime.md](docs/hardware-and-runtime.md): SH-2, SMPC, CD-Block/GFS, SCU, VDP1/VDP2, SCSP, and deterministic runtime-proof contracts.
- [docs/formats.md](docs/formats.md): retail disc filesystem inventory, `IP.BIN`, `SDDRVSA.TSK`/`TES.BIN`, LZSS codecs, stage overlays, text/UI formats, ADX/FILM containers, and Backup RAM records.
- [docs/sddrvsa.md](docs/sddrvsa.md): trace-backed M68000 source reconstruction, retail sound-bank playback, and the native verifier for all nine town overlays.
- [docs/names.md](docs/names.md): embedded disc strings, symbol provenance tiers, SH COFF prefixes, and cross-overlay exports.
- [docs/history.md](docs/history.md): release chronology, multi-layer disc overlays, and the three-compiler composition inside `CPK.BIN`.
- [docs/kept-constructs.md](docs/kept-constructs.md): the complete ledger of retained SH-2, SCU-DSP, SCSP-DSP, runtime, alignment, volatile, and compiler-shaped constructs.
- [docs/assembly.md](docs/assembly.md): per-span provenance for every SH-2 assembly unit and Cygnus runtime archive member.
- [docs/findings.md](docs/findings.md): code-verified retail bugs, unreached audio debug routines, orphaned disc binaries, and compiler forensics.

### Subsystem chapters

- [Boot and overlays](docs/systems/boot-and-overlays.md)
- [Rendering and VDP1/VDP2](docs/systems/rendering-and-vdp.md)
- [Dungeon generation](docs/systems/dungeon-generation.md)
- [Actors and combat](docs/systems/actors-and-combat.md)
- [Audio and CRI ADX](docs/systems/audio-and-adx.md)
- [Cinepak and movies](docs/systems/cinepak-and-movies.md)

## Licence

Original game: **Baroque** © 1998 Sting. No retail disc images, executables, Sega SDK files, CRI middleware binaries, or compiler binaries are committed in this repository.

The material authored here (reconstructed source text, names, comments, documentation, and build configuration) is licensed under both the Viral Public License ([LICENSE-VPL](LICENSE-VPL)) and the Source Seppuku License ([LICENSE-SSL](LICENSE-SSL)). The Cygnus GNU C runtime sources (`src/shared/cygnus/` and per-program wrappers) carry separate FSF provenance and notices (GPL version 2 or later with runtime linking permissions); see [docs/assembly.md](docs/assembly.md). That grant covers only what is authored here; the original game, Sega Basic Library, and CRI middleware remain their respective owners'.
