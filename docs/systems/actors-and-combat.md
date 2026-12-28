# Actor pools, combat math, status ticks, and script VMs

`BRQ.BIN` executes all gameplay logic from a single 60 Hz frame loop (`brq_run_game_loop()` in `src/BRQ/game_loop.c`) over five fixed-capacity static pools in BSS, driven by a player controller, a 20-opcode actor bytecode interpreter, a 6-opcode modal event/inventory VM, and integer combat/resistance formulas.

## Pool capacities and memory ownership

No dynamic heap allocation runs during floor gameplay. Every actor, floor item, transient effect, fixture, and inventory item lives in one of six static tables declared in `include/baroque/brq.h`, `include/baroque/brq_object.h`, and `include/baroque/brq_player.h`:

| Pool symbol | Count | Record size | Total bytes | Slot partitioning and role |
| --- | ---: | ---: | ---: | --- |
| `g_brq_objects` | 93 | 160 B | 14,880 B | `0` = player (`g_brq_player_object`), `1..14` = enemies and NPCs (14), `15..64` = floor items, traps, projectiles (50), `65..92` = controllers, waves, tilt, status guard (28) |
| Parallel stats (`brq_object_stats()`) | 64 | 104 B | 6,656 B | Paired 1-to-1 with `g_brq_objects[1..64]`; slot `0` uses `BRQ_PLAYER` (`g_brq_player_work`), slots `65..92` return `NULL` |
| `g_brq_effect_records` | 32 | 124 B | 3,968 B | Transient hit VFX, sparks, motes, flares, wave trails (`BrqEntityRecord`) |
| `g_brq_actors` | 16 | 64 B | 1,024 B | Kinematic actor ring (`BrqActor`, cleared by `brq_clear_all_actors()`) |
| `g_brq_entities` | 30 | 56 B | 1,680 B | Room fixtures, flare traps, room markers, wall-hit queues (`BrqEntitySlot`) |
| `g_brq_inventory_slots` / `g_brq_reserve_slots` | 20 / 30 | 44 B | 2,200 B | Active inventory (`20`) and reserve buffer (`30`) embedded inside `BrqPlayerWork` |

## Frame dispatch order and modal suspension

```mermaid
flowchart TD
    Loop["brq_run_game_loop(): brq_poll_pads(), SPR_2OpenCommand()"]
    P0["brq_dispatch_frame(): update player g_brq_objects[0]"]
    Cam["aaa_set_light_pos(), aaa_set_camera_rot(), aaa_begin_3d_frame(), aaa_set_camera_vectors()"]
    Inv["brq_tick_inventory(): tick status, proximity, absorb, alarm, transform items"]
    Objs["g_brq_objects[1..92]: update(obj), clear transient hit bits, brq_update_bounds(), brq_tick_actor_status()"]
    Pools["g_brq_effect_records[0..31] -> g_brq_actors[0..15] -> g_brq_entities[0..29] (clear flag 0x100)"]
    Tail["brq_update_enemy_spawns(), brq_update_hud(), brq_tick_text(), brq_update_palettes(), brq_update_visible_tiles()"]
    Close["aaa_end_3d_frame(), SPR_2CloseCommand(), brq_sync_frame()"]
    Modal{"Pause (Start 0x800) or overlay/event VM active?"}
    VM["Modal loop: brq_poll_pads(), brq_event_script_update(), g_brq_overlay_state.update(), brq_sync_frame()"]

    Loop --> P0 --> Cam --> Inv --> Objs --> Pools --> Tail --> Close --> Modal
    Modal -->|"active"| VM --> Modal
    Modal -->|"idle, !(flags & 0xC000)"| Loop
```

