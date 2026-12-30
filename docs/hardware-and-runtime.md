# Saturn hardware and runtime contracts

Baroque's runtime is a bus-level system: two SH-2 CPUs share RAM without cache snooping, the SCU schedules DMA and its DSP, VDP1 consumes command lists, VDP2 consumes shadowed register and palette updates, and the SH-2 talks to the SCSP through a Motorola 68000 mailbox. The C source models those ownership and ordering rules; it does not turn them into host pointers or synchronous abstractions.

## CPU topology and address spaces

The Saturn has a Master SH-2 and Slave SH-2, both SH7604-class processors running at 28 MHz after the BIOS clock change. Each CPU has its own 4 KiB, four-way cache. High Work RAM is visible at `0x06000000..0x060FFFFF` and through the uncached mirror `0x26000000..0x260FFFFF`; Low Work RAM is `0x00200000..0x002FFFFF`. The caches do not snoop each other.

| Owner | Address space | Contract |
| --- | --- | --- |
| Master/Slave SH-2 | High WRAM | Resident code, primary overlays, stage packs, persistent state, stack, and VDP1 indirect DMA table |
| Master/Slave SH-2 | Low WRAM | CD/GFS staging, text/texture scratch, LZSS staging, and CPK heap |
| SCU | DMA registers and DSP RAM | Moves command, palette, VDP, sound, and CD data without making cached SH-2 state coherent |
| VDP1 | `0x25C00000..0x25C7FFFF` | Command table, Gouraud table, CLUT, sprite/texture VRAM, or CPK film ring |
| VDP2 | `0x25E00000..0x25E7FFFF` | Four 128 KiB VRAM banks for scroll planes and movie bitmap banks |
| CRAM | `0x25F00000..0x25F00FFF` | Palette RAM, 15-bit or 24-bit mode |
| SCSP | `0x25A00000..0x25A7FFFF` plus control at `0x25B00000` | Sound RAM, M68K code/data, tone/sequence banks, PCM rings, and DSP program |

A cross-CPU flag therefore has two requirements: the C access must be volatile when the compiler must issue every read/write, and the address must use the uncached mirror when the other CPU is the observer. `include/saturn/hw.h`, `include/saturn/sh2.h`, and `include/baroque/sys.h` keep those conversions explicit.

## Boot, SMPC, and interrupt cadence

`src/AAA/start.S` sets the Master stack pointer to `0x060FC000`, exposes the resident `.data`/`.bss` descriptors, and enters `aaa_entry`. `src/AAA/boot.c` clears resident BSS, switches the system clock through the BIOS `SYS_CHGSYSCK` vector, initializes SCU DMA and the VDP subsystems, and starts the resident task/audio services.

The SMPC is the system-management boundary for clock, peripheral, and sound-CPU control:

- clock selection uses the BIOS vector at `0x06000320`;
- controller status and the mono/stereo system flag are read through the SBL peripheral layer;
- sound-driver stop/start uses SMPC sound-off/sound-on commands before and after the 68000 image is copied;
- interrupt stubs in the resident SBL install BIOS-compatible vector entries rather than direct C function pointers.

The frame cadence is VBlank-driven. VDP2 shadow changes and queued DMA transfers are flushed at the VBlank boundary; the dual-SH2 renderer must finish its shared work before the Master submits the VDP1 list. An empty polling loop is not a timing primitive: every shared completion flag and interrupt-visible queue field has an explicit memory and cache contract.

## CD-Block, GFS, and ISO-9660

The retail data track is ISO-9660 Mode 1/2352. Its root directory is flat; the SBL GFS layer indexes the root entries by the numeric file IDs used by the matched program. `GFS_Init()` mounts the directory, `GFS_Open()` resolves a file ID, and the resident load helpers round byte counts to 2048-byte sectors while retaining the exact requested byte length.

The data path is:

```mermaid
sequenceDiagram
    participant Game as AAA/BRQ caller
    participant GFS as GFS/SBL
    participant CDC as CD-Block
    participant LWRAM as Low WRAM
    participant Decode as LZSS/ADX decoder
    participant Dest as HWRAM/VRAM/SCSP
    Game->>GFS: GFS_Open(file_id)
    GFS->>CDC: sector request and filter
    CDC-->>LWRAM: 2048-byte sector blocks
    LWRAM-->>Decode: compressed or encoded stream
    Decode-->>Dest: exact byte extent / PCM / stage image
    Dest-->>Game: callback, queue, or next frame state
```

CD-Block completion is asynchronous. SBL task and interrupt code records the status, releases the waiting task, and preserves the interrupt mask around the hardware status sequence. The matched `GFS_` routines do not assume that a host file read is instantaneous or that a sector buffer can be reused before the task/interrupt handoff completes.

## SCU DMA and SCU-DSP

