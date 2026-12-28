# Boot, High-WRAM memory map, and overlay dispatch

Four SH-2 executables share one 1 MiB High Work RAM address space (`0x06000000–0x060FFFFF`). `AAA.BIN` stays resident from `0x06004000` through `0x06056D9C`, while `CPK.BIN`, `BRIGHT.BIN`, and `BRQ.BIN` load sequentially into the same 608 KiB overlay arena starting at `0x06058000`. Persistent cross-overlay state lives below `AAA.BIN` at `0x06001000–0x060037FF`, and a 16-bit selector word at `0x06003FFE` tells the resident loop which overlay to load next whenever the active overlay returns.

## Hardware memory and cache constraints

The Sega Saturn provides two separate 1 MiB main RAM banks: cached/uncached High Work RAM (`0x06000000–0x060FFFFF`, uncached mirror `0x26000000`) and uncached Low Work RAM (`0x00200000–0x002FFFFF`). Both SH-2 processors own independent 4 KiB 4-way set-associative caches (64 lines × 16 bytes per way) controlled through `SH2_CCR` (`0xFFFFFE92`) with no hardware bus snooping. Loading a new executable into `0x06058000` through GFS/DMA therefore leaves stale instruction and data lines cached until software invalidates all 256 tag slots or purges the modified range via the associative purge aperture (`0x40000000`).

Two Saturn BIOS vectors in low High-WRAM participate directly in boot and save handoffs: `SYS_CHGSYSCK_VEC` at `0x06000320` switches the system clock, and `BUP_LIB_VEC` at `0x06000354` holds the backup RAM library jump table used by `bup_set_date_from_rtc_impl()` (`include/baroque/sys.h`) and save routines in `src/BRQ/save/`.

| Address range | Size | Region | Persistence and owner |
| --- | ---: | --- | --- |
| `0x06000000–0x06000FFF` | 4,096 B | Saturn BIOS work RAM and vectors | Resident across overlays (`SYS_CHGSYSCK_VEC`, `BUP_LIB_VEC`) |
| `0x06001000–0x060037FF` | 10,240 B | Persistent cross-overlay work RAM (`BaroqueWorkRam` / `BrqSaveWork`) | Cleared once on cold boot in `main()`; survives overlay swaps |
| `0x06003FFE–0x06003FFF` | 2 B | Overlay selector (`BAROQUE_OVERLAY_SEL_ADDR`) | Written by exiting overlay (`0` = `BRQ`, `1` = `BRIGHT`, `2` = `CPK`) |
| `0x06004000–0x060238FF` | 129,280 B | `AAA.BIN` `.text` and constant pools | Resident kernel code (`start.S` entry `0x06004000`, `aaa_entry()` `0x06004030`) |
| `0x06023900–0x06025A47` | 8,520 B | `AAA.BIN` `.data` | Resident initialized globals and sound/video tables |
| `0x06025A50–0x06056D9B` | 201,548 B | `AAA.BIN` `.bss` | Zeroed once by `aaa_clear_bss()`; holds 3D, VDP, GFS, and ADX pools |
| `0x06058000–0x060EFFFF` | 622,592 B | Overlay arena (`BAROQUE_OVERLAY_BASE..BAROQUE_OVERLAY_END`) | Zeroed byte by byte before each overlay load by `aaa_clear_overlay()` |
| `0x060F0000–0x060FBFFF` | 49,152 B | Master SH-2 stack | Stack pointer `r15` initialized to `0x060FC000` in `src/AAA/start.S` |
| `0x060FC000–0x060FD7FF` | 6,144 B | VDP1 indirect DMA table | 512 × 12-byte transfer descriptors initialized by `SPR_InitEntryTable()` |

Low Work RAM carries fixed staging addresses shared across overlays (`include/baroque/sys.h`): `0x00203C00` (palette staging), `0x00220000` (2bpp font glyphs), `0x00242000` (text tilemap), `0x00244000` (unpacked 4bpp text cells), `0x0025B000` (texture and LZSS unpack scratch), and `0x00280000` (sound driver, sound map, and `BRIGHT` asset staging).

## Ownership and entry points

Resident boot and overlay switching reside in `src/AAA/start.S`, `src/AAA/boot.c`, `src/AAA/sbl/dma/csh.c`, and `src/AAA/audio.c`, with shared memory constants and types in `include/baroque/sys.h`. Each overlay enters directly at `0x06058000`: `bright_main()` (`src/BRIGHT/bright_main.c`), `brq_main()` (`src/BRQ/main.c`), and the Cinepak front end (`src/CPK/movie/`).

