# Preservation findings

These findings cover the four Sega Saturn SH-2 executables of Baroque (Japan, `T-33901G`, V1.004): `AAA.BIN`, `BRIGHT.BIN`, `BRQ.BIN`, and `CPK.BIN`. Every behavioural claim below is **code-read** from matched source; no console or emulator execution trace is claimed here. "No static caller" means zero direct call sites, address-of uses, or dispatch-table entries across all four matched executables, while leaving open whether external disc stage overlays (`0x060B8000`) invoke a routine indirectly at runtime.

## Clang Static Analyzer triage (cygnus-sh2)

The first native `saturn`/`cygnus-sh2` analyzer pass produced the following 24 new findings. These are source-level classifications; the retail bytes remain authoritative.

### `undefined_behaviour`

| Site | Class | Verified disposition |
| --- | --- | --- |
| `src/AAA/sbl/gfs/gfs_source.c:36` | B | Directory-less opens reach this line with `info == NULL`; the retail path dereferences the caller's null metadata pointer instead of reusing `reader->info.flags`. This is the known retail GFS precondition/bug and is intentionally not guarded. |
| `src/BRQ/ui/inventory_page.c:531` | B | Attribute-page rendering assumes a concrete inventory slot for the item-name/last-attribute path. The null slot is reserved for the player overview path; adding a guard changes the retail control flow. |
| `src/BRQ/ui/inventory_page.c:550` | B | The accessory-level cases are reached only for a concrete item slot. Player attribute keys are handled by the later player-stat cases; the retail switch has no null guard here. |
| `src/BRQ/ui/inventory_page.c:592` | B | Embedded-attribute rendering mutates the selected item slot temporarily; the caller must supply an item slot, not the null player pseudo-slot. |
| `src/BRQ/ui/pair_result.c:23` | B | `brq_check_item_pair()` intentionally accepts a null target for the player pseudo-slot, but the successful `0xd12` result path then assumes the overlay target cursor names a real inventory slot. |
| `src/CPK/movie/movie_display.rotation.c:958,972` | B | `offset` is selected by the valid surface/rotation-plane configuration macros. Unsupported surfaces or an unconfigured rotation plane leave it null; those are outside the SCL caller contract. |
| `src/CPK/movie/movie_display.rotation.c:975` | B | Bitmap mode (`datatype == 1`) leaves `page_size` at zero before the plane-map loop. This is the shipped CPK path's divide-by-zero defect, not a safe opportunity for a byte-preserving guard. |

### `uninitialised`

| Site | Class | Verified disposition |
| --- | --- | --- |
| `src/AAA/sbl/cdc/cdc_sector.c:59` | C | `CDC_Request()` fills the response packet before `response->data[0]` is consumed; the analyzer does not model this out-parameter contract. |
| `src/AAA/sbl/cdc/cdc_sector.c:120` | C | `CDC_SelectorResult()` fills the response packet on the successful selector path before the three result fields are read. |
| `src/AAA/sbl/gfs/gfs_iso.c:113,121,160` | B | `GFS_ReadIso()` writes these scalar outputs on success, but the wrappers return their automatic value even after an error. Callers must inspect `*error` before consuming the value; initializing it would alter the retail error path. |
| `src/AAA/sbl/gfs/gfs_volume.c:87` | B | `GFS_ReadRoot()` is entered after GFS initialization/mount has established `g_gfs_work->flags & 1`; the no-mount path leaves `info.size` unset before the directory call. This is a caller precondition in the retail SBL flow. |
| `src/AAA/sbl/snd/snd.c:108` | B | `SND_FindArea()` writes both out parameters only when the loaded driver's area map contains the requested type/bank. `SND_LoadArea()` requires that map-entry precondition. |
| `src/BRQ/actor/effect/hit_scatter.c:19,30` | C | The first and second `object == g_brq_objects` tests are the same stable owner test; neither `aaa_play_sfx()` nor `brq_attach_record()` reassigns `g_brq_objects`. The analyzer loses that invariant across helper calls. |
| `src/BRQ/render/erode_sprite.c:127,130` | B | The VDP1 character table supplies non-zero, word-aligned sprite widths and a valid next-row word. Width-zero/short-table inputs are outside the sprite asset contract. |
| `src/BRQ/ui/hud.c:186,193` | C | All in-tree `brq_paint_gauge()` calls pass fill, damage, or empty selector bits; `brq_gauge_pattern()` writes all eight pattern words for each of those three values. |
| `src/CPK/cpk_byte_time.c:18,53,58` | B | Existing audited retail preconditions: the byte-time conversion receives a valid timing record and non-zero divisor from the CPK stream format. |