SCU DMA is used for VDP1 command/palette transfers, VDP2 register and CRAM updates, sound staging, and other large aligned moves. Queue entries carry source, destination, length, and mode in the SBL-defined order. `SCL_QueueCopy()` feeds the DMA ring and `SCL_FlushUpdates()` drains it during the VBlank update phase.

The SCU-DSP is a separate 32-bit word-programmed processor. Baroque uses two programs:

| Program | Storage | Runtime role |
| --- | --- | --- |
| `g_adx_dsp_program[256]` | `src/AAA/codec/adx_data.inc`, 1,024 B in resident `.data` | Decodes up to eight 4-bit ADX slots; 204 words are active and 52 are zero tail words |
| CPK DSP `.Lprogram` | `src/CPK/cpk/cpk_dsp.S`, 128 B in CPK `.text` | Copies Cinepak PCM blocks through SCU-DSP bank 3 |

The ADX program receives aligned 18-byte block pairs through DMA, rotates nibbles, sign-extends 4-bit samples, multiplies by the scale word, and writes PCM words back through DMA. The SH-2 `adx_unpack.S` path handles an unaligned prefix before the DSP is launched. The CPK words are not SH-2 instructions and must be documented as SCU-DSP fields.

## VDP1 command and VRAM contract

VDP1 consumes a command list in VRAM. `SPR_2Initial()` partitions the 512 KiB region at `0x25C00000` into:

| Offset | Size | Contents |
| --- | ---: | --- |
| `0x00000` | 32 B | Root jump/end command |
| `0x00020` | 16,384 B | First 512-command table |
| `0x04020` | 6,144 B | First 768-entry Gouraud table |
| `0x05820` | 8,192 B | First 256 CLUT banks |
| `0x07820` | 16,384 B | Second command table |
| `0x0B820` | 6,144 B | Second Gouraud table |
| `0x0D020` | 8,192 B | Second CLUT banks |
| `0x0F020` | 462,816 B | Character and texture heap |

The Master and Slave allocate Gouraud entries from opposite ends of the active staging table. `SPR_2CloseCommand()` preserves the four setup commands and one end command, then builds the indirect DMA table at `0x060FC000`. When the user-command budget is exhausted, clip and local-coordinate commands remain so that VDP1 state does not become invalid halfway through the list.

## VDP2 scroll, color, and cycle control

VDP2 has four 128 KiB VRAM banks, 4 KiB CRAM, and shadowed registers at `0x25F80000`. The SCL layer collects register writes and VRAM copies in Low/High-WRAM structures, then flushes them in VBlank order:

1. VDP2 control and scroll registers;
2. CRAM, in the selected 15-bit or 24-bit transfer width;
3. queued VDP2 VRAM copies, coalesced by destination/source pair;
4. completion flags and process bits.

The cycle-pattern builder assigns character, pattern-name, and vertical-cell-scroll slots to each bank. It accounts for color depth, reduction, and bank splitting; a bank that is not split aliases its upper logical half onto the lower cycle registers. These are VDP2 bus scheduling rules, not arbitrary bitfield tables.

## SCSP, M68K driver, and command ring

The 68000 sound driver is copied to `0x25A00000`; the SH-2 reads its self-described work and mailbox offsets from the driver header before starting it through SMPC. `SDDRVSA.TSK` is Sega's `Ver- 2.09` driver and remains a documented retail payload rather than reconstructed game source.

The normal SH-2-to-M68K interface is an eight-slot, 16-byte command ring at `0x25A00700..0x25A0077F`:

1. `SND_FindCommand()` reserves a free slot while `SND_LOCK` prevents a second producer.
2. `SND_ARG(0..11)` writes the argument bytes in the slot.
3. The wrapper publishes the big-endian opcode word (`0x0100` start sequence, `0x0200` stop, `0x0500` volume, `0x0E00` pan, `0x8500`/`0x8600`/`0x8A00` PCM operations).
4. The request byte at `0x25A004E0` signals the 68000; the status byte at `0x25A004E1` acknowledges readiness.
5. The 68000 updates PCM play cursors at `0x25A007A0 + channel * 2`.

`IN_OUT.EXA` is loaded at `0x25A0B000`. It contains the SCSP DSP coefficient table and 128 64-bit `MPRO` steps. The first four active steps form the pass-through path; steps 92 through 127 contain six copies of the six-step CRI ADX de-emphasis filter. `adx_scsp_patch_filter()` patches channel-specific temporary, coefficient, and effect-register slots without asking the SH-2 to interpret SCSP DSP words as C instructions.

## Dual-SH2 render synchronization

The Master builds `RenderTransform` records in the resident command buffer at `0x06030000`; the Slave consumes them through the persistent render worker. `aaa_signal_slave_job()` increments the uncached render count, the Slave decrements it after processing, and `aaa_wait_slave_idle()` blocks the Master until the count reaches zero. Cache purge tasks run before the shared frame structures are consumed.

