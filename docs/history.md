# Release provenance and compiler archaeology

This repository targets the single retail Sega Saturn release of **Baroque** (*バロック*, Sting, Japan): product code `T-33901G`, version `V1.004`, mastered `1998-04-10`, published May 1998. No other regional release, pressing, revision, or platform port is targeted or claimed here.

## Retail disc chronology

Five distinct build dates are embedded verbatim across the retail disc's system area, SH-2 executables, and 68000 sound driver (established by direct inspection of the retail disc image):

| Date / timestamp | Disc file | Embedded banner | Component |
| --- | --- | --- | --- |
| `1994` | `IP.BIN` (`+0x0DBB`) | `COPYRIGHT(C) SEGA ENTERPRISES,LTD. 1994 ALL RIGHTS RESERVED` | Sega Saturn license/security bootstrap |
| `1995-10-05` | `CPK.BIN` (`0x060632B4`) | `CPK Version 1.20 1995-10-05` | Sega Saturn Cinepak 1.20 FMV library |
| `1997-04-11` | `AAA.BIN` (`0x06018040`) | `GFS_SBL Version 2.14 1997-04-11` | Sega Basic Library Game File System |
| `1997-06-30 14:33` | `SDDRVSA.TSK` (`+0x1022`) | `Ver- 2.09 << SEGASATURN >>Mon Jun 30 1997 14:33` | Sega Saturn Motorola 68000 sound driver |
| `1998-04-10 00:19:27` | `IP.BIN` / ISO-9660 PVD | `19980410` / `1998041000192700` | Disc mastering timestamp (`T-33901G` `V1.004`) |

No internal chronology between the four primary SH-2 executables (`AAA.BIN`, `BRIGHT.BIN`, `CPK.BIN`, and `BRQ.BIN`) is inferred from these timestamps alone; all four binaries ship together on the same `1998-04-10` master and share `AAA.BIN`'s exact 943-symbol export table (`link/aaa_syms.ld`).

## Toolchain archaeology across the four executables

`BRIGHT.BIN`, `AAA.BIN`, and `BRQ.BIN` link exclusively from Cygnus GNU SH-2 GCC `2.7-96Q3` objects plus SH-2 assembly. Within those three images, per-library build conventions remain visible in the machine code:

- Sting's game code, CRI ADX C units, and most SBL modules (`GFS`, `SCL`, `SPR`, `DMA`, `PER`, `INT`) compile with `-m2 -O2`.
- SBL's CD-Block driver (`src/AAA/sbl/cdc/cdc_*.c`), 68000 sound bridge and SCU-DSP wrapper (`snd.c`, `dsp.c`), SMPC peripheral sample (`per_sample.c`), and `CPK.BIN`'s three display units (`movie_display.c`, `movie_display.commands.c`, `movie_display.rotation.c`) compile unoptimized at `-m2 -O0`.
- Cygnus newlib and libgcc runtime members (`src/*/cygnus/`) compile for default SH-1 (`-O2`, without `-m2`; `-fno-builtin` on seven newlib string/memory/system units), matching Cygnus `2.7-96Q3`'s default `LIB/LIBC.A` and `LIB/LIBGCC.A` rather than the `LIB/M2/` multilibs.

The main compiler anomaly sits inside `CPK.BIN`. While Sting's movie front end, backup-RAM menu, initialized data, and display/DMA tail compile with Cygnus `2.7-96Q3`, the 25,152-byte `CPK Version 1.20 1995-10-05` block (`0x060631B8–0x060693F8`) mixes objects from three distinct SH compilers side by side:

- Cygnus `2.7-96Q3` compiles the CRI ADX/PCM bridge (`cpk_pcm_bridge.c`), Cinepak manager (`cpk_mng.c`), sound and error helpers (`cpk_snd.c`, `cpk_err.c`), and 22 pool-aligned Cinepak units (`cpk-pools` in `config/baroque/flags.tsv`).
- A pre-October-1995 Cygnus SH-2 GCC build accounts for 33 Cinepak units (`cpk-95q3-sh` in `config/baroque/flags.tsv`), evidenced by 29 occurrences of `or r0, r0` (`0x200B`) in branch delay slots across `0x06066968–0x0606846C` (a delay-slot filler that neither `BRIGHT.BIN`, `AAA.BIN`, `BRQ.BIN`, nor `cc1-sh-96q3.exe` ever emits), together with frame-pointer retention and earlier reload and widening-multiply patterns. Those 33 units compile from C to matching bytes under the reconstructed 95Q3-compatible `cc1-95q3.exe` (`-m2 -O2 -fno-omit-frame-pointer` with zero pool fill; see [building.md](building.md) for the exact Cygnus `2.6-95Q2` and Jim Wilson 1995 patchset provenance).
- Hitachi SHC originally compiled the three 15-bit RGB555 Cinepak decoder callbacks at `0x06068ED4` (`_cpk_expand_codebook16`, 676 B), `0x06069178` (`_cpk_draw_intra16`, 300 B), and `0x060692A4` (`_cpk_draw_inter16`, 340 B), totaling 1,316 bytes with descending `r14..r8` callee-save prologues and `xtrct` inner loops alongside the 32-word SCU-DSP copy microcode in `src/CPK/cpk/cpk_dsp.S`. Because no matching period Hitachi SHC binary is staged, those three callbacks remain documented SH-2 assembly in `src/CPK/cpk/cpk_decode16.S` ([assembly.md](assembly.md)).

## Multi-layer overlay architecture on disc

Beyond the four primary High-WRAM executables (530,836 bytes total on disc, containing 61,156 bytes of initialized `.data`), retail media inspection establishes two further layers of SH-2 code on the disc:

- All 42 LZSS-compressed stage packs (`BF01..BF22S.BIN`, `TOWN.BIN`, `TOWN00..07.BIN`, `LAB.BIN`, `TRAIN.BIN`, `TURO.BIN`) decompress to `0x060B8000` (`g_brq_fixtures`) as secondary SH-2 overlays carrying compiled `g_brq_fixtures->setup` routines (42 of 42) and fixture constructor tables (38 of 42) totaling 598,012 bytes of stage code and tail data ([formats.md](formats.md)).
- One unreferenced 162-byte file at the final LBA of Track 1 (`ENE00.BIN`, FID 87, LBA 174586) holds an SH-2 overlay test stub (`"Over Lay TEST PROGRAM\n\n"`) linked at `0x060E0000` whose literal pool targets `0x06026900`, `0x06026ABC`, `0x06026B28`, and `0x06026B4C` (addresses inside `AAA.BIN`'s `.bss` on the shipped disc, past its shipped `.text` end at `0x06023900`; see [findings.md](findings.md)).

## Reconstruction scope and verification milestones

Early verification placed individual compiled routines at fixed addresses while filling uncovered intervals from retail images. `BRIGHT.BIN`, `AAA.BIN`, `BRQ.BIN` (closing with the nearest-target search at `0x0605F54C`), `CPK.BIN`, and the SCSP-DSP image `IN_OUT.EXA` have all progressed to whole-object links from source with zero retail gap inputs under the pinned tools documented in [building.md](building.md). Matching SHA-256 digests establish binary identity of all five rebuilt images (including both embedded SCU-DSP programs) under those tools, and four deterministic dual-SH2 Saturn emulator scenarios (`605,861,825` SH-2 instructions, zero undefined-behavior events; [hardware-and-runtime.md](hardware-and-runtime.md)) verify runtime parity across all five rebuilt images. Physical Sega Saturn console runs and execution of all 42 secondary stage overlays remain outside that verification set.
