# Preservation findings

These findings cover the four Sega Saturn SH-2 executables of Baroque (Japan, `T-33901G`, V1.004): `AAA.BIN`, `BRIGHT.BIN`, `BRQ.BIN`, and `CPK.BIN`. Every behavioral claim below is **code-read** from matched source (or direct retail-disc inspection where explicitly noted); no console or emulator execution trace is claimed here. "No static caller" means zero direct call sites, address-of uses, or dispatch-table entries across all four matched executables, while leaving open whether external disc stage overlays (`0x060B8000`) invoke a routine indirectly at runtime.

## Retail bugs and silent traps

### Level-down items leave +1 permanent endurance on levels congruent to 2 mod 4

`brq_level_up()` increments `BRQ_PLAYER->extra_strength`, `BRQ_PLAYER->extra_endurance`, and `BRQ_PLAYER->recovery_rate` (clamped at 64) on every even level (`!(BRQ_PLAYER->level & 1)`). `brq_use_level_down_item()` decrements `extra_strength` on every even level (`!(BRQ_PLAYER->level & 1)`), decrements `extra_endurance` only on multiples of 4 (`!(BRQ_PLAYER->level & 3)`), and leaves `recovery_rate` untouched.

Cycling between level 1 and level 2 adds `+1` to `extra_strength`, `+1` to `extra_endurance`, and `+1` to `recovery_rate` on level-up, then subtracts only `extra_strength` on level-down. Repeating the cycle raises `extra_endurance` up to the 99 cap enforced in `brq_refresh_equipment()` and `recovery_rate` up to 64 without advancing net player level.

Basis: source
Builds: T-33901G-V1.004 (BRQ)
Proof: `src/BRQ/player/level_gain.c`, `brq_level_up()`, `src/BRQ/player/level_items.c`, `brq_use_level_down_item()`, `src/BRQ/brq_refresh.c`, `brq_refresh_equipment()`.

### Confused Saturn 3D Control Pad players cannot strafe left on random roll 4

When confusion status (`flags & 0x02000000`) is active in `brq_update_player_motion()`, both pad branches roll `g_brq_random_move_direction` in `0..5` every 8 ticks to override movement across six directions (turn left, turn right, forward, back, strafe left, strafe right). The analog-pad branch (`pad_id == 22`) clears `AXIS[2] = 0` and `AXIS[3] = 0` before the `switch`, then sets `case 4: AXIS[2] = 0;` instead of `255` (while `default:` sets `AXIS[3] = 255`).

Because `AXIS[2]` is already 0, roll 4 produces no left-strafe movement for that 8-frame window on a Saturn 3D Control Pad, whereas the digital-pad branch (`pad_id == 2`) maps `case 4:` to `PAD.held = 8` and strafes left normally.

Basis: source
Builds: T-33901G-V1.004 (BRQ)
Proof: `src/BRQ/player/update.c`, `brq_update_player_motion()`, `g_brq_random_move_direction`.

### Flare traps measure particle cull distance against slot 15 instead of the player on every sixth active frame

In phase 9 of `brq_update_flare_trap()`, local pointer `object` starts at `g_brq_objects` (slot 0, the player). On frames where `slot->work.flare.hit_timer > 4` (every sixth tick of phase 9), the damage loop steps `object` across slots `0..14` and terminates with `object == &g_brq_objects[15]` (the first floor-item/trap slot).

The flame-particle spawn check immediately after the loop evaluates `brq_ground_distance((BrqObject *)slot, object) < 640 * FIXED_ONE` using the mutated `object` rather than `g_brq_objects` (the audio check 27 statements later explicitly passes `g_brq_objects`). On five of every six phase-9 frames the particle cull tests distance to the player; on every hit-check frame it tests distance to `g_brq_objects[15]`.

Basis: source
Builds: T-33901G-V1.004 (BRQ)
Proof: `src/BRQ/world/fixture_sparks.c`, `brq_update_flare_trap()`, `g_brq_objects`.

### Camera pivot nodes overwrite local translation X with -Z and leave local Z uninitialized

In `aaa_submit_camera_pivot()`, the `pos != NULL` branch sets `local_mtx.trans.x = -pos->x;`, `local_mtx.trans.y = -pos->y;`, and then `local_mtx.trans.x = -pos->z;` before composing `&local_mtx` into `&node->mtx` via `_MTH_ComposeAffine` (`src/AAA/sbl/sys/fixed.S`). The third store overwrites `local_mtx.trans.x` instead of writing `local_mtx.trans.z`, discarding `-pos->x` and feeding an uninitialized stack word as `local_mtx.trans.z` whenever `brq_update_status_pivot()` submits a non-player status-guard pivot.