```mermaid
flowchart TD
    Boot["start.S (0x06004000): SP = 0x060FC000, jump aaa_entry()"]
    Bss["aaa_clear_bss(): zero 0x06025A50.._end (201,548 B)"]
    Cold["main() cold init: SYS_CHGSYSCK(1), DMA/VDP2/VDP1/SCSP, zero 0x06001000..0x060037FF"]
    SelInit["*(Uint16 *)0x06003FFE = 2 (CPK)"]
    Loop["Overlay loop: sh2_set_imask(0), aaa_clear_overlay() (622,592 B), aaa_overlay_reset_audio()"]
    Switch{"*(Uint16 *)0x06003FFE"}
    LoadBrq["FID 60 -> 0x06058000 (BRQ.BIN, 257,132 B)"]
    LoadBright["FID 59 -> 0x06058000 (BRIGHT.BIN, 14,584 B)"]
    LoadCpk["FID 69 -> 0x06058000 (CPK.BIN, 121,320 B)"]
    Cache["CSH_Init(): disable CCR, zero 4x64 tags at 0x60000000, enable CCR"]
    Run["Indirect call ((void (*)(void))0x06058000)()"]
    Cleanup["Overlay writes 0x06003FFE and returns -> aaa_reset_hardware_state()"]

    Boot --> Bss --> Cold --> SelInit --> Loop --> Switch
    Switch -->|"0 (BAROQUE_OVERLAY_BRQ)"| LoadBrq --> Cache
    Switch -->|"1 (BAROQUE_OVERLAY_BRIGHT)"| LoadBright --> Cache
    Switch -->|"2 / default (BAROQUE_OVERLAY_CPK)"| LoadCpk --> Cache
    Cache --> Run --> Cleanup --> Loop
```

## Cold startup and resident bootstrap

The 48-byte startup stub in `src/AAA/start.S` loads `0x060FC000` into `r15` and jumps to `aaa_entry()` at `0x06004030`. Immediately after the stub and alignment NOPs sit four 32-bit section descriptors (`0x06004020–0x0600402F`): `g_aaa_data_start` (`0x06023900`), `g_aaa_data_end` (`0x06025A48`), `g_aaa_bss_start` (`0x06025A50`), and `g_aaa_bss_end` (`_end`).

`aaa_entry()` calls `aaa_clear_bss()` to zero `g_aaa_bss_start` through `g_aaa_bss_end` one byte at a time, then invokes `main()` (`src/AAA/boot.c`). Cold initialization executes once:

1. `sh2_set_imask(0)` unmasks CPU interrupts and `(*SYS_CHGSYSCK_VEC)(1)` switches the Saturn to 28 MHz high-clock mode.
2. `DMA_ScuInit()`, `aaa_reset_hardware_state()`, `SCL_Vdp2Init()`, `SCL_SetDisplayMode(0, 0, 1)`, `SCL_SetColRamMode(0)`, and `SPR_2Initial()` bring SCU DMA, VDP2 (352×224 non-interlaced), and VDP1 double-buffered tables to a known baseline.
3. `aaa_sound_init_work(0)` mounts the GFS root directory (`512` entries via `aaa_init_disc_dir()`) and uploads the 68000 sound driver `SDDRVSA.TSK` (file ID returned by `aaa_get_file_count()` = `139`, 25,860 bytes) and sound area map `TES.BIN` (`aaa_get_render_version()` = `194`, 66 bytes) via `aaa_audio_load_driver()`.
4. `aaa_system_boot_audio()` queries SMPC system status (`g_per_system.status` bit 9) and applies the console's mono/stereo output setting to `g_aaa_mono_bgm` and SCSP register byte `g_aaa_scsp_output_mode[3]`.
5. A `Uint32 *` loop zeroes `BAROQUE_WORK_RAM_ADDR` (`0x06001000`) through `BAROQUE_WORK_RAM_END` (`0x060037FF`), and `*(Uint16 *)0x06003FFE` is seeded with `BAROQUE_OVERLAY_CPK` (`2`).

## Overlay loop, cache invalidation, and disc loading

Each iteration of the infinite loop in `main()` unmasks interrupts, zeroes the full 608 KiB overlay arena (`0x06058000–0x060EFFFF`) in `aaa_clear_overlay()`, and calls `aaa_overlay_reset_audio()` (which re-initializes the GFS root directory and resets audio debug counters). Because `aaa_clear_overlay()` zeros up to `0x060F0000`, every overlay enters with its `.bss` already zeroed and does not run its own BSS clear loop.

