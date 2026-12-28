# Spatial audio, SCSP 68000 sound driver, and CRI ADX streaming

Resident audio in `AAA.BIN` spans three hardware processors: the Master SH-2 runs spatial panning/attenuation and CD stream scheduling, the SCU-DSP unpacks 4-bit CRI ADX blocks into 16-bit PCM (with a hand-written SH-2 assembly fallback), and the Motorola 68000 drives the SCSP's 32 sound slots and 128-step DSP mixer/de-emphasis filter over 512 KiB of Sound RAM.

## Hardware memory map and bus constraints

SCSP Sound RAM maps into SH-2 space at `0x25A00000–0x25A7FFFF` (512 KiB) and SCSP control/DSP registers at `0x25B00000`. The SH-2 never writes SCSP voice registers directly for normal playback; instead, it passes commands to the 68000 sound driver through an 8-slot, 16-byte mailbox at `0x25A00700–0x25A0077F`, synchronized by request byte `0x25A004E0` (`0x80` = execute batch) and status byte `0x25A004E1` (bit 7 = ready). The 68000 publishes per-stream PCM playback positions in 4096-sample units at `0x25A007A0 + id * 2`.

| Hardware buffer / port | Address | Size / stride | Owner and contract |
| --- | --- | --- | --- |
| Sound driver work offsets | `0x25A00400–0x25A00419` | 26 B | Populated by 68000 driver; read by `SND_Initial()` for work, command, and area-map pointers |
| SCSP command handshake | `0x25A004E0–0x25A004E1` | 2 B | Request (`0x80`) and status (`0x80` ready) shared by `SND_WaitCommand()` and `adx_scmd_exec()` |
| 68000 command mailbox | `0x25A00700–0x25A0077F` | 8 × 16 B | Arguments written before opcode word (`0x0100–0x8C00`) so the 68000 sees atomic slots |
| PCM play-cursor feedback | `0x25A007A0–0x25A007AF` | 8 × 2 B | Low nibble × 4096 samples read by `adxsnd_get_play_pos()` |
| SCSP DSP `MPRO` filter tail | `0x25B00BD0` downward | 48 B/filter | 6 × 64-bit instructions per ADX channel patched by `adx_scsp_patch_filter()` |
| SH-2 ADX stream rings | `g_aaa_pcm_ring_0..3`, `g_aaa_bgm_ring` | 5 × 4,096 B | Compressed ADX bitstream rings fed from CD-Block/GFS sectors (2048 B/sector) |
| Sound RAM PCM rings | `0x25A67E80–0x25A7FFFF` | `4 × 0x4040` + `2 × 0x4040` | `g_aaa_pcm_work_0..3` (ch 10–13) and `g_aaa_bgm_work` (ch 14–15, `0x25A77F80`), 8,192 samples/ch + 32-sample wrap guard (`adxsnd_create()` seeds `0x25A70000` before players bind their slot buffer) |

## Ownership and audio pipeline

Sting's spatial audio controller, stage bank manager, and BGM/heartbeat logic live in `src/AAA/audio.c` (`include/baroque/audio.h`). Sega's 68000 command bridge lives in `src/AAA/sbl/snd/snd.c` (`include/saturn/snd.h`). The CRI ADX stack spans `src/AAA/adx_player.c`, `adx_stream.c`, `adx_hdr.c`, `adx_header_fields.c`, `adx_pd.c`, `adx_ring.c`, `adx_snd.c`, `adx_command.c`, `adx_cd.c`, `adx_file.c`, `src/AAA/codec/adx_data.inc`, and `src/AAA/adx_unpack.S` (`include/baroque/adx.h`).