Basis: source
Builds: T-33901G-V1.004 (AAA, BRQ)
Proof: `src/AAA/scene.c`, `aaa_submit_camera_pivot()`, `src/BRQ/actor/combat/status_effects.c`, `brq_update_status_pivot()`.

### Stage bank synchronization indexes byte 5 of a 5-byte stack array

In `aaa_play_sfx()`, `case 0x00FFU` initializes `keep[0]` through `keep[4]` of `Uint8 keep[5]` to `0`, then iterates `for (j = 0U; j <= 5U; j++)` over the 6-element `g_aaa_requested_bank_ids[6]` array writing `keep[j] = 1U`, followed by `for (i = 0U; i <= 5U; i++)` testing `keep[i] == 0U`.

Index `5` reads and writes one byte past the end of `keep[5]`. If slot 5 holds a requested bank that is not already open, `keep[5]` is never initialized to `0`, so whether `aaa_sound_open_bank_cmd()` runs for slot 5 depends on whatever byte sits on the stack immediately past `keep[4]`.

Basis: source
Builds: T-33901G-V1.004 (AAA)
Proof: `src/AAA/audio.c`, `aaa_play_sfx()`, `g_aaa_requested_bank_ids`.

### Directory-less GFS opens read Saturn boot ROM byte 11 to select sector size

In `GFS_InitReaderSource()`, when `info == NULL`, the routine loads file metadata into `reader->info` via `GFS_ReadFileInfo()`, then computes `r->sector_size = GFS_SectorSize(*(const Uint8 *)((Uint32)info + 11))` instead of passing `r->info.flags`.

With `info == NULL`, address `0x0000000B` maps into the Saturn boot ROM rather than the file's directory flags. `GFS_SectorSize()` inspects bits 6 (`0x40` = 2,352 bytes), 4 (`0x10` = 2,324 bytes), and 3 (`0x08` = 0 bytes) of that ROM byte on every directory-less open.

Basis: source
Builds: T-33901G-V1.004 (AAA)
Proof: `src/AAA/sbl/gfs/gfs_source.c`, `GFS_InitReaderSource()`, `GFS_SectorSize()`.

### Full VDP2 DMA queues spin forever in SCL_QueueCopy() because the queue counter is non-volatile

`SCL_QueueCopy()` waits for space in the 320-entry `g_dma_queue` ring with `while (DMA_COUNT == 320) {}`, where `scl_dma_count` is a non-volatile `Uint16`. Under Cygnus SH-2 `-m2 -O2`, the compiler hoists the read of `scl_dma_count` out of the empty loop body, so entering `SCL_QueueCopy()` when 320 transfers are queued deadlocks the SH-2 even after the DMA completion interrupt decrements `scl_dma_count`.

Basis: source
Builds: T-33901G-V1.004 (AAA)
Proof: `src/AAA/sbl/scl/scl_transfer.c`, `SCL_QueueCopy()`, `scl_dma_count`.

### CPK surface color-mode lookup falls through without returning a value on unknown selectors

`cpk_get_surface_color_mode()` extracts 3-bit Color RAM offset fields from the shadow VDP2 `CRAOFA` (`g_cpk_sprite_control[2]`) and `CRAOFB` (`g_cpk_sprite_control[3]`) words for recognized `CPK_DISPLAY_SURFACE_*` selectors, and `g_cpk_extra_surface_color_mode` for `CPK_DISPLAY_SURFACE_EXTRA`. Its `default:` branch breaks out of the `switch` and reaches the closing brace of the non-void `Uint32` function without writing a return value into `r0`.

```bitfield
v1
word bits=16 endian=big title="Shadow CRAOFA word (g_cpk_sprite_control[2])"
field name="NBG0" bits=0..2 role=count
field name="res" bits=3..3 role=reserved
field name="NBG1 / RBG0 alt" bits=4..6 role=count
field name="res" bits=7..7 role=reserved
field name="RBG0" bits=8..10 role=count
field name="res" bits=11..11 role=reserved
field name="RBG1" bits=12..14 role=count
field name="res" bits=15..15 role=reserved
```

