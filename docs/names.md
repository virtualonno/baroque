# Naming conventions and symbol provenance

Byte-exact compilation cannot recover original local spelling, internal helper names, or translation-unit filenames from stripped SH COFF flat binaries. Every symbol in this repository therefore belongs to one of four explicit provenance tiers, separating strings and API spellings evidenced by the retail disc or period libraries from descriptive names chosen here.

## Evidence embedded in the retail disc

The four primary SH-2 executables carry no symbol tables, and only a small set of ASCII strings survive inside them and the accompanying disc binaries:

| Binary | Offset / VA | Embedded string | What it establishes |
| --- | --- | --- | --- |
| `IP.BIN` | `+0x0000`, `+0x1748` | `SEGA SEGASATURN`, `T-33901G`, `V1.004`, `19980410`, `BAROQUE`, `Heap and stack collision` | Release identity, peripherals (`JE`), and Cygnus `sbrk` runtime in `SYS_INIT` |
| `AAA.BIN` | `0x06018040` | `GFS_SBL Version 2.14 1997-04-11` | Sega Basic Library Game File System release and date |
| `AAA.BIN` | `0x06023544` | `Heap and stack collision` | Cygnus newlib `syscalls.c` (`sbrk`) diagnostic string |
| `CPK.BIN` | `0x06058DB0–0x06058E47` | `DEMO.CAK` through `TITLE01.CAK` (13 names) | Exact `.CAK` movie filenames referenced by `g_cpk_movie_names[]` |
| `CPK.BIN` | `0x0605C3AC`, `0x06075158` | `BAROQUE___1`, `BAROQUE___0` | Saturn Backup RAM save filename templates |
| `CPK.BIN` | `0x060632B4`, `0x060664A4` | `CPK Version 1.20 1995-10-05`, `cpkd_sys_start` | Sega Cinepak 1.20 library release, date, and debug tag |
| `BRQ.BIN` | `0x06096C48` | `BAROQUE___0` | Backup RAM save filename template (`src/BRQ/save/save_slots.inc`) |
| `SDDRVSA.TSK` | `+0x1022` | `Ver- 2.09 << SEGASATURN >>Mon Jun 30 1997 14:33` | Sega Saturn 68000 sound driver release and build timestamp |
| `IN_OUT.EXA` | `+0x0000` | `in_out.EXB` | SCSP DSP effect binary identifier |
| `ENE00.BIN` | `+0x0006` | `Over Lay TEST PROGRAM` | Unreferenced SH-2 overlay test stub ([findings.md](findings.md)) |

## Four provenance tiers

Across the four executables' symbol tables (1,062 routines in `AAA`, 72 in `BRIGHT`, 462 in `CPK`, and 938 in `BRQ`, with shared runtime and text routines compiled into multiple overlays), names divide into four source-evidence tiers:

- Cygnus GNU C, newlib, and libgcc runtime (156 executable-table routine entries across `AAA`, `CPK`, and `BRQ`) keep exact FSF and Cygnus spellings verified directly against period `LIBC.A` and `LIBGCC.A` archive members (`memcpy`, `memset`, `strncpy`, `memcmp`, `strncmp`, `malloc`, `_malloc_r`, `abort`, `atexit`, `raise`, `_sbrk_r`, `_signal_r`, `___ashiftrt_r4_*`, `___sdivsi3`, `___udivsi3`, `___mulsi3`, `__muldi3`, `__lshrdi3`, `FP_PACK`/`FP_UNPACK` emitting `_pack_d`/`_unpack_d` and `_pack_f`/`_unpack_f`).
- Sega Basic Library and CRI middleware public interfaces follow Sega Saturn SBL 6.01, Cinepak 1.20, and CRI ADX conventions (`GFS_` 216 routines, `SCL_` 107 in `AAA` plus 13 in `BRIGHT` and 22 in `BRQ`, `CDC_` 82, `SND_` 46, `PER_` 35, `TASK_` 27, `DMA_` 25 in `AAA` plus 2 each in `BRIGHT`/`CPK`, `SPR_` 25, `MTH_` 19, `DSP_` 6, `INT_` 4, `FIX_` 3, `CSH_` 2, `CPK_` 54 in `CPK`, and `adx*` 290 in `AAA`). Internal helpers inside those libraries (`cpk_*`, `adxb_*`, `adxs_*`, `adxsnd_*`, `gfs_*`) carry descriptive names based on their observed data structures and state machines, so a library prefix alone does not claim original internal spelling.
- Sting resident and overlay routines (110 `aaa_*` in `AAA`, 37 overlay and text helpers in `BRIGHT`, 358 `cpk_*` in `CPK` covering both Sting's movie/backup UI and Cinepak internals, and 850 `brq_*` in `BRQ`) carry descriptive names grounded in demonstrated inputs, state mutations, hardware registers, and callers.
- File-global and cross-unit data symbols use `g_` plus a subsystem prefix (`g_aaa_*`, `g_brq_*`, `g_cpk_*`, `g_adx_*`, `g_scl_*`, `g_spr_*`, `g_per_*`, `g_scu_*`, `g_dma_*`); file-local statics in single-file overlays such as `src/BRIGHT/bright_main.c` use `s_` (`s_load_list`, `s_work_ram`). Shared work RAM pointers and struct types (`BaroqueWorkRam`, `BrqSaveWork`, `CpkBackup`, `BrqFixtureSet`, `RenderTransform`) reflect the field layouts proven by matched readers and writers.

## SH COFF symbol prefixes and cross-overlay bindings

The Cygnus SH COFF toolchain prepends a single leading underscore `_` to every C external identifier:

- `aaa_entry` in `src/AAA/boot.c` appears as `_aaa_entry` in `link/aaa.ld` and `src/AAA/start.S`.
- Runtime helpers whose C or assembly names already begin with `_` or `__` accumulate an additional underscore in COFF object tables and linker scripts (for example `___mulsi3`, `___ashiftrt_r4_1`, `___sdivsi3` in `src/shared/cygnus/lib1funcs.S` and `link/aaa.ld`).
- Aliases in linker scripts (`_alias = ABSOLUTE(_target);`) assign a second spelling to an existing address without emitting a second copy of the routine or datum.

All three overlays (`BRIGHT.BIN`, `CPK.BIN`, and `BRQ.BIN`) share load base `0x06058000` and import resident services from `AAA.BIN` through `link/aaa_syms.ld`, which exports 943 absolute SH COFF symbols (`INCLUDE "link/aaa_syms.ld"`). Cross-overlay declarations in `include/baroque/sys.h`, `include/baroque/adx.h`, and `include/saturn/*.h` must match `AAA.BIN`'s exact symbol spelling, parameter types, and calling convention even when the importing overlay defines no body of its own. Always qualify an overlay virtual address with its executable name (`BRIGHT`, `CPK`, or `BRQ`), and prefer describing a verified operation over inventing lore or untranslated game terms.