Inside `brq_dispatch_frame()` (`src/BRQ/actor/core/dispatch.c`), player slot `0` runs before `aaa_begin_3d_frame()` so the camera transform and light position match the current frame's movement. `brq_update_object()` skips empty slots (`NULL`) and paired slave slots (`BRQ_PAIRED_SLOT = 0x8000`), invokes `object->update(object)`, strips transient contact flags (`0x00070700` and `0x2000`) on slots `0..14` unless bit `0x10` or death bit `0x1000` is set, refreshes axis-aligned bounds with `brq_update_bounds()`, and ticks status timers in `brq_tick_actor_status()`.

Pressing Start (`0x0800`) inside `brq_run_game_loop()` ducks BGM via `aaa_audio_duck_bgm()`, writes five pause glyph tiles to `0x00240086`, and spins on `brq_poll_pads()`/`brq_sync_frame()` until Start is pressed again. Opening the inventory, map, or a scripted event sets `g_brq_overlay_state.update` or `g_brq_event_pc`, entering the modal loop that freezes world updates until both return to `NULL` (or soft reset bit `0x8000` fires).

## Player motion, equipment aggregation, and leveling

`brq_update_player()` (`src/BRQ/player/update.c`) checks menu/map triggers, updates boss-room BGM (`0x2FCD` when `progress_flags & 0x20000` in room `7`), and calls `brq_update_player_motion()`, `brq_pick_up_contact_item()`, `brq_update_player_attack()`, and `brq_check_player_triggers()`.

Movement speeds in `brq_update_player_motion()` are Q16 world units per frame:

| Player flag state | Forward | Back | Strafe |
| --- | ---: | ---: | ---: |
| Normal | `0x00090000` (9.0) | `0x00040000` (4.0) | `0x00060000` (6.0) |
| Slowed (`flags & 0x40000000`) | `0x00048000` (4.5) | `0x00020000` (2.0) | `0x00030000` (3.0) |
| Immobilized (`flags & 0x01000000`) | `0` | `0` | `0` |

Digital pads (`pad_id == 2`) ramp turn rate from `0x4000` by `+0x10A3` per frame up to `0x10000` multiplied against base turn step `0x45000`; analog 3D pads (`pad_id == 22`) scale stick axes above `BRQ_PLAYER->analog_dead_zone` and map left/right analog shoulder triggers (`AXIS[2]`, `AXIS[3]`) to proportional strafing. Blocked steps (`1 <= result <= 2`) slide along `g_brq_contact.z`, or probe up to 7 distance increments on both sides when the slide angle is zero.

`brq_refresh_equipment()` (`src/BRQ/brq_refresh.c`) scans all 20 `g_brq_inventory_slots` for equipped flags (`slot->flags & 1`), aggregates base attributes (`brq_player_attribute_stats()`), weapon (`0x100`/`0x200`), armor (`0x300`), and accessory (`0x400`) bonuses (running a deferred pass for weapon `20`, which scales off adjusted `hp_limit`), and applies strict clamps: `attack_bonus` and `defense_bonus` to `[-99, +99]`, `max_strength`/`max_endurance`/`extra_strength`/`extra_endurance`/`contact_chance` to `[0, 99]`, and `hp_limit`/`vitality_limit`/`attack`/`defense` to `[0, 999]`. Effective combat stats are `attack = strength + attack_bonus + extra_strength` and `defense = endurance + defense_bonus + extra_endurance`.

`brq_award_experience()` (`src/BRQ/player/level_gain.c`) awards `brq_type_info(object)->experience` for enemy types `<= 26` (`+20` with accessory `6`, `×2` under `exp_boost_timer`, `/2` with armor `15`). `brq_level_up()` caps level at `99`, rolls `max_hp` gain as `5 + ((roll >> 12) & 3) - ((roll & 0x30) >> 4)` (range `2..8`), and on every even level (`!(level & 1)`) increments `extra_strength`, `extra_endurance`, and `recovery_rate` (capped at `64`).

## Combat damage, criticals, knockback, and status ticks

`brq_apply_hit()` (`src/BRQ/actor/combat/hit_response.c`) guards hits against `status_guard_timer`/`g_brq_protection_timer` (player) or `stats->timer` (enemies). Modes `0xFD000000` and `0xFC000000` apply contact status only; all other directions call `brq_deal_contact_damage()` (`src/BRQ/actor/combat/contact_damage.c`):