The aliasing cleanup in this pass uses the existing Cygnus-compatible `__may_alias__` vocabulary only: the SCL resident view now has an alias-safe VDP2 register typedef, and packed BRQ/CPK/AAA word views use the established `Saturn*Alias` types. No build-identity conditionals or layout changes are involved.

## Interface and dependency audit

### CPK `cpk_get_surface_color_mode()` retains the retail fall-through return defect

The native `cygnus-sh2` pass reports one `return_contract` finding at `src/CPK/movie/movie_display.rotation.c:1498`: the non-void `cpk_get_surface_color_mode()` switch has no value return on its default path. An explicit `return 0;` is not byte-preserving under Cygnus SH-2: the relink grew the routine by 4 bytes and caused a 16-byte CPK image extent change, so the edit was reverted. The retail control-flow contract is therefore retained and documented rather than repaired speculatively. The measured defect count remains `1`.

### Header layering and typed collision geometry

The movie display declarations were split into the shared layout/state header `src/CPK/movie/movie_display_shared.h` and the public API header `src/CPK/movie/movie_display.h`; the command and rotation translation units now consume only the shared layer. This preserves the original declarations needed for Cygnus call generation while removing the former all-functions header dependency from those units.

BRQ collision tables are evidenced mesh tables, not opaque word tables: `BrqFixtureSet.tile_properties` and `special_properties` now use `BrqMesh **`, and `brq_resolve_mesh_contact()` accepts `BrqMesh *`. The old first-word tests are expressed as the real `BrqMesh.radius` field and relink byte-identically. This removes four unnecessary `void *` sites (`284 -> 280`) without changing the `unreferenced_struct_holes` count (`60`).

The soundness dependency SCCs are code-level call cycles rather than textual header cycles. The measured unit-cycle totals remain AAA `54`, CPK `46`, and BRQ `145` units (the split movie header does not change those SCCs): examples include the CPK display/rotation copy-helper loop, AAA CDC/DMA/GFS resident helper loops, and BRQ gameplay/effect/world callback loops. Breaking those edges would require moving or duplicating matched routines, changing the retail section order or call sites, so no speculative cycle-breaking rewrite was landed.

## Retail bugs and silent traps

### Level-down items leave +1 permanent endurance on levels congruent to 2 mod 4

`brq_level_up()` increments `BRQ_PLAYER->extra_strength`, `BRQ_PLAYER->extra_endurance`, and `BRQ_PLAYER->recovery_rate` (clamped at 64) on every even level (`!(BRQ_PLAYER->level & 1)`). `brq_use_level_down_item()` decrements `extra_strength` on every even level (`!(BRQ_PLAYER->level & 1)`), decrements `extra_endurance` only on multiples of 4 (`!(BRQ_PLAYER->level & 3)`), and leaves `recovery_rate` untouched.

Cycling between level 1 and level 2 adds `+1` to `extra_strength`, `+1` to `extra_endurance`, and `+1` to `recovery_rate` on level-up, then subtracts only `extra_strength` on level-down. Repeating the cycle raises `extra_endurance` up to the 99 cap enforced in `brq_refresh_equipment()` and `recovery_rate` up to 64 without advancing net player level.

Proof: `src/BRQ/player/level_gain.c`, `brq_level_up()`, `src/BRQ/player/level_items.c`, `brq_use_level_down_item()`, `src/BRQ/brq_refresh.c`, `brq_refresh_equipment()`.

### Confused Saturn 3D Control Pad players cannot strafe left on random roll 4

