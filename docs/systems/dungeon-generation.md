# Procedural Neuro Tower floor generation and room fixtures

Every Neuro Tower floor is synthesized in memory on entry into `brq_setup_floor()` (`src/BRQ/floor_setup.c`) from the stage fixture pack loaded at `0x060B8000` (`g_brq_fixtures`). The generator places multi-sector room templates onto an 8×8 sector grid (64×64 tiles), wires chain passages between adjacent rooms, routes secondary loop corridors across empty sectors, seals unlinked doorways, and spawns room-bound lighting, walls, enemies, items, and trap fixtures.

## Grid representation and coordinate system

Floor geometry occupies two fixed BSS tables declared in `include/baroque/brq_dungeon.h`: `g_brq_floor_grid[4096]` (16,384 bytes, 64×64 `Uint32` cells) and `g_brq_sector_rooms[64]` (64 bytes, 8×8 sector-to-room indices where `255` marks an unoccupied sector). Each sector covers `8×8` tiles, and each tile spans `128×128` world units (`0x00800000` in Q16 fixed-point). Sector `(sx, sz)` maps to world base `x = (sx * 8) << 23 - 0x10000000` and `z = 0x10000000 - ((sz * 8) << 23)`, placing the 8,192×8,192 world square symmetrically around `(0, 0)`.

| `g_brq_floor_grid` bitfield | Mask | Meaning |
| --- | --- | --- |
| Bits 0–7 | `0x000000FF` | Tile ID: `0x00–0xEB` room tiles, `0xEC` N–S straight, `0xED` E–W straight, `0xEE–0xF1` corners, `0xF2` 4-way crossroad, `0xF7–0xFA` T-junctions, `0xFB–0xFE` doorway thresholds, `0xFF` empty |
| Bits 8–13 | `0x00003F00` | Wall and sealed-door mask (`0x0100`, `0x1100`, `0x2100`, `0x3100` written by `brq_seal_exit()`) |
| Bits 14–15 | `0x0000C000` | Clockwise 90-degree tile rotation (`0x0000`, `0x4000`, `0x8000`, `0xC000`), unpacked 4 per byte MSB-first |
| Bits 16–21 | `0x003F0000` | Room lighting shade group index (`0..62`; `63` = unshaded) |
| Bit 22 | `0x00400000` | `SHADE_BLEND`: interpolate between base and alternate Gouraud tables |
| Bit 23 | `0x00800000` | `SHADE_DIRTY`: recompute blended Gouraud quad on next visible draw |

Exits (`BrqExit`) pack their cardinal direction into bits 8–9 (`BRQ_EXIT_DIRECTION = 0x0300`: `0x0000`, `0x0100`, `0x0200`, `0x0300`), link status into bit 13 (`BRQ_EXIT_LINKED = 0x2000`), blocked status into bit 12 (`0x1000`), and a temporary 1-based pairing ID into bits 0–7 until `brq_pair_exit()` draws the connecting corridor.

## Ownership and generation flow

Stage selection and setup live in `src/BRQ/floor_setup.c`. Layout reset, room chaining, room stamping, corridor linking, multi-sector routing, junction merging, and fixtures live in `src/BRQ/world/rooms.c`, `src/BRQ/world/room_chain.c`, `src/BRQ/world/place_room.c`, `src/BRQ/world/connecting_room.c`, `src/BRQ/world/route.c`, `src/BRQ/world/junctions.c`, and `src/BRQ/world/fixture_sparks.c`.

```mermaid
flowchart TD
    Setup["brq_setup_floor(): roll 0..15 in g_brq_fixtures->layouts -> room count"]
    Gen["brq_generate_layout(count)"]
    Reset["brq_reset_layout(): fill 64 sectors (0xFF) + 4,096 tiles (0x00FFFFFF), rebase room exits"]
    Anchor["brq_build_room_chain(): place anchor room at (3,3) (tower) or (0,0) (surface)"]
    Chain["Walk random free exit -> brq_place_connecting_room(dir ^ 0x200, x, z, link)"]
    Backtrack{"remaining > 0?"}
    FindPlaced["brq_find_placed_room(): resume from any placed room without bit 0x1000"]
    Link1["brq_link_rooms() pass 1: brq_pair_exit() -> brq_join_vertical() / brq_join_horizontal()"]
    Link2["brq_link_rooms() pass 2: unlinked exits -> brq_route_room_exit() (1-2 sectors, 12 offsets)"]
    Merge["brq_route_passage() + brq_join_passage_tile(): merge straight/corner/T/crossroad"]
    Link3["brq_link_rooms() pass 3: remaining unlinked exits -> brq_seal_exit()"]

    Setup --> Gen --> Reset --> Anchor --> Chain --> Backtrack
    Backtrack -->|"next room placed"| Chain
    Backtrack -->|"exit exhausted"| FindPlaced --> Chain
    Backtrack -->|"done or none left"| Link1 --> Link2 --> Merge --> Link3
```

