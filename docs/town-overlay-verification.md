# Retail town-overlay verification

This page records the native `saturn.overlay_verification.v1` run for
Baroque's nine retail town packs. The verifier loaded `AAA.BIN` at `0x06004000`,
`BRQ.BIN` at `0x06058000`, expanded each Sting stream at `0x060B8000`, and ran
10,000 SH-2 instructions from the fixture setup pointer. The exact machine report is committed as [town-overlay-verification.json](town-overlay-verification.json).

The pass invariants were `ub_count == 0`, `stopped == false`, and
`final_pc == 0x0602306a` for every row.

| File | Compressed bytes | Expanded bytes | Setup pointer | Verdict |
| --- | ---: | ---: | --- | --- |
| `TOWN.BIN` | 59,336 | 153,424 | `0x060DA910` | pass |
| `TOWN00.BIN` | 57,520 | 147,324 | `0x060D9090` | pass |
| `TOWN01.BIN` | 54,946 | 140,308 | `0x060D7A20` | pass |
| `TOWN02.BIN` | 53,852 | 137,324 | `0x060D6F10` | pass |
| `TOWN03.BIN` | 54,470 | 137,712 | `0x060D6D40` | pass |
| `TOWN04.BIN` | 53,368 | 134,728 | `0x060D6230` | pass |
| `TOWN05.BIN` | 57,050 | 144,744 | `0x060D83C0` | pass |
| `TOWN06.BIN` | 56,424 | 144,340 | `0x060D8580` | pass |
| `TOWN07.BIN` | 55,938 | 141,760 | `0x060D78B0` | pass |

Observed aggregate result was nine passes, zero undefined-behavior events,
`stopped=false`, and final PC `0x0602306a` in every run.

