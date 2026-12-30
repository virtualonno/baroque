# Disc stages, overlays, and runtime assets

Baroque uses three overlay tiers. `AAA.BIN` is the resident kernel at `0x06004000`; its loop loads one primary overlay at `0x06058000`; `BRQ.BIN` then loads a compressed floor pack at `0x060B8000`. The floor pack is not a small data-only archive: its leading data contains pointers and tables, and its tail contains linked SH-2 setup, actor, and fixture code.

## Three-tier load chain

```mermaid
flowchart LR
    IP["IP.BIN\n0x06002000\n32 KiB system area"] -->|"first read 0x06004000"| AAA["AAA.BIN\nresident 0x06004000\n137,800 B"]
    AAA -->|"selector 0x06003FFE\nGFS file load"| P["Primary overlay arena\n0x06058000..0x060EFFFF\n622,592 B"]
    P --> BRIGHT["BRIGHT.BIN\n14,584 B"]
    P --> CPK["CPK.BIN\n121,320 B"]
    P --> BRQ["BRQ.BIN\n257,132 B"]
    BRQ -->|"compressed file to\n0x0025B000"| LZ["aaa_unpack_lzss()"]
    LZ -->|"decompress in place\ntext_start = setup"| STAGE["42 secondary stage packs\n0x060B8000"]
    AAA --> SND["SDDRVSA.TSK\nM68K sound driver"]
    AAA --> DSP["IN_OUT.EXA\nSCSP DSP program"]
    AAA --> ENE["ENE00.BIN\nunreferenced test stub"]
```

The resident `main()` in `src/AAA/boot.c` clears the primary arena, reads the selector at `0x06003FFE`, opens the corresponding GFS file, loads it at `0x06058000`, invalidates the SH-2 cache tags, and calls the overlay entry. `BRQ.BIN` sets `g_brq_fixtures` to `0x060B8000`; `brq_load_sequence_step()` stages the selected compressed file at `0x0025B000` and calls `aaa_unpack_lzss()` from `src/AAA/audio.c`.

The runtime order is therefore:

1. BIOS loads `IP.BIN` and transfers to `AAA.BIN` at `0x06004000`.
2. `AAA.BIN` initializes GFS, SCU DMA, VDP1/VDP2, SMPC, the 68000 sound driver, and the resident ADX state.
3. The selector dispatches `BRIGHT.BIN`, `CPK.BIN`, or `BRQ.BIN` to `0x06058000`.
4. `BRQ.BIN` loads one of 42 floor/stage packs and exposes its first `BrqFixtureSet` at `0x060B8000`.
5. The stage data points into the same decompressed image, while `setup`, actor constructors, and fixture constructors execute from the image's later code section.
6. Shared actor pools and resident APIs remain in the primary `BRQ`/`AAA` images; the stage image supplies the floor-specific tables and the code selected for that floor.

**Proof:** `src/AAA/boot.c`, `src/AAA/audio.c`, `src/BRQ/sequence_callbacks.c`, `src/BRQ/work_area.c`, and `include/baroque/brq_render.h` establish the loader, destination, fixture pointer, and selector transitions.

## Verified compressed disc sizes

The 42 names below are the complete secondary-pack set. Sizes are the retail compressed file sizes in bytes; the aggregate is `2,841,200` bytes. `BF04C`, `BF10F`, `BF11F`, `BF12F`, `BF13F`, `BF21_2`, and `BF21_3` are distinct disc files, not aliases for the unsuffixed names.

| File | Bytes | File | Bytes | File | Bytes |
| --- | ---: | --- | ---: | --- | ---: |
| `BF01.BIN` | 59,586 | `BF02.BIN` | 101,448 | `BF03.BIN` | 75,626 |
| `BF04.BIN` | 107,114 | `BF04C.BIN` | 103,706 | `BF05.BIN` | 82,960 |
| `BF06.BIN` | 80,136 | `BF07.BIN` | 79,806 | `BF08.BIN` | 80,728 |
| `BF09.BIN` | 75,456 | `BF10.BIN` | 80,646 | `BF10F.BIN` | 82,716 |
| `BF11.BIN` | 85,616 | `BF11F.BIN` | 87,928 | `BF12.BIN` | 77,896 |
| `BF12F.BIN` | 79,674 | `BF13.BIN` | 75,652 | `BF13F.BIN` | 77,668 |
| `BF14.BIN` | 68,840 | `BF15.BIN` | 65,646 | `BF16.BIN` | 58,616 |
| `BF17.BIN` | 82,348 | `BF18.BIN` | 60,134 | `BF19.BIN` | 66,128 |
| `BF20.BIN` | 68,766 | `BF21.BIN` | 70,592 | `BF21_2.BIN` | 65,060 |
| `BF21_3.BIN` | 78,552 | `BF22.BIN` | 26,694 | `BF22S.BIN` | 28,018 |
| `TOWN.BIN` | 59,336 | `TOWN00.BIN` | 57,520 | `TOWN01.BIN` | 54,946 |
| `TOWN02.BIN` | 53,852 | `TOWN03.BIN` | 54,470 | `TOWN04.BIN` | 53,368 |
| `TOWN05.BIN` | 57,050 | `TOWN06.BIN` | 56,424 | `TOWN07.BIN` | 55,938 |
| `LAB.BIN` | 16,660 | `TRAIN.BIN` | 51,444 | `TURO.BIN` | 36,436 |