```mermaid
flowchart LR
    Game["Overlay calls aaa_play_sfx() / aaa_sound_update()"]
    Route{"sound_id >> 8 == 0xAA?"}
    Seq["Channels 4..8: aaa_audio_tick_sequences() -> SND_StartSequence() / Pan / Volume"]
    Pcm["Channels 0..3 + BGM (slot 4): AdxPlayer (8-slot pool) -> AdxStream (16-slot pool)"]
    Cd["adx_cd.c / GFS -> AdxRingBuf (4,096 B compressed bitstream)"]
    Dec{"AdxPd mode"}
    Dsp["SCU-DSP (g_adx_dsp_program[256], 8 AdxDspSlot): DMA_IN(9) -> 2x18 B blocks -> DMA_OUT(16)"]
    Cpu["SH-2 assembly (adx_unpack.S): adx_unpack_mono() / adx_unpack_stereo()"]
    Scsp["AdxSnd (8-slot pool): Sound RAM ring (8,192 smpl) + 0x85/0x86/0x88/0x8A cmds"]
    Filt["68000 + SCSP DSP: 6-step IIR de-emphasis filter (COEF[54..63]) -> L/R output"]

    Game --> Route
    Route -->|"0xAA (sequence)"| Seq --> Filt
    Route -->|"other (PCM/BGM)"| Pcm --> Cd --> Dec
    Dec -->|"mode 1 (SCU-DSP)"| Dsp --> Scsp
    Dec -->|"mode 0 (CPU / unaligned prefix)"| Cpu --> Scsp
    Scsp --> Filt
```

## Sting spatial engine and channel allocation

`g_aaa_sound_channels[9]` (9 × 28 bytes = 252 bytes) tracks nine spatial sound slots:

- Channels `0..3`: streamed ADX PCM sound effects mapped to `g_aaa_pcm_handles[0..3]` (each backed by a 4,096-byte compressed ring `g_aaa_pcm_ring_0..3`).
- Channels `4..6`: SBL 68000 sequence sound effects triggered whenever `(sound_id >> 8) == 0xAA`, using `g_aaa_sequence_sfx[]` (channel, bank, song, priority) and `g_aaa_sequence_durations[]` (`255` = looping).
- Channels `7..8`: stage room ambient sequence slots driven by `aaa_audio_update_ambient()` from `g_aaa_ambient_room_maps[]`, `g_aaa_ambient_emitters[][2]`, and bounding-box `SoundAmbientDesc` records (`g_aaa_ambient_descriptors[]`).
- `g_aaa_pcm_handles[4]`: dedicated BGM ADX stream (`g_aaa_bgm_ring`, 4,096 bytes, 36-sector buffer parameter), recreated in mono (`pan = 0`) or stereo (`pan = -128` auto) by `aaa_audio_recreate_bgm_stream()`.

`aaa_play_sfx()` (`src/AAA/audio.c`) dispatches both playback and bank control via `mode`: `1` clears the 6-slot `g_aaa_requested_bank_ids[]` list, `2` queues a bank ID, `0xFF` closes stale GFS bank handles and opens new ones, `0x100` stops any active channel matching `sound_id`, and `4` arms `g_aaa_bgm_fade` (100 frames normally, 92 under silence) with `g_aaa_queued_bgm = sound_id`. Passing `sound_id == 0` stops all five ADX streams and spins on `SND_StopSequence(0..7)` until every sequence slot acknowledges. When the gameplay overlay is active (`*(Uint16 *)0x06003FFE == 0`), silence status (`BRQ_PLAYER->silence_timer != 0`) suppresses every non-BGM (`(Uint8)sound_id != 0xCD`) trigger, and emitters farther than 500.0 units (`0x01F40000`) from the listener (`g_aaa_sound_work`) are culled immediately.

`aaa_calc_sound_angle()` computes the listener-relative azimuth in 0–255 turn units by folding `(dx, dz)` into one octant, shifting both coordinates right until both fit in 8 bits, forming `slope = (dz << 8) / dx`, and scanning the 32-entry table `g_aaa_sound_angle_slopes[]`. `aaa_calc_sound_rel_angle()` subtracts `listener->yaw >> 16`. `aaa_audio_tick_sequences()` services one sequence channel per tick on a 6-step cursor (`0..5`, skipping `3`), while `aaa_audio_tick_heartbeat()` triggers heartbeat SFX `0x2500` with long-range flag `0x0800` every 200 frames. `aaa_audio_duck_bgm()` lowers BGM by `(g_aaa_bgm_volume * -70) / 100` centibels (clamped at `-960` cB) when no fade is active.

## SBL 68000 sound driver interface

