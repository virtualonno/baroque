# Disc layout and binary formats

Baroque (`T-33901G`, V1.004, Japan) ships on a single two-track Sega Saturn CD-ROM. Every SH-2 and Motorola 68000 structure is big-endian unless noted otherwise (Windows BMP headers and `CPK.BIN` LZ/sprite archive headers use little-endian fields). Target scalar types in [types.h](../include/saturn/types.h) define 16-bit shorts, 32-bit longs, and 4-byte pointers; host code on little-endian or 64-bit platforms must read fields explicitly rather than casting raw buffers to C structs. Within a file-backed executable range ([program-map.md](program-map.md)), subtracting the image load address from a virtual address gives the file offset.

Every format description below combines direct inspection of the retail disc tracks with code reading of the matched C parsers in `src/AAA/`, `src/BRIGHT/`, `src/CPK/`, and `src/BRQ/`.

## Retail disc geometry and ISO-9660 filesystem

The retail disc holds two tracks (`CD-1/1`): Track 1 carries the 32 KiB Saturn system area (`IP.BIN`, LBA 0–15) and an ISO-9660 Mode 1/2352 filesystem (174,737 sectors, 410,981,424 bytes, SHA-256 `5a3fa8a51fb495c4edc7098caf4fb2093ce2f68b51abcb43cc87ba1d2ce8477f`), followed by Track 2, a 10.00-second CD-DA audio track (750 sectors, 1,764,000 bytes, 1,347,449 non-zero bytes, SHA-256 `b9a7d354cdbba8b3da28cbd71382a04ee79550110e6de45605d19028362192e1`).

