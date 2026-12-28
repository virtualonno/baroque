# Cinepak FMV playback, dual-SH2 decoding, and backup UI

`CPK.BIN` (`0x06058000–0x060ED140`, 121,320 bytes on disc) is Baroque's movie playback, title loop, and backup-RAM overlay. When loaded into the 608 KiB High-WRAM overlay arena by `AAA.BIN`, it pairs Sting's front end and save-file menu (`src/CPK/movie/`) with Sega's Cinepak 1.20 player (`CPK Version 1.20 1995-10-05`, `src/CPK/cpk/`), routing `.CAK` movie audio through `AAA.BIN`'s resident CRI ADX stream engine (`adxs_create()`) while presenting 352×224 24-bit frames directly into VDP2 NBG0 bitmap VRAM across a scanline-timed two-bank split.

## Hardware memory map and bus constraints

During movie playback, `CPK.BIN` reclaims VDP1's entire 512 KiB VRAM as the CD-ROM FILM ring buffer (no VDP1 sprites render while a movie plays), decodes 32-bit `0x80BBGGRR` frames into High-WRAM `.bss`, and blits them into VDP2 VRAM (`0x25E00000–0x25E7FFFF`) aligned on the 256 KiB Bank A0 / Bank B0 boundary at `0x25E40000`.

| Buffer / register | Address | Size / stride | Owner and contract |
| --- | --- | --- | --- |
| Persistent cross-overlay RAM | `0x06001000–0x060037FF` | 10,240 B | `CpkWorkRam` / `CpkBackup`: movie request flags, `seen_movies` bitmask, system options, and staged 4,380 B save slot |
| CRI ADX/PCM stream work | `0x06075A08` (`g_cpk_pcm_work`) | 36,900 B (`0x9024`) | Passed to `CPK_SetPcmWork()` and handed to `adxs_create()` for `.CAK` audio streams |
| Cinepak handle and codebooks | `0x0607EA38` (`g_cpk_movie_work`) | 16,844 B (`0x41CC`) | 460-byte `CpkWork` followed by 16,384 B codebook scratch (two 8 KiB 24-bit strip pairs) |
| Decoded 24-bit frame buffer | `0x06082C08` (`g_cpk_frame_buffer`) | 315,392 B active (stride 1,408 B) | Target of `CPK_SetDecodeAddr()` for `352 × 224` 32-bit `0x80BBGGRR` output |
| Slave SH-2 decoder mailbox | `0x060E1634` (`g_cpk_slave_busy`), `0x060EADC0` (`g_cpk_copy_jobs`), `0x060EB9E0` (`g_cpk_job_batches`) | 4 B / 2 copy jobs / 3 strip batches | Polled by Master SH-2 via uncached mirror (`| 0x20000000`); purged by Slave via `CSH_Purge()` |
| VDP1 VRAM FILM ring buffer | `0x05C00000–0x05C7FFFF` | 524,288 B (`0x80000`, 256 sectors) | Repurposed by `cpk_movie_open_handle()` for pinned FILM header, circular data window, and linear wrap tail |
| VDP2 NBG0 bitmap VRAM | `0x25E08000–0x25E77FFF` | 224 × 2,048 B stride (row 112 at `0x25E40000`) | 16-row offset (`scroll_y = 0x00100000`) splits rows `0..111` into Bank A0 and rows `112..223` into Bank B0 |
| SCSP Sound RAM PCM areas | `0x25A20000` (param) / `0x25A67E80` (ADX ring) | `0x10000` samples / SCSP ch `14`, `15` | `cpk_open_pcm()` disables Cinepak's internal PCM buffer (`0x25A20000`) and streams audio via `adxs_create()` at `0x25A67E80` (level 7) |
| Slave SH-2 FRT trigger | `0x21000000` | 2 B write (`-1`) | Asserts Slave SH-2 FRT input-capture flag (`SH2_FRT->ftcsr` bit 7) to wake `cpk_slave_main()` |
| SCU Timer0 and DSP control | `0x25FE0090` (`SCU_T0C`), `0x25FE0080` (`SCU_DSP_CONTROL`) | 32-bit MMIO | `SCU_T0C = 114` triggers `cpk_timer0_isr()` (vector 67) mid-frame; SCU DSP hosts 32-word copy microcode (`cpk_dsp.S`) |