When confusion status (`flags & 0x02000000`) is active in `brq_update_player_motion()`, both pad branches roll `g_brq_random_move_direction` in `0..5` every 8 ticks to override movement across six directions (turn left, turn right, forward, back, strafe left, strafe right). The analog-pad branch (`pad_id == 22`) clears `AXIS[2] = 0` and `AXIS[3] = 0` before the `switch`, then sets `case 4: AXIS[2] = 0;` instead of `255` (while `default:` sets `AXIS[3] = 255`).

Because `AXIS[2]` is already 0, roll 4 produces no left-strafe movement for that 8-frame window on a Saturn 3D Control Pad, whereas the digital-pad branch (`pad_id == 2`) maps `case 4:` to `PAD.held = 8` and strafes left normally.

Proof: `src/BRQ/player/update.c`, `brq_update_player_motion()`, `g_brq_random_move_direction`.

### Flare traps measure particle cull distance against slot 15 instead of the player on every sixth active frame

In phase 9 of `brq_update_flare_trap()`, local pointer `object` starts at `g_brq_objects` (slot 0, the player). On frames where `slot->work.flare.hit_timer > 4` (every sixth tick of phase 9), the damage loop steps `object` across slots `0..14` and terminates with `object == &g_brq_objects[15]` (the first floor-item/trap slot).

The flame-particle spawn check immediately after the loop evaluates `brq_ground_distance((BrqObject *)slot, object) < 640 * FIXED_ONE` using the mutated `object` rather than `g_brq_objects` (the audio check 27 statements later explicitly passes `g_brq_objects`). On five of every six phase-9 frames the particle cull tests distance to the player; on every hit-check frame it tests distance to `g_brq_objects[15]`.

Proof: `src/BRQ/world/fixture_sparks.c`, `brq_update_flare_trap()`, `g_brq_objects`.

### Camera pivot nodes overwrite local translation X with -Z and leave local Z uninitialized

In `aaa_submit_camera_pivot()`, the `pos != NULL` branch sets `local_mtx.trans.x = -pos->x;`, `local_mtx.trans.y = -pos->y;`, and then `local_mtx.trans.x = -pos->z;` before composing `MTH_ComposeAffine(&local_mtx, &node->mtx, &node->mtx)`. The third store overwrites `local_mtx.trans.x` instead of writing `local_mtx.trans.z`, discarding `-pos->x` and feeding an uninitialized stack word as `local_mtx.trans.z` whenever `brq_update_status_pivot()` submits a non-player status-guard pivot.

Proof: `src/AAA/scene.c`, `aaa_submit_camera_pivot()`, `src/BRQ/actor/combat/status_effects.c`, `brq_update_status_pivot()`.

### Stage bank synchronization indexes byte 5 of a 5-byte stack array

In `aaa_play_sfx()`, `case 0x00FFU` initializes `keep[0]` through `keep[4]` of `Uint8 keep[5]` to `0`, then iterates `for (j = 0U; j <= 5U; j++)` over the 6-element `g_aaa_requested_bank_ids[6]` array writing `keep[j] = 1U`, followed by `for (i = 0U; i <= 5U; i++)` testing `keep[i] == 0U`.

Index `5` reads and writes one byte past the end of `keep[5]`. If slot 5 holds a requested bank that is not already open, `keep[5]` is never initialized to `0`, so whether `aaa_sound_open_bank_cmd()` runs for slot 5 depends on whatever byte sits on the stack immediately past `keep[4]`.

Proof: `src/AAA/audio.c`, `aaa_play_sfx()`, `g_aaa_requested_bank_ids`.

### Directory-less GFS opens read Saturn boot ROM byte 11 to select sector size

In `GFS_InitReaderSource()`, when `info == NULL`, the routine loads file metadata into `reader->info` via `GFS_ReadFileInfo()`, then computes `r->sector_size = GFS_SectorSize(*(const Uint8 *)((Uint32)info + 11))` instead of passing `r->info.flags`.

With `info == NULL`, address `0x0000000B` maps into the Saturn boot ROM rather than the file's directory flags. `GFS_SectorSize()` inspects bits 6 (`0x40` = 2,352 bytes), 4 (`0x10` = 2,324 bytes), and 3 (`0x08` = 0 bytes) of that ROM byte on every directory-less open.

