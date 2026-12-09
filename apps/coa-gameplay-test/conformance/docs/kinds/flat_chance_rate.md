# Flat chance rate (`behaviour_metric_delta`, `kind: "flat_chance_rate"`, ADR 1012, provisional)

ADR 1012 has a provisional number and is renumbered at merge (guide 14.4).

A flat chance per trial ("Periodic damage dealt by Hex of Malice now has a 20% chance to collect a Spirit") whose
trial is not a landed hit of a cast trigger, so a `procs` entry cannot count it: a periodic tick only, an effective
self heal, or an owned creature's own attack. The scenario repeats a cycle around a real `trigger_spell` cast and
counts `trial` and `event` reads, before `talents` (default `spell`) are learned and after:

- `unlearned`: `unlearned_cycles` cycles, the control: any event alerts, and fewer than 50 pooled trials is
  `insufficient_trials`;
- `treatment`: `cycles` cycles, judged on the events over the trials (`events_per_proc` events per proc).

A cycle follows `layout`, a list of `{"do": ...}` steps: `trigger` (the `caster_health_pct` and `attempt_auras`
fixtures, the power and cooldown fixtures, the cast at `trigger_target`, a wait of `wait_ms`, then with
`stop_trigger_aura` the trigger aura removed from the dummy), `setup` (optional `auras` set before the cast in the
same format as `attempt_auras`, optional `restore_charges: true` to refill `setup.spell` charges before each setup
cast, a real `setup` cast every `setup.every` cycles, then `wait_ms`, optional `verify_aura: true` to read
`setup.spell`'s aura on `setup.target` after the setup wait and void the arm if not `1`, and optional `stop_aura: true`
to remove `setup.spell` from `setup.target` at the end of each cycle after `end` reads; `stop_aura`, `restore_charges`
and `verify_aura` require `every: 1`), `start` and `end` (the reads of one cycle, for a counter that belongs to one
creature or a per-cycle point-in-time `aura` or `spell_charges` event), and `wait`. Without `layout` a cycle is `setup`
(with `setup_wait_ms`, when there is a setup) then `trigger` (with `cast_wait_ms`). Without `start`/`end` the reads
bracket each arm. `unlearned` may name another `setup` and creature `entry` for the control, when the treatment's
creature exists only with the talent (Viper Ward 707329).

Reads: `trial` is `spell_damage_count` (with `periodic`, `critical` and `target`), `spell_heal_count` (with `target`),
`spell_cast_count`, `owned_creature_spell_cast_count` (with `entry`), or a creature's melee count read by `entry`
alone, no `spell` (ADR 1380): `pet_melee_hits` (its landed swings: crits, glancing and plain hits) or
`pet_melee_swings` (every swing), both recorded from the attacker state updates the caster sees
(`CoAGameplayTest.cpp` `meleeOutcomesByAttacker`), for a chance per hit of a summoned creature (Pecking 570737,
War Falcon 50393); `event` is `spell_cast_count`, `spell_energize_count`, `spell_cooldown_modify_count`,
`owned_creature_summon_count` (with `entry`), `owned_creature_spell_cast_count` (with `entry`), `spell_charges` (with
`spell` and no `target`, requires `start` and `end` in `layout`; reads the caster's restored charge pool once per
stream up front, requires every segment to start strictly below the pool so a charge was spent, alerts if charges fall
between `start` and `end`, and counts restored charges `end - start`), or `aura` (with `spell` and optional `target`,
read on `target` cast by `caster` when `target` is `dummy`; requires `start` and `end` in `layout` and checks per
segment that `start == 0` and `end >= start`, returning `unmeasured` otherwise). Every cast must be
spaced by its cast time and global cooldown (`stack_chance_rate.minimum_wait_ms`), a costed cast names its power,
and the talents are never learned up front.

