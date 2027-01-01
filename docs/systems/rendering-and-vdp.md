# Dual-SH2 3D rendering, VDP1 staging, and VDP2 scroll control

Baroque renders 3D dungeon rooms, actors, effects, and calibration geometry across both SH-2 processors into VDP1 distorted sprites while VDP2 composites text boxes, HUD overlays, fade color offsets, and fog/status palettes. The resident 3D subsystem lives in `AAA.BIN`, with dungeon culling and tile lighting in `BRQ.BIN` and monitor calibration driving the same resident entry points in `BRIGHT.BIN`.

## Hardware budgets and VRAM layout

VDP1 exposes 512 KiB of VRAM at `0x25C00000`. `SPR_2Initial()` (`src/AAA/sbl/spr/spr_init.c`) partitions VDP1 VRAM statically at startup into a 32-byte root jump command followed by two alternating frame sets (A and B) and a shared texture heap:

| VDP1 VRAM offset | Size | Contents |
| --- | ---: | --- |
| `0x00000–0x0001F` | 32 B | Root jump/end command (`VDP1_CTRL_END` at init, rewritten to `0x5000` jump by `SPR_2CloseCommand()`) |
| `0x00020–0x0401F` | 16,384 B | Buffer A command table (512 × 32-byte `Vdp1Cmd` slots) |
| `0x04020–0x0581F` | 6,144 B | Buffer A Gouraud shading table (768 × 8-byte `GouraudQuad` entries) |
| `0x05820–0x0781F` | 8,192 B | Buffer A color lookup tables (256 × 16-color 15-bit palettes) |
| `0x07820–0x0B81F` | 16,384 B | Buffer B command table (512 × 32-byte `Vdp1Cmd` slots) |
| `0x0B820–0x0D01F` | 6,144 B | Buffer B Gouraud shading table (768 × 8-byte `GouraudQuad` entries) |
| `0x0D020–0x0F01F` | 8,192 B | Buffer B color lookup tables (256 × 16-color 15-bit palettes) |
| `0x0F020–0x7FFFF` | 462,816 B | Character and texture pixel heap |

VDP2 exposes 512 KiB of VRAM at `0x25E00000` across four 128 KiB banks (`A0`, `A1`, `B0`, `B1`), 4 KiB of Color RAM at `0x25F00000`, and 288 bytes of I/O registers at `0x25F80000`. Because the Master and Slave SH-2 caches do not snoop each other, every cross-CPU parameter setter in `src/AAA/render_params.c` schedules a Slave-side `CSH_Purge()` task via `_TASK_Schedule` (`src/AAA/sbl/sys/task_sync.S`, mode `2`), and the shared job counter `g_aaa_render_sync` is always accessed through its uncached mirror (`| 0x20000000`).

## Ownership and dual-SH2 frame pipeline

Resident setup, culling, and synchronization live in `src/AAA/render_params.c`, `src/AAA/scene.c`, `src/AAA/render_pipeline.S`, `src/AAA/sbl/spr/spr_init.c`, `src/AAA/sbl/spr/spr_close.c`, `src/AAA/sbl/scl/scl_transfer.c`, and `src/AAA/sbl/scl/scl_schedule.c` (types in `include/baroque/render.h`, `include/saturn/vdp1.h`, and `include/saturn/vdp2.h`). Game-level tile culling, lighting interpolation, and actor submission live in `src/BRQ/render/visible_tiles.c`, `src/BRQ/render/tiles.c`, `src/BRQ/render/lighting.c`, `src/BRQ/render/actor_frame.c`, and `src/BRQ/texture_pack.c`.