Proof: `src/AAA/sbl/gfs/gfs_source.c`, `GFS_InitReaderSource()`, `GFS_SectorSize()`.

### Full VDP2 DMA queues spin forever in SCL_QueueCopy() because the queue counter is non-volatile

`SCL_QueueCopy()` waits for space in the 320-entry `g_dma_queue` ring with `while (DMA_COUNT == 320) {}`, where `scl_dma_count` is a non-volatile `Uint16`. Under Cygnus SH-2 `-m2 -O2`, the compiler hoists the read of `scl_dma_count` out of the empty loop body, so entering `SCL_QueueCopy()` when 320 transfers are queued deadlocks the SH-2 even after the DMA completion interrupt decrements `scl_dma_count`.

Proof: `src/AAA/sbl/scl/scl_transfer.c`, `SCL_QueueCopy()`, `scl_dma_count`.

### Redundant floor-trap 4 predicate and unguarded SND_StopChannels() mailbox write

In `brq_update_floor_item_model()`, the active floor-trap contact check tests both `index == 4` and `(Uint16)(index - 4) <= 1`, checking trap 4 twice before testing traps 5, 6, 7, 14, and 19.

In `src/AAA/sbl/snd/snd.c`, `SND_StopChannels()` omits the `SND_BEGIN()` guard (`SND_LOCK` check and `SND_FindCommand()` slot search) used by every other `SND_*` command wrapper. It writes arguments directly into the current `SND_CMD_PTR_MMIO` slot, publishes command `0x1000`, and clears `SND_LOCK = 0`. Neither `SND_StopChannels()` nor `SND_SetPortLevel()` has a static caller across the four matched executables.

Proof: `src/BRQ/render/floor_item.c`, `brq_update_floor_item_model()`, `src/AAA/sbl/snd/snd.c`, `SND_StopChannels()`, `SND_FindCommand()`.

## Unreached code and toolchain forensics

### Unreferenced audio debug bank-stepper and pan-sweep routines ship in AAA.BIN

Every overlay transition calls `aaa_overlay_reset_audio()`, which invokes `aaa_audio_reset_debug_state()` to clear `g_aaa_debug_bank_delays[5]`, `g_aaa_debug_bank_state[6]`, `g_aaa_debug_audio_state`, `g_aaa_debug_pan`, and `g_aaa_debug_sequence_state`. Two sibling debug routines live immediately below it in `src/AAA/audio.c`:

- `aaa_audio_step_bank()` closes the GFS bank handle in `slot`, increments or decrements `g_aaa_debug_bank_delays[slot]` across `0..31`, and opens `g_aaa_debug_bank_commands[index]`.
- `aaa_audio_debug_command()` steps `g_aaa_debug_pan` within `[-15, +15]` (or resets it to `0`), writes that pan to all four ADX PCM handles (`g_aaa_pcm_handles[0..3]`), converts it to `((g_aaa_debug_pan + 16) * 4) & 0xFC`, and updates sequence channels `0..4` with a 10,000-iteration spin delay between each call.

Neither `aaa_audio_step_bank()` nor `aaa_audio_debug_command()` has a static caller or table reference in `AAA.BIN`, `BRIGHT.BIN`, `BRQ.BIN`, or `CPK.BIN`.

Proof: `src/AAA/audio.c`, `aaa_overlay_reset_audio()`, `aaa_audio_reset_debug_state()`, `aaa_audio_step_bank()`, `aaa_audio_debug_command()`, `g_aaa_debug_bank_commands`.

### CPK.BIN combines three SH compilers inside one 25,152-byte Cinepak library block

`BRIGHT.BIN`, `AAA.BIN`, and `BRQ.BIN` link exclusively from Cygnus SH-2 GCC `2.7-96Q3` objects (with SH-1 `-O2` without `-m2` for Cygnus runtime members and `-O0` for SBL CDC, sound, DSP, and peripheral sample units) plus SH-2 assembly. Inside `CPK.BIN`'s `CPK Version 1.20 1995-10-05` block (`0x060631B8–0x060693F8`, 25,152 bytes), three compilers appear side by side:

- Cygnus `2.7-96Q3` across the manager, CRI ADX/PCM bridge, stream API, and 24-bit codebook/draw units in `src/CPK/cpk/`.
- An older 1995 Cygnus SH-2 compiler across the dual-SH2 job/stream helpers containing 29 `or r0, r0` (`0x200B`) branch delay slots in `0x06066968–0x0606846C` that `2.7-96Q3` never emits.
- Hitachi SHC across 1,316 bytes (three 15-bit decoder routines at `0x06068ED4`, `0x06069178`, and `0x060692A4` with descending `r14..r8` register-save prologues and `xtrct` pixel loops).

Proof: `docs/history.md`, `docs/assembly.md`, `src/CPK/cpk/cpk_dsp.S`, `src/CPK/cpk/cpk_decode16.S`.

### An unreferenced 162-byte SH-2 overlay test stub (`ENE00.BIN`) and sprite archive (`MENU.SLB`) ship on the retail disc

Cross-checking all 218 files in the retail disc's ISO-9660 root directory against every numeric GFS file ID and filename table across `AAA.BIN`, `BRIGHT.BIN`, `CPK.BIN`, and `BRQ.BIN` leaves two files outside the ISO-9660 PVD text descriptors (`STNG_CPY.TXT`, `STNG_ABS.TXT`, `STNG_BIB.TXT`) with zero static callers or loader table entries (retail-media inspection paired with code reading):

- `ENE00.BIN` (FID 87, LBA 174586, 162 bytes, the last file on Track 1): a 6-byte header (`04 00 00 9C FF B2`, where `0x009C = 156` equals the remaining payload size) followed by the ASCII string `"Over Lay TEST PROGRAM\n\n"` and four compiled SH-2 stub routines linked for load address `0x060E0000` (`0x060E0018`, `0x060E0054`, `0x060E006C`, `0x060E0084`). Its first literal pool loads resident target addresses `0x06026900`, `0x06026ABC`, `0x06026B28`, and `0x06026B4C`, which fall inside `AAA.BIN`'s zero-initialized `.bss` (`0x06025A50–0x06056D9C`) on the shipped disc rather than its `.text` (`0x06004000–0x06023900`).
- `MENU.SLB` (FID 122, LBA 174570, 2,575 bytes): a valid `cpk_spr_load_archive()` VDP1 sprite archive (`mode = 0` LZ-compressed, `pal_cnt = 16` grayscale RGB555 colors, `bpp = 0` 4bpp, 5,866 bytes uncompressed) adjacent to `BP.MSB` and `ENDLOGO.SLB` on the disc, with no FID 122 reference in `src/CPK/movie/` or any other overlay.

Proof: `src/CPK/movie/movie_spr.c`, `cpk_spr_load_archive()`, `src/BRQ/world/floor_loads.inc`, `src/CPK/movie/menu_data.inc`, `docs/formats.md`; retail disc Track 1 (`T-33901G`, V1.004) files `ENE00.BIN` (FID 87) and `MENU.SLB` (FID 122).

### The retail ISO-9660 volume descriptor keeps Sega's template name `SAMPLE_GAME_TITLE` and `STNG_CPY.TXT` misspells "Copyright"

Direct inspection of Track 1 (`T-33901G`, V1.004, mastered `1998-04-10 00:19:27`) shows three mastering artifacts left in the retail disc headers:

- The ISO-9660 Primary Volume Descriptor at LBA 16 retains Sega's default mastering-tool Volume Identifier `SAMPLE_GAME_TITLE`.
- The PVD copyright file `STNG_CPY.TXT` (FID 188, LBA 25, 36 bytes) reads `Copiright (C) STING co.,ltd. 1998`.
- `IP.BIN` offset `0x00F4` records First Read Size `0x00069D92` (433,554 bytes), whereas `AAA.BIN` (FID 2, LBA 28) is 137,800 bytes on disc (339,356 bytes including `.bss` through `0x06056D9C`).

Proof: `docs/formats.md`, `docs/history.md`, `src/AAA/start.S`, `src/AAA/boot.c`; retail disc Track 1 (`T-33901G`, V1.004) `IP.BIN` (LBA 0–15), PVD (LBA 16), `STNG_CPY.TXT` (LBA 25), and `AAA.BIN` (LBA 28).