The ISO-9660 Primary Volume Descriptor at LBA 16 records Volume Identifier `SAMPLE_GAME_TITLE` (Sega's default `VCDBUILD` template string), System Identifier `SEGA SEGASATURN`, Publisher and Data Preparer `SEGA ENTERPRISES,LTD.`, creation and modification timestamp `1998041000192700` (1998-04-10 00:19:27), and a combined volume space size of 175,487 sectors (`174,737 + 750`). Its Copyright, Abstract, and Bibliographic file identifiers point to `STNG_CPY.TXT` (LBA 25, 36 bytes, ASCII `Copiright (C) STING co.,ltd. 1998`), `STNG_ABS.TXT` (LBA 26, 125 bytes, Shift-JIS software abstract), and `STNG_BIB.TXT` (LBA 27, 79 bytes, Shift-JIS bibliographic credit).

The flat root directory at LBA 20 (10,240 bytes, zero subdirectories) contains 220 ISO-9660 records: `.` (FID 0), `..` (FID 1), and 218 files (FIDs 2–219) totaling 357,340,191 file bytes. Sega's Game File System (`GFS_Init()` in `src/AAA/sbl/gfs/gfs_init.c`) indexes files directly by their 0-based root directory position, so all hardcoded numeric file IDs across `AAA.BIN`, `BRIGHT.BIN`, `BRQ.BIN`, and `CPK.BIN` equal the alphabetical ISO-9660 entry index.

| File group | Count | Total bytes | FIDs / examples | Compression | Primary reader and RAM/VRAM destination |
| --- | ---: | ---: | --- | --- | --- |
| Primary SH-2 executables (`AAA`, `BRIGHT`, `BRQ`, `CPK`) | 4 | 530,836 | 2, 59, 60, 69 | Raw | `IP.BIN` -> `0x06004000`; `aaa_load_disc_file()` -> `0x06058000` |
| 68000 SCSP sound driver (`SDDRVSA.TSK`) | 1 | 25,860 | 139 | Raw | `aaa_audio_load_driver()` -> `0x00280000` -> `SND_Initial()` -> `0x25A00000` |
| Sound area map (`TES.BIN`) | 1 | 66 | 194 | Raw | `aaa_audio_load_driver()` -> `0x00286000` -> `SND_Initial()` -> `0x25A00500` |
| SCSP DSP program (`IN_OUT.EXA`) | 1 | 1,344 | 100 | Raw | `aaa_audio_load_driver()` -> `SND_LoadArea()` -> `0x25A0B000` |
| SCSP tone banks (`SE03B20.BIN`, `SE04B21.BIN`) | 2 | 257,888 | 140, 141 | Raw | `aaa_audio_load_driver()` -> `SND_LoadArea()` -> `0x25A10040`, `0x25A2FFBC` |
| SCSP sequence banks (`BGM05B20`, `SE06B21`, `SE07B22.SEQ`) | 3 | 49,502 | 55, 142, 143 | Raw | `aaa_audio_load_driver()` -> `SND_LoadArea()` -> `0x25A4EFA0–0x25A5B0FD` |
| CRI ADX BGM streams (`*.ADX`) | 10 | 38,082,560 | 56, 73, 74, 92, 99, 118, 127, 183, 184, 208 | 4-bit ADX v3 | `adx_player_play_file()` -> `g_aaa_bgm_ring` -> SCSP `0x25A77F80` |
| CRI ADX SFX banks (`SEA00`, `SEC*`, `SEE*.ACX`) | 39 | 931,840 | 144–182 | 4-bit ADX in bank | `adx_player_start_bank_entry()` -> `g_aaa_pcm_ring_0..3` -> SCSP `0x25A67E80` |
| Cinepak FMV streams (`*.CAK`) | 13 | 310,062,380 | 71, 78–85, 124, 128, 195, 196 | `cvid` + ADX in `FILM` | `CPK_CreateStmMovie()` -> VDP1 `0x05C00000` ring + SCSP `0x25A67E80` |
| Secondary SH-2 stage overlays (`BF*`, `TOWN*`, `LAB`, `TRAIN`, `TURO.BIN`) | 42 | 2,841,200 | 7–54, 116, 198–207, 209 | Sting 8-bit LZSS | `brq_load_sequence_step()` -> `0x0025B000` -> `aaa_unpack_lzss()` -> `0x060B8000` |
| VDP1 sprite and tileset packs (`*.TXD`) | 76 | 3,872,896 | 3, 5, 8–42, 57, 62, 68–219 | Raw or Sting LZSS | `aaa_load_file_list()` / `brq_load_sequence_step()` -> Low-WRAM `0x0020E000–0x002FFFFF` |
| UI, HUD, font, palette, and stage backdrops (`.BIN`) | 8 | 172,946 | 67, 88, 90, 91, 104, 109, 129, 211 | Raw | `brq_load_sequence_step()` / `aaa_load_file_list()` / `cpk_gfs_load_file()` -> Low-WRAM |
| Custom-encoded text archives (`*.MSB`) | 4 | 51,534 | 4, 6, 58, 102 | Raw glyph stream | `text_decode_next_char()` (`BRIGHT`, `BRQ`), `cpk_text_step_vram()` (`CPK`) |
| CPK title, logo, ranking, and menu archives (`*.CNS`, `ENDLOGO.SLB`) | 9 | 456,500 | 61, 63–66, 86, 119, 132, 133 | 1024-B LZSS (BMP or VDP1) | `cpk_gfs_load_lz_file()`, `cpk_load_lz_bmp_8bpp()`, `cpk_spr_load_archive()` |
| ISO-9660 PVD text descriptors (`STNG_*.TXT`) | 3 | 240 | 186, 187, 188 | Plain text / Shift-JIS | Referenced by PVD at LBA 16; not opened by game code |
| Unreferenced disc binaries (`ENE00.BIN`, `MENU.SLB`) | 2 | 2,737 | 87, 122 | Raw SH-2 / 1024-B LZSS | Zero static callers or table entries across all four SH-2 executables |

```mermaid
flowchart LR
    Disc["Retail Disc Track 1 (ISO-9660, 218 files, 357,340,191 B)"]
    IP["IP.BIN (LBA 0-15, 7,724 B active -> 0x06002000)"]
    HWRAM["High WRAM (0x06004000 AAA; 0x06058000 overlays; 0x060B8000 stage packs)"]
    LWRAM["Low WRAM (0x00200000-0x002FFFFF staging + 0x0025B000 LZSS scratch)"]
    LZ1["aaa_unpack_lzss() (8-bit distance, 7-bit len)"]
    LZ2["cpk_lz_decompress() (1,024 B ring, 10-bit pos)"]
    VDP1["VDP1 VRAM (0x25C00000 sprites / 0x05C00000 FILM ring)"]
    VDP2["VDP2 VRAM + CRAM (0x25E00000 planes / 0x25F00000 palettes)"]
    SCSP["SCSP Sound RAM (0x25A00000 SDDRVSA.TSK + banks + ADX rings)"]

    Disc -->|"BIOS boot"| IP -->|"1st read AAA.BIN"| HWRAM
    Disc -->|"raw GFS load"| HWRAM
    Disc -->|"raw GFS load"| LWRAM
    LWRAM -->|"compressed == 1"| LZ1 --> HWRAM
    LWRAM -->|"compressed == 1 (.TXD)"| LZ1 --> LWRAM
    LWRAM -->|"CPK .CNS / .SLB"| LZ2 --> VDP1
    LWRAM -->|"CPK BMP / FONT / HUD"| VDP2
    LWRAM -->|"BRQ sprite/tile DMA"| VDP1
    Disc -->|"CPK .CAK GFS DMA"| VDP1
    Disc -->|"SDDRVSA.TSK + TES.BIN + banks + ADX/ACX"| SCSP
```

## Initial program (`IP.BIN`, LBA 0–15)

The Saturn boot ROM loads the first 16 sectors (32,768 bytes, SHA-256 `cb596d29176dc50feb46ea7536bd217818f7b9b2e4369417d9c90483e807465c`) from Track 1 into High-WRAM starting at `0x06002000`. Active bytes span `0x0000–0x1E2B` (7,724 bytes, matching the header's IP Size field), followed by 25,044 zero bytes (`0x1E2C–0x7FFF`).

| Offset | Size | Field | Retail value |
| --- | ---: | --- | --- |
| `0x0000` | 16 B | Hardware ID | `SEGA SEGASATURN ` |
| `0x0010` | 16 B | Maker ID | Sega third-party licensee 339 (`SEGA TP` + licensee prefix, hex `53 45 47 41 20 54 50 20 54 2D 33 33 39 20 20 20`) |
| `0x0020` | 10 B | Product Number | `T-33901G  ` |
| `0x002A` | 6 B | Version | `V1.004` |
| `0x0030` | 8 B | Release Date | `19980410` |
| `0x0038` | 8 B | Device Information | `CD-1/1  ` |
| `0x0040` | 16 B | Area Symbols | `J               ` (Japan only) |
| `0x0050` | 16 B | Compatible Peripherals | `JE              ` (`J` = standard pad, `E` = 3D Control Pad) |
| `0x0060` | 112 B | Game Title | `BAROQUE` (space-padded) |
| `0x00E0` | 4 B | IP Size | `0x00001E2C` (7,724 bytes) |
| `0x00E8` | 4 B | Master SH-2 Stack | `0x00000000` (BIOS default; `src/AAA/start.S` later sets `0x060FC000`) |
| `0x00EC` | 4 B | Slave SH-2 Stack | `0x00000000` |
| `0x00F0` | 4 B | First Read Address | `0x06004000` (`AAA.BIN`) |
| `0x00F4` | 4 B | First Read Size | `0x00069D92` (433,554 bytes; exceeds `AAA.BIN`'s 137,800-byte file size) |

Inside the active 7,724-byte body, `0x0100–0x0DFF` holds Sega's System Security code and license-screen display (`PRODUCED BY or UNDERLICENSE FROM SEGA ENTERPRISES,LTD.` and `COPYRIGHT(C) SEGA ENTERPRISES,LTD. 1994 ALL RIGHTS RESERVED`), `0x0E00–0x0EFF` holds the Japan region check (`For JAPAN.`), and `0x0EA0–0x1E2B` holds Sega's SBL `SYS_INIT` SH-2 bootstrap (including the Cygnus `sbrk` diagnostic string `Heap and stack collision` at `0x1748` and a literal pool at `0x0F70–0x0FB7` containing VDP2 `TVSTAT` `0x25F80004`, BIOS vector `0x06000300`, and the jump target `0x06004000`). Once `AAA.BIN` enters `main()`, it clears `0x06001000–0x060037FF` and reclaims `IP.BIN`'s former RAM footprint as persistent cross-overlay work RAM.

## Compression codecs

Two distinct LZSS-family decompressors run on disc assets.

### Sting 8-bit-distance LZSS (`aaa_unpack_lzss()`)

Stage overlays (`BF*.BIN`, `TOWN*.BIN`, `LAB.BIN`, `TRAIN.BIN`, `TURO.BIN`) and compressed `.TXD` sprite packs use a byte-token stream decoded by `aaa_unpack_lzss()` (`src/AAA/audio.c`). Callers in `aaa_load_file_list()` (`src/AAA/audio.c`) and `brq_load_sequence_step()` (`src/BRQ/sequence_callbacks.c`) stage the compressed file into Low-WRAM at `0x0025B000` (`BAROQUE_LWRAM_UNPACK_BUF`) when `LoadListEntry.compressed == 1`, then expand directly into `dest`.

Each command byte `cmd` is interpreted in a loop terminating at `cmd == 0x00`:

- `cmd == 0x00`: end of stream (no output written).
- `cmd & 0x80 == 0` (`0x01–0x7F`): copy `len = cmd` literal bytes directly from `src` to `dst`.
- `cmd & 0x80 != 0` (`0x80–0xFF`): read one distance byte `dist = *src++`, compute `len = (cmd & 0x7F) + 3` (range 3–130 bytes) and `back = dst - dist - 1` (lookback 1–256 bytes), and copy `len` bytes forward one byte at a time so overlapping runs repeat naturally.

Worked example on the first 19 bytes of `BF01.BIN` (`0C 00 01 8E A4 00 14 00 00 06 0B 80 D8 82 07 06 0C 33 B0`):

1. `cmd = 0x0C` (MSB 0): copy 12 literal bytes `00 01 8E A4 00 14 00 00 06 0B 80 D8` to output offsets `0x00–0x0B`.
2. `cmd = 0x82` (MSB 1): `len = (0x82 & 0x7F) + 3 = 5` bytes, `dist = 0x07` (`back = 12 - 7 - 1 = 4`). Copies 5 bytes from output offsets `0x04–0x08` (`00 14 00 00 06`) to offsets `0x0C–0x10`, reconstructing word 3 (`0x00140000`) and the leading `0x06` byte of word 4 (`0x060C33B0`).
3. `cmd = 0x06` (MSB 0): copies the next 6 literal bytes starting with `0C 33 B0 ...` to complete word 4 (`0x060C33B0`) and begin word 5 (`0x060C3500`). Across the full 59,586-byte `BF01.BIN` file, the stream terminates cleanly at byte 59,585 (`0x00`) after emitting 138,536 bytes.

### CPK 1,024-byte-window LZSS (`cpk_lz_decompress()`)

`CPK.BIN` uses a separate 1,024-byte sliding-window LZSS codec (`cpk_lz_get_size()` and `cpk_lz_decompress()` in `src/CPK/movie/movie_mem.c`) for `.CNS` and `.SLB` graphics archives. A 12-byte little-endian header precedes the bitstream: bytes `8–11` store the uncompressed output length (`size`). If `size >= 0x40000` (262,144 bytes), `cpk_lz_decompress()` halts intentionally in an infinite spin loop incrementing `g_cpk_lz_byte_count`.

The 1,024-byte ring buffer `g_cpk_lz_window` is zero-initialized (`0x000–0x410`) with initial write cursor `r = 0x3EE`. Each 8-bit flag byte shifts right LSB-first (`1` = 1 literal byte; `0` = 2-byte match token `(b0, b1)` with 10-bit ring offset `pos = b0 | ((b1 & 0xF0) << 4)` and length `(b1 & 0x0F) + 3`, range 3–18 bytes). Decoding stops when `g_cpk_lz_write_offset > size` (writing `size + 1` bytes before returning; because `cpk_mem_alloc()` allocates in 2,048-byte Low-WRAM blocks, the trailing byte stays within allocated memory unless `size` is an exact multiple of 2,048).

## Secondary SH-2 stage overlays (`BF*`, `TOWN*`, `LAB`, `TRAIN`, `TURO.BIN`)

All 42 stage packs on the disc (30 `BF01..BF22S.BIN`, 9 `TOWN.BIN`/`TOWN00..07.BIN`, plus `LAB.BIN`, `TRAIN.BIN`, and `TURO.BIN`; 2,841,200 bytes compressed, 6,893,852 bytes uncompressed) are Sting-LZSS-compressed secondary SH-2 overlays linked for base address `0x060B8000` inside `BRQ.BIN`'s High-WRAM arena. `brq_load_sequence_step()` (`src/BRQ/sequence_callbacks.c`) decompresses the active floor's pack to `0x060B8000` (`g_brq_fixtures`), ranging from 38,232 bytes (`LAB.BIN`, ending at `0x060C1558`) up to 253,900 bytes (`BF04.BIN`, ending at `0x060F5FCC`, extending into the lower 24,524 bytes of the Master stack zone while leaving 24,628 bytes below `r15 = 0x060FC000`).

Each decompressed image starts at `0x060B8000` with a `BrqFixtureSet` header (`include/baroque/brq_render.h`) holding pre-relocated `0x060B8000+` pointers:

| Offset | Field | Type | Role (`BF01.BIN` example value) |
| --- | --- | --- | --- |
| `+0x00` | Header scalars | 4 × `Uint32` | Stage bounds/table parameters (`0x00018EA4`, `0x00140000`, `0x060B80D8`, `0x00140000`) |
| `+0x10` | `tiles` | `BrqModel *` | Room tile model table (`0x060C33B0`) |
| `+0x14` | `models` | `BrqModel *` | Stage prop/door model table (`0x060C3500`) |
| `+0x18` | `tile_properties` | `Uint32 **` | Per-tile collision and behavior descriptors (`0x060C38E8`) |
| `+0x1C` | `special_properties` | `Uint32 **` | Special tile property lists (`0x060C3990`) |
| `+0x20` | `lighting` | `BrqDungeon *` | Room templates, exits, entries, and Gouraud shade tables (`0x060C41D4`) |
| `+0x24` | `setup` | `void (*)(void)` | Compiled SH-2 stage setup callback called by `brq_setup_floor()` (`0x060D6240`) |
| `+0x28` | `layouts` | `Uint16 *` | Weighted `(layout, weight)` floor-size pairs summing to 16 (`0x060B8048`) |
| `+0x2C` | `fixtures` | `BrqEntitySlot *(**)(void)` | Table of SH-2 fixture constructor callbacks (`NULL` on `BF01.BIN`; non-null on 38 of 42 packs) |
| `+0x30` | `spawns` | `BrqSpawnEntry *` | Floor enemy/NPC spawn records (`0x060B8054`) |
| `+0x34` | `spawn_count` | `Uint16` | Entry count in `spawns` (4 on `BF01.BIN`) |
| `+0x38–0x47` | `weights`, `enemy_counts`, `intervals`, `item_counts` | `Uint16 *` | Weighted encounter tables, spawn cadence, and floor item counts |

All 42 stage packs populate the SH-2 `g_brq_fixtures->setup` callback pointer, and 38 of 42 populate a `fixtures` function-pointer table. Across the 42 packs, the trailing code and stage-callback section from `g_brq_fixtures->setup` to end of file totals 598,012 bytes. In `BF01.BIN`, the stage setup callback at `0x060D6240` runs a standard Cygnus SH-2 prologue (`mov.l r14,@-r15; sts.l pr,@-r15; mov r15,r14`), invokes `brq_set_room_mode()` (`0x0606FBCC`) with `(0, 1)`, invokes `brq_extend_rooms()` (`0x0606FC10`) with `(0x060C42F8, 4)`, and returns. Because these 42 packs carry executable SH-2 code outside `BRQ.BIN`, static caller scans limited to the four primary executables cannot prove a `BRQ.BIN` routine unreached without checking stage overlays.

## Resource lists, geometry, text, and graphics formats

### Overlay load lists (`LoadListEntry`)

`LoadListEntry` (`include/baroque/sys.h`, instantiated across `src/BRIGHT/bright_main.c` and `src/BRQ/world/floor_loads.inc`) is an 8-byte record: `Uint16 file_id`, `Uint16 compressed` (`0` = raw read to `dest`, `1` = load to `0x0025B000` and unpack via `aaa_unpack_lzss()`), and `void *dest`. A `file_id` of `0xFFFF` (`LOAD_LIST_END`) ends the list. `BRIGHT.BIN` loads five entries synchronously via `aaa_load_file_list()`; `BRQ.BIN` drives 42 floor/surface load tables asynchronously frame-by-frame via `brq_load_sequence_step()`.

### Fixed-point math and 3D transforms

`Fixed32` (`include/saturn/types.h`) is signed Q16.16 (`FIXED_ONE = 0x00010000`). A `Mat3x4Fx` stores nine Q16.16 rotation/scale elements followed by three Q16.16 translation words (48 bytes). Each 80-byte `RenderTransform` command node embeds its `Mat3x4Fx` at byte 12 and its parent pointer at byte 76. The resident trig table in `src/AAA/sbl/sys/trig.S` scales one full turn to 256 fixed-point units (`0x01000000`), distinct from 16-bit binary angles.

### Font, text archives (`.MSB`), and item message streams

`FONT.BIN` (FID 88, 69,632 bytes) stores 1,088 fixed 16×16-pixel 2bpp glyphs (64 bytes per glyph: four 8×8 tiles of eight big-endian `Uint16` rows, 2 bits per pixel). Both `BRIGHT.BIN` and `BRQ.BIN` load `FONT.BIN` to `0x00220000` (`BAROQUE_LWRAM_FONT_2BPP`) and expand each glyph into four 4bpp VDP2 tiles in `text_unpack_2bpp_to_4bpp()` (`src/shared/text_renderer.c`), adding `g_text_color` only to non-zero pixels. `CPK.BIN` expands the same `FONT.BIN` into 8bpp pixels in `cpk_unpack_glyph()` (`src/CPK/movie/movie_pixels.c`).

All four `.MSB` archives (`AB_MES.MSB` 322 B in `BRIGHT`, `ALLMSG.MSB` 37,802 B at `0x00210000` and `ITEM.MSB` 12,008 B at `0x0021C000` in `BRQ`, and `BP.MSB` 1,402 B in `CPK`) encode glyph indices directly for `FONT.BIN` (`text_decode_next_char()` in `src/shared/text_renderer.c` and `cpk_text_step_vram()` in `src/CPK/movie/movie_pixels.c`):

| Leading byte | Meaning |
| --- | --- |
| `0x00–0xF7` | Single-byte glyph ID (`0–247`) |
| `0xF8–0xFB` | Two-byte glyph ID: `(((lead & 7) + 1) << 8) \| next_byte` (`256–1,087`) |
| `0xFC` | Substitute pending BCD digits (`g_text_bcd_cur`, adding `0xA2` per digit) in `BRIGHT`/`BRQ` |
| `0xFD` | Set text palette index from following byte (`next << 2`) in `BRIGHT`/`BRQ` |
| `0xFE` | Line break (advances row or column depending on vertical/horizontal flag bit 1) |
| `0xFF` | String terminator |

In `BRQ.BIN`, item message descriptors (`src/BRQ/player/item_messages.inc`) are zero-terminated `Uint32` word streams where addresses in `0x00210000–0x0021FFFF` point into `ALLMSG.MSB`/`ITEM.MSB` and literal `1` inserts the caller's numeric parameter; these are distinct from the callback pointer tables in `src/BRQ/player/item_effects.inc`.

### HUD, palette, sprite (`.TXD`), and CPK bitmap/sprite archives (`.CNS`, `.SLB`)

- `PALET.BIN` (FID 129, 288 bytes): nine 16-color 15-bit Saturn RGB555 palettes (9 × 32 bytes), loaded to `0x00203C00` (`BAROQUE_LWRAM_PALETTE`) and uploaded to VDP2 CRAM by `text_init()`.
- `GAUGE.BIN` (FID 90, 16,384 bytes -> `0x00200000`), `ITMWIN.BIN` (FID 104, 13,216 bytes -> `0x00204000`), and `CHUDAN.BIN` (FID 67, 12,224 bytes -> `0x00208000`): uncompressed VDP2 4bpp cell/tilemap assets copied to VDP2 VRAM `0x25E08000` by `src/BRQ/ui/hud.c` (`0x4000` bytes), `src/BRQ/ui/inventory_setup.c` (`0x600` longwords), and `src/BRQ/ui/movie_stats.c` (`0x1300` halfwords).
- `GND.BIN` (FID 91, 44,624 B), `KAO.BIN` (FID 109, 11,296 B), and `T_MUSI.BIN` (FID 211, 5,144 B): stage-specific raw `.BIN` blocks staged at Low-WRAM `0x00250000` for surface town (`TOWN*.BIN`), Floor 1 (`BF01.BIN`), and Floor 14 (`BF14.BIN`) respectively.
- `*.TXD` (76 files, 3,872,896 bytes): VDP1 4bpp/8bpp texture and sprite sheets. Floor tilesets (`BF*.TXD`, `GROUND.TXD`, `LAB.TXD`, `TURO.TXD`) and `EFE.TXD` load uncompressed; actor, item, and UI sprite packs (including `ABBAR.TXD` in `BRIGHT`, `ITEM.TXD`, `YJB.TXD`, and 50+ actor packs in `BRQ`) load Sting-LZSS-compressed and register characters and palettes through `brq_load_sprite_pack()` (`src/BRQ/texture_pack.c`) and `SPR_2SetChar()`/`SPR_2SetPalette()`.
- `BRQ_TI.CNS`, `LOGO.CNS`, and `ENDLOGO.SLB`: 1,024-byte-window LZ-compressed Windows BMP images parsed by `cpk_bmp_parse_header()` (`src/CPK/movie/movie_vdp.c`). `BRQ_TI.CNS` (FID 61, 200,327 -> 253,496 B) holds one 352×240 24bpp title splash (`cpk_show_title_splash()`). `LOGO.CNS` (FID 119, 38,570 B) concatenates three LZ-compressed 352×224 8bpp BMPs at file offsets `0x0000`, `0x3472`, and `0x66D7` (`cpk_show_company_logos()`, each expanding to 79,926 bytes). `ENDLOGO.SLB` (FID 86, 27,476 B) concatenates two LZ-compressed 352×224 8bpp BMPs at offsets `0x0000` and `0x3406` (`cpk_show_logo_bitmaps()`, each 79,926 bytes).
- `BUPBACK0..3.CNS` (FIDs 63–66), `RNKNG.CNS` (FID 133), and unreferenced `MENU.SLB` (FID 122): VDP1 sprite archives parsed by `cpk_spr_load_archive()` (`src/CPK/movie/movie_spr.c`). Bytes 0–11 store `mode` (`0` = LZ-compressed body), little-endian `pal_cnt` at bytes 2–3, `bpp` (`0` = 4bpp, `1` = 8bpp) at byte 4, and little-endian uncompressed size at bytes 8–11, followed immediately by `pal_cnt * 2` bytes of 15-bit Saturn RGB555 palette colors and then the 1,024-byte LZ stream. After decompression, a little-endian `Uint16` sprite count precedes `count` two-byte `(width_in_8px_tiles, height_in_8px_tiles)` descriptors and raw pixel blocks DMA'd to VDP1 VRAM starting at `0x25C08000` (`height == 32` encodes 254 pixels). `RANKING.CNS` (FID 132, 1,532 -> 8,192 B) holds the LZ-compressed 4bpp ranking digit font (`g_cpk_record_font`).

## Audio, SCSP 68000 driver, and Cinepak container formats

### Motorola 68000 SCSP sound driver (`SDDRVSA.TSK`) and area map (`TES.BIN`)

At cold boot, `aaa_audio_load_driver()` (`src/AAA/audio.c`) fetches FID 139 (`aaa_get_file_count()`) to Low-WRAM `0x00280000` and FID 194 (`aaa_get_render_version()`) to `0x00286000`, then passes both to `SND_Initial()` (`src/AAA/sbl/snd/snd.c`).

- `SDDRVSA.TSK` (FID 139, 25,860 bytes, SHA-256 `bb8e3c2ec245cab025250af606266716f92f220745939f71d694b38bfd2663e0`): Sega Saturn 68000 Sound Driver bearing the ASCII banner `Ver- 2.09 << SEGASATURN >>Mon Jun 30 1997 14:33` at offset `0x1022`. Its 68000 reset vector specifies Initial SSP `0x0000A000` and Initial PC `0x00001000`. Its host-interface table at `0x0400–0x0415` publishes four Sound RAM offsets read by `SND_Initial()`: `SND_WORK` at `0x0440`, `SND_CMD_BASE` at `0x0700`, `SND_AREA_MAP` at `0x0500`, and `SND_DRIVER_DATA` at `0x0480` (with `0x040C = 0x00000600`).
- `TES.BIN` (FID 194, 66 bytes, SHA-256 `2b8174af392199107788caadcdc30d61b4bd332b38c57ac7f7c8c7857f0b8e5b`): eight 8-byte `SND_AREA_MAP` records plus a 2-byte `0xFFFF` terminator (8 × 8 + 2 = 66 bytes). In each 8-byte record, word 0 packs `((type & 7) << 28) | ((bank & 15) << 24) | (sound_ram_offset & 0xFFFFF)` (`SND_FindArea()` in `src/AAA/sbl/snd/snd.c`) and word 1 stores byte length (bit 31 set by `SND_LoadArea()` once loaded).
- The retail driver has a trace-backed source-level reconstruction in [`sddrvsa_m68k.md`](sddrvsa_m68k.md) and semantic source declarations in [`sddrvsa_data.asm`](sddrvsa_data.asm). Named equates and labels describe vectors and tables, repeated storage uses `.fill`, and only authenticated embedded spans retain byte declarations. It covers 851 statically reachable decoded instruction addresses seeded by a 600,000-instruction reset and `0x8500` PCM trace. The native assembler emits the complete image without a retail input, then the retail payload is compared independently for the exact SHA-256.

| Area slot | Raw word 0 | Raw word 1 | Class / bank | Sound RAM range | Exact size | Backing disc file (`g_aaa_bank_load_lists`) |
| --- | --- | --- | --- | --- | ---: | --- |
| 0 | `0x2000B000` | `0x00000540` | Type 2 (DSP), bank 0 | `0x25A0B000–0x25A0B53F` | 1,344 B | `IN_OUT.EXA` (FID 100, header `in_out.EXB`) |
| 1 | `0x3000C000` | `0x00004040` | Type 3 (DSP work), bank 0 | `0x25A0C000–0x25A1003F` | 16,448 B | SCSP DSP delay-line scratch RAM |
| 2 | `0x00010040` | `0x0001FF7C` | Type 0 (Tone), bank 0 | `0x25A10040–0x25A2FFBB` | 130,940 B | `SE03B20.BIN` (FID 140) |
| 3 | `0x0102FFBC` | `0x0001EFE4` | Type 0 (Tone), bank 1 | `0x25A2FFBC–0x25A4EF9F` | 126,948 B | `SE04B21.BIN` (FID 141) |
| 4 | `0x1004EFA0` | `0x00000500` | Type 1 (Seq), bank 0 | `0x25A4EFA0–0x25A4F49F` | 1,280 B | `BGM05B20.SEQ` (FID 55) |
| 5 | `0x1104F4A0` | `0x00007C6C` | Type 1 (Seq), bank 1 | `0x25A4F4A0–0x25A5710B` | 31,852 B | `SE06B21.SEQ` (FID 142) |
| 6 | `0x1205710C` | `0x00003FF2` | Type 1 (Seq), bank 2 | `0x25A5710C–0x25A5B0FD` | 16,370 B | `SE07B22.SEQ` (FID 143) |
| 7 | `0xF0067000` | `0x00019000` | Type 7 (`0xF0` PCM), bank 0 | `0x25A67000–0x25A7FFFF` | 102,400 B | CRI ADX rings (`0x25A67E80` + 6 × `0x4040` -> `0x25A80000`) |

### CRI ADX streams (`.ADX`) and SFX archives (`.ACX`)

`adx_parse_header()`, `adx_parse_cutoff()`, and `adx_parse_loop()` (`src/AAA/adx_header_fields.c`, invoked by `adxb_parse_hdr()` in `src/AAA/adx_hdr.c`) validate magic `0x8000` at byte 0, compute header size as `be16(2) + 4`, read coding type, block bytes, bit depth, and channel count at bytes 4–7, sample rate (`sfreq`) at byte 8, total samples (`total_smpl`) at byte 12, and samples per block as `(blk_bytes - 2) * 8 / bit_depth`. Cutoff frequency sits at byte 16 (`data_off >= 14`); loop fields sit at bytes 20–47 (`data_off >= 44`, active when `lp_flg == 1`).

All 10 retail `.ADX` BGM tracks (`BGMKZ`, `LITTLE`, `DUNGEON2`, `DUNGEON3`, `SORROW`, `SORROW2`, `INTDUNGN`, `GOD`, `NPC`, `TRIN.ADX`) share identical encoding parameters: coding 3, 18-byte blocks (32 samples per block), 4-bit ADPCM, 2 channels (stereo), 22,050 Hz, 2,048-byte headers (`be16(2) = 0x07FC`), 500 Hz high-pass cutoff, ADX version 3, and full-track looping (`lp_flg = 1`). For example, `SORROW.ADX` (FID 183, 4,046,848 bytes) opens with `80 00 07 FC 03 12 04 02 00 00 56 22 00 36 D7 00 01 F4`: header size `0x07FC + 4 = 2,048` bytes, `(18 - 2) * 8 / 4 = 32` samples/block, `0x5622` = 22,050 Hz, `0x36D700` = 3,593,984 samples (162.99 seconds), loop 0–3,593,984 samples (byte range `0x000800–0x3DB9E0`).

The 39 `.ACX` sound-effect banks (`SEA00.ACX`, `SEC00..13.ACX`, `SECFF.ACX`, `SEE00..21.ACX`, `SEESP.ACX`, FIDs 144–182) pack multiple mono ADX clips behind one 2,048-byte big-endian directory sector read by `adx_player_start_bank_entry()` (`src/AAA/adx_player.c`): word 0 is `0`, word 1 holds entry count N (`SEA00.ACX` has `0x33` = 51 clips; `SEE02.ACX` has 3 clips), and entries `0..N-1` store `(offset, byte_size)` pairs at words `(i + 1) * 2` and `(i + 1) * 2 + 1` (each offset aligned to 2,048-byte sectors starting at `0x0800`).

### Cinepak FILM containers (`.CAK`)

All 13 `.CAK` movies (310,062,380 bytes, 86.77% of disc file bytes) are Sega Saturn `FILM` v1.09 containers parsed by `cpk_mng_prepare_playback()` (`src/CPK/cpk/cpk_mng.c`). Each opens with the 16-byte `FILM` chunk (`"FILM"`, total header size, `"1.09"`, 0), a 32-byte `FDSC` descriptor (`"FDSC"`, `0x20`, codec `"cvid"`, height 224, width 352, depth 24, 2 audio channels, 16-bit audio resolution, audio compression 2 indicating CRI ADX audio, sample rate), and a `STAB` sample table (`time_scale = 600` ticks/s followed by 16-byte sample records). Twelve streams carry 44,100 Hz stereo audio; `DEMO.CAK` (FID 71, 55,267,324 bytes, 3,944 samples) carries 22,050 Hz stereo audio. `CPK_CreateStmMovie()` (`src/CPK/cpk/cpk_pcm_bridge.c`) disables Sega Cinepak's native PCM playback in `cpk_open_pcm()` and bridges the interleaved `.CAK` audio directly into `AAA.BIN`'s `adxs_create()`.

## Saturn Backup RAM records

`CPK.BIN` (`src/CPK/movie/backup.h`, `backup_helpers.c`, `movie_bup_util.c`) and `BRQ.BIN` (`include/baroque/brq_save.h`, `src/BRQ/save/backup.c`, `save_options.c`) read and write two Backup RAM record classes via the Saturn BIOS vector table at `0x06000354` (`BUP_LIB_VEC`), disabling the SMPC reset button around every write and delete:

- System and ranking file `BAROQUE___9` (internal Backup RAM device 0 only, half-width katakana comment `ｼｽﾃﾑﾃﾞｰﾀ`, 1,240 bytes / `0x04D8`, `CpkSystemData` / `BrqOptions`): big-endian `Uint32 checksum` at `+0x00`, `Uint16 version = 0x0323` at `+0x04`, option flags, audio mono/BGM/SFX volumes, widescreen/mode flags, five custom button masks, current rank index, and 50 × 22-byte `BrqRanking` records (`name[6]`, `level`, `score`, `floor`, `play_time`, `run_count`, `result`).
- Game save files `BAROQUE___1` and `BAROQUE___2` (internal device 0 and optional cartridge device 1, comment `ｹﾞｰﾑﾃﾞｰﾀ`): on-media BIOS allocation `dir->size = 0x1AC0` (6,848 bytes, matching `g_cpk_backup_image[6848]`), whose front 4,380 bytes hold `CpkSaveHeader` / `BrqSaveData`: `Uint32 checksum` (`+0x00`), `Uint16 resume_mode` (`+0x04`), `Uint16 version = 0x0323` (`+0x06`), `Uint16 length = 4380` (`+0x08`), 6-byte player name (`+0x0A`), `play_time` (capped at `0x014996FF` frames in `brq_save_player()`), `brightness` Q16 scalar, `restart` and `rank` flags, `initial_max_hp`, and the embedded `BrqPlayerWork` state (stats, inventory, reserve, and 28 × 68-byte event record blocks).

Both overlays validate integrity with an identical unsigned 32-bit additive byte sum (`cpk_backup_checksum()` in `src/CPK/movie/backup_helpers.c`, `brq_save_checksum()` in `src/BRQ/save/`) over bytes `[4, size)` (1,236 bytes for `BAROQUE___9`, 4,376 bytes for `BAROQUE___1`/`2`). On load in `cpk_read_backup_devices()`, any file failing `checksum`, `version == 0x0323`, or `length == 4380` (`dir->size == 1240` for `BAROQUE___9`) is flagged corrupt and offered for deletion.

## What remains unanalyzed on the retail disc

The executable rebuild reproduces the four primary SH-2 High-WRAM binaries and both embedded SCU-DSP programs (`g_adx_dsp_program` and `cpk_dsp.S`). Internal structures not yet parsed or reconstructed from source are the 42 secondary SH-2 stage overlays' per-stage callback code at `0x060B8000`, the raw formats of `GND.BIN`, `KAO.BIN`, and `T_MUSI.BIN`, and the SCSP sequence bytecode inside `*.SEQ`. The SCSP DSP instruction words inside `IN_OUT.EXA` and the reachable M68000 instruction paths inside `SDDRVSA.TSK` now have source-level reconstructions and native assembly paths. Retail payloads remain independent verification oracles.