```mermaid
flowchart LR
    Begin["aaa_begin_3d_frame(): clear 256-slot cmd buf (0x06030000) and Z buckets, schedule aaa_purge_frame_state()"]
    Submit["aaa_submit_mesh_node() / aaa_submit_model() / aaa_submit_scene(): lock 0, append RenderTransform (80 B), aaa_signal_slave_job()"]
    Workers["Dual workers (render_pipeline.S): Master aaa_render_worker_a() + Slave aaa_render_worker_b()"]
    Shade["Opposite-end Gouraud buffer: Master forward (+8 B), Slave backward (-8 B), max 768 quads"]
    End["aaa_end_3d_frame(): aaa_wait_slave_idle() (uncached g_aaa_render_sync == 0), aaa_submit_command_list()"]
    Close["SPR_2CloseCommand(): queue shade + 8,192 B palette DMA, walk 256 priority queues (<= 507 cmds) into 0x060FC000"]
    Vdp1["VDP1 VRAM (0x25C00000): DMA transfer + jump root 0x5000"]
    Vdp2["VBlank SCL_FlushUpdates(): push Vdp2Regs (288 B), CRAM (2 or 4 KiB), <= 8 SCL_CopyReg() blocks"]

    Begin --> Submit --> Workers
    Workers --> Shade --> End --> Close --> Vdp1
    Close -->|"SCL_QueueCopy()"| Vdp2
```

`aaa_init_3d_system()` (`src/AAA/render_params.c`) initializes synchronization primitives (locks `0`, `1`, `4`; semaphore `2` at count `255`; semaphore `3` at count `0`; condition `5`) and starts two persistent assembly render workers in `src/AAA/render_pipeline.S`: `_aaa_render_worker_b` on the Slave SH-2 (mode `2`) and `_aaa_render_worker_a` on the Master SH-2 (mode `1`).

Each frame follows four fixed stages:

1. `aaa_begin_3d_frame()` resets `g_aaa_command_cursor` and `g_aaa_command_end` to `AAA_CMD_BUF_BASE` (`0x06030000`), zeroes `g_aaa_draw_count`, clears all four 256-entry Z-sort bucket arrays (`g_aaa_master_buckets_a/b`, `g_aaa_slave_buckets_a/b`), builds the transposed view matrix in `g_aaa_camera_node` and normalized `g_aaa_eye_forward`, clears uncached `g_aaa_render_sync`, and dispatches `aaa_purge_frame_state()` to purge the Slave cache across those shared structures.
2. Scene submitters (`aaa_submit_mesh_node()`, `aaa_submit_model()`, `aaa_submit_scene()`, `aaa_submit_camera_pivot()`) cap submissions at `g_aaa_draw_count < 256`. Under lock `0` (acquired via `_TASK_LockWithRetry` in `src/AAA/sbl/sys/task_sync.S` with retry count `32`), each call allocates one 80-byte `RenderTransform` slot, composes its `Mat3x4Fx` transform, and calls `aaa_signal_slave_job()` (wait semaphore `2`, increment uncached `g_aaa_render_sync` under lock `4`, signal semaphore `3`). `aaa_submit_mesh_node()` culls meshes whose transformed bounding sphere fails `dist > g_aaa_relative_fog_depth`, `dist < -g_aaa_camera_z - mesh->radius`, or `dot <= 0x0000D918` (cosine of roughly 32 degrees); `aaa_submit_scene()` also caps multi-node scene count to `g_aaa_fog_shift` when the first node reaches `g_aaa_relative_fog_depth`.
3. `aaa_end_3d_frame()` blocks in `aaa_wait_slave_idle()` on condition `5` until uncached `g_aaa_render_sync == 0`, then invokes `_aaa_submit_command_list` (`src/AAA/render_pipeline.S`) to merge both processors' sorted Z-buckets into the VDP1 priority queues.
4. `SPR_2CloseCommand()` (`src/AAA/sbl/spr/spr_close.c`) commits the frame to VDP1. Because Master and Slave allocate Gouraud entries from opposite ends of the 768-quad staging buffer (`g_spr_shade_buffer`), it queues up to two separate `SCL_QueueCopy()` transfers (`g_spr_shade_count` forward from offset 0, `g_spr_slave_shade_count` backward from the top) plus all 8,192 bytes of `g_spr_palette_banks`. It then walks the 256 priority queues from `255` down to `0`, building indirect DMA entries at `0x060FC000` for at most 507 user commands (leaving 4 setup commands `SCLIP`, `UCLIP`, `LCOORD`, background `POLY`, plus 1 `END` command inside the 512-slot table). When `count > available`, only control commands (`entry->cmd.ctrl & 8`, clip and local-coordinate commands) are kept so clipping state never drops mid-frame.