All 42 streams decompress cleanly to the single `0x00` terminator. Every compressed file has an even byte length: 22 end at the terminator and 20 carry one trailing zero alignment byte. The total uncompressed extent is `6,893,852` bytes, from `38,232` bytes for `LAB.BIN` to `253,900` bytes for `BF04.BIN`.

## Sting-LZSS framing

`aaa_unpack_lzss()` reads one command byte at a time:

| Command | Meaning |
| --- | --- |
| `0x00` | End of stream. The decoder returns the emitted byte count. |
| `0x01..0x7F` | Copy that many literal bytes from the compressed stream to the destination. |
| `0x80..0xFF` | Read one distance byte, then copy `(command & 0x7F) + 3` bytes from `dst - distance - 1`. Overlap is intentional and implements the LZSS repeat run. |

The compressed file is read to Low-WRAM scratch at `0x0025B000`; the destination is normally `0x060B8000` for a stage pack. The one-byte distance makes this an 8-bit-distance, 7-bit-length stream, distinct from the 1,024-byte-ring codec used by Cinepak archives.

A worked `BF01.BIN` prefix demonstrates the framing: the first six bytes form a literal `BrqFixtureSet` prefix; a subsequent command with its high bit clear copies literal pointer/table bytes; a high-bit command copies an overlapping run from the already-emitted image. The first pointer in the resulting image is `0x060B80D8`, proving that the pack contains relocated runtime addresses rather than a file-relative archive that still needs a relocation pass.

**Proof:** `aaa_unpack_lzss()` in `src/AAA/audio.c`, the compressed-load branch in `src/BRQ/sequence_callbacks.c`, and the `BrqFixtureSet` definition in `include/baroque/brq_render.h` provide the command, destination, and pointer evidence.

## Secondary image layout

All 42 decompressed images share the same two-section architecture:

| Section | Aggregate bytes | Address rule | Contents |
| --- | ---: | --- | --- |
| Leading data | 6,295,840 | `0x060B8000 .. setup` | `BrqFixtureSet`, sprite packs, models, room/layout tables, lighting, spawn records, function-pointer tables, and other stage assets |
| SH-2 code/tail | 598,012 | `setup .. end` | Cygnus SH-2 prologues, stage setup callbacks, actor constructors, fixture constructors, literal pools, and final tail data |

`setup` is the per-file `text_start`. It is not always `0x060B8000`, and a flat-executable model that assumes `.text == load_address` misclassifies the leading tables as code. No local entry point occurs before `setup` in the 42-image survey. Only `1,006` bytes in aggregate occur after the final `RTS`; those bytes are final literal-pool/tail material, not a third code section.

The first 72 bytes are a `BrqFixtureSet`. Its leading 16 bytes are the embedded `BrqSpritePack`; the remaining fields point to the stage's setup function, lighting tables, layouts, tile/model arrays, spawn records, and fixture constructor table. Pointers are already linked for `0x060B8000`. `spawn_count` bounds the initial VRAM reservation loop; it does not prove that the spawn array ends at that count, because a later room entry can use an additional record sharing an already-reserved data pointer.

`TRAIN.BIN` is the explicit multi-set case: it contains four consecutive `BrqFixtureSet` records. The training-floor selector in `src/BRQ/work_area.c` advances `g_brq_fixtures` by record count, so a loader that assumes one header per file loses the deeper training-floor fixtures.

