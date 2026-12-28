# Program map

Baroque (`T-33901G`, V1.004, Japan) distributes runtime execution across five Sega Saturn processing units: the Master SH-2 and Slave SH-2 CPUs at 28 MHz, the SCU-DSP, the Motorola 68000 sound CPU, and the SCSP DSP, driving VDP1 and VDP2. Its primary SH-2 code lives in four High-WRAM executables on the retail disc: one resident system and engine core (`AAA.BIN`) and three overlays (`BRIGHT.BIN`, `CPK.BIN`, and `BRQ.BIN`) swapped sequentially into `0x06058000`. All address ranges below are hexadecimal and end-exclusive.

## Hardware platform constraints and global memory map

Both SH-2 CPUs share 1 MiB of High Work RAM (`0x06000000–0x060FFFFF`, uncached mirror `0x26000000`) and 1 MiB of uncached Low Work RAM (`0x00200000–0x002FFFFF`), each behind an independent 4 KiB 4-way set-associative cache (64 lines × 16 bytes per way) with no hardware bus snooping. Every cross-CPU flag (`g_aaa_render_sync`, `g_cpk_slave_busy`, `DMA_CpuAllResult()`) must therefore cross the uncached `0x20000000` mirror, and every overlay load or cross-CPU structure update flushes or purges cache lines explicitly via `CSH_Init()` or `CSH_Purge()`.

VDP1 provides 512 KiB of VRAM at `0x05C00000` (`0x25C00000` uncached). VDP2 provides 512 KiB of VRAM across four 128 KiB banks (`A0`, `A1`, `B0`, `B1` at `0x25E00000–0x25E7FFFF`), 4 KiB of Color RAM (`0x25F00000`), and 288 bytes of I/O registers (`0x25F80000`). The SCU-DSP holds 256 words of 32-bit Program RAM and four 64-word Data RAM banks (`0x25FE0080`). The Motorola 68000 and SCSP share 512 KiB of Sound RAM mapped into SH-2 space at `0x25A00000–0x25A7FFFF`, with SCSP control and 128-step DSP `MPRO` registers at `0x25B00000`.