1. **Base stats (`brq_calculate_contact_damage()`):** attacker supplies `(attack, element & 7)` from `BRQ_PLAYER`, `BrqObject`, or `BrqEntitySlot`; defender supplies `defense = max(1, type->defense + stats->defense_mod)` (enemies) or `BRQ_PLAYER->defense` (player).
2. **Range band bonus:** if `range != 0` and both shapes are present, `bonus = attack / 10`. Both collider radii are subtracted from `range` and `brq_ground_distance()`, clamping negative remainders to `0`, and `band = range / 3`. Distance `< band` adds `+bonus`; `< 2 * band` adds `+bonus / 2`.
3. **Defense subtraction:** `attack = max(1, attack - defense)`.
4. **Elemental bonus:** if `element & 7` is non-zero, the code finds the minimum target `damage_resistance[k]` across set element bits (`0` when target has no matching resistance bit, `7` when `element_resist_timer` or `stats->resistance_timer` is active), then adds `(attack * (7 - resistance)) / 10` and sets `target->flags |= element << 16`.
5. **Critical roll (`brq_roll_contact()`):** draws `brq_random_range(0, 255) < chance` (player `contact_chance`, or enemy `type->crit_chance + stats->contact_chance` for slots `1..14`). On hit, `damage += damage / 2`, and player crits OR `0x8000` into the return value to trigger critical audio (`0x113`) and burst VFX (`g_brq_hit_effect_callbacks[5]`).
6. **Status application (`brq_apply_contact_status()`, `brq_roll_status_mask()`):** if the target survives (`hp > 0`), each of the 7 status bits (`0x0100..0x4000`) rolls `brq_random_range(0, 9) < 10 - resistance[i]`. Resistance `10` (forced by `status_guard_timer`/`g_brq_protection_timer`) guarantees `0` chance.

After damage, `brq_apply_hit()` saves object state (`brq_save_object()`) and switches `target->update` to one of three knockback handlers (`brq_slide_until_hit` for `flags & 0x80000000`, `brq_slide_with_limit` for `flags & 0x40000000`, or `brq_decay_knockback` with `param = flags << 2`), or calls `brq_finish_knockback()` immediately when `direction == 0xFF000000`. Hit VFX records queue through `brq_delay_hit_effect` staggered by 3 frames per active element bit.

`brq_tick_actor_status()` (`src/BRQ/actor/combat/status_tick.c`) ticks six player status timers (`status_time[0..5]`, draining by `2` per frame when `BRQ_PLAYER->condition == 22`, else `1`), inflicts 1 HP damage every 64 ticks under status bit `0x04000000` unless guarded, chimes `0xAAB7` every 16 ticks below 50 frames for expiring buffs (`element_resist_timer`, `exp_boost_timer`, minimum active guard timer), and restores BGM when `silence_timer` reaches zero. Enemy slots `1..14` tick their 7 status timers (`stats->status_time[0..6]`), dealing 1 HP damage every 64 ticks under `0x04000000` and spawning `g_brq_hit_effect_callbacks[6]` every 64 ticks under `0x20000000`.

## Actor bytecode VM, event VM, and item timers

Non-player behavior tables execute inside `brq_run_actor_script()` (`src/BRQ/actor/core/actor_script.c`). Each actor supplies a `Uint32 **states` table indexed by `stats->state`; entries below `0x100` redirect immediately to another state index. The interpreter loops until opcode `255` (halt) or `254` (advance state when entry bit `1` is set), dispatching low-byte opcodes `0–19`: one-shot state/dialogue entry callbacks (`0`, `19`), 8-way directional and linear sprite animation (`1–4`), sight/arc/distance/same-room aggro checks (`5`), target pursuit and wander (`6–8`), line-of-sight attack checks (`9`), facing (`10`), effect setup (`11`), flag toggles (`12–13`), direct callbacks (`14`), and conditional dialogue scripts (`15`, evaluating memory/value comparisons `0x2000000–0x7000000` before running text commands after `-1`).

