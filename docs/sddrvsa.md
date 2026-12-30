# SDDRVSA.TSK reconstruction and Saturn execution evidence

`SDDRVSA.TSK` is the retail Motorola 68000 sound driver used by Baroque's
SCSP. The authenticated payload is 25,860 bytes with SHA-256
`bb8e3c2ec245cab025250af606266716f92f220745939f71d694b38bfd2663e0`. Its
reset vector is SSP `0x0000A000`, PC `0x00001000`, and its host table publishes
the work, command, area-map, and driver-data offsets documented in
[`formats.md`](formats.md).

## Source-level reconstruction

[`sddrvsa_m68k.md`](sddrvsa_m68k.md) is a trace-backed
Motorola source listing recovered from the retail bytes with a canonical
M68000 decoder. The listing contains 851 statically
reachable decoded instruction addresses seeded by 283 addresses reached during
retail reset and a real `0x8500` start-PCM mailbox command. Three of those
records are decoder-visible branch-extension overlaps, so the native encoder
emits 848 unique instruction bodies. The dynamic trace ran 600,000 M68000
instructions with zero faults. Direct and conditional targets become labels,
gaps retain their original `.org` addresses, and indirect dispatches remain
explicit control-flow boundaries. The native encoder also covers the common
supervisor, stack, multiply/divide, address-arithmetic, condition-code,
exchange, and memory-shift forms used by this corpus.

Assembling [`sddrvsa_m68k.md`](sddrvsa_m68k.md) together with the non-code image
declarations in [`sddrvsa_data.asm`](sddrvsa_data.asm) reproduces the complete
25,860-byte image without passing a retail binary as an assembler input. Named
`.equ` constants describe reset vectors and handler targets, labels identify
host/work tables, `.fill` describes repeated areas, and `.byte` remains only for
authenticated embedded spans. The assembled image has SHA-256
`bb8e3c2ec245cab025250af606266716f92f220745939f71d694b38bfd2663e0`; the retail
payload remains an independent verification oracle.

## End-to-end retail boot

The current Saturn engine ran the retail disc with rebuilt `AAA.BIN` for 350
frames. The run executed 21,786,566 SH-2 instructions, 5,092,096 M68000
instructions, and 6,979,328 SCSP-DSP steps. It produced 54,526 SCSP audio
samples with zero M68000 faults and did not stop. The run used the retail disc
and the rebuilt `AAA.BIN`, with the existing disc-backed overlay and DSP load
path.

## Retail sound-bank playback

The driver was initialized with the retail `IN_OUT.EXA` image and the retail
`SE03B20.BIN` bank. A real `0x8500` start-PCM command keyed a SCSP slot at the
driver-selected address. Over 20,000 coprocessor ticks the engine recorded
1,536,000 M68000 instructions, zero faults, 24,000 SCSP audio samples, and
3,072,000 SCSP-DSP steps. The keyed slot produced peak mixed amplitude 32,639
and peak DSP output 2,038. `SE03B20.BIN` is 130,940 bytes with SHA-256
`b4933f54e5b624451dac9d48c6e9760e35bb0922ac0a0265eed0b6b1041476fe`.

## Retail town-overlay verification

The Saturn overlay verifier exercises the resident and secondary-overlay call
boundary across `AAA.BIN`, `BRQ.BIN`, and all nine retail town packs
(`TOWN.BIN`, `TOWN00.BIN` through `TOWN07.BIN`).

For each pack it loads the resident at `0x06004000`, loads `BRQ` at
`0x06058000`, decompresses the Sting stream into `0x060B8000`, writes the real
`g_brq_fixtures` pointer at `0x06097438`, calls the fixture setup pointer at
offset `0x24`, and runs 10,000 SH-2 instructions. A pass requires zero
undefined-behavior events, no stop, and convergence at `0x0602306a`.

The nine retail town files all passed. Their compressed and expanded sizes and
setup pointers are recorded in [town-overlay-verification.md](town-overlay-verification.md)
and [town-overlay-verification.json](town-overlay-verification.json).