The safe sequence is:

```mermaid
stateDiagram-v2
    [*] --> BeginFrame
    BeginFrame: clear 256 command slots\nclear Z buckets\npurge shared cache lines
    BeginFrame --> Submit
    Submit: Master appends RenderTransform\nsignals uncached job count
    Submit --> Workers
    Workers: Master/Slave render workers\nwrite command and Gouraud staging
    Workers --> WaitIdle
    WaitIdle: Master waits for uncached count == 0
    WaitIdle --> Commit
    Commit: merge VDP1 priority buckets\nqueue DMA and VDP2 VBlank work
    Commit --> [*]
```

## Headless deterministic parity

The Saturn line's headless judge is the runtime complement to the byte relink. A declared scenario resets the same image, RAM, selector, controller stream, CD/GFS responses, and timing seed for the retail reference and rebuilt image. At each checkpoint it compares the deterministic state that the software owns: SH-2 registers and RAM slices, selector/queue state, VDP1 command and VRAM ranges, VDP2 registers/VRAM/CRAM ranges, SCU DMA/DSP state, and SCSP mailbox/sound-RAM ranges. The first differing checkpoint identifies whether the divergence is in boot, an overlay transition, a DMA completion, a VBlank update, or audio/SCSP state.

A parity pass requires identical checkpoint digests across Master/Slave SH-2 registers, High/Low WRAM, VDP1 VRAM, VDP2 VRAM, CRAM, and SCSP Sound RAM over the declared frame budget with zero undefined-behavior events; a byte match alone does not satisfy it. Four deterministic headless dual-SH2 Saturn scenarios have been verified with all five rebuilt images (`AAA.BIN`, `CPK.BIN`, `BRIGHT.BIN`, `BRQ.BIN`, and `IN_OUT.EXA`) mounted against the retail disc (`605,861,825` total SH-2 instructions, `0` UB, `519/1,062` resident `AAA` routines reached directly):

| Scenario | Frames | SH-2 instructions | Distinct PCs | Overlay PCs | VBlank IRQs | CD reads | SCU DMA | Audio cmds | Verified runtime path |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | --- |
| `boot_aaa_cpk` | 350 | 21,839,978 | 21,376 | 2,837,540 | 663 | 263 | 0 | 12 | Cold boot `AAA.BIN`, GFS init, `SDDRVSA.TSK` + `IN_OUT.EXA` load, initial `CPK.BIN` handoff |
| `title_skip_menu` | 1,250 | 111,351,111 | 25,567 | 45,951,194 | 2,463 | 425 | 66 | 20 | `CPK.BIN` splash LZSS decompress/fade-in, SMPC `START` into live title menu and cursor motion |
| `brightness_calibration` | 2,500 | 230,422,526 | 29,790 | 80,915,922 | 4,963 | 529 | 179 | 24 | Title menu -> `BRIGHT.BIN` dual-SH2 3D corridor, manual slider calibration, confirm, return to `CPK.BIN` |
| `new_game_brq` | 2,600 | 242,248,210 | 37,178 | 82,866,818 | 5,163 | 4,378 | 525 | 51 | Title menu -> New Game -> save-slot select -> name entry -> opening FMV skip -> `BRQ.BIN` Neuro Tower 3D gameplay |

One-byte mutation sensitivity probes confirmed that flipping a single byte triggers deterministic divergence detection in `BRIGHT.BIN` (`master-cpu` SH-2 state mismatch during `brightness_calibration`), `BRQ.BIN` (`master-cpu` SH-2 state mismatch during `new_game_brq`), and `IN_OUT.EXA` (`low-wram` digest mismatch during `boot_aaa_cpk` SCSP-DSP staging). No physical Sega Saturn console trace is claimed.

The current engine also runs the retail SCSP sound CPU instead of treating its
mailbox as a counter. A 350-frame retail boot with rebuilt `AAA.BIN` executed
21,786,566 SH-2 instructions, 5,092,096 M68000 instructions, and 6,979,328
SCSP-DSP steps with zero M68000 faults and 54,526 generated audio samples.
Retail `SE03B20.BIN` PCM bytes drove a keyed SCSP slot through a real `0x8500`
command and reached peak mixed amplitude 32,639 in a direct driver test.

**Proof:** `src/AAA/start.S`, `src/AAA/boot.c`, `src/AAA/audio.c`, `src/AAA/render_pipeline.S`, `src/AAA/sbl/`, `src/CPK/cpk/cpk_dsp.S`, `include/saturn/hw.h`, `include/saturn/sh2.h`, `include/saturn/vdp1.h`, `include/saturn/vdp2.h`, and `include/saturn/snd.h` contain the runtime entry, cache, DMA, VDP, DSP, and mailbox contracts.