## VDP2 scroll updates and VRAM cycle scheduling

`SCL_Open()` and `SCL_Close()` (`src/AAA/scl_util.c`) gate bit `0` of `g_aaa_scl_process`. During VBlank (`SCL_VblankStart`), `SCL_FlushUpdates()` (`src/AAA/sbl/scl/scl_transfer.c`) exits immediately if bit 15 (`0x8000`) is set; otherwise it flushes pending updates in strict order: VDP2 shadow registers (`SCL_WriteRegisters()` writes `tvmd`, `exten`, `vrsize`, then copies 120 halfwords from `ramctl` and 16 halfwords at offset `0x100`), Color RAM (`1024` longwords in 24-bit mode, `512` longwords in 15-bit mode from `0x060558F0`), and up to 8 queued `SCL_CopyReg()` blocks (coalescing duplicate `(dst, src)` pairs to the largest word count), then clears bits `0–2`.

`SCL_BuildCyclePatterns()` and `SCL_AssignCharacterCycles()` (`src/AAA/sbl/scl/scl_schedule.c`) compute the 8-nibble access schedules (`cyca0l..cycb1u`) for enabled normal scroll planes (`NBG0–NBG3`). Each 32-bit bank pattern packs eight 4-bit timing slots (`T0–T7`), assigning vertical cell scroll (`12–13`), pattern names (`0–3`), and character fetches (`4–7`) scaled by color depth (`0–4`) and reduction factor (`0–2`). When a bank is unsplit (`SCL_GetBankA() == 0` or `SCL_GetBankB() == 0`), addresses in its upper 128 KiB half map onto the lower half's cycle registers.

## Dungeon tile culling, Gouraud lighting, and calibration mode

Every gameplay frame, `brq_update_visible_tiles()` (`src/BRQ/render/visible_tiles.c`) resets the 64-entry per-frame shade cache (`brq_reset_shade_cache()`), maps the player position onto the 64×64 grid (`128` world units per tile), and iterates over an 11×11 window (`col = x - 5..x + 5`, `row = z - 5..z + 5`) clipped to `0..63`. Non-empty cells (`tile != 255`) are tested against a shifted eye point and culled if `distance > 0x0335C28F` (821.76 units), `distance < -0x00400000 - g_aaa_camera_z`, or `dot <= 0x0000D918`. Room tiles (`0..235`) query `brq_tile_shades()` and submit via `brq_draw_tile_model()` with texture base `231` and palette base `133` (plus wall model `19` when `(entry.word & 0xF00) == 0x100`); corridor/doorway tiles (`236..254`) submit directly via `aaa_submit_scene()`.

Dynamic room lighting (`src/BRQ/render/lighting.c`) transitions tiles carrying `SHADE_BLEND` (`0x00400000`) and `SHADE_DIRTY` (`0x00800000`) toward their alternate shade tables as `g_brq_lighting_phase` steps between `0` and `0x2000` (`brq_step_lighting()`). `brq_blend_tile_shades()` tracks per-index completion across two 32-bit masks (`g_brq_shade_cache[0..1]`) so each shared lighting group (`0..62`) blends at most once per frame.

Dynamic actor sprites share 14 VDP1 character blocks reserved in `brq_init_dynamic_vram()` (`src/BRQ/texture_pack.c`) via repeated 128×128 allocations on character slot `119`. `brq_draw_actor_frame()` (`src/BRQ/render/actor_frame.c`) stages sprite frames lazily into VRAM and supports three frame encodings: composite multi-part rigs (`stats->frame_image & 1`), raw mesh pointer pairs (`*(Sint32 *)stats->frame_image > 0x06000000`), and standard single-model sprites.