## Ownership and playback pipeline

Sting's overlay entry, interrupt setup, VDP2 frame blitter, movie routing, and backup/title UI live in `src/CPK/movie/` (`include/baroque/cpk_movie.h`, `src/CPK/movie/backup.h`, `src/CPK/movie/records.h`, `src/CPK/movie/movie_display.h`). Sega's Cinepak 1.20 player, CRI ADX/PCM audio bridge, dual-SH2 job scheduler, 24-bit YUV codebook/block decoders, and SCU DSP microcode live in `src/CPK/cpk/` (`include/saturn/cpk.h`, `src/CPK/cpk/cpk_jobs.h`, `src/CPK/cpk/cpk_dsp.S`).

```mermaid
flowchart LR
    Entry["cpk_overlay_entry() (0x06058000)"]
    Req{"Pending request or title loop"}
    Bup["Backup scan and title UI (cpk_read_backup_devices(), cpk_run_title_menu())"]
    Open["cpk_play_movie() -> cpk_movie_open_handle() -> CPK_CreateStmMovie()"]
    Ring["GFS DMA (10 sct/read) -> VDP1 VRAM FILM ring (0x05C00000, 512 KiB)"]
    Audio["cpk_open_pcm() -> adxs_create() (AAA.BIN, SCSP ch 14/15, 0x25A67E80)"]
    Sched["cpk_decode_cinepak_frame() -> serial (CPK_CPU_MAIN) or dual-SH2 batches"]
    Decode["cpk_expand_codebook() + cpk_draw_intra() / cpk_draw_inter() -> 0x06082C08"]
    Blit["cpk_blit_frame_2pass(): Timer0 line 114 -> Bank A0 DMA; VBlank-In -> Bank B0 DMA"]
    Vdp2["VDP2 NBG0 32-bit bitmap (0x25E08000, window 2..349 x 2..221)"]

    Entry --> Req
    Req -->|"menu / save"| Bup
    Req -->|"movie ID 0..12"| Open
    Open --> Ring --> Sched --> Decode --> Blit --> Vdp2
    Open --> Audio
```

## Ring buffer partitioning, FILM parsing, and audio bridge

`cpk_movie_init_cinepak()` (`src/CPK/movie/movie_main.c`) calls `CPK_InitWithPcm()`, configures the CRI ADX/PCM bridge via `CPK_SetPcmWork((void *)0x25A67E80UL, 7, 2, ch_tbl, g_cpk_pcm_work, 0x9024)` for SCSP channels `14` and `15`, and sets mono (`0, 0`) or stereo (`-128, -128`) channel pan from `g_aaa_mono_bgm`.

`cpk_movie_open_handle()` then opens the GFS stream handle with `CPK_CreateStmMovie()`, passing `g_cpk_movie_work` (`0x41CC` bytes), VDP1 VRAM (`0x05C00000`, `0x80000` bytes), and `pcm_addr = 0x25A20000` (`pcm_size = 0x10000` samples). It configures CPU-word PCM transfer mode (`CPK_SetTrModePcm(hn, 0)`), GFS DMA stream transfer (`CPK_SetTrMode(hn, 2)`), 10-sector reads (`CPK_SetLoadNum(hn, 10)`), 24-bit output (`CPK_SetColorDepth(hn, 24)`), frame destination `g_cpk_frame_buffer` at stride `1,408` bytes (`CPK_SetDecodeAddr()`), and prebuffer trigger `0x73000` bytes (471,040 bytes, via `CPK_SetStartTriggerSize()`).

Inside `CPK_CreateStmMovie()` (`src/CPK/cpk/cpk_pcm_bridge.c`), `cpk_open_pcm()` clears `st->pcm_play_flag` and `para->pcm_enable` so Sega Cinepak's internal SCSP PCM ring stays inactive, creates an `AdxStream` handle via `adxs_create()`, registers the `(hn, pcm)` pair in `g_cpk_pcm_entries[1]`, and starts ADX streaming. `CPK_GetPlayStatus()` merges both pipelines: even after Cinepak video reaches `CPK_STAT_PLAY_END`, it keeps reporting `CPK_STAT_PLAY_TIME` until `adxs_status()` reports `5` (`playend`) or `0` (`stop`).