`aaa_load_disc_file()` (`src/AAA/audio.c`) opens the chosen numeric GFS file ID (`59`, `60`, or `69`), retrying `GFS_Open()` until non-null, rounds the byte size up to 2048-byte CD sectors with `(size + 2047) / 2048`, loops on `GFS_Fread()` until the full byte count is delivered into `0x06058000`, and closes the handle with `GFS_Close()`. Immediately before calling `((void (*)(void))0x06058000)()`, `main()` calls `CSH_Init()` (`src/AAA/sbl/dma/csh.c`):

- Clear bit 0 (`CSH_ENABLE`) of `SH2_CCR`.
- For each of the 4 cache ways (`way = 0..3`), select the way in bits 7–6 of `SH2_CCR` and write zero to all 64 cache address-array tags starting at `0x60000000` at 16-byte stride.
- Set bit 0 (`CSH_ENABLE`) of `SH2_CCR` to re-enable caching.

Overlays load bulk data packs through `aaa_load_file_list()` (`src/AAA/audio.c`), which iterates over `LoadListEntry` triples (`file_id`, `compressed`, `dest`) until `file_id == 0xFFFF`. Uncompressed entries (`compressed == 0`) stream directly into `dest` via `aaa_load_disc_file()`; compressed entries (`compressed == 1`) load into Low-WRAM scratch at `0x0025B000` (`BAROQUE_LWRAM_UNPACK_BUF`) and expand into `dest` via `aaa_unpack_lzss()` (single `0x00` terminator byte; command MSB = `0` copies `cmd & 0x7F` literal bytes; command MSB = `1` copies `(cmd & 0x7F) + 3` bytes from `dst - (*src++) - 1`).

## Worked transition and boundary cases

Tracing an exit from `bright_main()` (`src/BRIGHT/bright_main.c`) back to `CPK.BIN` shows the persistent work RAM handoff and exact scaling arithmetic:

1. On entry to `bright_main()`, `s_work_ram` binds to `0x06001000` (`BaroqueWorkRam`). If `s_work_ram->brightness` holds the default `Q16` scalar `0x00013AE1` (approximately `1.23`), `bright_main()` converts it to calibration units with `(MTH_Mul(0x00013AE1, 0x00640000) + 0x00008000) & 0xFFFF0000`. `1.23 × 100.0 = 123.0`, rounded to integer `Q16` `0x007B0000` (`BRIGHT_VAL_DEFAULT`), and sets `s_work_ram->status = 4`.
2. If the user holds A+B+C (`0x0700`) and presses Start (`0x0800`), `bright_main()` sets `s_exit_flag = 1`, disables display updates via `SCL_SetFrameInterval()`, waits one VBlank, and writes `s_work_ram->status = 2`.
3. Leaving the frame loop, `bright_main()` sets `g_aaa_vblank_flag = 1`, writes `2` (`BAROQUE_OVERLAY_CPK`) to `*(Uint16 *)0x06003FFE`, converts `s_saved_brightness` back with `MTH_Mul(0x007B0000, 0x028F) = 0x00013AC5` (using `0x028F / 65536 ≈ 0.0099945` for `1/100`), calls the resident shutdown entry `aaa_shutdown_overlay`, masks all interrupts (`sh2_set_imask(15)`), and returns through `r15` into `main()`.
4. `main()` executes `aaa_reset_hardware_state()`, unmasks interrupts on the next loop pass, clears `0x06058000–0x060EFFFF`, reads `0x06003FFE == 2`, loads FID 69 (`CPK.BIN`, 121,320 bytes), runs `CSH_Init()`, and calls `0x06058000`. `CPK.BIN` reads the updated `s_work_ram->status` and `s_work_ram->brightness` directly from `0x06001000`.

Two boundary details are settled directly by code inspection:

- In `main()`, the cold-boot clear loop tests `work <= (Uint32 *)0x060037FF` with a 4-byte pointer increment. The final iteration writes `0x060037FC` (bytes `0x060037FC–0x060037FF`), advancing `work` to `0x06003800` and exiting after clearing 2,560 longwords (10,240 bytes) without touching `0x06003800–0x06003FFF`.
- In `main()`, any selector value other than `0` (`BRQ`) or `1` (`BRIGHT`) falls into the `default:` arm and boots FID 69 (`CPK.BIN`). Overlays `BRQ` and `BRIGHT` both return to `CPK` by writing `BAROQUE_OVERLAY_CPK` (`2`) to `0x06003FFE`.

Behaviour above is established by code reading across `src/AAA/`, `src/BRIGHT/`, and `src/BRQ/`; no runtime trace on Saturn hardware has been recorded here.