Modal menus and cutscenes run a separate 6-opcode bytecode interpreter in `brq_event_script_update()` (`src/BRQ/event_script.c`): `brq_event_script_op_call()` (`0`), `brq_event_script_op_jump()` (`1`), `brq_event_script_op_branch()` (`2`, indirect through a `Uint8 *` selector), `brq_event_script_op_wait()` (`3`, installs a per-frame handler in `g_brq_overlay_state.update` and yields), `brq_event_script_op_end()` (`4`, clears both `update` and `g_brq_event_pc`), and `brq_event_script_op_select()` (`5`, bounds-checked function-table call).

Item spawning (`brq_initialize_item()` in `src/BRQ/brq_initialize_item.c`) writes identically to either a floor `BrqObject`'s stats block or a direct `BrqInventorySlot`, rolling identification against `info->weights[group + 4]`, weighted level from `info->levels` (`0..15`), parasite chance (`slot->parasite = 11`), random `tick_timer` (`64..192`), and recursive random attributes for key `0xD18` (`0xD02..0xD11`). Active inventory items with periodic behaviors tick inside `src/BRQ/brq_item_timers.c`: status self-infliction (`brq_tick_status_item()`), enemy-proximity unequip (`brq_check_proximity_item()`, 128-unit radius), item absorption into key `0x715` (`brq_tick_absorb_item()`), room-wide alarm wakeups (`brq_tick_alarm_item()`), and item transmutation into key `0x717` (`brq_tick_item_transform()`).

## Worked combat calculation and boundary cases

Tracing `brq_deal_contact_damage()` -> `brq_calculate_contact_damage()` (`src/BRQ/actor/combat/contact_damage.c`) for a player strike with `BRQ_PLAYER->attack = 45`, `BRQ_PLAYER->contact_status = 1` (element bit 0), `BRQ_PLAYER->contact_chance = 64`, `range = 192.0`, collider radii `16.0` and `16.0`, ground distance `50.0`, against an enemy with `defense = 12` (`defense_mod = 0`) and `damage_resistance[0] = 3`:

1. `bonus = 45 / 10 = 4`. Subtracting summed radii (`32.0`) leaves `effective_range = 160.0` (`band = 53.33`) and `effective_distance = 18.0`. Because `18.0 < 53.33`, `attack` becomes `45 + 4 = 49`.
2. Subtracting defense: `49 - 12 = 37` (`> 0`, so no clamp).
3. Element bit `0` matches target `damage_resistance[0] = 3` (with `stats->resistance_timer == 0`): elemental bonus `= (37 * (7 - 3)) / 10 = 148 / 10 = 14`, raising `attack` to `37 + 14 = 51`.
4. If `brq_roll_contact()` draws `40 < 64`, critical damage adds `51 / 2 = 25`, yielding `76` HP deducted from `stats->hp` and return value `0x8000 | 76 = 0x804C`.

Boundary cases proven in the same routines:

- **Floor clamp at 1 damage:** if `attack <= defense`, `brq_calculate_contact_damage()` clamps `attack` to `1` before the elemental step. Even with `resistance = 0`, `(1 * 7) / 10 = 0`, and a critical hit adds `1 / 2 = 0`, so minimum damage stays `1`.
- **Non-combatant targets:** when `target != g_brq_objects` and `brq_object_type(target) > 26` (NPCs), `brq_deal_contact_damage()` still calls `brq_calculate_contact_damage(source, target, 0)` (which sets `target->flags |= element << 16` if elemental), then discards the result and returns `0` without reducing HP.
- **Lethal hit skips status:** when `brq_change_hp()` drops `hp` to `0`, `brq_deal_contact_damage()` sets death bit `0x1000` and skips `brq_apply_contact_status()`.

All pool counts, dispatch order, and combat formulas above come from code reading in `src/BRQ/`.