| Bus / bank | Address range | Size | Active owners and runtime role |
| --- | --- | ---: | --- |
| High WRAM | `0x06000000–0x06000FFF` | 4,096 B | Saturn BIOS work RAM and jump vectors (`SYS_CHGSYSCK_VEC` `0x06000320`, `BUP_LIB_VEC` `0x06000354`) |
| High WRAM | `0x06001000–0x060037FF` | 10,240 B | Cold-boot `IP.BIN` footprint (`0x06002000–0x06003E2B`), cleared once by `main()` into persistent `BaroqueWorkRam` / `BrqSaveWork` / `CpkBackup` |
| High WRAM | `0x06003FFE–0x06003FFF` | 2 B | 16-bit overlay selector (`0` = `BRQ`, `1` = `BRIGHT`, `2` = `CPK`) |
| High WRAM | `0x06004000–0x06056D9C` | 339,356 B | Resident `AAA.BIN` (`.text` 129,280 B, `.data` 8,520 B, `.bss` 201,548 B) |
| High WRAM | `0x06058000–0x060EFFFF` | 622,592 B | Primary overlay arena (`BRIGHT`, `CPK`, or `BRQ`); zeroed by `aaa_clear_overlay()` before each load |
| High WRAM | `0x060B8000–0x060F5FCC` | up to 253,900 B | Secondary SH-2 stage overlay unpacked by `BRQ.BIN` (`BF01..BF22S`, `TOWN*`, `LAB`, `TRAIN`, `TURO.BIN`); `BF04.BIN` reaches `0x060F5FCC` |
| High WRAM | `0x060F0000–0x060FBFFF` | 49,152 B | Master SH-2 stack (initial `r15 = 0x060FC000` in `src/AAA/start.S`; 24,628 B headroom above `BF04.BIN`) |
| High WRAM | `0x060FC000–0x060FD7FF` | 6,144 B | VDP1 indirect DMA table (`512 × 12` B entries initialized by `SPR_InitEntryTable()`) |
| Low WRAM | `0x00200000–0x002FFFFF` | 1,048,576 B | `BRIGHT`/`BRQ`: static UI, font (`0x00220000`), text map/cells (`0x00242000`/`0x00244000`), LZSS scratch (`0x0025B000`), and `.TXD`/driver staging (`0x00280000`). `CPK`: 512 × 2 KiB block heap (`cpk_mem_alloc()`) |
| VDP1 VRAM | `0x25C00000–0x25C7FFFF` | 524,288 B | `AAA`/`BRIGHT`/`BRQ`: root jump, double-buffered 512-cmd/768-Gouraud/256-CLUT tables (`0x00000–0x0F01F`) + 462,816 B texture heap. `CPK` FMV: reclaimed as 512 KiB `FILM` ring buffer (`0x05C00000`) |
| VDP2 VRAM | `0x25E00000–0x25E7FFFF` | 524,288 B | `BRIGHT`/`BRQ`: 4bpp text cells (`A0`), text map (`B0`), HUD/UI (`0x25E08000`). `CPK` FMV: 352×224 32-bit NBG0 bitmap split across Bank A0 (`0x25E08000`) and Bank B0 (`0x25E40000`) |
| VDP2 CRAM | `0x25F00000–0x25F00FFF` | 4,096 B | 15-bit RGB555 or 24-bit color palettes flushed from `0x060558F0` (`AAA`) or `g_cpk_palette_shadow` (`CPK`) |
| SCSP RAM | `0x25A00000–0x25A06504` | 25,860 B | 68000 sound driver `SDDRVSA.TSK` (`Ver- 2.09`; work `0x440`, map `0x500`, mailbox `0x700`, PCM cursors `0x7A0`) |
| SCSP RAM | `0x25A0B000–0x25A5B0FE` | 327,934 B | `TES.BIN` sound areas: `IN_OUT.EXA` DSP (`0x0B000`), DSP work (`0x0C000`), tone banks (`0x10040`, `0x2FFBC`), sequence banks (`0x4EFA0`, `0x4F4A0`, `0x5710C`) |
| SCSP RAM | `0x25A67000–0x25A7FFFF` | 102,400 B | CRI ADX PCM rings (`0x25A67E80`: 4 × `0x4040` mono SFX + 2 × `0x4040` stereo BGM/FMV -> `0x25A80000`) |

```memory-map
v1
title="Baroque High Work RAM partition (0x06000000–0x06100000, 1 MiB)"
region 0x06000000..0x06001000 label="Saturn BIOS work RAM & vectors" fill=hatch
region 0x06001000..0x06004000 label="Persistent work RAM + selector (0x06003FFE)" fill=light
region 0x06004000..0x06056D9C label="Resident AAA.BIN (.text / .data / .bss)" fill=solid
region 0x06058000..0x060B8000 label="Primary overlay arena (BRIGHT / CPK / BRQ)" fill=light
region 0x060B8000..0x060F5FCC label="Secondary stage overlay (42 LZSS packs)" fill=light
region 0x060F5FCC..0x060FC000 label="Master SH-2 stack headroom (SP = 0x060FC000)" fill=none
region 0x060FC000..0x060FD800 label="VDP1 indirect DMA table (512 x 12 B)" fill=hatch
arrow from="Resident AAA.BIN (.text / .data / .bss)" to="Primary overlay arena (BRIGHT / CPK / BRQ)" label="aaa_load_disc_file + CSH_Init"
arrow from="Primary overlay arena (BRIGHT / CPK / BRQ)" to="Secondary stage overlay (42 LZSS packs)" label="aaa_unpack_lzss"
```

## Executable inventory

### Rebuilt primary SH-2 executables