`cpk_mng_create()` and `cpk_mng_prepare_playback()` (`src/CPK/cpk/cpk_mng.c`) partition the 512 KiB VDP1 ring buffer in two stages:

1. At creation, `ring_spare_size` starts at `(buf_size & 0x7FF) + 0xB000` (22 sectors = 45,056 bytes) reserved at the tail so any single sample spanning the ring wrap can be linearized by `cpk_mng_wrap_copy()`.
2. Once the `FILM` header arrives, `cpk_mng_prepare_playback()` pins `ring_hdr_aligned = (header_size + 0x7FF) & ~0x7FF` at the front of `0x05C00000` so the sample table remains intact in place, scans `sample_info[1..sample_num - 1]` for the largest sample `max_size`, shrinks `ring_spare_size` down to the smallest 2,048-byte sector multiple covering `max_size`, and places the circular data window over the remaining bytes between `ring_buf_start` and `ring_buf_end`.
3. `cpk_mng_start_play_time()` holds playback in `CPK_STAT_PLAY_START` until `ring_write_total` reaches `min(start_tr_size, total_size)` so short movies whose total size falls below `0x73000` start as soon as their final sample lands in the ring.

## Cinepak decoding, dual-SH2 scheduler, and SCU DSP copy path

`cpk_decode_cinepak_frame()` (`src/CPK/cpk/cpk_frame.c`) parses the Cinepak frame header and up to three horizontal strips (`0x10` intra / `0x11` inter). Each strip populates a `CpkJobBatch` entry in `g_cpk_job_batches[3]` containing up to two codebook expansion jobs (`0x20`/`0x21` detail 4-vector codebook and `0x22`/`0x23` smooth 1-vector codebook, each 4,096 bytes for 24-bit output or 2,048 bytes for 15-bit output), optional color-key passes (`cpk_key_32()` / `cpk_key_16()`), and a block-draw pass (`0x30` mixed intra, `0x32` smooth intra, `0x31` inter via `cpk_draw_intra()` / `cpk_draw_inter()`). Inter strips that inherit codebooks from the previous strip record a `CpkCopyJob` in `g_cpk_copy_jobs[2]`.

Codebook expansion in `cpk_expand_codebook()` (`src/CPK/cpk/cpk_codebook.c`) turns each 6-byte `[y0, y1, y2, y3, u, v]` vector into four 32-bit VDP2 direct-color pixels (`0x80BBGGRR`) using `g_cpk_clamp8_mid[256]`, flanked in RAM by 256 zeroes (`g_cpk_clamp8_low`) and 256 copies of `255` (`g_cpk_clamp8_high`) initialized by `cpk_init_clamp_tables()` (`src/CPK/cpk/cpk_tables.c`) so out-of-range YUV sums clamp with a single indexed load and zero branches.

Two execution modes share the same job-batch arrays:

- **Master-only mode (`CPK_CPU_MAIN`, Baroque's runtime default):** `cpk_mng_init()` sets `g_cpk_cpu_mode = CPK_CPU_MAIN`, and `cpk_movie_init_cinepak()` never calls `CPK_SetCpu(CPK_CPU_DUAL)`. `cpk_decode_cinepak_frame()` therefore runs `cpk_run_serial_batches()` on the Master SH-2.
- **Dual-SH2 library mode (`CPK_CPU_DUAL`):** Calling `CPK_SetCpu(CPK_CPU_DUAL)` resets the Slave SH-2 via SMPC commands in `cpk_start_slave()` (`src/CPK/cpk/cpk_slave_start.c`), installs `cpk_slave_main()` (`src/CPK/cpk/cpk_slave_loop.c`) at vector `0x94`, and spins the Slave on `SH2_FRT->ftcsr` bit 7 (`0x80`). `cpk_run_batches()` (`src/CPK/cpk/cpk_dispatch.c`) runs 1 strip on Master alone, splits 2 strips across Master (strip 0) and Slave (strip 1 via `cpk_run_master_jobs()` / `cpk_run_slave_jobs()`), and splits 3 strips so Master finishes strips 0 and 1 while Slave expands strips 1 and 2 and finishes strip 2 (`cpk_run_three_batches()` / `cpk_run_two_slave_batches()`). `cpk_dispatch_slave()` writes `g_cpk_slave_busy = 1`, `g_cpk_slave_job`, and `g_cpk_slv_func = cpk_slave_execute`, then writes `-1` to `0x21000000` to raise the Slave's FRT input-capture flag. `cpk_slave_execute()` purges `g_cpk_job_batches` and `g_cpk_copy_jobs` via `CSH_Purge()`, runs the Slave callback, and clears `g_cpk_slave_busy`; `cpk_wait_slave()` polls `g_cpk_slave_busy` through `SATURN_UNCACHED_MASK` (`0x20000000`).

The library also includes a 32-word SCU DSP memory-copy program in `src/CPK/cpk/cpk_dsp.S` (`_cpk_dsp_load_copy_program`, `_cpk_dsp_start_copy`, `_cpk_dsp_is_idle`), invoked by `cpk_snd_dma_task()` (`src/CPK/cpk/cpk_snd.c`) when async PCM transfer mode 3 is selected. It streams 64-longword (256-byte) blocks through SCU DSP Data RAM bank 3 (`DMA_READ_BANK3` / `DMA_WRITE_BANK3`). Baroque selects `CPK_SetTrModePcm(hn, 0)` (CPU copy via `cpk_copy_ring_words()`), leaving the DSP copy path unused during retail playback.

## FRT clock scaling and two-pass VDP2 frame presentation

`cpk_init_frt()` (`src/CPK/cpk/cpk_frt.c`) sets the Master SH-2 Free-Running Timer prescaler to `phi / 128` (`TCR = (TCR & 0xFC) | 2`). `cpk_read_frt()` (`src/CPK/cpk/cpk_timer.c`) reads the 16-bit FRT counter under interrupt mask 15, detects 16-bit wraps against `g_cpk_frt_prev` to advance `g_cpk_frt_upper` by 256, and returns monotonic ticks in units of 256 FRT counts. When playback starts, `cpk_mng_start_play_time()` selects `frt_clk_scale` (ticks per second) from VDP2 `TVSTAT` (`0x25F80004` bit 0: PAL vs NTSC) and `SYS_GETSYSCK_VAL` (`0x06000324`: 26 MHz vs 28 MHz):

| Video standard | 26 MHz (`SYS_GETSYSCK_VAL == 0`) | 28 MHz (`SYS_GETSYSCK_VAL != 0`) |
| --- | ---: | ---: |
| NTSC (`TVSTAT & 1 == 0`) | 820 ticks/s | 874 ticks/s |
| PAL (`TVSTAT & 1 != 0`) | 814 ticks/s | 868 ticks/s |

`cpk_elapsed_samples()` (`src/CPK/cpk/cpk_elapsed_samples.c`) converts `cpk_elapsed_ticks()` to sample units without 32-bit overflow by splitting both operands into quotients and remainders modulo `frt_clk_scale`, adding `cnt_4ksample * 4096`, and rounding down to a 4-sample multiple (`samples &= ~3`).

Frame presentation in `cpk_play_movie()` (`src/CPK/movie/movie_main.c`) configures VDP2 NBG0 for 32-bit direct-color bitmap mode (`coltype = 4`), clips the display window to `(2, 2)–(349, 221)`, sets the bitmap base to `0x25E08000` with vertical scroll `16.0` (`g_cpk_menu_scroll_y = 0x00100000`), and arms SCU Timer0 at scanline `114` (`SCU_T0C = 114`, `SCU_T1MD = 0x0101`, vector 67 -> `cpk_timer0_isr()`). Shifting the bitmap down 16 rows (`16 × 2,048 = 0x8000` bytes) aligns row `112` (`0x25E08000 + 112 × 0x800 = 0x25E40000`) directly onto the boundary between VDP2 VRAM Bank A0 (`0x25E00000–0x25E3FFFF`) and Bank B0 (`0x25E40000–0x25E7FFFF`).

Whenever `CPK_IsDispTime()` returns `TRUE`, `cpk_blit_movie_frame()` checks `w * h <= 0xA200` (41,472 pixels). Baroque's `352 × 224` frames (`78,848` pixels) always take `cpk_blit_frame_2pass()`:

1. Clear `g_cpk_vblank_out_flag` and wait until `cpk_timer0_isr()` fires at scanline 114 (after the raster has finished reading Bank A0), then clear `g_cpk_vblank_in_flag`.
2. Release Bank A0 VRAM cycles (`VDP2_CYCA0_L = 0xEEEEEEEE`), issue 112 `DMA_ScuCopy()` calls of `1,408` bytes each into `0x25E08000` at stride `2,048` bytes, and restore `VDP2_CYCA0_L = 0x44444444`.
3. Wait for `cpk_vblank_in_isr()` to set `g_cpk_vblank_in_flag`, release Bank B0 (`VDP2_CYCB0_L = 0xEEEEEEEE`), DMA the bottom 112 rows into `0x25E40000..0x25E77FFF`, and restore `VDP2_CYCB0_L = 0x44444444`.

Smaller frames (`w * h <= 0xA200`) take `cpk_blit_frame_1pass()`, copying both halves consecutively after scanline 114 without waiting for VBlank-In.

## Movie dispatch table and backup-RAM UI

`g_cpk_movie_names[13]` (`src/CPK/movie/movie_data.inc`) indexes all 13 `.CAK` streams on the disc:

| Index | Disc file | Trigger path in `cpk_overlay_entry()` / `cpk_handle_movie_request()` |
| ---: | --- | --- |
| 0 | `TITLE01.CAK` | Attract cycle step 1 (`0 -> 1 -> 12 -> 0`) |
| 1 | `TITLE02.CAK` | Attract cycle step 2 |
| 2 | `OP01.CAK` | Played after starting a new game from `cpk_run_title_menu()` (`menu_ret == 1`) |
| 3 | `MULTILG.CAK` | Replayed automatically when `status == 32` and `(seen_movies & movie_req) != 0` |
| 4 | `END01A.CAK` | `status == 32`, `movie_req & 0x02FF == 0x0001` |
| 5 | `END01B.CAK` | `status == 16` (unless `movie_req == 0xFFFF` or backup warning active), or `status == 32`, `0x0002` |
| 6 | `END02B1.CAK` | `status == 32`, `0x0004` with bit `0x0100` set (also the `default` case) |
| 7 | `END02B2.CAK` | `status == 32`, `0x0004` with bit `0x0100` clear |
| 8 | `END03A.CAK` | `status == 32`, `0x0008` or `0x0020` |
| 9 | `END03B.CAK` | `status == 32`, `0x0010` |
| 10 | `END04.CAK` | `status == 32`, `0x0040` or `0x0080`; chains into `END.CAK`, `cpk_show_logo_bitmaps()`, and `cpk_show_company_logos()` |
| 11 | `END.CAK` | `status == 32`, `0x0200` (or chained after `END04.CAK`) |
| 12 | `DEMO.CAK` | Attract cycle step 3 |

On entry, `cpk_overlay_entry()` initializes VDP1/VDP2/GFS/DMA, calls `cpk_read_backup_devices(0)` (`src/CPK/movie/movie_bup_util.c`) to scan both internal Saturn Backup RAM (device 0) and any external cartridge (device 1) for up to four 4,380-byte save files (`BAROQUE___1` and `BAROQUE___2` on each device) plus the 1,240-byte system/ranking file (`BAROQUE___9` on internal RAM, holding 50 ranking entries and audio/button options), validates every file's version (`0x0323`) and additive byte checksum via `cpk_backup_checksum()` (`src/CPK/movie/backup_helpers.c`), and prompts to delete corrupt files before entering `cpk_handle_movie_request()` or the title/attract loop. Selecting the brightness menu option writes `BAROQUE_OVERLAY_BRIGHT` (`1`) to `0x06003FFE`; starting or continuing a game calls `cpk_resume_backup()` (`src/CPK/movie/backup_resume.c`), sets `g_cpk_work_ram->status = 8`, and hands off to `BRQ.BIN` (`0`).

## Worked ring-partition and Cinepak 24-bit vector examples

Tracing `cpk_mng_create()` and `cpk_mng_prepare_playback()` (`src/CPK/cpk/cpk_mng.c`) with Baroque's 512 KiB VDP1 ring (`para.buf_addr = 0x05C00000`, `para.buf_size = 0x80000`) on a FILM stream whose header is `0x2800` bytes (10,240 bytes) and whose largest sample across `sample_info[1..sample_num - 1]` is `0x5A00` bytes (23,040 bytes):

1. `cpk_mng_create()` sets initial `ring_spare_size = (0x80000 & 0x7FF) + 0xB000 = 0xB000` (45,056 bytes) and checks `0x80000 > 0xB000 + 0x800`, placing the initial window over `0x05C00000..0x05C75000`.
2. After the `FILM` tag and header bytes arrive, `cpk_mng_prepare_playback()` aligns the resident header to `ring_hdr_aligned = (0x2800 + 0x7FF) & ~0x7FF = 0x2800` and trims `ring_spare_size` by `(0xB000 - 0x5A00) & ~0x7FF = 0x5000`, leaving `ring_spare_size = 0x6000` (24,576 bytes, 12 sectors).
3. Total reserved space is `0x2800 + 0x6000 = 0x8800`. The active circular data window spans `ring_buf_start = 0x05C02800` to `ring_buf_end = 0x05C7A000` (`ring_buf_size = 0x77800` = 489,472 bytes), leaving `0x05C7A000..0x05C7FFFF` as the linear wrap tail.
4. Boundary cases: if any sample exceeds `0xB000` bytes, `cpk_mng_prepare_playback()` returns `-1` with `CPK_ERR_TOO_SMALL_FLBUF`. When `cpk_open_pcm()` has cleared `para->pcm_enable`, the library skips Cinepak's built-in SCSP PCM size validation (for raw-PCM streams, `pcm_size` must be a 4,096-sample multiple in `8,192..65,536` and at least `audio_freq * 750 / 1000` samples, where Baroque's `0x10000` sits at the exact upper bound `(0x10000 >> 12) - 2 == 14`).

