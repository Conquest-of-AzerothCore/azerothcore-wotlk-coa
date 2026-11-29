# Portal teleport (`behaviour_metric_delta`, `kind: "portal_teleport"`, ADR 1341, provisional)

ADR 1341 has a provisional number and is renumbered at merge (guide 14.4).

Proves a portal-creation spell end to end: casting `spell` (with DBC reagents automatically granted) places a portal
gameobject (`portal_entry`), checks its remaining lifetime (`gameobject_remaining_ms`), verifies that an ungrouped
`outsider` clicking the portal is refused (when `party_only: true`, default), verifies that a grouped `member` clicking
the portal arrives at `destination` `(map, x, y)` within `destination_tolerance_yd` while `caster` remains at the start
location, and optionally waits past `duration_ms` (`check_expiry: true`) to confirm the portal despawns. Zero C++
harness changes.

## Scenario and judgement

- **Players:** `caster` and grouped `member` (plus ungrouped `outsider` when `party_only: true`, default) at `location`
  (default Elwynn `map: 0, x: -9458.0, y: 42.0, z: 55.5`).
- **Pre-cast control:** Reads `nearby_gameobject_count`, `owned_gameobject_count` (both `0`), and `map_id` /
  `position_x` / `position_y` on `caster`, `member`, and (when `party_only`) `outsider`. Dirty baselines return
  `unmeasured`.
- **Stage 1 (portal creation & lifetime):** `caster` casts `spell` and waits `cast_wait_ms` (default
  `cast_time_ms + 1000`). Checks `cast_failure == 0`, `nearby_gameobject_count == 1`, `owned_gameobject_count == 1`,
  and when `duration_ms` is present (defaults to DBC `SpellDuration`), `gameobject_remaining_ms` in
  `[duration_ms - duration_tolerance_ms, min(duration_ms, duration_ms - cast_margin_ms + 1000)]`.
  - `duration_tolerance_ms` defaults to `min(5000, (duration_ms - 1) // 10)` and must satisfy
    `duration_tolerance_ms * 10 < duration_ms` (strictly below 10%) so `±10%` duration mutants always alert.
  - `cast_margin_ms = cast_wait_ms - cast_time_ms` must satisfy `cast_margin_ms + 1000 <= duration_tolerance_ms`, and
    `duration_ms` must exceed the pre-member click window (`cast_margin_ms + teleport_wait_ms` when `party_only`).
- **Stage 2 (outsider control, `party_only: true`):** `outsider` clicks `portal_entry` (`use_nearby_gameobject`,
  `owner: caster`) and waits `teleport_wait_ms` (default `6000`). `outsider` must remain on the start map within
  `10 yd` of `location`.
- **Stage 3 (grouped member transfer):** `member` clicks `portal_entry` (`use_nearby_gameobject`, `owner: caster`) and
  waits `teleport_wait_ms`. `member` must reach `destination` `(map, x, y)` within `destination_tolerance_yd`
  (default `10 yd`), while `caster` remains on the start map within `10 yd` of `location` (catching same-map
  self-teleport regressions).
- **Stage 4 (optional expiry, `check_expiry: true`):** Waits until `duration_ms + expiry_margin_ms` (default `3000`)
  after portal spawn and verifies `owned_gameobject_count == 0` and `nearby_gameobject_count == 0`.
- **Chronological milestone judging:** Creation is judged before requiring downstream click measurements, so a failed
  portal spawn alerts instead of becoming `unmeasured` when `use_nearby_gameobject` aborts.
- **Validation & evidence rows:** `label_suffix` must be a non-empty trimmed string. Registers
  `nearby_gameobject_count` (`event`) on the module, the metric of every verdict the kind writes. `map_id`
  (`readback`) and `position_y` (`state`, promised by `teleport`) are base `coverage.py` rows (ADR 1332), which the
  module does not override (ADR 1339); `owned_gameobject_count`, `gameobject_remaining_ms`, and `position_x` come from
  existing option modules.

Primalist: Dreamway portals `809935` (`376296`), `809936` (`376297`), `809937` (`376298`), `809938` (`376299`).