Each disc image backs `.text` (code, constant pools, and read-only tables) and initialized `.data` (61,156 bytes combined across all four images). `.bss` is zeroed in RAM by `aaa_clear_bss()` (for `AAA.BIN`) or `aaa_clear_overlay()` (for the three overlays).

| Image | File size | `.text` (size) | `.data` (size) | `.bss` (size) | Entry | Units (`.c` / `.S`) | Routines / data |
| --- | ---: | --- | --- | --- | --- | ---: | ---: |
| `AAA.BIN` | 137,800 B | `0x06004000–0x06023900` (129,280 B) | `0x06023900–0x06025A48` (8,520 B) | `0x06025A50–0x06056D9C` (201,548 B) | `0x06004030` | 102 / 18 | 1,062 / 112 |
| `BRIGHT.BIN` | 14,584 B | `0x06058000–0x0605ABF0` (11,248 B) | `0x0605ABF0–0x0605B8F8` (3,336 B) | `0x0605B900–0x0605BE20` (1,312 B) | `0x06058000` | 4 / 0 | 72 / 88 |
| `CPK.BIN` | 121,320 B | `0x06058000–0x06074D60` (118,112 B) | `0x06074D60–0x060759E8` (3,208 B) | `0x060759F0–0x060ED140` (489,296 B) | `0x06058000` | 91 / 3 | 462 / 119 |
| `BRQ.BIN` | 257,132 B | `0x06058000–0x0608B860` (211,040 B) | `0x0608B860–0x06096C6C` (46,092 B) | `0x06096C70–0x060A36B4` (51,780 B) | `0x06058000` | 276 / 1 | 938 / 1,115 |
| `IN_OUT.EXA` | 1,344 B | — (0 B) | `0x25A0B000–0x25A0B540` (1,344 B) | — (0 B) | `0x25A0B540` | 1 / 0 | 0 / 1 |

Thirteen shared C units and four shared assembly files under `src/shared/` are included into per-program wrappers rather than compiled separately. Because `BRIGHT.BIN`, `CPK.BIN`, and `BRQ.BIN` all map at `0x06058000`, every overlay virtual address must name its executable.

### Embedded SCU-DSP microcode and non-rebuilt disc code

Two SCU-DSP programs live inside the matched SH-2 binaries and rebuild byte-exact from source:

- CRI ADX decoder (`g_adx_dsp_program[256]` in `src/AAA/codec/adx_data.inc`, VA `0x06024EC0` in `AAA.BIN` `.data`, 1,024 bytes): 204 active 32-bit SCU-DSP instructions followed by 52 zero NOP words, uploaded by `DSP_LoadProgram()` (`src/AAA/sbl/dma/dsp.c`) to unpack up to eight 4-bit ADX channels per `DSP_Start(0)` call.
- Cinepak async PCM copy microcode (`src/CPK/cpk/cpk_dsp.S`, VA `0x06068840–0x060688C0` in `CPK.BIN` `.text`, 32 active 32-bit words / 128 bytes): streams 256-byte blocks through SCU-DSP Data RAM bank 3 when Cinepak PCM mode 3 is selected (unused by Baroque's mode 0 runtime setup).

Four non-rebuilt executable payload categories remain on the retail disc outside the five rebuilt images above (documented in [formats.md](formats.md)): `IP.BIN` (7,724 active bytes of Sega Saturn boot/security/`SYS_INIT` code), `SDDRVSA.TSK` (25,860-byte Motorola 68000 sound driver), the 42 LZSS-compressed secondary SH-2 stage overlays loaded at `0x060B8000` (598,012 bytes of stage `g_brq_fixtures->setup` and fixture-constructor code and tail data across all 42 files), and the unreferenced 162-byte SH-2 stub `ENE00.BIN`. The SCSP-DSP effect program `IN_OUT.EXA` (1,344 bytes) is rebuilt byte-exact from semantic C macros in `src/SCSP/in_out.c`.

## Boot chain, overlay lifecycle, and coprocessor topology

[start.S](../src/AAA/start.S) initializes `r15` to `0x060FC000` and jumps to `aaa_entry()` in [boot.c](../src/AAA/boot.c). `aaa_clear_bss()` zeroes resident `.bss`, `main()` brings up SCU DMA, VDP2, VDP1, GFS, SMPC, and the 68000 sound driver (`SDDRVSA.TSK` + `TES.BIN` + six sound banks), clears `0x06001000–0x060037FF` once, and seeds `0x06003FFE` with `2` (`CPK.BIN`). On every loop pass, `main()` runs `aaa_clear_overlay()`, loads FID 60 (`BRQ.BIN`), FID 59 (`BRIGHT.BIN`), or FID 69 (`CPK.BIN`) to `0x06058000`, invalidates all 4×64 cache tags with `CSH_Init()`, and calls `0x06058000`.

```mermaid
flowchart TD
    BIOS["Saturn BIOS -> IP.BIN (0x06002000-0x06003E2B) -> jump 0x06004000"]
    AAA["AAA.BIN Resident Core (0x06004000-0x06056D9C, SP 0x060FC000)"]
    Work["Persistent Work RAM (0x06001000-0x060037FF, 10,240 B; sel 0x06003FFE)"]
    Arena["Overlay Arena (0x06058000-0x060EFFFF, 622,592 B; cleared + CSH_Init())"]
    CPK["CPK.BIN (FID 69, sel 2, 121,320 B: FMV + backup UI)"]
    BRIGHT["BRIGHT.BIN (FID 59, sel 1, 14,584 B: brightness calibration)"]
    BRQ["BRQ.BIN (FID 60, sel 0, 257,132 B: Neuro Tower gameplay)"]
    Stage["42 Stage Overlays (0x060B8000, LZSS -> up to 253,900 B; setup + fixtures)"]
    Slave["Slave SH-2 (aaa_render_worker_b() / cpk_slave_main())"]
    ScuDsp["SCU-DSP (g_adx_dsp_program 204w / cpk_dsp.S 32w)"]
    M68k["M68000 + SCSP (SDDRVSA.TSK @ 0x25A00000, mailbox 0x25A00700)"]

    BIOS --> AAA
    Work <--> AAA
    AAA -->|"aaa_load_disc_file()"| Arena
    Arena --> CPK
    Arena --> BRIGHT
    Arena --> BRQ
    BRQ -->|"brq_load_sequence_step() + aaa_unpack_lzss()"| Stage
    CPK -->|"write 0x06003FFE, return"| AAA
    BRIGHT -->|"write 0x06003FFE, return"| AAA
    BRQ -->|"write 0x06003FFE, return"| AAA
    AAA <-->|"uncached sync + TASK_Schedule()"| Slave
    AAA -->|"DSP_Start(0)"| ScuDsp --> M68k
    AAA -->|"SND_* / adx_scmd_exec()"| M68k
```

## Module layout across executables

`AAA.BIN` places Sting's resident kernel first (`start.S`, `boot.c`, `render_params.c`, `scene.c`, `render_pipeline.S`, `audio.c` across `0x06004000–0x06007A28`), followed by the CRI ADX streaming and SCU-DSP stack (`0x06007A28–0x0600EBC4`), Sega Basic Library (`TASK`, `PER`, `SPR`, `SCL`, `MTH`/`FIX`, `DMA`, `GFS_SBL 2.14`, `INT`, `CDC`, `CSH`, `SND`, `DSP` across `0x0600EBC4–0x06022D8C`), and Cygnus runtime archive members (`0x06022D8C–0x06023900`).

`BRQ.BIN` groups initialization, stage loading, and event scripting (`src/BRQ/*.c`) ahead of its five subsystem subdirectories: `src/BRQ/actor/` (object pools, combat damage, knockback, status ticks, actor bytecode VM), `src/BRQ/player/` (movement, attack, items, traps, leveling), `src/BRQ/render/` (11×11 tile culling, Gouraud lighting blends, actor VRAM staging, windows), `src/BRQ/world/` (procedural room chaining, corridor routing, junction merging, room fixtures), `src/BRQ/ui/` (HUD, inventory, map, dialogs), and `src/BRQ/save/` (Backup RAM save/load and 50-entry ranking), closing with Cygnus floating-point and 64-bit integer helpers (`src/BRQ/cygnus/`).

`CPK.BIN` separates Sting's movie front end and backup-RAM menu (`src/CPK/movie/`, `0x06058000–0x060631B8`) from Sega's Cinepak 1.20 player (`src/CPK/cpk/`, `0x060631B8–0x060693F8`) and the display, SBL DMA, and Cygnus runtime tail (`0x060693F8–0x06074D60`):

```mermaid
flowchart LR
    Front["Movie Front End and Backup UI (src/CPK/movie/, 0x06058000-0x060631B8)"]
    Stream["Cinepak 1.20 Stream API (src/CPK/cpk/: GFS preload, ring buffer, PCM bridge)"]
    Sched["Dual SH-2 and SCU DSP Copy (cpk_slave.c, cpk_jobs.c, cpk_dsp.S 0x060687D0-0x060688C0)"]
    Decode["15/24-bit Cinepak Decoders (Cygnus 0x060672D8-0x060685C4 + SHC 0x06068ED4-0x060693F8)"]
    Display["Display, SBL DMA, and Cygnus Tail (movie_display.c + dma + fp/dp_bit, 0x060693F8-0x06074D60)"]

    Front --> Stream --> Sched --> Decode --> Display
    Front --> Display
```

## Subsystems

Resident platform and engine layer (`AAA.BIN` and `BRIGHT.BIN`):

- [Boot, High-WRAM memory map, and overlay dispatch](systems/boot-and-overlays.md): cold startup, High-WRAM and Low-WRAM partitions, `0x06003FFE` overlay handoff, `CSH_Init()` cache invalidation, and LZSS disc loading.
- [Dual-SH2 3D rendering, VDP1 staging, and VDP2 scroll control](systems/rendering-and-vdp.md): `RenderTransform` command buffer (`0x06030000`), Master/Slave workers, opposite-end Gouraud staging, VDP1 VRAM partitioning (`0x25C00000`), VDP2 VBlank flush and cycle scheduling, dungeon tile culling, and brightness calibration.
- [Spatial audio, SCSP 68000 sound driver, and CRI ADX streaming](systems/audio-and-adx.md): Sting 9-channel spatial SFX/ambient engine, `SDDRVSA.TSK` and `TES.BIN` sound-area mapping, SBL 68000 mailbox (`0x25A00700`), CRI ADX stream state machine, SCU-DSP and SH-2 `adx_unpack.S` decoders, and SCSP DSP de-emphasis filters.

Gameplay overlay layer (`BRQ.BIN`):

- [Procedural Neuro Tower floor generation and room fixtures](systems/dungeon-generation.md): 64×64 tile grid, 8×8 sector occupancy map, room chain builder, three-pass corridor linking and junction merging, lighting/wall/drop entries, and flare traps.
- [Actor pools, combat math, status ticks, and script VMs](systems/actors-and-combat.md): static object/stats/effect/actor/entity/inventory pools, per-frame dispatch order, player movement and equipment clamping, contact damage and resistance rolls, actor bytecode VM, and modal event VM.

Cinepak FMV and backup-RAM overlay layer (`CPK.BIN`):

- [Cinepak FMV playback, dual-SH2 decoding, and backup UI](systems/cinepak-and-movies.md): 512 KiB VDP1 VRAM FILM ring buffer (`0x05C00000`), CRI ADX/PCM audio bridge (`0x25A67E80`), Cinepak 1.20 24-bit codebook/block decoding and dual-SH2 scheduler, SCU DSP copy microcode (`cpk_dsp.S`), Timer0/VBlank two-bank VDP2 blitting, 13-stream `.CAK` routing, and Saturn Backup RAM menu/ranking management.