Basis: source
Builds: T-33901G-V1.004 (CPK)
Proof: `src/CPK/movie/movie_display.rotation.c`, `cpk_get_surface_color_mode()`, `g_cpk_sprite_control`, `g_cpk_extra_surface_color_mode`.

### Redundant floor-trap 4 predicate and unguarded SND_StopChannels() mailbox write

In `brq_update_floor_item_model()`, the active floor-trap contact check tests both `index == 4` and `(Uint16)(index - 4) <= 1`, checking trap 4 twice before testing traps 5, 6, 7, 14, and 19.

In `src/AAA/sbl/snd/snd.c`, `SND_StopChannels()` omits the `SND_BEGIN()` guard (`SND_LOCK` check and `SND_FindCommand()` slot search) used by every other `SND_*` command wrapper. It writes arguments directly into the current `SND_CMD_PTR_MMIO` slot, publishes command `0x1000`, and clears `SND_LOCK = 0`. Neither `SND_StopChannels()` nor `SND_SetPortLevel()` has a static caller across the four matched executables.

Basis: source
Builds: T-33901G-V1.004 (AAA, BRQ)
Proof: `src/BRQ/render/floor_item.c`, `brq_update_floor_item_model()`, `src/AAA/sbl/snd/snd.c`, `SND_StopChannels()`, `SND_FindCommand()`.

## Unreached code and toolchain forensics

### Unreferenced audio debug bank-stepper and pan-sweep routines ship in AAA.BIN

Every overlay transition calls `aaa_overlay_reset_audio()`, which invokes `aaa_audio_reset_debug_state()` to clear `g_aaa_debug_bank_delays[5]`, `g_aaa_debug_bank_state[6]`, `g_aaa_debug_audio_state`, `g_aaa_debug_pan`, and `g_aaa_debug_sequence_state`. Two sibling debug routines live immediately below it in `src/AAA/audio.c`:

- `aaa_audio_step_bank()` closes the GFS bank handle in `slot`, increments or decrements `g_aaa_debug_bank_delays[slot]` across `0..31`, and opens `g_aaa_debug_bank_commands[index]`.
- `aaa_audio_debug_command()` steps `g_aaa_debug_pan` within `[-15, +15]` (or resets it to `0`), writes that pan to all four ADX PCM handles (`g_aaa_pcm_handles[0..3]`), converts it to `((g_aaa_debug_pan + 16) * 4) & 0xFC`, and updates sequence channels `0..4` with a 10,000-iteration spin delay between each call.

Neither `aaa_audio_step_bank()` nor `aaa_audio_debug_command()` has a static caller or table reference in `AAA.BIN`, `BRIGHT.BIN`, `BRQ.BIN`, or `CPK.BIN`.

Basis: source
Builds: T-33901G-V1.004 (AAA)
Proof: `src/AAA/audio.c`, `aaa_overlay_reset_audio()`, `aaa_audio_reset_debug_state()`, `aaa_audio_step_bank()`, `aaa_audio_debug_command()`, `g_aaa_debug_bank_commands`.

### CPK.BIN combines three SH compilers inside one 25,152-byte Cinepak library block

`BRIGHT.BIN`, `AAA.BIN`, and `BRQ.BIN` link exclusively from Cygnus SH-2 GCC `2.7-96Q3` objects (with SH-1 `-O2` without `-m2` for Cygnus runtime members and `-O0` for SBL CDC, sound, DSP, and peripheral sample units) plus SH-2 assembly. Inside `CPK.BIN`'s `CPK Version 1.20 1995-10-05` block (`0x060631B8–0x060693F8`, 25,152 bytes), three compilers appear side by side:

- Cygnus `2.7-96Q3` across the manager, CRI ADX/PCM bridge, stream API, and 24-bit codebook/draw units in `src/CPK/cpk/`.
- An older 1995 Cygnus SH-2 compiler across the dual-SH2 job/stream helpers containing 29 `or r0, r0` (`0x200B`) branch delay slots in `0x06066968–0x0606846C` that `2.7-96Q3` never emits.
- Hitachi SHC across 1,316 bytes (three 15-bit decoder routines at `0x06068ED4`, `0x06069178`, and `0x060692A4` with descending `r14..r8` register-save prologues and `xtrct` pixel loops).