`SND_Initial()` (`src/AAA/sbl/snd/snd.c`) halts the 68000 via SMPC `SMPC_CMD_SNDOFF`, writes `0x0200` to SCSP register `0x25B00400`, zeroes `0xB000` bytes of Sound RAM, copies `SDDRVSA.TSK` (FID 139, 25,860 bytes, Sega Sound Driver `Ver- 2.09`, built `Mon Jun 30 1997 14:33`) to `0x25A00000`, reads the driver's own table pointers from `0x25A00400–0x25A00414` (`SND_WORK` `0x440`, `SND_CMD_BASE_MMIO` `0x700`, `SND_AREA_MAP` `0x500`, `SND_DRIVER_DATA` `0x480`), copies the 66-byte `TES.BIN` (FID 194) area map into `0x25A00000 + SND_WORK[2]`, and starts the 68000 with `SMPC_CMD_SNDON`. `aaa_audio_load_driver()` then streams six banks from `g_aaa_bank_load_lists` (`SE03B20.BIN`, `SE04B21.BIN`, `BGM05B20.SEQ`, `SE06B21.SEQ`, `SE07B22.SEQ`, and DSP effect `IN_OUT.EXA`) through `SND_LoadArea()`, which resolves `(type, bank)` in `SND_AREA_MAP` (high byte `(type << 4) | bank`, sentinel `0xFF`), copies the bank into Sound RAM, and sets bit 31 on the area size word.

Every command wrapper guards re-entry with `SND_LOCK` and scans the 8 mailbox slots via `SND_FindCommand()`, writing argument bytes (`SND_ARG(0..11)`) before publishing the big-endian opcode word (`0x0100` start sequence, `0x0200` stop, `0x0500` volume, `0x0E00` pan, `0x8500` start PCM, `0x8600` stop PCM, `0x8A00` change PCM).

## CRI ADX streaming, dual-path decoder, and SCSP filters

The CRI ADX stack layers five static handle pools (`include/baroque/adx.h`): `g_adx_players[8]` -> `g_adx_streams[16]` -> `g_adx_ring_pool[16]` + `g_adxb_pool[8]` + `g_adx_packet_decoders[8]` + `g_adx_sound_pool[8]`. `adx_player_start_bank_entry()` (`src/AAA/adx_player.c`) reads one 2048-byte bank header sector (word 1 = entry count; words `(index + 1) * 2` = byte offset) and seeks the GFS stream before starting `AdxStream`.

`adxs_exec_hndl()` (`src/AAA/adx_stream.c`) drives the 6-state playback machine: `0` (`stop`), `1` (`decinfo`: parses the big-endian `0x8000` ADX header via `adxb_entry_hdr()`, sets prebuffer threshold `prep_smpl = (sfreq / vsync_hz) * 3` for looping streams or `3/2` frames for one-shots, configures SCSP filter rate and pan), `2` (`prep`: decodes until `prep_smpl` buffered, then issues 68000 command `0x85`), `3` (`play`: decodes blocks on demand until marker `0x8001` triggers `adxsnd_start_clear()`), `4` (`decend`: zeroes played tail until `nsmpl == 0` and stops playback), and `5` (`playend`). After each decoded batch, `adxsnd_advance_write_cursor()` (`src/AAA/adx_snd.c`) mirrors sample `0` to `buf[buf_smpl]` (for both L and R channels) so SCSP hardware linear interpolation never reads garbage across the ring wrap.

Each 18-byte ADX block starts with a 16-bit big-endian scale word (`0x8001` marks stream end) followed by 16 bytes carrying 32 signed 4-bit ADPCM nibbles. Two decode engines share the `AdxPd` interface:

- **SCU-DSP engine (`g_adx_dsp_program[256]` in `src/AAA/codec/adx_data.inc`, control in `src/AAA/adx_command.c`):** processes up to 8 `AdxDspSlot` channels per `DSP_Start(0)` launch. Each active slot DMAs 9 longwords (`36` bytes = 2 ADX blocks) into DSP bank 0, extracts both scale words (`+1` added before multiply), rotates 64 nibbles into bank 1, sign-extends bit 3, multiplies each 32-sample half by its scale, packs pairs back to bank 0, and DMAs 16 longwords (`32` samples) out per block (`stride = 32` words for mono pairs, `16` words for stereo L/R). Because SCU-DSP DMA requires 4-byte-aligned inputs, `adx_dsp_entry_mono()` decodes 1 prefix block on the SH-2 via assembly entry `_adx_unpack_mono` whenever `(in_buf % 4) > 0`, recording the count in `g_adx_dsp_prefix_blocks[ch]`.
- **SH-2 assembly engine (`src/AAA/adx_unpack.S`):** `_adx_unpack_mono` and `_adx_unpack_stereo` preserve `MACH`/`MACL`, scale each block's header word as `r0 = (scale << 3) | 7`, interleave even and odd nibble `muls` instructions to hide multiply latency, extract `((s32)macl >> 16) << 1` to 16-bit PCM, and return `initial_blocks - remaining_r5`.

ADX applies high-frequency de-emphasis in the SCSP DSP rather than on the SH-2. `adx_scsp_setup_filters()` (`src/AAA/adx_command.c`) scans all 128 live 64-bit `MPRO` steps to find unused `TEMP`, `MIXS`, and `EFREG` registers, writes fixed IIR coefficients to `COEF[54..63]` (`adx_scsp_init_coefs()`), and patches 6-step `g_adx_filter_template` instances downward from `0x25B00BD0` (48 bytes per channel). `adx_scsp_set_filter_rate()` retunes `COEF[54..60]` for `5512`, `6300`, `7350`, `8820`, `11025`, `22050`, and `44100 Hz` streams.

## Worked ADX unpack and spatial attenuation examples

Tracing `_adx_unpack_mono` (`src/AAA/adx_unpack.S`) on a single block with header word `0x0040` and first nibble byte `0x5E` (nibbles `+5` and `-2`):

1. `mov.w @r4+, r0; extu.w r0, r0` loads `0x0040`. Because `0x0040 != 0x8001`, `shll2; shll; or #7` computes `r0 = (0x0040 << 3) | 7 = 0x0207` (`519`).
2. First nibble (`0x5`): masked with `r14 = 0xF000`, `r3 = 0x5000` (signed 16-bit `+20,480`). `muls r0, r3` puts `519 × 20,480 = 10,629,120` (`0x00A23000`) into `MACL`. `shlr16 r3` gives `0x000000A2` (`162`), and `add r3, r3` produces `0x0144` (`+324`), written to `@r6`.
3. Second nibble (`0xE`, shifted left 4 bits into `r1`): masked with `0xF000`, `r3 = 0xE000` (signed 16-bit `-8,192`). `muls r0, r3` puts `519 × (-8,192) = -4,251,648` (`0xFFBF2000`) into `MACL`. `shlr16 r3` yields `0x0000FFBF`, `add r3, r3` yields `0x0001FF7E`, and `mov.w` stores `-130` (`0xFF7E`).
4. Boundary case: if the block header word equals `0x8001` (`r13`), `cmp/eq r13, r0; bt .Lmono_done` exits before reading nibble bytes and `sub r5, r0` returns the exact number of completed blocks.

Tracing `aaa_audio_update_pcm_3d()` (`src/AAA/audio.c`) for a normal PCM SFX (`flags & 0x0800 == 0`, so `div = 2`) at world distance `200` units with `g_aaa_pcm_volume = 80` and relative azimuth `rel_angle = 32` (45 degrees right of listener):

- Pan (stereo mode, `g_aaa_mono_bgm == 0`): `pan = (Sint8)(32 + 64) = 96`; `(96 / 4) - 16 = +8`, passed to `adx_player_set_pan()` (clamped to `[-15, +15]`).
- Level: `val = 50 - 200 / 2 + ((80 * 96) / 10 - 960) = -50 + (768 - 960) = -242` cB, within `[-960, 0]`, passed to `adx_player_set_level()`.
- Boundary case: at distance `531` (`val > 530`) without flag `0x0800`, `aaa_audio_update_pcm_3d()` stops the ADX stream (`adx_player_stop()`), clears channel status bit 0, and frees the channel. With flag `0x0800` (heartbeat), `div` becomes `16` and the `> 530` stop check is skipped.

All audio state machines, register layouts, and arithmetic above are established by code reading in `src/AAA/`.