The native Saturn overlay verifier now exercises the retail resident and
setup callback boundary for every town pack. `TOWN.BIN` and
`TOWN00.BIN` through `TOWN07.BIN` all decompress, run 10,000 SH-2
instructions, avoid undefined behavior, remain resident, and converge at
`0x0602306a`.

## What the stages contribute

The 42 files contain the floor-specific half of the actor/fixture runtime. Across the survey, stage `spawns[].create` pointers are local to the decompressed image, while some fixture constructors intentionally point back into `BRQ.BIN`. Repeated actor and fixture bodies are byte-identical after relocation across many floors; the disc format therefore behaves as a linked per-floor selection of a shared actor pool, not as 42 independent high-level programs.

`BRQ.BIN` supplies the stable API surface: room placement, actor scripts, sprite-region allocation, lighting, text, task, and resident audio calls. The stage image supplies the callback tables and the code selected by those tables. This is why a static caller scan restricted to the four primary images cannot classify every stage-only API as unused.

## Adjacent runtime payloads

| Payload | Retail size | Destination | Role |
| --- | ---: | --- | --- |
| `AAA.BIN` | 137,800 B | `0x06004000` | Resident kernel and SBL/ADX services |
| `BRIGHT.BIN` | 14,584 B | `0x06058000` | Brightness calibration overlay |
| `CPK.BIN` | 121,320 B | `0x06058000` | Cinepak/movie and backup-RAM overlay |
| `BRQ.BIN` | 257,132 B | `0x06058000` | Gameplay overlay and stage loader |
| `IP.BIN` | 32,768 B | `0x06002000` | Saturn system area; 7,724 active bytes |
| `SDDRVSA.TSK` | 25,860 B | `0x25A00000` | Sega 68000 sound driver in SCSP RAM |
| `IN_OUT.EXA` | 1,344 B | `0x25A0B000` | SCSP DSP effect image |
| `ENE00.BIN` | 162 B | linked for `0x060E0000` | Unreferenced overlay test stub |

`ENE00.BIN` is structurally separate from the 42 stage packs. Its six-byte header is followed by four small SH-2 stubs and the string `Over Lay TEST PROGRAM`; it is not loaded by the primary overlay loop in the retail runtime.

## Saturn memory map used by this chain

| Region | Address range | Runtime use |
| --- | --- | --- |
| High WRAM | `0x06000000..0x060FFFFF` | Resident, primary overlay, secondary stage image, stack, and DMA table |
| Persistent work | `0x06001000..0x060037FF` | Cross-overlay `BaroqueWorkRam`/save state; cleared once at cold boot |
| Resident AAA | `0x06004000..0x06056D9C` | SBL, ADX, rendering, GFS, SMPC, and overlay dispatcher |
| Primary overlay arena | `0x06058000..0x060EFFFF` | One of `BRIGHT`, `CPK`, or `BRQ`; cleared before every load |
| Secondary stage arena | `0x060B8000..0x060F5FCC` | Decompressed stage image; `BF04.BIN` is the largest observed image |
| Master stack | `0x060F0000..0x060FBFFF`, `r15 = 0x060FC000` | Stack zone; largest stage leaves 24,628 bytes below the initial stack pointer |
| Low WRAM | `0x00200000..0x002FFFFF` | CD/GFS staging, text and texture buffers, LZSS scratch, and CPK heap |
| VDP1 VRAM | `0x25C00000..0x25C7FFFF` | Command tables, Gouraud tables, CLUTs, sprites, and CPK movie ring |
| VDP2 VRAM | `0x25E00000..0x25E7FFFF` | Scroll-plane cells/maps and CPK movie bitmap banks |
| CRAM | `0x25F00000..0x25F00FFF` | 15-bit or 24-bit palette RAM |
| SCSP sound RAM | `0x25A00000..0x25A7FFFF` | 68000 code/data, tone/sequence banks, ADX PCM rings, and DSP image |

The primary overlay and secondary stage arenas overlap in address space by design: the stage image is loaded into the high end of the `BRQ` arena after `BRQ.BIN` is resident, and its maximum extent is checked against the initial master stack boundary.

**Proof:** `docs/formats.md`, `docs/program-map.md`, `src/AAA/audio.c`, `src/AAA/boot.c`, `src/BRQ/sequence_callbacks.c`, `src/BRQ/work_area.c`, `include/baroque/brq_render.h`, and `include/saturn/hw.h` provide the file inventory, decoder, pointers, and memory addresses.

The measured town subset is preserved as [town-overlay-verification.md](town-overlay-verification.md) alongside the verifier command.
