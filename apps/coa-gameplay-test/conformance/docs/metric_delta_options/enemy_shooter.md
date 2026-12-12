# Enemy shooter (`metric_delta` `enemy_shooter`, ADR 1209, provisional)

`enemy_shooter` makes the enemy player of `enemy_player_race` act in the uncast before phase and read what it did
while the trigger was on it. Keys (all required except `power`, `relocate`, `native_refusals` and
`attack_time_ms`):

- `mode`: `ranged` (an auto-repeat shot such as Auto Shot 75) or `ability` (an instant ability with a cooldown, cast
  again after the trigger).
- `class`: a CoA class, 12 to 32; `weapons`: `[{item, slot}]`; `skills`: skill lines set to 300; `learn`: spells learned
  beside `spell`; `spell`: the spell the enemy casts at the caster.
- `power`: `[type, value]` set on the enemy before each cast; `relocate`: `[dx, dy]` yards, moved before the control
  window (the enemy and the caster start on the same point; a ranged shot needs a line of sight, so the direction is
  stated per entry); `window_ms`: the control window; `distance_yd`: `[least, most]`, the enemy's `distance_2d` to the
  caster, read before the control window.
- `native_refusals`: `[[spell, reason]]` the cast refuses by design, for the ranged mode (Calm on a player refuses its
  own trigger 807778 with reason 27); any other refused cast voids the trial. `source` states the fixture.

- `attack_time_ms`: `{hand, value, tolerance}`, optional, a void guard. The scenario reads `attack_time_ms` of `hand`
  (0..2) on the enemy once, after its setup and before the control window, and the trial is `unmeasured` when the
  read is missing or differs from `value` by more than `tolerance` ms. It adds no counted label and never makes a
  verdict `ok` or `alert`. Use it when the planned count of the control depends on the shooter's swing interval, such
  as the 2434.78 ms of a Witch Hunter's crossbow (2800 ms with Auto Shot 75's +15% ranged speed).

The entry targets and measures the `enemy` (`target`, `measure_actor`), has no `cast_in_before`, and states
`expected_gain` (the metric after the trigger less the metric after the control window) with `before_expected` the
least control reading. The control window runs `window_ms` ms with no trigger; the treatment window is the aura read
(1000 ms after the trigger) plus the entry's `wait_ms`, never shorter than `window_ms`.

The verdict is `unmeasured` (a void trial, never `ok` or `alert`) when the control read less than 1, the enemy's
distance is outside `distance_yd`, the attack time read is off its `attack_time_ms` guard, the trigger aura
(`trigger_spell` cast by the caster) is not on the enemy, or a cast other than `native_refusals` was refused in the
ranged mode. In the ability mode a refusal after the trigger is the effect under test and is not a void.

Sun Cleric: Calm 804057 `shooter_ranged` (Auto Shot of a Witch Hunter enemy) and `shooter_ability` (Justice 572848 of a
Sun Cleric enemy, the positive control).

## A trigger on the caster and a moved caster (ADR 1497, provisional)

Four optional keys, absent by default (the scenario and model are then unchanged):

- `trigger_on`: `"enemy"` (default) or `"caster"`. With `"caster"` the entry's `target` is `caster`: a trigger the
  caster casts on itself or on the ground around it (an area), with the enemy still the measuring actor.
- `applied_on`: `"enemy"` (default) or `"caster"`: the unit on which the trigger aura (cast by the caster) is read
  1000 ms after the trigger; its absence voids the trial.
- `caster_relocate` (`[dx, dy]`) with `relocated_yd` (`[least, most]`), both or neither: after the trigger has landed
  the caster moves by `[dx, dy]` yards (an area it left stays where it was cast) and the enemy's `distance_2d` to it
  is read; outside `relocated_yd` the trial is void. The applied read and the enemy's ability cast follow the move.

Venomancer: Shadra's Lair 804978 `lair_into` (enemy outside, aura read on the caster), `lair_out` (enemy inside, the
caster moved out) and `lair_inside` (both inside, the cast goes), an enemy Venomancer's Serpent's Fang 800946.