Basis: source, toolchain
Builds: T-33901G-V1.004 (CPK)
Proof: `docs/history.md`, `docs/assembly.md`, `src/CPK/cpk/cpk_dsp.S`, `src/CPK/cpk/cpk_decode16.S`.

### An unreferenced 162-byte SH-2 overlay test stub (`ENE00.BIN`) and sprite archive (`MENU.SLB`) ship on the retail disc

Cross-checking all 218 files in the retail disc's ISO-9660 root directory against every numeric GFS file ID and filename table across `AAA.BIN`, `BRIGHT.BIN`, `CPK.BIN`, and `BRQ.BIN` leaves two files outside the ISO-9660 PVD text descriptors (`STNG_CPY.TXT`, `STNG_ABS.TXT`, `STNG_BIB.TXT`) with zero static callers or loader table entries (retail-media inspection paired with code reading):

- `ENE00.BIN` (FID 87, LBA 174586, 162 bytes, the last file on Track 1): a 6-byte header (`04 00 00 9C FF B2`, where `0x009C = 156` equals the remaining payload size) followed by the ASCII string `"Over Lay TEST PROGRAM\n\n"` and four compiled SH-2 stub routines linked for load address `0x060E0000` (`0x060E0018`, `0x060E0054`, `0x060E006C`, `0x060E0084`). Its first literal pool loads resident target addresses `0x06026900`, `0x06026ABC`, `0x06026B28`, and `0x06026B4C`, which fall inside `AAA.BIN`'s zero-initialized `.bss` (`0x06025A50–0x06056D9C`) on the shipped disc rather than its `.text` (`0x06004000–0x06023900`).
- `MENU.SLB` (FID 122, LBA 174570, 2,575 bytes): a valid `cpk_spr_load_archive()` VDP1 sprite archive (`mode = 0` LZ-compressed, `pal_cnt = 16` grayscale RGB555 colors, `bpp = 0` 4bpp, 5,866 bytes uncompressed) adjacent to `BP.MSB` and `ENDLOGO.SLB` on the disc, with no FID 122 reference in `src/CPK/movie/` or any other overlay.

```bytefield
v1
bytes 32 endian=big title="ENE00.BIN prefix (FID 87, 162 B total; linked at 0x060E0000)"
field name="tag" offset=0 size=2 value="0x0400"
field name="payload_len" offset=2 size=2 value="0x009C (156 B)"
field name="hdr_tail" offset=4 size=2 value="0xFFB2"
field name="banner" offset=6 size=23 value="Over Lay TEST PROGRAM\n\n"
field name="pad / stub0" offset=29 size=3 type="align + SH-2"
```

Basis: source, retail-media
Builds: T-33901G-V1.004 (AAA, BRQ, CPK)
Proof: `src/CPK/movie/movie_spr.c`, `cpk_spr_load_archive()`, `src/BRQ/world/floor_loads.inc`, `src/CPK/movie/menu_data.inc`, `docs/formats.md`; retail disc Track 1 (`T-33901G`, V1.004) files `ENE00.BIN` (FID 87) and `MENU.SLB` (FID 122).

### The retail ISO-9660 volume descriptor keeps Sega's template name `SAMPLE_GAME_TITLE` and `STNG_CPY.TXT` misspells "Copyright"

Direct inspection of Track 1 (`T-33901G`, V1.004, mastered `1998-04-10 00:19:27`) shows three mastering artifacts left in the retail disc headers:

- The ISO-9660 Primary Volume Descriptor at LBA 16 retains Sega's default mastering-tool Volume Identifier `SAMPLE_GAME_TITLE`.
- The PVD copyright file `STNG_CPY.TXT` (FID 188, LBA 25, 36 bytes) reads `Copiright (C) STING co.,ltd. 1998`.
- `IP.BIN` offset `0x00F4` records First Read Size `0x00069D92` (433,554 bytes), whereas `AAA.BIN` (FID 2, LBA 28) is 137,800 bytes on disc (339,356 bytes including `.bss` through `0x06056D9C`).

Basis: source, retail-media
Builds: T-33901G-V1.004 (AAA)
Proof: `docs/formats.md`, `docs/history.md`, `src/AAA/start.S`, `src/AAA/boot.c`; retail disc Track 1 (`T-33901G`, V1.004) `IP.BIN` (LBA 0–15), PVD (LBA 16), `STNG_CPY.TXT` (LBA 25), and `AAA.BIN` (LBA 28).