Tracing `cpk_expand_codebook()` (`src/CPK/cpk/cpk_codebook.c`) on one 6-byte 24-bit vector `[y0=16, y1=128, y2=240, y3=200, u=-20, v=+40]` (`0x10, 0x80, 0xF0, 0xC8, 0xEC, 0x28`):

1. `v = (Sint8)0x28 = +40`, doubled to `+80`. `u = (Sint8)0xEC = -20`; `green = (-20 + 80) >> 1 = +30`; `u` doubles to `-40`.
2. Pixel 0 (`y = 16`): `table[16 - 40] = table[-24] = 0` (from `g_cpk_clamp8_low`), `table[16 - 30] = table[-14] = 0`, `table[16 + 80] = table[96] = 0x60` -> `0x80000060`.
3. Pixel 1 (`y = 128`): `B = table[88] = 0x58`, `G = table[98] = 0x62`, `R = table[208] = 0xD0` -> `0x805862D0`.
4. Pixel 2 (`y = 240`): `B = table[200] = 0xC8`, `G = table[210] = 0xD2`, `R = table[320] = 0xFF` (clamped in `g_cpk_clamp8_high`) -> `0x80C8D2FF`.
5. Pixel 3 (`y = 200`): `B = table[160] = 0xA0`, `G = table[170] = 0xAA`, `R = table[280] = 0xFF` -> `0x80A0AAFF`.
6. When `cpk_blit_movie_frame()` presents this `352 × 224` frame (`78,848 > 0xA200`), `cpk_blit_frame_2pass()` transfers rows `0..111` (`112 × 1,408 = 157,696` bytes across `0x25E08000..0x25E3FD80`) in Bank A0 after Timer0 line 114, and rows `112..223` (`0x25E40000..0x25E77D80`) in Bank B0 after VBlank-In.

All buffer addresses, decoder formulas, register timings, and backup-RAM rules above are established by code reading in `src/CPK/` and `include/`; no hardware or emulator execution trace is claimed here.