`also_spells` (a list of spell ids on a `spell_damage_count` trial, ADR 1450, provisional) sums the landed hits of
those spells into the trials: each is read with the trial's target and periodic filter wherever the trial is read
(`<trial label> <spell>`), and the judge adds their differences. It is for a chance that a triggered hit rolls again,
a chain: Shadowsong's Mandate 805439 rolls on every damaging critical strike, the Warden's Blade 805508 hits it
triggers included, so the trials are the Sentinel Glaive 800506 hits plus the Warden's Blade hits and the events the
Warden's Blade casts. Refused on the event, another trial metric, an empty or repeated list, the trial spell itself,
and with `charge_slots`. An entry without it is unchanged.

`critical` (a boolean on a `spell_damage_count` or `spell_heal_count` trial, ADR
[1467](../../../../../docs/adr/1467-a-flat-chance-can-be-certain-over-critical-trials.md), provisional) puts the
harness `critical` filter on every trial read, the `also_spells` reads included: with `true` the trials are the
critical hits only, for a chance that rolls on critical strikes without forcing every hit to crit. Refused on the event,
another trial metric and a non-boolean. An entry without it is unchanged.

`chance_pct: 100` with `bonus_pct` (ADR 1467, provisional) states a certain chance: a bonus that lifts a base chance to
100% (Highest Order 680771, +60% on the 40% of Shadowsong's Mandate 805439). `bonus_pct` is the stated bonus and only
sets the band: the G-19 band of the bonus (3 points for +60) bounds the treatment, judged on the pooled trials of every
part (no between-part interval: a certain rate has no spread). One trial without its event alerts; with every event
present, the Wilson 99% lower bound `n / (n + z^2)` must reach 1 minus the band, so the arm needs
`ceil(z^2 (1 - band) / band)` trials (215 for +60) and generation refuses fewer. `bonus_pct` is refused without
`chance_pct` 100 and required with it. The control arm is unchanged (no event before the talents). Natural crits
with `critical: true` end a chain that the 100% chance would otherwise repeat on every forced crit.

`charge_slots` (`{"spell", "spend", "power"}`, ADR 1447, provisional) counts restored charges of a spell with native
charges as the events, for a chance to refresh a charge (Star-Guided Arrows 524642, Trueshot 520590). The `event` is
then `spell_charges` of that spell and the layout holds one `charges` step before its `start` read: the harness
`restore_charges`, then `spend` real casts of the spell at the dummy (each after a `set_power` to `power` when given,
and a wait of its cast and global cooldown), then the step's `wait_ms`. The charge count and recovery come from
`SpellCharges.dbc` and `SpellChargesCategory.dbc` (the server reads the same tables, `AscensionClassMechanics.cpp`
`ClientSpellCharges`). Generation refuses a spell without a charge row, `spend` above the maximum or below
`trials_per_cycle`, and a window from the spent charge to the `end` read that reaches the recovery time (a natural
recovery would count as an event). The judge makes a part `unmeasured` when a cycle's `start` read is not the
maximum minus `spend` or a cycle has more trials than open slots, and alerts when a cycle restores more charges than
it had trials. An entry without `charge_slots` is unchanged.

`charge_slots.target_auras` (`[[aura, stacks], ...]`, ADR 1455, provisional) has the caster set those auras on the dummy
right before each spending cast, for a spell refused without a state on its target: Trueshot 520590 needs a Scattered
Star 804378 on the dummy (`SPELL_FAILED_TARGET_AURASTATE` 111 otherwise), while the layout's one `setup` keeps the star
for the trigger spell. Without the key the charge step is unchanged.

`charge_slots.own_trials: true` (ADR 1463, provisional) is for a spending cast whose own hit is a trial of the same
chance: a Trueshot with a Scattered Star on its target deals the star hit 804995, which may refresh the charge it just
spent before a `start` read placed after the spends (lot S runs read 2 charges where 1 was expected). The layout then
has no `trigger` and puts the `charges` step after the `start` read; the harness `restore_charges` moves to right
before that read, so the window opens at the maximum and holds the `spend` casts, each with its own trial
(`trials_per_cycle` up to `spend`). Each spend opens the slot its own hit may refill, so no trial meets a full bar.
The restored charges of a cycle are its end read less its start read plus `spend`; the judge makes a part
`unmeasured` when a start read is not the maximum, and the other checks are unchanged. `trigger_spell` names the
charge spell (it is learned, not cast). Without the key the layout rules are unchanged.

Any refused cast of the charge spell in a part (a native cast failure in the result, ADR
[1466](../../../../../docs/adr/1466-a-refused-charge-spend-is-unmeasured.md), provisional) makes the verdict
`unmeasured`: a refused spend keeps a charge that the end read would count as restored. Lot S run h08 read one restore
per cycle without the talent because every second Trueshot was refused with `SPELL_FAILED_TARGET_AURASTATE` (111).

An `aura_stacks` event (`{"metric": "aura_stacks", "spell", "reset"}`, ADR
[1598](../../../../../docs/adr/1598-flat-chance-gains-per-event.md), provisional) reads the stack count of an aura on the
caster at every `start` and `end` read, for a chance to gain a stated number of stacks of a resource aura (Cogmaster
504525: "a 50% chance to generate 3 Scrap", Scrap 801816). `events_per_proc` is the stated gain, so a gain counts as
one event. `reset` (optional, a whole stack count) has the harness `set_aura` set the aura to that count right before
every `start` read; generation refuses a reset whose gains per cycle would reach the aura's `StackAmount` cap. Per
segment the judge alerts when the stacks rise by other than a whole number of gains or by more gains than trials, and
makes the part `unmeasured` when they fall or the `end` read is at the cap. The event needs `start` and `end` in the
layout.

`amount_only: true` (ADR 1598, provisional) judges the gain, not the rate, when another entry already proves the
rate: it takes an `aura_stacks` event, one trial per cycle and a chance below 100%. Each arm then needs
`ceil(ln 0.001 / ln(1 - chance))` trials (10 at 50%), the count at which the stated chance leaves no gain with
probability below 0.001; a gain without the talents alerts, no gain with them alerts, and whole gains of the stated
amount at most one per trial are `ok` (the measured value is the stated amount). Without the key the rate is judged
as before.

`player_ratings` (a map of the player fixture's rating fields, such as `ranged_crit_rating`, to non-negative integers)
sets those ratings on the caster for both arms of every part, for a chance that a rating raises; with `streams`,
every stream's caster carries them, with the class file's `ratings` (ADR
[1465](../../../../../docs/adr/1465-every-stream-caster-keeps-the-entry-ratings.md), provisional). With it,
`rating_bonus` (`{"rating": CombatRating, "expected_pct": n, "tolerance": n}`) reads `combat_rating_bonus` of that
rating once per part, after the learns; a part whose bonus is missing or off the stated percentage points by more
than the tolerance makes the verdict `unmeasured` (the fixture is not the stated arm). The entry's `chance_pct` is
then the stated base chance plus that bonus (ADR 1048, provisional).

An `attempt_auras` item (`{"spell", "stacks", "source"}`) may add `effect` (0 to 2) and `amount` (a whole number),
together: the harness `set_aura` then sets that effect's amount before every trigger cast, so an attempt can carry a
chosen haste (a ranged haste aura's percent, for a stated Auto Shot period). `attack_time`
(`{"hand": 0..2, "expected_ms": n, "tolerance_ms": n}`) reads the caster's `attack_time_ms` of that hand on every
stream at the end of the treatment arm; a part whose read is missing or off the stated period by more than the
tolerance makes the verdict `unmeasured` (the fixture is not the stated arm), and a held period is named in the
explanation (ADR 1373, provisional).

The judge pools the parts: a Wilson interval below 10 parts, the between-part t interval from 10 parts, inside the
G-19 band of the chance (`compare.banded_rate`). Sizing is the flip-proof rule of `stack_chance_rate` (mentor M-14):
`cycles x trials_per_cycle x parts` must reach `arm_trials_needed(chance, 1, parts)`, unless `pilot`; the judge
refuses fewer measured trials. The verdict states the fixtures. Its evidence metric is `flat_chance_rate`, an event
count.

`out_of_combat_control: true` (ADR 1379) turns the control into a combat contrast, for a chance the tooltip limits
to combat ("only ... while in combat"): `talents` are learned before the control arm instead of between the arms,
and every control trigger cast is preceded by a player `.combatstop` (`Player::CombatStop` and
`RemoveMeFromThreatLists`; every caster gets `security` 2, as the scenarios that use the command do) and an assert
that the caster's `combat` reads 0, so the scenario fails when the caster is still in combat. The control still
alerts on any event, the treatment arm (in the combat its own casts keep) is judged at `chance_pct`, the control arm
is named `out_of_combat` and a held control stamps the `condition` contrast instead of `learned`. Code reading, to
check against a run: a cast at a hostile unit enters combat in `Spell::HandleLaunchPhase` before the
`OnSpellCast` hook, so a hook that tests `IsInCombat` sees combat for such a cast even right after the stop.

`ally` (`{"source": text}`, ADR
[1558](../../../../../docs/adr/1558-a-flat-chance-can-count-a-grouped-allys-swings.md), provisional) is for a chance
that the caster's aura gives its allies ("allies within 10 yds of you have a 5% chance to trigger a Sound of War on any
damage dealt", Hero's March 801774): every stream adds an ally player with the caster's class, race, level, ratings and
weapons (`ally`, `ally1`, ...), moved onto its caster's place (asserted within 0.5 yd of the caster and at the dummy
distance from the own dummy). A layout step `{"do": "ally_attack", "wait_ms": n}` has every ally auto attack its own
dummy for `n` ms and stop. A read with `"actor": "ally"` is that ally's own count; the trial is then
`melee_damage_count` (the ally's damaging swings, no other key) or any trial metric, and the event any event metric
but `aura` and `spell_charges`. The contrast is the group: in the control arm every ally stays outside any group, and
between the arms each ally joins its own caster's group (harness `group`), so the control is named `ungrouped` and a
held control stamps the `condition` contrast. `talents` must be empty; `out_of_combat_control`, `charge_slots`,
`rating_bonus` and `also_spells` are refused, and so is a single stream (the ally rides the stream placement). With
more than 8 players the scenario takes schema 2. Generation also asserts no damage of the trigger spells by an ally on
another stream's dummy. The ally option needs the ally's trial and an `ally_attack` step, and neither exists without it;
an entry without `ally` is unchanged. Guardian Hero's March 801774 `ally_sow_rate`: each 15500 ms cycle casts Hero's
March, the allies swing from 1000 to 14500 ms after the cast (803524 leaves with 801774 at 15000 ms,
`AscensionGuardianCompletion.cpp`), 6144 trials per run.

`spare` (`{"gap_yd": g, "radius_yd": r, "source": text}`, 0 < g < r, ADR
[1670](../../../../../docs/adr/1670-a-flat-chance-can-read-its-event-on-a-spare-creature.md), provisional) is for a
chance whose event lands on another enemy than the trial's target, a copy of an aura on a unit near it: every stream
adds a creature `spare` (`spare1`, ...), a copy of its dummy `g` yd from it along -x on the dummy line (harness `dx`),
inside the radius `r` that `source` cites. The event must then be `{"metric": "aura", "spell", "target": "spare"}`:
the caster's aura on the stream's spare, read at each cycle `start` and `end` (the `aura` segment rules hold:
`start == 0`), and removed from the spare at the end of each cycle (harness `set_aura` 0), after the setup's
`stop_aura`. The distance from every caster to its spare is asserted (0.5 yd); with streams, no damage of the trigger
spells from one stream on another stream's spare is asserted, and the spare's gap counts against the spacing (the
spacing less `g` must exceed `reach_yd` plus two 2 yd combat reaches). Refused: a spare read without the option, the
option without that event, `ally`, and more than 16 creatures. An entry without `spare` is unchanged.
Stormbringer: Lightning Rod 300609 (claims 20 and 21): a real Volt 501409 on the primary each cycle (verified), a
Forked Lightning 582304 at it, the Volt copy read on the spare 3 yd away (Lightning Rod spread radius 8 yd);
`spread_rate_static0` (Thunder Ward 800098 held, Static 0, 15%) and `spread_rate_static100` (Static 100, 90%).

## Streams

`streams` (default 1) runs that many independent copies of the design in one scenario, so a part gathers that many
times the trials in the same game time. Stream 0 is `caster` and `dummy`, stream k is `casterk` and `dummyk`. Every
cast, fixture and read of a stream names its own caster and dummy by id; waits are shared, so every stream keeps the
single-stream timing. Each stream has its own unlearned control arm and learns the talents between the arms. The
reads are per stream and summed per part; the sizing rule, the band and the judge are unchanged, only the trials
per part are multiplied by `streams`, so `cycles` (or the arm `trials`) shrink by that factor for the same totals.

The scenario stands at the flat, open, dry ground of `STREAM_LOCATION` (map 1, the Shimmering Flats, z -58.75
over the whole 116 x 43 yd box, no model or liquid; checked with the server map and vmap data), facing +y.
The dummies are 100 / (`streams` - 1) yd apart along x (the creature `distance` limit is 100 yd); each caster is
moved by `relocate` steps to `dummy_distance` yd (default 3) in front of its own dummy. Nobody is grouped.

A multi-stream entry must declare `isolation`: `reach_yd` (the largest radius, chain or splash reach of any spell
involved, from a stream's caster or dummy), `source` (why, from the DBC and the code) and `wards`, one item per
owned creature that attacks on its own: `entries`, `within_yd` (its largest distance from its owner), `reach_yd`
(its attack reach), `combat_reach_yd` (a bound on its own combat reach) and `spells` (its damage spells, read per
ward guid). Generation refuses an entry whose spacing is not beyond `reach_yd` plus two 2 yd combat reaches, or
whose ward, at `within_yd` from its owner, could come within its reach plus both combat reaches of another dummy.

Asserted in the scenario (harness assertions, min and max, so a breach fails the run), and judged again by the
verdict (`isolation` in the model: a damage or heal read across streams outside its bounds alerts, a placement
read outside its bounds or any missing read is `unmeasured`):
- the ground height and z of every caster and dummy (z -58.75 plus or minus 0.5), their combat reaches (at most
  2 yd) and the distance from every caster to every dummy (plus or minus 0.5 yd);
- every ward entry: no owned ward farther than `within_yd` from its owner, at every cycle end read while the ward
  lives (or after every cycle for a layout without per-cycle reads);
- ward `spells`: the current ward's damage on every other dummy is 0, read at every cycle end read, or before
  every setup recast and at the end when the layout has no per-cycle reads;
- at the end, per dummy, no damage from any other stream's caster with the trigger, the spells it triggers in the
  DBC and the trial spell, read by the dummy's owner with `caster`; for a heal trial, no heal on any other stream's
  caster.

The harness has no read of every ward guid of an entry across its lifetimes: a ward's hits are read while it lives
(the last seconds of a Serpent Ward's life after the end read, and Mass Serpent Wards, of which several can live at
once, rest on the asserted placement).

Witch Doctor: Darkspear Traditionalist 503707, Hexfire Mass 807450 and Berserking 705925 (one Hex of Malice tick per
cycle, the Hex removed after 3500 ms), Mojo Madness 705871 and Loa Spirits 804620 and 807904 (a Loa's Brew self heal
at 30% health), Voodoo Fire 802262 and 803846 and Spirit Striker 806286 (one Serpent Ward per cycle, its attacks the
trials), Viper Ward 707329 (one Viper Ward per cycle, a plain Serpent Ward in the control; `viper_rating_rate` at 280
ranged critical strike rating, one stream), Overflowing Juju 705844 (the five Shadow Puppet 802745 hits of one Shadow
Puppets cast per cycle). Streams: 8 for 503707, 705844 and the three heal entries; 4 for 705925 and the three Voodoo
Fire entries (a Serpent Ward 3 yd in front of a caster 25 yd from its dummy); 3 for 807450 and 707329 (a ward at the
dummy itself).