## Room placement, entries, and three-pass linking

`brq_setup_floor()` dispatches five stage groups (`BRQ_PLAYER->floor & 0xFF00`):

- `0x000` (surface town): generates a 1-room layout (`brq_generate_layout(1)`), spawns fixed surface items (`0xB01`, `0x101`), reserve items, and room markers.
- `0x100` floor 0 (tower entrance) and `progress_flags & 0x40000` (boss/ending floors): bypass `brq_build_room_chain()` and stamp room 0 directly at `(0, 0)` via `brq_place_room()`.
- Standard tower floors (`0x100` / `0xF00`) and non-goal `0x200` floors: roll `0..15` against the `(layout, weight)` pairs in `g_brq_fixtures->layouts`, run `brq_generate_layout(layout)`, place the player via `brq_try_spawn_rooms()`, and populate enemies and items.
- `0x200` with `progress_flags & 0x80000` stamps room 11 directly; `0x300` stamps room 0 at `(0, 0)`.

In `brq_reset_layout()` (`src/BRQ/world/rooms.c`), every room's `sectors[]` and `exits[]` are rebased back to relative offsets by subtracting the room's origin sector (`*room->sectors`). `brq_build_room_chain()` (`src/BRQ/world/room_chain.c`) selects the first room marked with `flags & 1` (or scans cyclically from a random room skipping `flags & 2`), places it at `(3, 3)` on tower floors (bounded to `max = 6` to leave a border for corridors) or `(0, 0)` on `0x000`/`0x300` (`max = 7`), and iteratively extends the graph by picking a random unvisited exit on the current room and calling `brq_place_connecting_room()` (`src/BRQ/world/connecting_room.c`) with the opposing exit direction `direction ^ 0x200`. `brq_place_connecting_room()` runs two passes: pass 0 considers only mandatory rooms (`(flags & 0x2003) == 1`), returning sentinel `(BrqRoom *)1` if a mandatory room exists but cannot fit at that exit; pass 1 considers any unplaced room without `flags & 2`.

When a room fits, `brq_place_room()` (`src/BRQ/world/place_room.c`) sets `BRQ_ROOM_PLACED` (`0x2000`), records the room index across `g_brq_sector_rooms`, translates its exits, unpacks tile IDs and 2-bit rotations into `g_brq_floor_grid`, and dispatches each `BrqRoomEntry` by `entry->id`:

| `entry->id` | Action in `brq_place_room()` |
| --- | --- |
| `0`, `1` | Applies room tile lighting via `brq_apply_room_lighting()` (`id == 1` sets `SHADE_BLEND` and initializes active shades; floors `0x102`/`0x104` respect `player->flags & 0x400000`) |
| `2` | Spawns a fixed actor from `g_brq_fixtures->spawns[spawn->type]` at the room-relative position (`heading == 255` rolls a random cardinal heading) |
| `3` | Spawns a room fixture entity from `g_brq_fixtures->fixtures[fixture->type]` (`entity->room_tag = fixture->type`) |
| `4` | Rolls `0..15` across `BrqRoomChoice` drop groups filtered by `g_brq_room_choice_flags`, placing floor items (`key & 0xF00`), random non-boss enemies (`key == 255`, rejecting types `16` and `19` over 10 tries), or specific spawns |
| `5` | Writes room wall flags via `brq_apply_room_walls()` and creates a `brq_apply_queued_hits` entity (`room_tag = 0xFF00 | room_index`) with a 16-byte `0xFF`-initialized hit queue |

`brq_link_rooms()` (`src/BRQ/world/connecting_room.c`) then runs three sequential passes over all rooms:

1. **Chain pairing:** every exit with a non-zero pairing ID (`flags & 255`) calls `brq_pair_exit()`, which finds its partner in another room, draws a vertical (`brq_join_vertical()`) or horizontal (`brq_join_horizontal()`) corridor, and clears the low pairing byte on both exits.
2. **Loop routing:** every placed room's unlinked exits (`!(flags & BRQ_EXIT_LINKED)`) call `brq_route_room_exit()` (`src/BRQ/world/route.c`). It steps 1 or 2 empty sectors ahead (`pass = 0..1`) and probes up to 12 rotated sector offsets (`g_brq_route_offsets[]`). On finding an unlinked compatible doorway in a neighboring room, it opens the threshold (`path = 13`), draws two turning/crossing legs via `brq_route_passage()`, merges intersections with `brq_join_passage_tile()`, and marks both exits linked. An occupied sector with `g_brq_route_offsets[i].flags & 0x1000` aborts that 6-entry sweep.
3. **Sealing:** every remaining unlinked exit on a placed room calls `brq_seal_exit()` (`src/BRQ/world/junctions.c`), clearing bits `8–13` of its grid cell and writing a directional wall mask (`0x0100`, `0x1100`, `0x2100`, or `0x3100`).

## Room fixtures and flare traps

Room fixtures run in the 30-slot `g_brq_entities` pool (`src/BRQ/world/fixture_sparks.c`). Wall flare traps (`brq_update_flare_trap()`) run only while `BRQ_PLAYER->flags & 0x400000` is set, stepping `slot->work.flare.phase` through arming (`0`: wait 40 frames), spark emission and opening (`1 -> 5 -> 2 -> 3 -> 4`, spreading panels to `9.0` units), active blast (`9`: 20 frames, testing `g_brq_objects[0..14]` within 128 units every 6th frame with `slot->attack = 50` and spawning `brq_update_fixture_flare` particles), and closing (`10..14 -> 40 -> 0`). Every frame draws four symmetric wall panels offset by `spread` along the wall axis selected by `slot->flags & 0xC000`. Turning fixtures (`brq_update_turning_fixture()` and paired, triple, and quad variants) modulate rotation speed over a 250-frame cycle via `STEP_TURN`.

## Worked corridor and junction examples

Tracing `brq_join_vertical()` (`src/BRQ/world/connecting_room.c`) between two vertically paired exits `start = (18, 23)` and `end = (21, 32)`:

1. Initial cursor: `x = 18`, `z = 24`, `length = 32 - 24 - 1 = 7`. Cell `(18, 24)` receives doorway threshold `0xFB`, then `z` increments to `25`.
2. For `z = 25..30` (`(z & 7) != 7`), each step writes north–south passage tile `0xEC` along column `18`, decrementing `length` from `6` down to `1`.
3. When `z` reaches `31` (`(31 & 7) == 7`) and `offset = 21 - 18 = +3 != 0`, the dogleg branch writes corner `0xF0` at `(18, 31)`, two east–west tiles `0xED` at `(19, 31)` and `(20, 31)`, and corner `0xEF` at `(21, 31)`, then advances `z` to `32` and breaks because `--length == 0`.
4. Cell `(21, 32)` receives the closing threshold `0xFC`, leaving a continuous 1-tile corridor between both doorways. If `start->x == end->x` (`offset == 0`), the dogleg branch never triggers and the corridor stays straight.

Tracing `brq_join_passage_tile()` (`src/BRQ/world/junctions.c`) when a routed corridor crosses an existing tile at `(x, z)`:

- An east–west leg (`direction = 1` or `3`) entering an empty cell (`0xFF`) writes `0xED`.
- Entering an existing corner (`0xEE` or `0xEF`) promotes the cell to T-junction `0xF9`; entering `0xF0` or `0xF1` promotes it to `0xFA`.
- Entering an existing north–south straight (`0xEC`) or north–south T-junction (`0xF7`, `0xF8`) promotes the cell to 4-way crossroad `0xF2`.
- Boundary case: if an east–west leg enters an already east–west tile (`0xED`) or an incompatible junction (`0xF2`, `0xF9`, `0xFA`), none of the `case` arms match and the cell remains unchanged.

All corridor rules, bit masks, and fixture timings above come from code reading in `src/BRQ/world/` and `src/BRQ/floor_setup.c`.