`bright_main()` (`src/BRIGHT/bright_main.c`) exercises the same resident 352×224 pipeline (`SPR_2SetTvMode(0, 0, 0, 351, 223)`, screen center `(176, 112)`, near/far `0..640.0`, fog depth `640.0` shift `3`) without `BRQ.BIN`. Automatic calibration runs an 8-step binary search over `[23.0, 223.0]` starting at `123.0`, narrowing `[s_calib_lo, s_calib_hi]` in `auto_calib_step()` with `(((hi - lo) >> 1) + lo + 0x0147) & 0xFFFF0000` and updating the 256-entry depth LUT via `aaa_set_brightness_curve()`.

## Worked brightness curve and Gouraud blend examples

Tracing `aaa_build_brightness_table()` (`src/AAA/render_params.c`) with the runtime arguments passed by `brq_main()` (`src/BRQ/main.c`) illustrates the exact Q16 fixed-point depth attenuation curve:

- Inputs: `near_z = 0`, `far_z = 0x02800000` (`640.0`), `camera_z = -0x00130D73` (`-19.0525`), `scale = 0x00012666` (`1.15`), `linear = 0`, `quadratic = 76` (`0x0000004C`), `center = 0x00800000` (`128.0`).
- `step = MTH_Div(g_aaa_relative_far_z - g_aaa_relative_near_z, 0x01000000) = 640.0 / 256.0 = 2.5` (`0x00028000`).
- At index `i = 0` (`z = 0`): `dz = -128.0` (`-0x00800000`), `q = MTH_Mul(0x4C, -0x00800000) = -0x00002600` (`-0.1484375`), `MTH_Mul(q, |q|) = -0x000005A4` (`-0.02203`), denominator `= 1.15 - 0.02203 = 1.12797`, so `g_aaa_depth_brightness[0] ≈ 0.8866` (`0x0000E2F8`).
- At index `i = 51` (`z = 127.5`): `dz = -0.5`, `q ≈ 0`, so `g_aaa_depth_brightness[51] = 1.0 / 1.15 ≈ 0.8696` (`0x0000DE9D`).
- Boundary case: if a large negative `dz` or negative `linear` term drives the denominator to zero or negative, `_MTH_Div` overflows or produces `val <= 0`; the guard `if (val <= 0 || val > 0x02000000L) val = 0x02000000L;` clamps the entry to `512.0`.

Tracing `brq_blend_quad()` (`src/BRQ/render/lighting.c`) on one packed 15-bit Saturn color (`0x8000 | (b << 10) | (g << 5) | r`) at midpoint phase `level = 0x1000` (`factor = 0x1000 >> 8 = 16`):

- Start corner `*base = 0x8424` (`r = 4`, `g = 1 << 5 = 0x20`, `b = 1 << 10 = 0x400`); target corner `*target = 0xC634` (`r = 20`, `g = 17 << 5 = 0x220`, `b = 17 << 10 = 0x4400`).
- Red channel: `next = 20 - 4 = 16`; `((16 + 1) * 16) >> 5 = 272 >> 5 = 8`; `r = 4 + 8 = 12`.
- Green channel (in-place at bits 5–9): `next = 0x220 - 0x20 = 0x200`; `((0x200 + 32) * 16) >> 5 = 0x110`; masked by `0x3E0` -> `0x100`; `g = 0x20 + 0x100 = 0x120` (channel value 9).
- Blue channel (in-place at bits 10–14): `next = 0x4400 - 0x400 = 0x4000`; `((0x4000 + 1024) * 16) >> 5 = 0x2200`; masked by `0x7C00` -> `0x2000`; `b = 0x400 + 0x2000 = 0x2400` (channel value 9).
- Output word: `0x8000 | 0x2400 | 0x120 | 12 = 0xA52C`, returning `1` (blend still in progress). Once `level >= 0x2000`, `brq_blend_quad()` copies all four corners directly from `target` and returns `0`, clearing `SHADE_DIRTY`.

All behavior above is established by code reading; no emulator or console frame dump has been measured here.
