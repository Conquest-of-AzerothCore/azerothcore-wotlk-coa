# Behaviour scenarios

A `behaviours` entry of the class file is a passive whose tooltip states a behaviour in **prose**, with no `$`
token: "2 additional enemies," "an additional copy," "doubles the healing," "always triggers," "refreshes the
duration." Phase 2's design explicitly parked these as a non-goal of the token method (ADR 0011). This section
crosses that line on purpose, for a bounded, named list of spells, and never becomes a general prose parser.

The expected value is still DBC-derived: it is the literal number or count written in `Description[enUS]`, quoted
verbatim in the scenario's `rule`, never invented or rounded to "look right." Every `Expectation` built from a
`behaviours` entry uses a check name distinct from `effect_value`/`aura_amount`/`passive_delta`, so a reader of
`verdicts.json` can always tell a prose-sourced result from a token-sourced one, even though both ultimately
produce the same status vocabulary (`ok`, `alert`, `unmodelled`, `measured`, `ambiguous_tooltip`,
`insufficient_trials`, `unmeasured`; no new status is invented):

| Check | Claim |
|---|---|
| `behaviour_count` | a count ("N additional targets," "an additional copy" = +1, summon counts) |
| `behaviour_ratio` | a ratio ("doubles the healing" = x2, "twice the damage" = x2) |
| `behaviour_duration` | a duration refresh or reduction |
| `behaviour_duration_ratio` | a duration reduction on a mechanic the engine's own generic `SPELL_AURA_MECHANIC_DURATION_MOD` consumer applies, read off a named vehicle spell cast at the caster rather than off a forced crit |
| `behaviour_trigger` | a scripted "always fires" claim not reachable through `triggers.py`'s native `EffectTriggerSpell` path |
| `behaviour_metric_delta` | a passive whose change is read through a harness metric already used elsewhere in the scenario (`owned_creature_count`, `aura_amount`, `power`, ...) around a named active spell, judged by exact equality rather than a tolerance band |
| `behaviour_duration_refresh` | a passive that resets a named aura's remaining duration back to (near) its own DBC maximum when a named breaker spell is cast at a gating condition, with the same with/without-the-passive check every other `behaviours` kind applies |
| `behaviour_ratio` (`kind: "health_ratio"`) | a ratio conditional on the caster's own health, read at several health percentages in one scenario |
| `behaviour_crit_guarantee` (`kind: "crit_guarantee"`) | "this is guaranteed to critically strike against" a named creature type: every triggered hit of a named spell logged against an in-type creature fixture must be critical |
| `behaviour_aura_grant` (`kind: "aura_grant"`) | "and granting an Oath"-shaped claims: a single cast of a named ability must grant a named aura and increase a named stacking aura's `aura_stacks` by exactly 1, judged by exact equality (no tolerated band: an integer stack delta has no near-miss) |
| `behaviour_oath_consumption` (`kind: "oath_consumption"`) | "Consumes your Oaths, dealing additional damage/healing for each consumed"-shaped claims: a deterministic damage/healing formula metric is read before and after fixturing one Oath aura to the caster (no cast), then the trigger spell is actually cast once and the Oath's own `aura_stacks` is read afterward (must be 0, consumed) |
| `behaviour_oath_consumption_removal` (`kind: "oath_consumption_removal"`) | "Consumes your Oaths, dealing additional damage for each consumed"-shaped claims whose own ability bakes the bonus into its own aura's script value at cast time and consumes the Oaths only when that aura is later removed: one or more Oath auras are fixtured, each one's own `aura_amount` is read, the trigger spell is cast once, its own aura's `aura_script_value` is read shortly after (must equal the summed `aura_amount` readings) while every Oath's `aura_stacks` must still read 1, then after the aura expires naturally every Oath's `aura_stacks` must read 0 |
| `behaviour_charge_recharge` | a native spell-charge count ("N Charges") and its recharge interval ("T sec recharge"), proven by spending every charge one cast at a time, confirming an over-cast attempt is refused, and bracketing the recharge window at a tolerance |
| `behaviour_cast_gate` | a cast-attempt gate on the target's own `TargetAuraState`, and an optional bypass of that gate by a second, named spell's own ability-ignore-aurastate effect |
| `behaviour_cast_condition` (`kind: "cast_state"`) | "Usable while feared."-shaped claims: a spell allowed in a caster state that refuses a control spell |
| `behaviour_immunity` (`kind: "immunity"`) | "granting immunity to fear ... effects": each named effect lands before the cast and none lands after it |
| `behaviour_threat_slope` (`kind: "threat_slope"`) | "High Threat" damage: threat per point of damage of one landed hit, the flat `SPELL_EFFECT_THREAT` amount taken out |
| `behaviour_event_delay` (`kind: "event_delay"`) | "After a short delay": the time from a cast to the delayed cast of another spell, read from event stamps |
| `behaviour_dispel_count` (`kind: "dispel_count"`) | a cast that dispels a stated number of effects per dispel type from an ally, counted per cast against a control arm |
| `behaviour_metric_delta` (`kind: "dispel_removal"`) | a dispel/cleanse active that removes a named debuff aura from a target (self or a grouped ally) the moment it is cast, read as the generic `aura` metric going from present to absent |
| `behaviour_metric_delta` (`kind: "aura_presence"`) | an active that grants an arbitrary metric's "present" state (an aura, a water-walk flag, ...) on a target (self or a grouped ally) the moment it is cast, read going from absent to present |
| `behaviour_taken_hit` (`kind: "taken_hit"`) | a hit the caster takes: a striker's fixed-damage spell, its absorbed amount, absorbed share or delayed debt read from the damage logs the caster receives |
| `behaviour_threat_redirect` (`kind: "threat_redirect"`) | "threat generated by your allies is redirected to you": the dummy's threat on a grouped ally and on the caster around the ally's attack |
| `hit_mean` (`kind: "script_hit"`) | the amount of a hit a class script casts on an event, read from the tooltip of the spell that states it, with a control arm that counts no hit |
| `behaviour_immunity` (`kind: "charm_immunity"`) | immunity to a charm: a real charm cast by the dummy at the caster, without and with the immunity, read inside the charm, removed and cleaned up after each read |
| `behaviour_taken_outcome` (`kind: "taken_outcome"`) | a changed chance of an outcome of melee attacks the caster takes ("your chance to parry is increased by"): the outcome rate of incoming swings with and without an aura |

Every `Expectation.rule` of these checks starts with the literal prefix `prose: ` followed by the quoted
`Description[enUS]` fragment that states the number, e.g.
`prose: "strikes 2 additional enemies near the primary target" (525024)`. This is the one thing that must never be
skipped: it is what keeps a behaviour `ok` honestly distinguishable from a token `ok` if anyone audits later.

| Field | Content |
|---|---|
| `spell`, `name` | the passive and its `SpellName[enUS]` |
| `kind` | `count`, `ratio`, `duration`, `duration_ratio`, `duration_refresh`, `trigger`, `spread`, `metric_delta`, `health_ratio`, `crit_guarantee`, `aura_grant`, `oath_consumption`, `oath_consumption_removal`, `cast_gate`, `cast_condition`, `dispel_removal` or `aura_presence`: which scenario builder and judge rule apply |
| `quote` | the exact prose fragment of `Description[enUS]`, checked to be a substring at generation time |
| `expected` | the number, ratio or duration the quote states (not used by `health_ratio`, which states its ratios in `levels` instead, one per health percentage, or by `duration`, which states its milliseconds in `expected_ms` instead) |
| `variant` | optional; disambiguates the generated manifest key (`conformance.add_behaviour`) when a class legitimately needs more than one `behaviours` entry on the same `spell` id, e.g. a tooltip that makes two independently checkable claims about the same passive (magnitude, then an interaction with another buff). Defaults to `''`, which reproduces the pre-`variant` key exactly, so every existing entry is unaffected. |
| `gameplay_clock` | `dispel_removal` only, optional, `'real'` when set; omit for a clause with no clock dependency. Threaded into every `Expectation.model` the entry builds; `compare.judge_expectation` reports `unmeasured` instead of judging the measured values when the recorded run's own clock (read from the case's `summary.json`) does not match, so a default simulated-clock run of a clock-sensitive clause (ADR 0060) is never mistaken for a regression of a real-clock-confirmed `ok`. Conformance scenarios are always exploratory files, so `batch.py --real-pace-rerun` never reaches them; `--gameplay-clock real` for the whole run is the only way to exercise such a clause. |
| kind-specific fields | `count`: `target_rank` (the active spell cast), `radius` and `radius_reason` (the source citation that grounds the fixture placement, never a guessed distance), `metric` (`spell_damage_count`, the default, for a spell with a school-damage effect, or `aura` for a spell whose own effect is not damage, such as a silence); `ratio`: `targets`, a list of `[rank_id, name]` pairs; `spread`: `seed_spell` (cast on the primary dummy to install the aura the passive must copy), `aura_spell` (the aura id measured on every extra dummy), `target_rank` (the active whose damage triggers the copy), `radius`/`radius_reason`; `trigger`: `shield_aura` (the absorb aura that must be fully consumed), `trigger_spell` (the spell the break casts), `breaker_spell` (a spell of the absorb's own school that the striker casts directly at the caster to deplete it deterministically), `striker_entry` (a creature template entry to cast it from), `break_timeout_ms` (how long to wait for the aura to clear once the breaker spell lands, default 3000); `metric_delta`: `trigger_spell` (the active spell cast to create the measurable state, learned once up front since it is not otherwise granted to the reference character), `metric`/`fields` (the harness metric and its query fields, e.g. `owned_creature_count`/`{"entry": ...}`, `aura_amount`/`{"spell": ..., "effect": ...}` or `power`/`{"power": <type>}`), `before_expected` (the DBC-derived baseline value asserted on the "before" measurement), `wait_ms` (settle time after the cast before measuring, default 3000), `expire_ms` (wait after the learn before the second cast, long enough for the first cast's effect to fully expire so it cannot contaminate the second measurement, default 20500), `target` (`"caster"`, the default, or `"dummy"` for a trigger spell that needs a hostile target, such as a periodic-damage spell; adds the stock creature fixture only when set to `"dummy"`), `disable_regeneration` (default `false`; `true` sets `allow_regeneration: false` on the player fixture, for a `power` metric whose resource type regenerates on its own — a resource pool's passive regen (confirmed empirically: Energy regenerated ~10/sec of real time during the cast-and-wait window, contaminating both the "before" and "after" absolute reads by the same roughly-equal amount, even though it cancels out of the delta) would otherwise make the check's required exact-equality baseline nondeterministic, since the exact regen gained during a fixed wait is itself a live-timing read, not a DBC-derived constant); `setup_casts` (default `()`, an empty tuple reproduces every existing entry's generated scenario byte-for-byte): spell ids cast at `target` immediately before each timed `trigger_spell` cast, in both phases, each preceded by its own power/cooldown/`required_aura_steps` fixtures exactly as `trigger_spell` itself gets them, with `trigger_spell`'s own power re-asserted afterwards so a setup cast's cost never starves the timed cast that follows it — for a passive whose condition needs a second, independent spell's effect already present on the target when `trigger_spell` is cast (Transcending Strikes 804897 needs the caster's own Blade of Faith 803872 on the target before Divine Force 806153 is cast); setup_only_after` (default `false`, omitting it reproduces every existing entry's generated scenario byte-for-byte): when `true`, the gate spell (`gate_spell` or `spell`) is learned once at the very start instead of between phases, and `setup_casts` are cast only in the "after" phase, never the "before" one — for a clause whose trigger spell's effect is gated on a *second*, independent condition (a target's own debuff) rather than on the passive itself, so the passive must stay known throughout while the other condition is the one phase-dependent variable (Transcending Strikes 804897's "target_gate" variant: 804897 known in both phases, Blade of Faith 803872 withheld from the dummy in the first phase and cast on it in the second, isolating the clause's "when used on enemies affected by Blade of Faith" half from the already-proven "while 804897 is known" half); requires a non-empty `setup_casts` (ADR 0058); `setup_wait_ms` (default 0, which adds no step): a wait after each setup cast, for setup casts of one spell that the global cooldown would otherwise refuse (Tyr's Blessing 705285: four Condemn 804906 casts 1500 ms apart before the timed fifth, ADR 0144); `setup_actor_aura` (default `None`, omitting it reproduces every existing entry's generated scenario byte-for-byte): a spell id applied to the caster with the existing `set_aura` action (1 stack) at the very start of each `cast_steps()` call, in both the "before" and "after" phase, for a passive whose tooltip claims an interaction with a second, independently-learnable buff that must already be present when `trigger_spell` is cast and stay present through the wait (Whirling Tempest 300504's "stacks with Courage" clause needs Courage 707754 active in both phases so the delta reflects the two auras together, not 300504 alone); `cast_in_before` (default `true`, omitting it reproduces every pre-round10 entry's generated scenario byte-for-byte): `false` skips the "before" phase's own `reset_cooldown`/mana-fixture/`cast`/`wait` steps (while still applying `setup_actor_aura`), for a `trigger_spell == spell` entry whose own cast is what the clause measures, so the baseline must not already include it (Crusader's Presence 562302's mounted-speed clause: the "before" reading is the mount alone, the "after" reading is the mount plus an actual 562302 cast); `gate_spell` (default `None`, omitting it reproduces every existing entry's generated scenario byte-for-byte): learned between the "before" and "after" cast in place of `spell`, for a passive that is never itself learnable because the server only ever casts it internally on another aura's apply hook, so the real known/unknown toggle belongs to a different, parent spell (Whirling Tempest 301340's own slow immunity is gated on `player->HasAura(300504)`, the parent passive, not on 301340 itself being learned); `duration_refresh`: `target_aura` (the aura whose `aura_duration_ms` is read before and after the breaker cast), `gating_aura`/`gating_stacks` (the stack-gated aura and the stack count the breaker's own code checks, held fixed in both phases since the passive's presence is the axis under test here, not the stack threshold), `apply_spell` (cast at the creature fixture to apply `target_aura`), `breaker_spell` (cast afterwards; refreshes `target_aura` only when the passive is known and `gating_aura` has at least `gating_stacks`), `decay_ms` (wait between the apply and the breaker cast, default 4000), `refresh_margin_ms` (how close to the DBC's own full duration the "with" phase's refreshed reading must land, default 500); `health_ratio`: `probe_spell` (a magic-school spell not exempted from damage-taken modifiers, fed to `script_spell_damage_taken` as a stand-in hit), `levels` (a list of `[health_pct, expected_ratio]` pairs, one `Expectation` per pair); `duration`: `target_aura` (the aura whose `aura_duration_ms` is read before and after one forced melee crit), `expected_ms` (the milliseconds the quote states, added on top of the one swing interval that elapses naturally), `debt_aura` (the real absorb aura that must carry a nonzero debt amount before the crit, so the forcing fixture exercises the real damage-absorb hook instead of a bare `set_aura`), `breaker_spell`/`striker_entry` (the spell and creature template entry that deplete `debt_aura` deterministically before the measured crit), `mechanism_file`/`override_file`/`reduce_function` (free text naming the server source file that resets the duration, the file that overrides the aura's periodic base points, and the function whose early-removal branch the debt fixture must avoid triggering for the wrong reason — generated into the scenario's own `contract` field, so each class supplies its own instead of the builder hardcoding one class's names); `duration_ratio`: `vehicle_spell` (a stock, non-class spell whose own mechanic the passive's `SPELL_AURA_MECHANIC_DURATION_MOD` effect targets, cast by a striker at the caster once before and once after the passive is learned), `striker_entry` (a creature template entry, default 36); `crit_guarantee`: `trial_spell` (the spell whose landed hits are measured), `target_entry` (a `creature_template` entry of the claimed type, overriding the shared dummy), `target_type`/`target_type_name` (the `creature_template.type` value and its name, both documentation only — never read back by the code, so a mismatch cannot silently pass), `attempts` (auto-attack swings, default 100), `minimum_events` (default 5; fewer triggered hits of `trial_spell` than this reports `insufficient_trials` instead of judging a ratio); `aura_grant`: `trigger_spell` (the ability cast once), `oath_aura` (the specific aura it must apply, read via the `aura` metric after the cast), `chain_aura` (the stacking aura whose `aura_stacks` is read before and after the cast, default 704576, the Templar's Oath Chain); `oath_consumption`: `trigger_spell` (the Breaker ability cast once to prove consumption), `oath_spell` (the Oath aura fixtured to 1 stack with `set_aura`, no cast, between the "before" and "after" formula reads), `relation` (`"ratio"`, for a `SPELLMOD_PCT` modifier, multiplying the "before" reading, or `"flat"`, for a `SPELLMOD_FLAT` one, added to it), `expected` (the ratio or flat delta the Oath's own registered `Player::m_spellMods` entry/entries produce — ground-truthed with the harness's own `spell_modifier` metric, base 1000, against the live op, never hand-derived from raw `Spell.dbc` `EffectBasePoints`, since `SpellEffectInfo::CalcValue`'s `DieSides == 1` roll adds +1, not +0), `metric` (`"spell_damage_done"` or `"spell_healing_done"`), `effect` (the formula's own effect index, default 0), `periodic` (default `false`; `true` reads the formula's `DOT`/`SPELLMOD_DOT` path instead of the direct-damage/`SPELLMOD_DAMAGE` one, for a spell whose own effect is `SPELL_AURA_PERIODIC_DAMAGE`), `target` (default `"dummy"`; `"caster"` for a self-targeted heal); `oath_consumption_removal`: `trigger_spell` (the ability cast once, whose own aura both bakes the bonus and later removes the Oaths), `oath_spells` (a list of Oath aura ids fixtured to 1 stack each with `set_aura`, no cast, before the trigger is cast; more than one proves "for each consumed" sums across different Oath types rather than special-casing a single id), `oath_effect` (the Oath's own `AuraEffect` index summed by the trigger's script, default 2), `settle_ms` (wait after the cast before reading the trigger's own `aura_script_value` and the Oaths' `aura_stacks`, default 500, kept well inside the trigger's own DBC duration), `expire_margin_ms` (added on top of the trigger's own remaining duration before the final `aura_stacks` read, so the wait reliably outlasts natural expiry, default 1500); `cast_gate`: `bypass_spell`/`bypass_name`/`bypass_quote` (a second spell cast on the caster between the "blocked" and "allowed" attempts, whose own tooltip clause is proven by a third attempt made with it active and the target fixture untouched); `cast_condition`: `condition` (`"outdoors"` or `"mounted"`, which caster-state setup pair to apply) and `blocked_result` (the `SpellCastResult` the quote's restriction is expected to fail with when the condition is unmet); `cast_combat`: no extra fields beyond `spell`/`name`/`quote` - the setup (attack a dummy, kill the ally fixture) is fixed, since the only modelled shape so far is a spell whose only effect targets a dead ally |

`behaviours.py`'s `behaviour_scenario(class_file, entry)` dispatches on `kind` to a scenario builder shaped like
`passives.passive_scenario` (base steps, measure "before," `learn`, measure "after"), with a kind-specific measure
step instead of a stat-sheet read. `conformance.py generate --behaviour <spell>` selects one or more entries by
spell id; with no filter, every class behaviour entry is generated.

### Target-count scenarios (`behaviour_count`)

The scenario places `expected + 1` creature fixtures (one "primary," `expected` "extra") along the caster's fixed
spawn axis, the primary at 3 yards and the extras spread within `radius` yards of the primary (the harness places
every creature fixture at `owner position + (distance, 0, 0)`, `CoAGameplayTest.cpp` `CreateTargets`, so creatures
at different `distance` values share the same line). It learns `target_rank` once up front, before the first
cast (matching the pattern `hits.py` and `values.py` already use for their own cast targets, since the reference
character is created directly at level 60 and a cast of an unlearned spell is silently dropped by
`HandleCastSpellOpcode` rather than failing loudly), then casts it at the primary `repeats`
times (5, "ever hit at least once" per dummy rather than a single-cast snapshot, since neither this package nor a
probe established that the harness's AoE or chain targeting hits every dummy in range on one cast), measures
`spell_damage_count {spell, target}` per dummy (or, for an entry whose `metric` is `aura`, `aura {spell, caster}`
read on the dummy itself, for a target spell whose own effect is not a school-damage hit), learns the passive,
repeats the casts and the measurement. The scenario offers `expected + 1` extra dummies inside the radius
(`behaviours.COUNT_HEADROOM`, model `headroom` 1), so a server that reaches one target too many is seen. The judge
(`compare.behaviour_count_verdict`) counts, among the extra dummies only, how many were hit before the learn and
how many were newly hit after (`after - before > 0`), then compares that count with `expected` exactly
(`compare.exact_count_verdict`, ADR 0124): one target too few or too many is an `alert`; `unmeasured` when an extra
dummy was already hit before the learn (the before phase is the negative arm), since the delta cannot then be
isolated. For a `spell_damage_count` entry the judged phase also reads every dummy after every cast (model
`per_cast`); the judge then counts, for each cast that hit the primary dummy, the extra dummies that cast hit, and
judges the widest cast (`compare.per_cast_count_verdict`), since a melee chain's in-front filter or an aura the
casts themselves grant can move the targets between casts. A `fixed_count` entry (Holy Cleave 573049) names
`clear_auras`, set to 0 stacks before every cast: Holy Cleave's own Oath 804903 adds a jump target
(`SPELLMOD_JUMP_TARGETS`) to the next cast, which the per-cast reads showed as [1, 2] before the Oath was cleared.
A matching count from a scenario without a candidate beyond the stated number (model `headroom` 0 or absent) is
`insufficient_trials`: a server reaching more would read the same. An ally-heal-breadth entry
(`kind: "ally_heal_breadth"`) states every offered ally (model `all_offered`), so its match is judged.

A `fixed_count` entry may set `pull_reads`: every dummy's `distance_2d` to the caster is read before the casts and
after them, and the verdict is an `alert` unless each dummy inside the radius ends at least 1 yd closer and the one
beyond it moves less than 0.5 yd (ADR 0186). Templar Rituals 520534 pulls the dummies at 3.75, 7.5 and 11.25 yd to
0, 0 and 1.23 yd, and leaves the one at 20 yd in place, after one Righteous Tempest. `push_reads` (ADR 0736) is its
mirror for a knockback: the same reads, and each dummy inside the radius must end at least 1 yd farther (model
`push`); the two are exclusive and both need the far dummy. Witch Hunter: Repulse 680273 `knockback`.

`cast_power` (on `hit_ratio`, `taken_hit` and `metric_delta`) sets the caster's power to that value before each cast
in place of the plain cost, for a channel that also drains power per second (ADR 0187): at exactly its 15 cost,
Testament of Fortitude 500678 ends at its first drain and never heals. With 100 Energy its heal reads 5% of the maximum
health (108 of 2173, 217 under +100% health), its first tick lands between 950 and 1050 ms, and a Holy strike under it
reads 550 against 1100.

### Healing-ratio scenarios (`behaviour_ratio`)

Each `targets` entry is either a 2-element `[rank_id, name]` (method `"cast"`, the default) or a 3-element
`[rank_id, name, {"method": "effect_value" | "taken", ...}]`. A `"cast"` target is cast at the caster, then measured
with `spell_healing_done {spell, target: caster}`, for each phase: `spell_healing_done` calls
`Unit::SpellHealingBonusDone`, the *caster*-side healing-bonus multiplier (`SpellPctHealingModsDone` and the
caster's own fixed-bonus auras), so this method only sees a passive that augments the healer's own output. An
`"effect_value"` target is never cast at all — it is measured directly with `spell_effect_value {spell, effect}`
before and after the passive is learned, for a doubling that is fully determined by the target spell's own
`SpellEffectInfo::CalcValue` (a `SPELLMOD_EFFECT1`-style percent modifier applied while computing the effect's
amount) rather than by anything that shows up only once the spell is cast and ticks. A `"taken"` target is cast at
the caster like `"cast"`, but measured with `spell_healing_taken {spell, target: caster}`, which calls
`Unit::SpellHealingBonusTaken` on the target instead: the *target*-side multiplier (`SPELL_AURA_MOD_HEALING_RECEIVED`
and the other taken-side healing auras) that `spell_healing_done` cannot see, because `SpellHealingBonusDone` never
reads a taken-side aura of the healed unit. All three methods feed the same `Expectation` shape
(`before_label`/`after_label`/`expected`/`quote`/`target_name`), so the judge below needs no per-method branch. The
judge (`compare.behaviour_ratio_verdict`)
computes `ratio = after / before` for reporting, but judges the *delta* (`after - before`) against the delta the
expected ratio implies (`before * (expected_ratio - 1)`), on the metric's own scale rather than the ratio scale:
`ok` when `|delta - expected_delta| <= max(1, 0.5% of |expected_delta|)`, with the same zero-vs-nonzero guard as
`behaviour_count` (a measured delta of exactly 0 against a nonzero expected delta is always `alert`); `unmeasured`
when the before measurement is 0 or less, since a ratio needs a positive baseline.

### Aura-spread scenarios (`behaviour_count`, `kind: "spread"`)

`target_count_scenario`'s `aura` metric always reads the *cast* spell's own aura, which does not fit a passive
whose claim is that a different active's damage copies a *pre-existing, independent* aura onto a nearby target
(Holy Tempest 301339: Righteous Tempest's damage spreads Condemn, not Righteous Tempest's own aura). `behaviours.py`
adds a second, additive builder for this shape rather than overloading `TargetCountSpec`'s contract: `AuraSpreadSpec`
names `seed_spell` (cast on the primary dummy before each `target_rank` cast, to install the aura that must spread),
`aura_spell` (the aura id measured on every extra dummy; usually the same spell as `seed_spell`) and `target_rank`
(the active whose damage triggers the copy) separately. `aura_spread_scenario` learns both `seed_spell` and
`target_rank` once (talent-chain ranks this deep are not granted by the reference character automatically, unlike
some lower active ranks reused by other `behaviours` entries), then per phase and per repeat: casts `seed_spell` at
the primary dummy, waits past its cast time, waits one explicit global-cooldown interval, casts `target_rank` (no
explicit target: its own implicit targeting is "nearby enemies"), and waits its full periodic-buff duration
(`Records.duration_ms(target_rank)`) before the next repeat. It then measures `aura {aura_spell, caster}` on every
extra dummy only, never re-measuring the primary (its own copy of `seed_spell`'s aura is a setup fact, not part of
the behaviour under judgment). The resulting `Expectation` is shaped exactly like `target_count_scenario`'s, so
`compare.behaviour_count_verdict` judges it: `alert` on a count other than `expected` (the absent-effect case this
check exists to catch), `unmeasured` when an extra dummy already carries the aura before the passive is learned.
The scenario offers no dummy beyond `expected` (model `headroom` 0): `SpreadCondemn` copies Condemn to the next
dummy not yet afflicted on every Righteous Tempest hit, so a further dummy would also be afflicted by a correct
server over one cast. A matching count is therefore `insufficient_trials`, not `ok`, until a scenario can show
that one extra dummy stays clear.

`first_tick: true` reads the spread after one damaging hit instead (ADR 0150). Each phase seeds once, casts
`target_rank` once and reads every extra dummy half a period after its first tick, before the second; the before
phase then waits out the periodic buff, so no tick of its cast reaches the after phase. The scenario offers
`expected + 1` extra dummies (model `headroom` 1), all placed beyond the reach of the periodic trigger's own radius
(`SPREAD_CLEARANCE_YD` past it) and within `radius` of the primary dummy, so only the primary is hit and every
copy comes from its hit: one copy on one of two dummies is `ok`, a copy on both is an `alert`. Holy Tempest 301339
reads 1 of 2 after the first tick of Righteous Tempest 807274 (570205, 5 yd).

An optional `force_crit` (`melee`, `spell` or `ranged`, not with `first_tick`) gives the caster that crit rating at
100000, places the primary dummy at `target_rank`'s cast distance and casts `target_rank` at it, for a spread that
a critical hit on the struck unit triggers, with one dummy beyond the stated count inside the radius (ADR 0701).
Every critical hit of the cycle can copy the aura again, so the count holds only when one critical hit lands per
phase. Absent, the scenario is unchanged.

### Shield-break trigger scenarios (`behaviour_trigger`)

This is the first `behaviour_trigger` entry: a tooltip claim that is a scripted "always fires" cast, reachable
only from an `AfterEffectRemove`-style hook, not from `triggers.py`'s native `EffectTriggerSpell` path (that path
only recognises a cast or a swing the caster performs, `triggers.py:47-53`; here the triggering action is damage
*taken*, consumed by an absorb shield). `ShieldBreakTriggerSpec` names `shield_aura` (the absorb aura that must be
fully depleted), `trigger_spell` (the spell the break casts), `breaker_spell` (a spell of the absorb's own school,
cast directly by the striker at the caster, that reliably exceeds the absorb amount), `striker_entry` (a creature
template entry to cast it from) and `break_timeout_ms` (how long to wait for the aura to clear once the breaker
spell lands). `shield_aura`'s own `SchoolMask` decides what `breaker_spell` must be: a generic hostile creature's
melee is Physical and a `SPELL_AURA_SCHOOL_ABSORB` only intercepts its own school (confirmed empirically for
Staffguard 706583, Holy-only: a melee-only striker left its 8-second duration to expire untouched every time,
`without`/`with` elapsed consistently ~7980 ms regardless of real melee damage landing on the caster, never from
an `AURA_REMOVE_BY_ENEMY_SPELL` absorption), so a melee swing can never satisfy this check and a Holy nuke
(Smite 48123 here) must be cast directly at the caster instead. `shield_break_trigger_scenario` spawns one
"striker" fixture, then runs two phases, once without the passive known and once with it: apply `shield_aura`
fresh (`set_aura`), measure `spell_damage_count {trigger_spell, target: striker}` on the caster, have the striker
`cast` `breaker_spell` directly at the caster (the harness's own creature-cast action, bypassing AI pathing and
its timing variance entirely), wait `CAST_SETTLE_MS` (500 ms: the aura-removal callback was observed to still be
mid-flight on the very next assert without this wait, intermittently failing `the shield is fully consumed` even
though the cast had already landed), then assert `shield_aura` is fully gone (`metric: "aura", equals: 0`) within
`break_timeout_ms` (real incoming damage consuming the shield, not an expiry or a manual cancel), and measure
`spell_damage_count` again. The passive is `learn`ed between the two phases. The judge
(`compare.behaviour_trigger_verdict`) computes `without_delta` and `with_delta` (the after-minus-before
`spell_damage_count` of each phase): `ok` only when `without_delta == 0` (the damage never fires without the
passive known) **and** `with_delta >= expected` (it fires at least once, the one time the shield broke, with the
passive known); `alert` when `without_delta > 0` (the damage fires even without the passive, contradicting the
tooltip's gating) **or** `with_delta == 0` (the passive is known but the break never casts the trigger spell -
the absent-effect case this check exists to catch, since a zero effect must never read as `ok`).

### Metric-delta scenarios (`behaviour_metric_delta`)

Some prose passives change a quantity none of the shapes above fit: not a count of targets hit, not a healing
ratio, not a scripted "always fires" trigger, but a plain before/after read of a metric the harness already
exposes for other purposes (how many of a summon creature entry the caster owns, the computed amount of an
aura effect, ...). `metric_delta_scenario` learns `trigger_spell` once up front (the active spell a reference
character this deep in a talent chain is not otherwise granted, the same reason `aura_spread_scenario` learns
its own actives explicitly), casts it, waits `wait_ms`, measures `metric` with `fields` ("before"), `learn`s
the passive, waits `expire_ms` (long enough for the first cast's effect to fully expire, so a still-alive
summon or a still-ticking aura from the "before" phase cannot leak into the "after" reading), casts
`trigger_spell` again and measures again ("after"). The judge (`compare.behaviour_metric_delta_verdict`) checks
both reads by exact equality, not the shared tolerance-margin scale the other behaviour judges use: `ok` only
when `before == before_expected` **and** `after == expected`; `alert` otherwise, including when `before` alone
is wrong (an implementation that gets the delta right from a wrong baseline is still caught) and when `after`
is off by as little as one unit, since the shared margin's floor of 1 absolute unit would otherwise mask the
exact failure this check exists to catch (a modifier of +1 silently not applying). Exact equality is sound here
specifically because both metrics are deterministic integer reads taken with no combat in flight, unlike the
damage logs of real hits, which do need a tolerance band. (`melee_damage_taken`/`spell_damage_taken` are not such
logs: they return the damage-taken calculation of a fixed 1000 with no hit, so they are readbacks, ADR 0153.)
"Exact" means within `compare.METRIC_DELTA_FLOAT_TOLERANCE` (1e-5), not `compare.FLOAT_EPSILON` (1e-9): every
`metric_delta` entry before round4's Whirling Tempest checks had an integer-valued `expected`/`before_expected`
(creature counts, aura amounts, power), for which the two tolerances behave identically. **Maintenance follow-up
(round4 `trigger-lot-r4-6` review)**: a `cooldown_ms` metric read some fixed time after a cast (Transcending
Strikes 804897) bakes the harness's own per-step simulated-clock overhead into the literal
`before_expected`/`expected` constants (e.g. 116994/112994, a 120000 ms base minus a 6 ms processing delta neither
entry derives from the DBC), because `behaviour_metric_delta_verdict` compares absolute readings, not their delta;
any future change to that overhead, unrelated to 804897's own mechanism, would turn this entry `alert` with no real
regression behind it. A `metric_delta` variant judged on `(after - before)` rather than on the two absolute values
would remove this fragility for any future wait-based metric and is a reasonable addition to `compare.py`'s judge
family; not built this round, since no existing entry needed it before 804897. `run_speed_rate`
(`Unit::GetSpeedRate`, a float32 ratio of percent-based aura modifiers) is the first non-integer metric this
kind measures, and it round-trips through the wire as e.g. `1.3200000524520874` for an exact `1.32f` on the
server — a ~5e-8 IEEE-754 single-precision artifact, not a defect. 1e-5 absorbs that noise while staying four
orders of magnitude tighter than the smallest defect this family of checks is meant to catch (a non-stacking
regression reads ~0.12 off, not ~1e-7).

`target_casts_before` (ADR 0426) has the dummy cast those spells on itself right before each trigger cast (a 300 ms
settle after each), for an interrupt that needs a target casting: Heartchill 801739 interrupts the dummy's Evocation
12051 channel (`casting` reads 1 then 0, a state read its clause's cast words promise, ADR 0403) and slows it.
The same channel's school lockout reads with `school_prohibited` (`fields.school_mask`), a state read its
claim's interrupt, lockout or `for $d` duration words promise (ADR 1191): Luminary Mendicant 547214 reads Arcane locked 3000 ms and free
3475 ms after a Horusath Blast cast.

`caster_health_pct` (ADR 0423) holds the caster at that percent of the 10000 health fixture before each trigger
cast, for a heal the script applies by `ModifyHealth` with no heal event: Flesh Symbiosis 301207 reads 5000 then 5200
after one 5000 ms period with an Abomination raised. A `fixed_count` entry may set `select_primary` (ADR 0423) to
select the primary dummy before each cast, for a Command whose spell has no unit target and finds its target through
the selection (Command: Bonefreeze 504489).

`gate_settle_ms` (ADR 0320) waits that long after a `gate_timing: "start"` gate is learned, before the first read, for
a passive whose effect the server applies on its next update (Summoning Adept 92123 raises the Life Force 525004 the
Necromancer update syncs every 500 ms).

`cast_in_before` (round10, ADR 0052; default `true`, omitting it reproduces every pre-round10 entry's generated
scenario byte-for-byte) controls whether the "before" phase's `cast_steps()` call casts `trigger_spell` at all.
Every entry above this field's introduction has `trigger_spell != spec.spell`: a separate active spell whose
*own* effect a known/unknown passive changes, so casting it in both phases is required to observe that
difference. `trigger_spell == spec.spell` is also valid (an active spell whose own cast is what the clause
measures, already castable on its own without a parent passive) but then casting it in the "before" phase
would already include the effect under test, leaving no ungated baseline; `cast_in_before: false` skips the
`reset_cooldown`/mana-fixture/`cast`/`wait` steps for that one phase while still applying `setup_actor_aura`
(so a caster-state precondition like being mounted is still set up), and the "after" phase casts normally.
`setup_in_before: true` (ADR 0360) keeps the setup casts in that uncast "before" phase, so a read of a minion the
setup raises finds it in both phases: Unholy Frenzy 805029 reads the Ghoul's swing interval, cast speed and run speed
with a Ghoul raised and no cast, then with a second Ghoul raised and 805029 cast on both.
A read's `target` field that names the enemy player (with `enemy_player_race`) or the dummy brings that unit into the
scenario like a cast target does (ADR 0360): Undead: Assault 500982, a self cast, reads the caster's
`melee_crit_chance_against` an enemy player and the dummy.
`strike` (ADR 0361) has the passive striker of `taken_hit` hit the caster in each phase, after the setup casts and
before the trigger cast: the caster moves by `dx`, its health is set to `health` of `max_health`, and the striker
casts `spell` at it `count` times, `wait_ms` apart (Phylactery 500933: the Shade, its immunity, its revive and its
death). Setup and trigger casts first get their reagents; a scenario whose waits pass 80000 ms (ADR 0405) takes a
matching timeout, up to the accelerated cap.
A `cost_gate` entry's `after_cast_gap_ms` (ADR 0361) waits after each of its `after_casts` (Underking 704701: ten Command
casts 1600 ms apart); the gaps count toward the attempt's wait.
A `hit_ratio` arm's `target_health_pct` (ADR 0362) sets the dummy to that health percent before every trial's cast, so
the arms differ by target health (Harvest Plague 583256: the tick at 50% against about 100%).
A `hit_ratio` arm's `caster_health_pct` (ADR 1529, provisional) sets the casting player to that percent of the
fixture maximum at the start of every trial, before the arm's auras, so the arms differ by caster health (Annihilation
504581 with 712294: 80% or 30% against 50%). Both arms set it; it is refused with swings, another casting unit, a
target health on the caster, or an entry-level `caster_health` or `caster_health_pct` key.
A `hit_ratio` arm's `cast_power` (ADR 1547, provisional) sets the caster's power, in the observed cast's power type,
before every observed cast of that arm, so the arms differ by the power the cast reads (Calculated Strike 705341: 705342
per hit at 100 over 50 Energy, ratio 2). Both arms set it; it is refused in one arm only, beside the entry-level
`cast_power`, with swings, or below 0. Without it the scenario is unchanged.
A `hit_ratio` or `crit_rate` entry's `restore_charges: true` (ADR 1533, provisional) restores the player's native
charges of the trial's cast spell (the harness `restore_charges` action) right before its `reset_cooldown`, for every
trial cast of both arms, so a spell with charges casts at the global cooldown instead of its recharge (Gore 680944 under
Consuming Blade 707388). It is refused unless `true` or `false`, with swings, or with a casting unit other than the
player; the harness refuses a spell without native charges.
A `hit_ratio` entry's `relocate_before_cast: {"dx": yards}` (ADR 1549, provisional; nonzero, at most 20, one harness
`relocate` step) moves the player that many yards along x from where it stands, facing unchanged, right before every
observed cast of both arms (the `cost_gate` `relocate_before_attempt` of ADR 1278), so a charge that leaves the caster
next to the dummy does not make the next cast `SPELL_FAILED_TOO_CLOSE`. It requires the trial cast spell
(`cast_spell` or `observe_spell`) to carry `SPELL_EFFECT_CHARGE`, and is refused with swings, a second cast, a
casting unit other than the player or a target other than the dummy. Without it the scenario is unchanged. Battle Rush
501548 `ap_slope` (SpellRange 95, 8 to 25 yd): dummy 12 yd away, `dx` -10, so the first cast is from 22 yd and every
later one from about 10 yd plus the charge's contact distance.
A `hit_ratio` entry's `clear_target_diminishing: true` (ADR 1651, provisional) clears the diminishing returns of the
cast target (the harness `clear_diminishing` step with `target`) at the start of every trial of both arms, after the
arm's auras and before its casts, so a stun or other control effect cast at the dummy in each trial lands at its full
duration instead of a diminished one or immunity. It is refused unless `true` or `false`, with swings, with a cast
target that is the casting unit, and on `crit_rate`. Without it the scenario is unchanged. Frozen Tankard 807809
(`stun_frozen`, `stun_no_talent`): at the 3.2 s trial cadence the diminished stun left the dummy Frozen at only 2
observed Smashes in 7.
A `metric_delta` entry's `player_ratings` (ADR 0363) sets class file ratings to other values for its scenario
(Necromancy 804360: melee hit rating 0, so the Ghouls' swings are dodged and parried).
`after_at_most` (with `after_at_least`) and [`player_spell_power`](metric_delta_options/player_spell_power.md)
(ADR 0364) judge one rolled amount inside its stated range at a set spell power (Harvest Plague 583256: the first
tick in [172, 210] at 0 and [3172, 3210] at 20000).

The caster is armed for `trigger_spell` (`values.armed_for`): a trigger that needs another weapon class than the
reference weapon gets the class file's matching alternate (Divine Fury 500689, a one-hand weapon).

`attack_swings` (default 0, omitting it reproduces every existing entry's generated scenario byte-for-byte) replaces
the cast with auto attacks at the dummy, for a passive whose trigger is a swing: each phase attacks for
`attack_swings` reference swing intervals and stops before its reading, the gate is learned between the phases, and
`trigger_spell` names the observed spell without being cast. It requires `target: "dummy"` and the default
`gate_timing`, and refuses `setup_casts`, `setup_actor_aura` and `trigger_only_after`. `force_crit` (`melee`,
`spell` or `ranged`, ADR 0692) sets the forced crit rating on the caster, as the trigger entries do; auto-attack
swings refuse `ranged`. `phase_auras` (ADR 1270) are set at the start of each phase, followed by a `wait_ms` wait
before the attack, so a condition aura and what its scripts apply are in place for the first swing (`after_auras` stay
refused): Grommash's Folly 805236 sets Felfury 800058 and Inner Demon 804216 before each phase's forced crits. The
scenario's `timeout_ms` is its
summed waits plus the 60 s margin. Parry Dance 804912 uses it to read the `aura_stacks` of 560651 after ten
forced-crit swings: 0 without the passive, the cap of 5 with it.
`gate_cast: true` (ADR 0380) casts the gate at the caster between the attack phases instead of learning it, after
`setup_casts` made once before the first phase: Undead: Pacify 500983 raises a Ghoul, which joins the caster's
attacks, then is cast, and the Ghoul adds no hit. `expected_gain` (ADR 0380) judges the after reading less the before
reading, with `before_expected` the least before reading at which a floor of the metric cannot hide the gain, and
`expected` their sum: Bone Ward 681529 reads a dummy's attack power, lifted by AP Test 56412, fall by 223 after a
Bone Toss 707669.
`forced_chance` (`{"talent", "aura", "entry"}`, ADR 0482) is a forcing fixture for the effect of a rolled aura on
a minion: a `spell_mod_mutant` of SPELLMOD_CHANCE_OF_SUCCESS +1000% on `talent` right after the base steps, a read of
`aura` on the owned creature `entry` just before the before reading (it must be absent) and just before the after
reading, on every creature of that entry (otherwise the verdict is `unmeasured`, never `ok`), and at the end the mutant owner aura removed and
`spell_mod_mutants` read 0 (otherwise an alert). It never proves a rate: rate claims stay with their proc entries.
`kind: "aura_expiry"` (ADR 0485) has [its own page](kinds/aura_expiry.md).
`game_time` (ADR 0501) stamps a metric_delta reading in game time: `{"after": [low, high]}` reads `game_time_ms` right
before the treatment phase's trigger cast and right before the after reading, and `"expired": [low, high]` (with
`expiry_wait_ms`) also before the expiry reading. Each reading's game time after the cast must lie in its window (the
G-19 band around the stated duration or cast time, so a held / ends pair brackets the end inside the band on both sides
in game time); a reading outside its window alerts, a missing stamp is `unmeasured`. The
[`game_time_anchor`](metric_delta_options/game_time_anchor.md) option (ADR 1389) also stamps a setup cast and judges the
readings in windows from it, for an aura that setup cast applies and the trigger lengthens.
`expected_ratio` with a `tolerance` (ADR 0380) judges the after reading over the before reading instead, with
`before_expected` its least before reading: Pierced 570216 leaves 0.9 of the dummy's armor. `setup_target` sends the
setup casts to their own unit: Greater Skeletal Warrior 504901's raise goes to the caster and its Command to the dummy.
`target_entry` (ADR 0381) replaces the dummy's creature entry (Ghoulify 800706 on Kobold Vermin 6, a Humanoid);
`enemy_casts` has the enemy player cast learned spells at itself after each trigger cast (Plague of Undeath 503640
cured by Cure Disease 528); `target_health_pct` sets the trigger target's health percent before each trigger cast
(the Skeletal Rogue's Command below 35%).
`target_casts` (ADR 0385) has the dummy cast spells at itself after each trigger cast (Plague of Undeath cured by the
dummy's own Cure Disease 528), `helper_casts` a second enemy player of the enemy's faction cast them at the enemy.
A dispel among the `target_casts` makes the dummy the dispeller of the caster's debuff: the harness casts a creature's
spell triggered, and `Spell::CheckCast` skips its "nothing to dispel" refusal for a triggered cast, so the control
phase's dispel with no debuff is not refused. Reaper Soulrot 805196 (claim 338, G-39 note g39-338: the debuff 804660,
Dispel 2, deals 805089 to its dispeller through an `AfterDispel` hook on any dispeller,
AscensionReaperTalentProcs.cpp:221-241) reads `spell_damage_total` of 805089 from the caster to the dummy after the
dummy's curse dispel 475 (Effect[0] 38, misc 2); no option is needed (`TargetCastsDispelTests`).
`setup_only_after` always casts the trigger in the before phase and reads no expiry: `cast_in_before` is inert there
(kept, 58 entries of other classes carry it), `expiry_wait_ms` is refused (ADR 1668); for "no cast before, setup and
trigger after" use `gate_timing: start` with `trigger_only_after` and `setup_casts`.

### Health-threshold ratio scenarios (`behaviour_ratio`, `kind: "health_ratio"`)

Some passives state a ratio that only applies while the caster's own health sits above or below a threshold
("while above 80% health or below 20% health, ..."), a condition `healing_ratio_scenario`'s single before/after
pair cannot exercise, since it never varies the caster's health and a passive that always applied the ratio
would pass it just as well as one that gates it correctly. `health_threshold_ratio_scenario` instead sets the
caster's health with `set_health` (`actor` the caster, `maximum` fixed at 10000 so each `levels` percentage maps
to a round `value`) to each `levels` percentage in turn and measures `script_spell_damage_taken {spell:
probe_spell, target}` on the `dummy` fixture right after, once per level before the passive is learned and once
per level after. `script_spell_damage_taken` calls `ScriptMgr::ModifySpellDamageTaken` directly on a fixed probe
amount (1000), the same `UnitScript` hook a real hit of `probe_spell` would invoke, without needing a live caster
to actually land one. One `Expectation` per `levels` pair reuses `compare.behaviour_ratio_verdict` unmodified
(`before_label`/`after_label` naming that level's before/after measurement, `target_name` the health percentage):
`ok` when the measured damage delta matches `before * (expected_ratio - 1)` on the damage scale; `alert` on a
measured ratio of 1.0 (no change) against a `levels` entry whose `expected_ratio` is not 1.0 - the absent-effect
case this check exists to catch, since nulling the gate's health check or its aura check both collapse to this.
A `levels` entry with `expected_ratio` of exactly `1.0` (the mid-health case where neither threshold applies) is
what proves the gate itself is being tested, not just the reduction: a scenario that only measured the reduced
levels could not tell "the ratio is right" apart from "the ratio applies unconditionally."

### Leech-ratio scenarios (`behaviour_ratio`, `kind: "leech_ratio"`)

`healing_ratio_scenario`'s no-combat probe (`spell_healing_done`) never reaches `SpellEffectInfo::CalcValueMultiplier`,
the pipeline a `SPELLMOD_VALUE_MULTIPLIER` passive modifies, and its cast always targets the caster, which a hostile,
health-gated rank (Titanstrike) would refuse outright. `leech_ratio_scenario` instead casts the rank for real, once
before the passive is learned and once after, each at its own dummy (`set_health_pct` cannot raise health back up,
so the same dummy could not take a second cast once the fixture or the first cast's leech has already lowered it),
and measures the real `spell_damage_total` and `spell_heal_total` (`HealBySpell` always heals the caster, regardless
of the cast's target) of that one cast. Both effects of a `SPELL_EFFECT_HEALTH_LEECH` spell share the same random
roll (the heal is computed from the resolved, already-mitigated `damageInfo.damage`), so their ratio is exactly
deterministic once two measurement effects specific to this metric are accounted for:

- `spell_heal_total` sums every matching heal event since the scenario started, not since the last measurement, so
  the "after" phase's reading also carries the "before" phase's heal (the two casts heal the same caster with the
  same spell id). `leech_ratio_verdict` (`compare.py`) subtracts a `heal_baseline_label` (the "before" phase's own
  heal label; `null` for the "before" phase itself, which is naturally the first heal of the scenario) before
  computing the ratio.
- `Spell.cpp`'s health-leech handling computes the heal from `damageInfo.damage`, which already carries the
  reference character's own damage-done percent modifiers (`known_auras`, aura 341), then applies the healing-done
  percent modifiers of the same auras again on top (aura 136, through `SpellHealingBonusDone`/`Taken`) before
  calling `HealBySpell`. The two percents do not cancel against the recorded damage total, so the ratio the scenario
  can actually measure is `healMultiplier x heal_done_factor`, not `healMultiplier` alone.
  `leech_heal_modifier_factor` folds every known `heal`-side `Modifier` (`hits.aura_modifiers`) into the spec's
  `expected_before`/`expected_after` at scenario-build time, the same way `rank_hit` folds known auras into a
  `hit_mean` model, so the expected value stays DBC-plus-known-modifier derived, never invented.

`leech_ratio_verdict` reuses `behaviour_ratio_verdict`'s delta-on-the-damage-scale judging (`compare.py`):
`ok` when `|actual_heal - damage| <= max(1, 0.5% of damage x (expected - 1))`, `alert` otherwise, including a
measured 0 against a nonzero expected delta. Templar: Titanfall 300607 against Titanstrike 806835, expected 1.0
(no Titanfall) and 2.0 ("twice the damage dealt") before the known-modifier factor.

### Duration scenarios (`behaviour_duration`)

Some prose passives state a flat change to another aura's remaining duration ("removes 1 sec from the duration
of X"), gated on a condition — here, a critical strike — that neither `behaviour_count`/`behaviour_ratio`'s
no-combat before/after casts nor any existing `run.py` action can force directly: there is no "guarantee the next
swing crits" action or metric. `duration_scenario` forces the condition instead of adding one: it overrides the
scenario's own player fixture (not the shared class-file `ratings` other scenarios reuse) with an absurd
`melee_crit_rating` (100000), which drives `Unit::RollMeleeOutcomeAgainst`'s crit roll past 10000 (centipercent)
and guarantees the crit branch wins, once the fixture's existing `melee_hit_rating`/`expertise_rating` have
already suppressed miss/dodge/parry/glancing/block/crushing for other scenarios in this class file. The scenario
`learn`s the passive, `set_aura`s the target aura (`stacks: 1`, giving it its DBC `SpellDuration` on application),
measures `aura_duration_ms` ("before"), `attack`s a plain dummy, waits `CAST_SETTLE_MS` (500 ms, reused from the
shield-break scenario's own "let an async effect land" wait), `stop_attack`s, then measures `aura_duration_ms`
again ("after") and `melee_damage_count {hand: 0, critical: true}` as a sanity count of the forced crit. The wait
is `CAST_SETTLE_MS`, not the weapon's own `swing_interval(class_file)`, because starting an attack was observed
(an exploratory `coa-verify --ram` run of this exact scenario) to land its first swing immediately: a
`swing_interval`-length wait measured **two** crits, one essentially instant and one at the weapon's normal
speed, not one — `duration_scenario` therefore refuses to build at all (`NotModelled`) for any class whose
`swing_interval` does not comfortably exceed `CAST_SETTLE_MS`, rather than silently risk the same double-swing on
a faster weapon. The judge (`compare.behaviour_duration_verdict`) first checks the sanity count: anything other
than exactly 1 is `unmeasured`, not `ok` or `alert` — the forcing assumption, not the passive, failed (a miss, a
`CREATURE_FLAG_EXTRA_NO_CRIT` dummy, or the double-swing above, must never silently pass as a non-event or a false
alert). Only once exactly one crit is confirmed does it compute `measured = before - after` and judge it against
`expected = wait_ms + expected_ms` (the natural elapsed time of the wait, which the engine's own duration
decrement removes regardless of the passive, plus the claimed extra milliseconds): `ok` when
`expected - CAST_MARGIN_MS <= measured <= expected + run.max_step_ms` (the lower side is the one-sided window
`judge_time` uses for a wall-clock delta: the server can only lose *at least* the natural elapsed time, never
less; the upper side adds `run.max_step_ms`, the harness's own per-run tick-overshoot bound, because a `wait`
step's actual elapsed time can only round *up* from its nominal `ms`, never finish early, so a correct,
exactly-`expected_ms` fix still measures slightly more than `expected` on a real run), `alert` otherwise —
including exactly `wait_ms` with no extra milliseconds at all, the absent-effect case this check exists to
catch, and any overshoot beyond `run.max_step_ms`.

Templar's own Sacred Oath 712346 scenario (`coa-verify --ram --stages gameplay`, the same exploratory run that
surfaced the double-swing above) measured 2 forced crits, not 1, inside the original `swing_interval`-length wait
— `after` read `0` because the second `ReduceDebt` call emptied Oathkeeper 803237's tiny debt amount and removed
the aura outright (`AscensionTemplar.cpp`'s `if (reduction >= amount) aura->Remove();` branch), not because
anything set its duration directly. This matches the investigation's reading of `ReduceDebt`/`Tick` (neither
calls `SetDuration`) but by a more dramatic path than "no effect at all": a crit can destroy Oathkeeper early
through debt depletion, never shorten its timer the way the tooltip's "removes 1 sec" literally describes. The
fix (`CAST_SETTLE_MS` instead of `swing_interval`) isolates exactly one crit so the check measures the single-crit
claim the tooltip actually makes.

### Mechanic-duration-ratio scenarios (`behaviour_duration_ratio`, `kind: "duration_ratio"`)

`SPELL_AURA_MECHANIC_DURATION_MOD` (232) and `SPELL_AURA_MOD_DEBUFF_RESISTANCE` (178) are generic engine aura
types `passives.py` classifies as family `P6` ("scripted or crowd-control effect") because their handlers are
no-ops in `SpellAuraEffects.cpp` (`HandleNoImmediateEffect`): the real consumer is `Unit::ModSpellDuration`
(mechanic duration mod, called from the live cast path, not the passive's own effect handler) or
`Unit::MagicSpellHitResult` (debuff resistance, a hit/miss roll contribution). Neither is reachable from a
no-combat before/after stat read, but both are reachable through a real cast: `mechanic_duration_scenario`
has a striker (creature entry `striker_entry`, `spell_hit_bonus` forced to 100) cast `vehicle_spell` — a stock,
non-class spell whose own effect mechanic matches the passive's `EffectMiscValue` (e.g. `MECHANIC_DISARM`,
`MECHANIC_SNARE`) — directly at the caster, once before the passive is learned and once after, reading
`aura_duration_ms` of `vehicle_spell`'s own applied aura `CAST_MARGIN_MS` (500 ms) after the last of up to
`MECHANIC_LAND_ATTEMPTS` (3) casts, `MECHANIC_RETRY_WAIT_MS` (500 ms) apart, per phase. A `vehicle_spell` with
`DmgClass SPELL_DAMAGE_CLASS_MELEE`, such as Hamstring 1715, rolls the melee combat table, which `spell_hit_bonus`
(the magic hit modifier, read by `MagicSpellHitResult` only) does not reach: its miss roll subtracts the striker's
melee hit modifier alone (`MeleeSpellMissChance`), so it misses the caster about 5% of the time unless the entry sets
`striker_melee_hit_bonus: true` (the striker fixture's `melee_hit_bonus` 100, ADR 1049, provisional; both the
readback and the `duration_ratio_expiry` striker take it), and it rolls a dodge/parry leg, so each phase opens with a
`set_combat_avoidance` fixture step (`Player::SetRealDodgeParryForTest`, round10 ADR 0053, superseding round9's
retry-only ADR 0050) that zeroes the caster's dodge and parry chance before the attempts, making the first
attempt land deterministically; 712466's `behaviour_duration_ratio` flipped `unmeasured`/`alert` across round
8's two runs before this fix, for exactly the dodge/parry-roll reason above. The retry loop itself stays as a
harmless safety margin (never needed once avoidance is zeroed, and a no-op for any non-melee vehicle, which
never rolled dodge/parry at all). `vehicle_spell` does not stack and refreshes to its full duration on every
landed cast, so the repeated attempts are safe: whichever attempt lands last is what
the final, fixed-delay-from-the-last-attempt read reflects, identically for the `before` and `after` phase).
The two phases are separated by `vehicle_spell`'s own DBC duration
plus 15000 ms plus a margin (`records.duration_ms(vehicle_spell) + MECHANIC_DR_RESET_MS + MECHANIC_GAP_MARGIN_MS`
in `behaviours.py`): this is a conservative allowance against a vehicle carrying its own stock
diminishing-returns reduction against a non-player caster (`SpellMgr.cpp`'s `GetDiminishingReturnsGroupForSpell`/
`GetDiminishingReturnsGroupType`), not a guarantee that it does. The generic mechanic-based match in that switch
defaults non-exempt groups to `DRTYPE_PLAYER`, but a spell can instead be matched first by its own
family-specific branch into a different group — one that can resolve to `DRTYPE_NONE` for a non-player caster,
which `Unit::ApplyDiminishingToDuration` then never reduces by percentage — so each vehicle's actual
diminishing-returns path has to be checked on its own rather than inferred from its mechanic alone. The gap
stays uniform across vehicles regardless, since an unneeded wait only slows the scenario and never produces a
wrong reading.

The judge (`compare.behaviour_duration_ratio_verdict`) computes `ratio = after / before` and
`expected_delta = before * (expected_ratio - 1.0)`: `unmeasured` when `before <= 0` (a ratio needs a positive
baseline — the vehicle cast landed nothing to read, the forced-hit fixture's own absent-effect case); `alert`
when `measured` (`after - before`) is 0 against a nonzero `expected_delta` (the absent-effect case the check
exists to catch); `ok` when `|measured - expected_delta| <= CAST_MARGIN_MS + run.max_step_ms`, `alert` otherwise.
The margin is sized on the full settle window rather than a small fraction of the expected delta because the
two `aura_duration_ms` reads are each taken a fixed wall-clock wait after their own cast, not a fixed number of
milliseconds into the aura's own remaining-duration countdown (missile travel time and tick scheduling both
vary slightly run to run); that per-read jitter is amplified by the ratio itself
(`ratio * elapsed_before - elapsed_after`), which an exploratory `coa-verify --ram` run of this exact scenario
measured at up to ~100 ms for Courage's -20% rank — within `CAST_MARGIN_MS`, comfortably outside the shared
delta-margin scale's usual 0.5%-of-expected floor.

Two opt-in fields (ADR 1198) leave every other entry unchanged. `attempts` (1 to 3, default 3) lands the vehicle that
many times per phase; 1 reads a single landing, never a diminished re-application. `margin_ms` (absent by default)
replaces `CAST_MARGIN_MS` in the judge's margin, `margin_ms + run.max_step_ms`, and the verdict is `unmeasured` when
that margin is not below 10% of `|expected_delta|`, so a stated margin never passes a 10% deviation. With
`margin_ms` the judge compares the landing-corrected durations (each read plus the game time elapsed since its
landing) and reports their ratio as `measured`, on the scale of its own `low` and `high`.

A `duration_ratio` entry may name a `variant` (ADR 1134, provisional): its labels then end in it
(`<spell> behaviour_duration_ratio <variant>` and `<spell> behaviour_expiry <variant>`), so one passive can carry one
entry per mechanic (Spice: Peacebloom 803700 `root` with Chains of Ice 29991 and `stun` with Stun 2880 beside its
unnamed snare entry). An entry without a variant keeps its labels.

### Duration-refresh scenarios (`behaviour_duration_refresh`, `kind: "duration_refresh"`)

Some prose passives refresh an existing aura's remaining duration back to its own maximum, rather than reducing
or extending a fresh one by a ratio: a condition that no shape above fits, since `duration_scenario` forces one
melee crit to read a *decrease* against a running debt mechanism, and `mechanic_duration_scenario` compares two
*fresh* applications of a stock vehicle spell rather than a refresh of one already-applied aura. `duration_refresh_scenario`
runs two phases, each casting `apply_spell` at the creature fixture (install `target_aura`), waiting `decay_ms`
for it to partially decay, measuring `aura_duration_ms` ("before"), setting `gating_aura` to `gating_stacks` and
casting `breaker_spell` (the real condition the server code checks), then measuring again ("after"): once
*without* the passive learned (the breaker must leave the decayed duration alone — the absent-effect case this
check exists to catch) and once *with* it (the breaker must return the duration to within `refresh_margin_ms` of
`records.duration_ms(target_aura)`, the DBC's own full duration, read once at generation time rather than
hardcoded). Both phases hold `gating_stacks` fixed at the breaker's own gating threshold, since only the
passive's presence varies between them; a scenario that also wanted to prove the stack *threshold* itself would
need the shape round3's `trigger-lot-5-spec.md` originally sketched, which (as with the issue scenario this
entry's mechanism matches, `apps/coa-gameplay-test/scenarios/templar-blessing-of-aggramar-blade-refresh-7806.json`)
holds the passive constant and varies the stack count instead — a different scenario for a different claim,
not duplicated here.

The judge (`compare.behaviour_duration_refresh_verdict`) reads all four measurements: `ok` only when the
without-phase's `after <= before` (any increase without the passive is always an alert, since the breaker's own
gating condition should never fire) **and** the with-phase's `after >= full_duration - refresh_margin_ms`
(a reading that stays merely decayed, rather than refreshed, is always an alert); `alert` otherwise. There is no
tolerance-margin scale here because the claim itself is binary (refreshed to near-full, or not), not a ratio or
a delta of a known magnitude.

### Amount-delta scenarios (`behaviour_amount_delta`, `kind: "amount_delta"`)

Some prose passives reduce a running debt aura's own stored amount by a percentage the moment a *different*
spell is cast ("Using a Libram now removes 70% of the delayed damage from Oathkeeper"): a condition
`metric_delta_scenario` cannot express, since its `before_expected`/`expected` are fixed constants read once at
generation time, not a fraction of whatever amount a fresh debt-establishing hit happens to produce, and
`duration_scenario` forces a melee crit to read a *duration* decrease, not an *amount* decrease around a cast of
an unrelated spell. `amount_delta_scenario` runs two phases, each: `set_aura`s `debt_aura` (`stacks: 1`), has a
`striker` creature (reusing `behaviours.py`'s `STRIKER` fixture, `spell_hit_bonus: 100` so the breaker cannot
miss) `cast` `breaker_spell` directly at the caster, asserts the resulting `target_aura`'s `aura_amount` effect 0
is nonzero (the same `DEBT_ASSERT_TIMEOUT_MS` pattern `duration_scenario` already uses), measures `aura_amount`
("before"), casts `trigger_spell` (self-targeted) and measures `aura_amount` again ("after") — once *without*
the passive learned (the reduction call is gated on it and must leave the amount unchanged — the absent-effect
case this check exists to catch) and once *with* it (must drop by exactly `fraction`, truncating integer
division, matching the server's own `uint64` arithmetic). The wait between the cast and the "after" read is
`AMOUNT_DELTA_CAST_WAIT_MS` (150 ms), not the usual `CAST_SETTLE_MS` (500 ms): an exploratory `coa-verify --ram`
run of this exact scenario at `CAST_SETTLE_MS` for both the debt-settle wait and the post-cast wait measured a
spurious reduction in the *without* phase too (293 before, 251 after, no passive known) — `target_aura` itself
carries `EffectApplyAuraName[0]` 3 (`SPELL_AURA_PERIODIC_DAMAGE`) at `EffectAmplitude[0]` 1000 ms (read from the
client DBC), releasing part of its own staggered amount on a 1-second cycle independent of any Libram cast, and
`500 + 500 = 1000` ms straddled that cycle on almost every run; shrinking the post-cast wait keeps the total
elapsed time from the debt-establishing hit to the "after" read comfortably under 1000 ms, so neither read
straddles a natural tick.

The judge (`compare.behaviour_amount_delta_verdict`) computes `percent = round(fraction * 100)` and
`with_expected = with_before - (int(with_before) * percent) // 100` (the same truncating integer division the
server's `ReduceDebt` performs, not a float multiply, so a server using ceiling or rounding instead of
truncation would be caught): `ok` only when the without-phase's `after == before` exactly **and** the
with-phase's `after == with_expected` exactly (a deterministic integer read with no combat-roll variance, so no
tolerance band beyond `FLOAT_EPSILON`); `alert` otherwise, including a without-phase change (the absent-effect
case) and a with-phase mismatch of any size.

### Crit-guarantee scenarios (`behaviour_crit_guarantee`, `kind: "crit_guarantee"`)

Some passives force a hit of a specific spell to critically strike whenever its target is a given
`creature_template.type` ("This is guaranteed to critically strike against Undead enemies."), implemented as a
hard override of the hit's own `TargetInfo.crit` at damage-calculation time (an `OnSpellCalculatedTarget`
hook), not a `SPELL_AURA_MOD_ATTACKER_SPELL_AND_WEAPON_CRIT_CHANCE`-style stat change. The already-existing
`spell_taken_crit_chance` metric (`player->SpellDoneCritChance`/`target->SpellTakenCritChance`, used for this
same clause shape on other classes, e.g. the hand-written `scenarios/chronomancer-wand-of-time-crits-undead-
demons-10851.json`) is structurally blind to this hook and would read the ordinary crit-chance stat regardless
of the target's type; a real per-hit measurement, filtered by target creature type, is needed (ADR 0055).

`crit_guarantee_scenario` overrides the shared `creature_fixture`'s `DUMMY_ENTRY` with the class file's own
`target_entry` (forcing `reaction: 0`, since an arbitrary creature template does not inherit the dummy's usual
implicit friendliness), learns the passive, then auto-attacks that creature for `attempts` swings (100 by
default) and measures `spell_damage_count` of `trial_spell` against it twice — once `critical=True`, once
`critical=False` — reusing the metric's existing `target`/`critical` filters unchanged (the same ones
`hits.py`'s `critical_hits`/`blocked_hits` measurements already use for other checks), so no
`CoAGameplayTest.cpp` change was needed.

The judge (`compare.behaviour_crit_guarantee_verdict`) sums `crit + noncrit`: below `minimum_events` (5 by
default — the scenario did not generate enough triggers of `trial_spell` to judge anything, for example a
`proc_rate` regression elsewhere) it reports `insufficient_trials`; otherwise `ratio = crit / total` is banded
against `1.0` through the shared `banded_status` tolerated-band mechanism (ADR 0051): `ok` at exactly 1.0,
`tolerated` within 5%, `alert` otherwise (any non-critical hit of `trial_spell` against the declared creature
type).

### Aura-grant scenarios (`behaviour_aura_grant`, `kind: "aura_grant"`)

Some abilities' tooltips state an unconditional self-effect of casting them, not a separate learnable passive
("... and granting an Oath"), implemented in a hook that runs once per cast regardless of hit/miss (e.g.
`OnSpellCast`, not a hit-result or chance-rolled proc hook). None of the existing kinds fit: `triggers.py`'s
shapes all model a passive that changes a *different*, repeated action's outcome (sized for a probabilistic
sample), and every other `behaviours.py` metric-delta kind compares a "without the gating passive" phase
against a "with it learned" phase — there is no separate passive to gate on here, the cast itself always does
it (ADR 0056).

`aura_grant_scenario` learns `trigger_spell`, resets its cooldown, reads `aura_stacks` of `chain_aura` (the
stacking aura that accumulates across repeated grants, before the cast), casts `trigger_spell` once at a fresh
creature fixture, waits 500 ms, then reads `aura_stacks` of `chain_aura` again (after) and `aura` of
`oath_aura` (the specific aura the cast must apply). No `CoAGameplayTest.cpp` change was needed: `aura_stacks`
and `aura` already exist and need only a `spell` field.

The judge (`compare.behaviour_aura_grant_verdict`) takes the integer delta `after - before`: `ok` only when it
equals exactly 1 and `oath_aura` is present after the cast, `alert` otherwise. There is no tolerated band —
an integer stack delta is either right or wrong, with no near-miss to tolerate.

### Oath-consumption scenarios (`behaviour_oath_consumption`, `kind: "oath_consumption"`)

Several Breaker abilities' tooltips state "Consumes your Oaths, dealing additional damage/healing for each
consumed," a claim about `Player::m_spellMods`, not about any CoA-specific code: every Oath aura
(`804903`/`804904`/`804922`/`804924`/`805332`) carries one or more `ADD_FLAT_MODIFIER`/`ADD_PCT_MODIFIER`
effects (`SpellAuraEffects.cpp:777-795`, `AuraEffect::CalculateSpellMod`) whose `EffectSpellClassMask` matches
the Breaker spell's own `SpellFamilyFlags`; holding one registers it in `Player::m_spellMods[op]`, and
`Unit::SpellDamageBonusDone`/`SpellHealingBonusDone` (`Unit.cpp:9920`/`10868`) apply every matching entry
through `Player::ApplySpellMod` when the Breaker spell's own damage/healing formula is computed, before
`AscensionTemplarAbilities.cpp`'s `Breaker(info)` branch calls `ClearOaths` on the same cast ("consumed"). No
existing kind fit a "read a deterministic formula, fixture one aura with no cast, read it again, then cast
once to confirm consumption" shape (ADR 0057).

`oath_consumption_scenario` learns `trigger_spell`, reads `metric` (`spell_damage_done`/`spell_healing_done`,
`effect`/`periodic`/`target` as given) as the "before" reading — a deterministic formula call with no combat
roll — then fixtures `oath_spell` to 1 stack with the existing `set_aura` action (no cast) and reads the same
metric again as "after." It then sets the trigger spell's power cost if any, resets its cooldown, applies any
`required_aura_steps` prerequisite (a Breaker spell typically requires at least one Oath already held to cast
at all, surfaced by `required_aura_steps` fixturing the Oath Chain `704576`), casts `trigger_spell` once, waits
500 ms, and reads `oath_spell`'s own `aura_stacks` (must be 0 afterward).

The judge (`compare.behaviour_oath_consumption_verdict`) takes `delta = after - before` and computes the
expected delta from `relation`/`expected` (`before * (expected - 1.0)` for `"ratio"`, `expected` itself for
`"flat"`), then bands it through the same `deterministic()`/`banded_status` tolerated-band mechanism (ADR
0051) every other deterministic-formula check in this file uses: `ok` within the usual tolerance,
`tolerated` within 5%, `alert` otherwise. A nonzero `aura_stacks` reading after the cast always downgrades an
otherwise-passing verdict to `alert` — the Oath must be consumed, not just read.

The `oath_consumption` reads are computed formula calls with no hit applied, so they are readbacks (the internal
damage read ruling of 2026-11-11). "Dealing additional damage/healing for each consumed" is proven by a `hit_ratio`
entry, `variant` and `label_suffix` `oaths`: the Breaker's level 60 rank is cast at the dummy (or Benediction at the
ally, `metric: "spell_heal_total"`), with no Oath in the control arm and two distinct Oaths set before every
treatment cast, 804904 (Righteous Lunge, +5% and +30%) and 804922 (Condemn, +30%), whose `SPELLMOD_DAMAGE` effects
carry the Breaker mask (`EffectSpellClassMask` word 2 bit 128). The percent mods multiply, so the stated ratio is
1.05 x 1.30 x 1.30 = 1.7745; one Oath's 1.365 or an additive 1.65 lies outside the band. A Holy Breaker sets 823764
in both arms, a stat fixture makes the scaled term dominate the die, and only non-critical hits count. The ledger
row keeps the `oath_consumption` label beside the hit ratio, because its stacks read after a real cast proves the
removal. Reckoning 805421 (572741) and Benediction 578276 read +77.3% and +77.45% (`20261111-221450`).

### Oath-consumption-on-removal scenarios (`behaviour_oath_consumption_removal`, `kind: "oath_consumption_removal"`)

Righteous Tempest 805409's own "Consumes your Oaths, dealing additional damage for each consumed." clause does
not fit `oath_consumption`'s shape: its own aura bakes the bonus from currently held Oaths at *apply* time
(`AscensionTemplarAuras.cpp`'s `aura_ascension_templar_lifecycle::Calculate`, summing
`max(0, GetAuraEffect(oath, EFFECT_2)->GetAmount())` over `{804904, 804922, 804924, 805332}` into
`SetScriptValue(805409, bonus)`, read back by `OnSpellCalculatedTarget`'s `1.0 + scriptValue / 100.0` factor on
every triggered hit), and only clears the Oaths on that same aura's own *removal* (`::Remove`'s
`Named(GetSpellInfo(), 805409)` branch, which fires on natural expiry too, not just on cast — `OnSpellCast`'s
`Breaker(info)` branch explicitly exempts `Named(info, 805409)` from its usual unconditional `ClearOaths`)
(ADR 0058).

`oath_consumption_removal_scenario` fixtures every `oath_spells` entry to 1 stack with the existing `set_aura`
action (no cast) and reads each one's own `aura_amount` (effect `oath_effect`, default 2) — the same per-Oath
value the trigger's own `Calculate` hook sums. It then sets the trigger spell's power cost if any, resets its
cooldown, applies `required_aura_steps`, casts `trigger_spell` once at the caster, waits `settle_ms` (default
500, read against the trigger's own DBC duration via `Records.duration_ms` so it always lands well inside it),
and reads the trigger's own applied aura's `aura_script_value` (`key: trigger_spell`) plus every Oath's own
`aura_stacks` (expected 1, not yet consumed). It then waits out the remainder of the trigger's own duration
plus `expire_margin_ms` (default 1500) so the aura expires naturally, and reads every Oath's `aura_stacks`
again (expected 0, consumed only now).

The judge (`compare.behaviour_oath_consumption_removal_verdict`) sums the measured `aura_amount` readings as
the expected value and bands the measured `aura_script_value` against it through the same
`deterministic()`/`banded_status` tolerated-band mechanism (ADR 0051) every other deterministic-formula check
in this file uses. Either a wrong "still held" stacks reading (not 1) right after the cast or a wrong
"removed" stacks reading (not 0) once the aura has expired always downgrades an otherwise-passing verdict to
`alert`.

### Internal-cooldown-gate scenarios (`behaviour_internal_cooldown_gate`, `kind: "internal_cooldown_gate"`)

Some proc tooltips end in a sentence no existing kind measures: "Can only occur every/once per ...". The gating
auras already have proven `trigger_count` proc entries in `triggers.py`, but those entries deliberately space
every attempt past the cooldown (via `internal_cooldown_ms`) so the rate check is never contaminated by the
gate — which also means they never actually exercise the gate's own window. `AscensionTemplarEvents.cpp`'s
`Check`/`Proc` enforce it with a per-player `State(player).cooldowns` world-tick timer the CoA scripts own
directly (`ScheduleEvent`/`HasTimeUntilEvent`), not the engine's native `Aura::IsProcOnCooldown` (ADR 0059).

`icd_gate_scenario` casts `trigger_spell` three times (via `hits.cast_steps`, which resets its cooldown, sets its
power cost and applies `required_aura_steps` before each cast, plus any `restore_charges`/`caster_health_pct`
fixture reapplied every time): the gap after the first cast is half of `internal_cooldown_ms` (inside the
window), the gap after the second is the remaining half plus `reopen_margin_ms` (default 500 ms, past it).
`observe_spell`'s cumulative `spell_cast_count` is read right after each cast.

An optional `forced_roll` (a talent id) forces a chance-gated proc for the whole scenario with the
SPELLMOD_CHANCE_OF_SUCCESS +1000% mutant of the `metric_delta` option `forced_roll` (ADR 0588), removed and read
released at the end (ADR 0702); the judge then also requires the first cast to fire exactly once and the mutant to
read released, else `alert`. `forced_roll` may also be the `metric_delta` dict form `{"talent": id,
"forced_percent": P}` (ADR 1623, provisional; ADR 0752's percent), for a chance that +1000% leaves short of 100%
(Runemaster Steam Conjurer 805743: 5% x 21 = 105% with 2000); `release_after_setup` is refused. An optional
`dummy_distance` places the dummy through `dummy_placement` for a ranged trigger.
An optional `force_crit` (`melee`, `spell` or `ranged`; `ranged` added by ADR 1573, provisional) sets that crit
rating to the forced value on the caster, for a proc that needs a critical hit (Tinker Scrapshielding 806627 with
Scrap Shot 500549).
`trigger_actor: "striker"` has a passive striker (`striker_entry`, `reaction` 0, stationary) cast `trigger_spell` at
the caster for each attempt. With it, `caster_health_pct` (ADR 1582, provisional) sets the caster to that share of
10000 health before every strike, for a proc that fires on falling below a health threshold (Tinker Backup Fuel
705810: 36%, then a 1000 physical always-hit 32247 below 35%); `restore_charges`, `force_crit`, `forced_roll` and
`dummy_distance` are refused there.

The judge (`compare.behaviour_internal_cooldown_gate_verdict`) checks the delta between the first two readings
first: nonzero is an immediate `alert` (fired again before the window closed). Only then does it check the delta
between the last two readings: exactly `+1` is `ok`, anything else `alert`. No tolerated band — an integer event
count at a fixed timing boundary has no near-miss.

An optional `closed_gap_ms` (ADR 1381, provisional) replaces the half-cooldown first gap: the second attempt comes
`closed_gap_ms` after the first and the third `internal_cooldown_ms - closed_gap_ms + reopen_margin_ms` after the
second, so the two probes can sit on both edges of the G-19 band. Absent, the gaps are unchanged.

`trigger_actor: "kill"` (ADR 1381, provisional) is a kill-event proc ("Killing an enemy that yields experience ...
Can only occur once every 4 sec."): no `trigger_spell`, no `target`, and `closed_gap_ms` is required. Three dummies
(creature 36 at 3, 5 and 7 yd, `dummy`, `dummy2`, `dummy3`) stand in for the victims; each attempt is the caster's
killing blow on the nearest living one (harness `attack_nearby` with `kill`: `Unit::DealDamage`, then `Unit::Kill`
hands the killer `PROC_FLAG_KILL`), and the caster's `game_time_ms` is read right after each kill. The judge then
requires the first kill to fire exactly once and places the probes in game time: the refused kill must lie at least
95% and the answered one at most 105% of `internal_cooldown_ms` after the first (G-19), so the gate lies in a bracket
inside the band, `ok`. A probe outside that band with the expected outcome is `unmeasured`; a kill answered below 95%,
refused above 105%, or a first kill that does not fire once alerts. Ranger: Falcon Diving 520783.

### Charge-recharge scenarios (`behaviour_charge_recharge`, `kind: "charge_recharge"`)

A tooltip's "N Charges" / "T sec recharge" pair names the WotLK-era spell-charge system (`SpellInfo::MaxCharges`/
`ChargeRecoveryTime`, read by `Player::GetSpellCharges`/`HasSpellCooldown`), not a plain cooldown; no other
behaviour kind spends a resource down to zero and times its recovery. `charge_recharge_scenario` learns `spell`,
then casts it `max_charges` times in a row (relocating `CHARGE_OFFSET_YD` away between casts whenever `spell`
closes distance via `SPELL_EFFECT_CHARGE`/149, the same fixture the existing `triggers.py` entries that repeat-
cast this spell already use), snapshotting `spell_charges` after each cast. It then attempts one more cast past
the last charge and snapshots both `spell_charges` (must stay at 0) and `cast_failure` (must be nonzero: the
native `HasSpellCooldown` gate refuses a cast with `Available == 0` rather than letting a fourth consumption
through). Finally it waits to `recharge_ms * (1 - tolerance)` and snapshots `spell_charges` again (still 0, i.e.
not recharged early), then waits the rest of the way to `recharge_ms * (1 + tolerance)` and snapshots once more
(must now read 1, i.e. recharged by then). `tolerance` defaults to 0.05 (the owner's standing 5%-on-numbers
rule) and is carried in the model so the judge never hard-codes it.

The judge (`compare.behaviour_charge_recharge_verdict`) computes the whole expected sequence from `max_charges`
in Python (`max_charges - 1, max_charges - 2, ..., 0`) and compares it against the measured snapshots alongside
the over-cast refusal and the before/after-recharge pair; `ok` only when every one of those checks holds, `alert`
otherwise (a wrong starting count, a charge sequence that does not strictly decrement, a fourth charge granted
instead of refused, an early recharge, or a recharge that never arrives are all caught).

An optional `dummy_distance` (ADR 0733, dummy target only) places the dummy through `dummy_placement`, as the
cast_gate `dummy_distance` does; absent, the dummy keeps the melee placement. When `spell` also closes the distance,
the caster steps `dummy_distance` yd back along -x before every cast after the first, so a charge that left it at
the dummy (inside a minimum range) casts from the placement again; a return farther than one relocate step (20 yd)
is refused. Witch Hunter: Hunt 802006 (5-30 yd charge, 15 yd).

An optional `charge_at_cast_end: true` (ADR 1481, provisional) is for a spell with a cast time, which spends its
charge when the cast ends: the recharge window is timed from the end of the first cast, so both waits before the
recharge reads grow by the spell's cast time (SpellCastTimes.dbc) and the model carries `consumed_after_ms`. An instant
spell or a non-boolean value is refused. Venomancer: Alkahest 578310 (2000 ms cast, 2 charges, 12000 ms).

Two opt-in fields (ADR 1399, provisional) prepare the caster. `setup_casts` (distinct spell ids) casts each spell for
real on the caster after `spell` is learned and before the `initial` read (learned unless it is `spell`, cooldown
reset, power set, its `CasterAuraSpell` set, then a wait of its cast time plus the global cooldown) and reads its aura
on the caster (`<spell> charge_recharge setup <setup> aura`); an absent aura makes the verdict `unmeasured`. It is for
a charged spell usable only in a state a cast grants: Haunt 573425 (`SPELL_ATTR0_ONLY_STEALTHED`, `Stances` forms 28
and 30) after a real Underwalk 800797 (aura 36 form 30 and aura 16 stealth; `weapon_set` "Soul", as Underwalk's
`EquippedItemSubClassMask` 41105 holds daggers). `cancel_auras` (distinct spell ids) cancels each aura on the caster
(`cancel_aura`, the client's own cancel) before every cast after the first, the over-cast attempt included, and reads
it gone (`<spell> charge_recharge cancel <aura> before_attempt_<n>|before_overcast`); an aura still present makes the
verdict `unmeasured`. It is for a charged spell whose own aura refuses its next cast: Ghostly Weapon 803997
(`ExcludeCasterAuraSpell` 803997). Absent, both leave the scenario, model and judge unchanged.

An optional `unlearn` (distinct spell ids other than `spell` and its `setup_casts`; ADR 1574, provisional) unlearns
each spell right after `spell` is learned, before any read, so a passive that changes the cast or recharge timing
leaves the run; the contract names them and the model and judge are unchanged. Tinker: Makeshift Dynamite 572888
(2000 ms cast, `charge_at_cast_end`) with `unlearn: [75]`, as Auto Shot 75 grants +33% ranged attack speed while it is
known (`AscensionAutoShotHaste.cpp`), which shortens the ranged-slot cast and moves the charge spend earlier.

Two more opt-in fields (ADR 1666, provisional) serve a charged spell that needs a place or a target state.
`location` (the `metric_delta` `location` shape) starts the scenario there; `phase_auras` (`[spell, stacks, on, by]`)
sets each aura right before every cast, the over-cast attempt included. Absent, both leave the scenario, model and
judge unchanged. Stormbringer: Stormbreaker 705669, a hostile dispel refused in the Northshire sanctuary, casts in
Elwynn with Arcane Intellect 1459 and Prayer of Fortitude 21562 on the dummy and spell penetration 823764 on the
caster (3 charges, 15000 ms from SpellChargesCategory 40; the tooltip says 12 sec). `phase_auras` also funds a
resource spender: Updraft 570166 (20 Static per cast, CasterAuraSpell 681016) with Static 803102 at 100 stacks.

### Cast-gate scenarios (`behaviour_cast_gate`, `kind: "cast_gate"`)

Some tooltips state a castability condition on the *target*'s own health, rather than a magnitude or a count:
"Only usable on enemies below N% health." `values.py`'s `required_target_health_steps` already fixtures the
DBC's own `TargetAuraState` to the health percentage its own `AURA_STATE_HEALTHLESS_35_PERCENT`-style flag needs,
for the unrelated `effect_value` scenario that measures the spell's damage — but nothing asserted that the same
spell actually *refuses* the cast above that threshold, nor that a second spell's tooltip claim to bypass the
gate ("are usable regardless of your target's health percentage") does anything in practice.
`cast_gate_scenario` attempts the gated `spell` at the stock `dummy` fixture three times, `reset_cooldown` and a
fresh `set_power` before each attempt so a prior successful cast's cooldown or cost never contaminates the next:
once at the fixture's own default (full) health with neither spell known (must refuse with
`SPELL_FAILED_TARGET_AURASTATE`, 111); once with `bypass_spell` learned and cast on the caster first, at the same
untouched full health (must succeed, proving the bypass); and once with `bypass_spell` unlearned again and the
target's health lowered through `required_target_health_steps` (must succeed through the health gate itself, not
the bypass). `bypass_spell`, `bypass_name` and `bypass_quote` are optional together (ADR 0688): without them only
the refused and the allowed attempts run, and the entry yields the `blocked` and `allowed` expectations. The three attempts run in that order because `set_health_pct` can only lower a creature fixture's
health, never raise it back (`README.md`): the health fixture only applies to the last attempt, after both
full-health attempts are already measured. Each attempt's `cast_failure` is read straight off the harness's
existing metric (`cast_failure`), with no new metric: zero means the cast went through, any other value is the
native `SpellCastResult` reason the client was told.

The judge (`compare.behaviour_cast_gate_verdict`) reads the attempt's own `cast_failure` measurement and compares
it for exact equality against the `Expectation.displayed` reason code (`exact()`, the same integer-exact helper
`behaviour_count_verdict` uses): `ok` only when the measured reason matches exactly, `alert` otherwise, including
a "blocked" attempt that actually went through or an "allowed"/"bypassed" attempt still refused.
When the target state comes from an aura fixture (`AURA_STATE_FROZEN`, Frost Nova 122), the allowed attempt waits
`GCD_WAIT_MS` first, since that fixture has no wait of its own (ADR 0400).
An optional `dummy_distance` (yd, 0 < d <= 100) places the dummy through `dummy_placement` for a ranged gated
spell that the melee default refuses as too close (ADR 0698); absent, the dummy keeps the melee placement.

### Cast-condition scenarios (`behaviour_cast_condition`, `kind: "cast_condition"`)

Some tooltips state a castability condition on the *caster*'s own transient state rather than the target's
health: "Can only be used outdoors." or "Can only be used while Mounted." `cast_condition_scenario` attempts the
gated `spell` on itself twice, `reset_cooldown` and a fresh `set_power` before each attempt: once with the
condition deliberately unmet (expecting refusal with `blocked_result`), once with it met (expecting
`NO_CAST_FAILURE`, 0). Two conditions are modelled: `"outdoors"` teleports the caster between a known indoor
location and a known outdoor one (the same pair already proven in
`scenarios/reaper-ghost-form-indoor-corpse-reclaim-6437.json`, map 0, Firebrew Inn indoor at
`(-4840.67, -857.094, 501.997)` versus open-world outdoor at `(-9617.06, -288.949, 57.3053)`), each followed by a
2000 ms settle wait before the attempt; `"mounted"` applies or removes a generic ground-mount fixture aura
(458, Brown Horse, confirmed `SPELL_AURA_MOUNTED` in Spell.dbc effect 0) directly through the existing
`set_aura` action, independent of any class-specific mount ability.

The judge reuses `compare.behaviour_cast_gate_verdict` unchanged (the same exact `cast_failure`-vs-reason-code
comparison `cast_gate` uses): `ok` only when the measured reason matches exactly, `alert` otherwise, including a
"blocked" attempt that actually went through or an "allowed" attempt still refused.

### Cast-combat scenarios (`behaviour_cast_combat`, `kind: "cast_combat"`)

Some tooltips state the opposite of a castability restriction: that the spell works even in a state that, for a
sibling spell of the same shape, would normally block it. "Usable while in combat." on a spell whose only effect
is `SPELL_EFFECT_RESURRECT` is this shape: a stock resurrection spell (e.g. Redemption 7328) carries
`SPELL_ATTR0_NOT_IN_COMBAT_ONLY_PEACEFUL`, which the engine's own `CheckCasterAuras` path refuses with
`SPELL_FAILED_AFFECTING_COMBAT` whenever `caster->IsInCombat()`; the clause states this spell carries no such
restriction. `cast_combat_scenario` has the caster attack the stock `dummy` fixture (a real `CMSG_ATTACKSWING`,
so `Unit::IsInCombat()` - the harness's own `combat` metric - reads true, not a scripted shortcut), kills the
`ALLY` player fixture (`die`, the same dead-ally shape the generic rank scenario already proves for any
`targets_resurrect()` spell) and casts `spell` at `ALLY` while still fighting the dummy. Two measurements prove
the clause together, not one: `combat` (must read 1 - without this, a broken fixture that never actually entered
combat would let the cast "succeed" for the wrong reason, proving nothing) and `cast_failure` (must read
`NO_CAST_FAILURE`, 0).

The judge reuses `compare.behaviour_cast_gate_verdict` unchanged for both measurements (it only compares a
measured value to the `Expectation.displayed` float, regardless of which metric produced it): `ok` only when
each measured value matches exactly, `alert` otherwise, including a fixture that never reached real combat or a
cast still refused while in it.

### Cast-state scenarios (`behaviour_cast_condition`, `kind: "cast_state"`)

"Usable while feared." states that a spell goes through in a caster state that refuses other spells.
`cast_state_scenario` has the dummy apply `state_aura` to the caster (`set_aura` with `caster: dummy`, so the
aura is applied by `AddAura` from a hostile unit), attempts `control_spell` on the caster (a spell of the class
without the allowing attribute: must be refused with `blocked_result`), reads `aura` of `state_aura` (must still be
1, so the state held at the attempt), then attempts `spell` on the caster (must read `NO_CAST_FAILURE`). The control
comes first because the spell under test may remove the state it is allowed in. The three readings are judged by
`compare.behaviour_cast_gate_verdict` (exact).

`kept: true` (in place of `blocked_result`, ADR 1353) is the form for a state the caster's own casts end rather than
refuse, such as stealth: `Spell::prepare` removes the `AURA_INTERRUPT_FLAG_CAST` auras for a spell without
`SPELL_ATTR1_ALLOW_WHILE_STEALTHED` ("Does not break stealth"). The caster sets `state_aura` on itself, casts
`control_spell` on itself (`<spell> cast_state control` 0, `control_state` 0: the state is gone), sets the state
again after the global cooldown and casts `spell` on itself (`allowed` 0, `kept` 1). A control spell with the
attribute is refused at generation, and so is a tested `spell` that is `state_aura`, applies aura 16 or 36, or reaches
either through a trigger-spell effect (64, 142): its `kept` reading would be 1 without keeping anything (mentor
M-r6-6). Reading "Usable while stealthed" as "does not break stealth" is the attribute's
meaning, not a refusal; a hostile cast leaves this form out (Ranger Precision Shot 572113 has the attribute and still
ends Elude 801345 when it hits).

### Mount-block scenarios (`behaviour_cast_condition`, `kind: "mount_block"`, ADR 0202)

"preventing them from mounting" states that a unit holding `spell` cannot mount. `mount_block_scenario` teleports the
caster to the open-world outdoor site of the `cast_condition` kind (mounts are OUTDOORS_ONLY), learns `mount_spell`
(default Brown Horse 458, which must apply SPELL_AURA_MOUNTED), and sets `spell` on the caster with `set_aura`, cast by
the caster itself so that the aura's apply hooks run. It then attempts the mount: `<spell> mount_block <mount>
blocked` must read SPELL_FAILED_CASTER_AURASTATE (22) and `... unmounted` (the mount aura, after the cast time) 0.
`spell` is removed and the mount attempted again: `... allowed` reads 0 and `... mounted` 1, the control that the
mount works at this site. `spell` is then set again on the mounted caster: `... dismounted` must read 0. The five
readings are judged exactly (`compare.behaviour_cast_gate_verdict`). An entry's `blocked_result` (a positive
SpellCastResult code other than 255 `SPELL_CAST_OK`, default 22) replaces 22 in the `blocked` reading and the contract, for a spell whose block
reaches the caster through another check: Ranger Crippling Shot 804725 (aura 77 MECHANIC_IMMUNITY on the mount
mechanic 21) is refused 146 SPELL_FAILED_DAMAGE_IMMUNE by `Spell::CheckCast` (Spell.cpp:6288-6294, a self-cast spell
whose Mechanic the caster is immune to) (ADR [1368](../../../../docs/adr/1368-mount-block-stated-refusal-code.md)).
`blocked_code` is accepted as the same field (Sun Cleric Chains of Light 801524); an entry states one of the two,
not both. `aura_spell` sets that aura on the caster in place of `spell` (Sun Cleric 806697).

### Flee-block scenarios (`behaviour_cast_condition`, `kind: "flee_block"`, ADR 0298)

"preventing them from fleeing" states that a creature holding `spell` does not flee at low health.
`flee_block_scenario` spawns two defensive (`reaction` 1) creatures of `creature_entry`, which must have a SmartAI
flee-for-assistance row at low health, with 1,000,000 health each. The caster casts `spell` at the first
(`<spell> flee_block <entry> cast` reads 0, `... branded` 1), attacks it for 1000 ms so that it takes the caster as its
victim (`Creature::DoFleeToGetAssistance` needs one), stops and brings it to `flee_health_pct` with `set_health_pct`.
`moving` is then read `reads` times, `read_interval_ms` apart: `... blocked` is their sum and must be 0, and
`... held` (the brand, after the reads) 1. The second creature goes through the same steps without the brand:
`... control` is the sum of its reads and must be at least 1. Sums are judged by
`compare.behaviour_cast_gate_verdict` (`sum_labels`, exact, or a floor with `at_least`).

### Immunity scenarios (`behaviour_immunity`, `kind: "immunity"`)

"granting immunity to fear, charm, and horrify effects" states that named effects no longer land. `effects` lists
one fixture spell per named word (`words` must appear in `quote`), each with a single aura effect, so an immune
effect leaves no aura behind. `immunity_scenario` applies each fixture from the dummy with `set_aura` and reads its
`aura` (must be 1: the caster is not immune by itself), removes it, casts `spell` on the caster (cast reads
`NO_CAST_FAILURE`, `aura` of `spell` reads 1), then has the dummy cast each fixture at the caster `IMMUNITY_CASTS`
(3) times, a real creature cast with `TRIGGERED_FULL_MASK`, and reads its `aura` (must be 0). An accepted cast
that never lands reads 0 as well, so the scenario then waits out `spell`'s DBC duration (`<spell> immunity <spell>
expired` reads 0) and has the same dummy cast each fixture the same way again: `<spell> immunity <effect> control`
must read 1, the proof that the cast route lands at all (ADR 0134; the shape of the catalog's
`runemaster-hurricane-fear-immunity-7716`). Each control aura is removed after its reading. The control runs after
the immune window, not before it, because a landed creature fear raises the player's diminishing-returns level and
would shorten later fears for a reason unrelated to the immunity. A named word without a fixture stays an unproven
claim of the ledger entry. Judged exactly (`compare.behaviour_immunity_verdict`).
An optional `cast_target: "dummy"` (ADR 1197, with `aura` and the caster as subject) casts `spell` at the dummy, an
enemy target, for a spell that puts its immunity `aura` on the caster (Valkyr's Calling 520024 -> 520025); the
carrier is read with no extra settle, and an immune window (the cast read plus the dummy's casts) longer than the
carrier's DBC duration is refused as not modelled.
`target: "ally"` (ADR 0204) makes the grouped ally the subject: the ally player is added and grouped, the fixtures are
set on and cast at the ally, `spell` is cast at the ally and every reading is the ally's (Testament of Will 801455,
TARGET_UNIT_TARGET_ALLY: a slow 35317 and a root 47021).
`caster_auras` (ADR 0862) lists spell ids set on the subject with `set_aura` (1 stack) right before the cast attempt, for a
spell whose cast needs a window aura (Witching Shroud 805770 needs 805771); `dummy_distance` (ADR 0862) places the dummy
that many yd from the caster, for a stealthed subject that a creature sees only inside its combat reach
(`WorldObject::CanDetectStealthOf`). Both are absent by default and change no other entry.
`variant` (ADR 0864) inserts a word in every label of the entry (`805770 immunity arcane_physical 37133 with`), so a
second entry of the same spell keeps its labels apart. An effect with `"lands": true` is a landing control: it is read
present after the same casts under the immunity (no `words` match with the quote is needed), removed with `set_aura`,
and has no post-expiry control arm. Both are absent by default and change no other entry.
`expired_extra_ms` (ADR 1114, provisional) waits that much longer before the expired reading, for a carrier `aura`
that outlives the spell's duration by a stated linger (Big Bad Voodoo 802719 `field`: the spirit's field 802718 carries
a 2200 ms duration, 2500 ms); absent by default.

### Threat-slope scenarios (`behaviour_threat_slope`, `kind: "threat_slope"`)

"High Threat" damage carries no number in the tooltip; the owner set the expectation (2026-11-10: threat x2 on
damage, the flat +100 of `SPELL_EFFECT_THREAT` kept). `threat_slope_scenario` casts `hit_spell` once at a fresh
dummy and reads the dummy's `health` before and after and its `threat` on the caster. The judge
(`compare.behaviour_threat_slope_verdict`) takes the sum of the `SPELL_EFFECT_THREAT` (63) points of `hit_spell`
from the DBC as the flat part and computes `(threat - flat) / health lost`: `ok` within 0.001 of `expected_slope`,
`alert` outside, `unmeasured` when the cast failed or no health was lost. The verdict states the excluded slopes.

A `threat_slope` entry may name `flat_spells`, spells the hit triggers on the dummy whose `SPELL_EFFECT_THREAT` points
join the flat part, and the hit spell's `CasterAuraSpell` is set before its cast (ADR 0225). Sacred Swing 572769: the
slow 301061 it triggers adds a flat 50.

Opt-in fields (ADR 1203): `flat` adds a stated flat part (the SpellLevel initial threat of `Spell.cpp:5736-5737`),
`learn` learns spells after `hit_spell` (the talent), `label_suffix` keeps a talent entry and its control apart,
`settle_ms` lengthens the read wait for a delayed hit, and `unlanded` (needs `settle_ms`) reads
`spell_damage_count` of each named spell on the dummy after the threat read; a count above 0 makes the trial
`unmeasured`. Sun Down 572752 (flat 178, `settle_ms` 2500, `unlanded` [807175]) reads after its 572753 hit and
before the first Solar Flare tick; its control without the talent must read 1.0.

`setup_casts` (a list of spell ids, ADR 1398) casts each spell for real on the caster before the health read (learned
unless `learn` or `hit_spell` already holds it, cooldown reset, power set, its `CasterAuraSpell` set, then a wait of its
cast time plus the global cooldown) and reads its aura on the caster (`<spell> threat_slope <hit>[ <suffix>]
<setup>_aura before`); an absent aura makes the trial `unmeasured`. The judge is otherwise unchanged. It is for a
talent that is a stance to cast, not a passive: Dominion 807735 (`learn` and `setup_casts` [807735]) on Dreadwake
503531 (Frost), `flat` 58 = Dreadwake's `SpellLevel` (Spell.dbc), the initial threat `Spell::HandleThreatSpells` adds for
a spell with no `spell_threat` row (`Spell.cpp:5745-5754`), unscaled by the stance; expected slope 8.8 (4.4 x
`Rate.Threat.TankStance` 2.0). Its Shadow arm stays a gap (no castable Shadow hit: Horrorbolt is refused for mana).

### Event-delay scenarios (`behaviour_event_delay`, `kind: "event_delay"`)

A spell whose effect casts another spell some time later (`SPELL_EFFECT_ASCENSION_TRIGGER_SPELL_DELAYED`, ADR 0144)
names `observe_spell`, the delayed spell, and `expected_ms`, the delay its own `Spell.dbc` points give.
`event_delay_scenario` casts `spell` at the dummy `trials` times (default 3), `wait_ms` apart (default 3000, which
must exceed `expected_ms`), resetting its cooldown and setting its power each time. After each cast it reads
`event_first_ms` of the `spell_damage` stream of `observe_spell` on the dummy twice: since the cast packet of
`spell`, and since the cast packet of `observe_spell` itself (its cast-to-hit time, such as a missile's travel), and
the cumulative `spell_damage_count`. The judge (`compare.behaviour_event_delay_verdict`) takes, per cast, the first
reading less the second: the time from the cast to the delayed cast. It is `ok` when every delay lies within
`max(5% of expected_ms, 50 ms)` (two 25 ms stamps) of `expected_ms`, and `alert` otherwise, or when a cast is not
followed by a stamped hit. The second stamp is the in-trial control: a first version that compared the hit with the
cast alone read Norgannon's Wrath's blast at 1628-1636 ms (`.cache/verify-all/20261111-142214`), its 1500 ms delay
plus the 125 ms flight of 524740 (`Speed` 30). An entry whose `observe_spell` is its own `spell` is refused.
Optional `caster_auras` (spell ids) sets each aura on the caster (one stack) before every cast, after the
cooldown reset and power, as the aura-presence, cast-applies-aura, immunity and source-stack kinds do; the
contract and the expectation's model name them. Tinker 500249 carries spell penetration 823764: without it
the dummy resists the lesser Sticky Bomb 504667 that casts the observed 801009 about 12% of the time (ADR 1608).

### Proc-reset scenarios (`behaviour_proc_reset`, `kind: "proc_reset"`)

"Melee damage dealt now has a 10% chance to reset the cooldown and reduce the Energy cost of your next Argent Blade by
50%" states two outcomes of one chance roll. `proc_reset_scenario` casts `reset_spell` `baseline_trials` (20) times
without the passive and `trials` (100) times with it, each time from a reset cooldown and twice its power cost
(regeneration off), one cast per `cast_interval`. After each cast it reads the spell's `cooldown_ms`, the power left
and the cumulative `spell_cast_count` of `marker_spell`, the spell the proc casts. A trial fired when its count rose.
The judge (`compare.behaviour_proc_reset_verdict`, ADR 0150) needs, in every trial, a fired trial to read no cooldown
and a quiet one the cooldown still running, and the cast right after a fired trial to cost the reduced amount
(`marker_spell`'s one `SPELLMOD_COST` percent modifier applied to the cost) and every other cast the full cost; a
fired trial without the passive is a fault too, so the 20 baseline casts are the control arm. Any fault is an
`alert`; fewer than `min_events` (3) fired, quiet or discounted trials is `insufficient_trials`. The reset spell's
cooldown must outlast the interval between trials, or the scenario is `NotModelled`. So is a `marker_spell`
without exactly one `SPELLMOD_COST` percent modifier: the cost half of the claim would go unjudged. The cooldown
read depends on
the engine sending the cooldown before the hits (`Spell::_cast`, Spell.cpp:4029 and :4134), so a proc on the cast's
own hit resets the cooldown that cast started.

### Aggro-redirect scenarios (`behaviour_aggro_redirect`, `kind: "aggro_redirect"`)

Some tooltips state that casting the spell makes one or more hostile creatures switch their current attack
target (their "victim") to the caster: "Taunt an enemy to attack you" (single target) and "Taunt all enemies
within $N yds" (self-centred area). `Spell::EffectTaunt`/`AuraEffect::HandleModTaunt` both no-op unless the
target already has a non-empty threat list, so each listed dummy fixture must genuinely be in combat with
another actor first. Every creature fixture elsewhere in this harness spawns `REACT_PASSIVE`, under which
`CreatureAI::UpdateVictim` unconditionally calls `AttackStop()` on any victim every AI tick (confirmed by two
independent gameplay runs before this kind existed, see ADR 0056); `aggro_redirect_scenario` instead spawns
each dummy `REACT_DEFENSIVE` (`AGGRO_REDIRECT_REACTION`), relocates the `ALLY` actor next to it (the dummy is
stationary, to keep its own distance from the caster — what an area clause's radius is judged against —
unchanged) and has `ALLY` really attack it for one swing interval before stopping; a `victim` reading before
the gated cast asserts this precondition itself (the dummy's own victim is really `ALLY`), and one after the
cast per dummy proves whether it switched to `CASTER`. A `self_cast: true` entry (an area clause) casts
`spell` with no explicit target; otherwise the cast targets the first listed dummy (a single-target clause).

The judge (`compare.behaviour_aggro_redirect_verdict`) is an exact 0/1 comparison of the measured `victim`
reading against `Expectation.displayed`: `ok` only when a dummy expected to redirect reads `1` and one
expected not to redirect reads `0`, `alert` otherwise.

### Mount-grant scenarios (`behaviour_mount_grant`, `kind: "mount_grant"`)

Some tooltips grant a mount to the caster *and* the caster's party, and separately claim the caster can keep
casting afterwards without losing it: "You and your party members leap upon a divine steed," and "While active,
casting does not dismount you or your allies." `mount_grant_scenario` groups the caster with a second player
actor (`ALLY`, `values.ALLY`) in range, then casts `spell` once and reads `mount_display_id`
(`Unit::GetMountID()`) on both actors (the `granted` moment). It then casts a second, unrelated `persist_spell`
on the caster and reads `mount_display_id` on both actors again (the `persisted` moment). Each moment produces
one `Expectation` whose model carries both actors' own measurement labels (`caster_label`/`ally_label`) rather
than a single label, since both actors must satisfy the same clause together.

The judge (`compare.behaviour_mount_grant_verdict`) reads both of a moment's labels and compares each to the
entry's own `mount_display_id` for exact equality (`FLOAT_EPSILON`): `ok` only when both the caster and the ally
read the expected display id, `alert` if either does not, with the explanation naming both readings.

A `dispel_removal` entry may list `arms` (`name`, `target` `ally` or `dummy`, `removed`, optional `away_yd`,
`refused` and `caster_removed`): each arm sets the debuffs on the caster and on its target, reads them, steps
`away_yd` back, casts the spell at the target, reads the cast's `cast_failure` (judged exactly against `refused`,
default 0) and the debuffs again (0 when `removed`, else 1), and steps forward again (ADR 0189). `caster_removed`,
when set, replaces `removed` for the caster's reads of that arm only (ADR 0291). Silverhand Incantation 801465 clears
Sacred Restraint 102208 from both on an ally, from the caster alone on the dummy (ADR 0292), and from neither when
refused out of range (97).

### Amount-match scenarios (`behaviour_amount_match`, `kind: "amount_match"`)

"For the same amount" compares two amounts of one cast (ADR 0200). `amount_match_scenario` casts `cast_spell` at
`cast_target` once per trial, with the entry's `auras` set before each cast, and after `wait_ms` reads the non-critical
total and count of two sides, `first` and `second` (`metric` `spell_damage_total` or `spell_heal_total`, `spell`,
`target` the dummy, the ally or the caster). The judge requires, in every trial with an event on both sides, per-event
amounts within `tolerance` (default 1) of each other; fewer than half the trials with both is `unmeasured`. Silverhand
Incantation 801465 reads 740 damage on the dummy and 740 heal on the grouped ally per cast.

### Aura-presence scenarios (`behaviour_metric_delta`, `kind: "aura_presence"`)

Some active spells grant a metric's "present" state to a target rather than remove one: a self-targeted area
aura that radiates to nearby party/raid members ("granting the ability to walk on water"), or any other active
whose effect a harness metric already reads as a 0/1 flag. `aura_presence_scenario` learns `spell`, groups the
caster with `target` first when `target` is not the caster (the `group` action, so a party/raid area aura
reaches the second player fixture), measures `metric`/`fields` on `target` ("before"), casts `spell` on the
caster and waits `wait_ms`, then measures the same metric again ("after"). The judge
(`compare.behaviour_metric_delta_verdict`, the same one `metric_delta` and `dispel_removal` use) requires the
"before" reading to match `before_expected` (0.0: the metric must be absent beforehand) and the "after" reading
to match `expected` (1.0: the metric must be present once the spell has had time to apply); `alert` on either
mismatch, including a target that already carried the metric before the cast (a fixture bug, not a server
proof) or one that never gains it.

### Heal-block scenarios (`behaviour_heal_block`, `kind: "heal_block"`)

Some active spells make a target unable to be healed for a condition the tooltip states (a creature type, in
Interdict's case). `heal_block_scenario` casts `spell` on a `creature_entry` fixture (an enemy-targeted, hostile
fixture, unlike `aura_presence`'s ally one), measuring the `aura` metric for `block_spell` (the DBC-confirmed
heal-block mechanism's own spell id) on that creature before the cast and `wait_ms` after. The judge
(`compare.behaviour_heal_block_verdict`) reuses `behaviour_metric_delta_verdict`'s exact-match pattern:
`blocked: true` expects the mechanism aura present (1.0) after the cast, `blocked: false` expects it to stay
absent (0.0); both expect 0.0 before the cast. A creature self-casting an actual heal spell was tried first and
found unreliable in this harness independent of Interdict or creature type (see ADR 0059); measuring the
mechanism's own aura, the same idiom `dispel_removal`/`aura_presence` already use, sidesteps that entirely.
Several entries for the same spell (one per creature type under test) are disambiguated by the class file's
own `variant` field, the same mechanism `whirling_tempest`'s existing multi-entry clauses already use.

### Group-stack-cap scenarios (`behaviour_group_stack_cap`, `kind: "group_stack_cap"`)

"Does not stack with similar effects": `group_stack_cap_scenario` reads `metric` with neither passive known, after
learning `spell` alone and after also learning `partner`. The judge expects the combined reading at the stronger of
the two percentages (`effect` of `spell`, `partner_effect` of `partner`, read from the DBC), times any uncapped
`personal_effect`. The stronger is the one of larger magnitude in the direction both move the metric
(`behaviours.strongest_percent`): +5% over +4%, and -10% over -6% for reductions, as the server keeps the highest
absolute amount of an exclusive spell group (`Unit::GetHighestExclusiveSameEffectSpellGroupValue`,
Unit.cpp:5312-5314) and the most negative amount of a capped negative aura type (`Unit::GetMaxNegativeAuraModifier`,
Unit.cpp:7107-7121). Two percentages of opposite signs are refused when the scenario is generated.
`relation: "additive"` (ADR 0420), on `group_stack_cap` and `party_stat_ratio`, adds the percent as points instead of
multiplying: a crit chance of 5.25 reads 8.25 under +3%. Chilling Presence 300958: the grouped ally's melee crit
chance gains 3 points, and the caster's Frost spell crit chance gains 3 with Electrifying Aura 560568 as well, not 6.
An effect with `EffectRealPointsPerLevel` is read at the class file's `level`, counted from the spell's `BaseLevel`
(`Records.levels_above_base`), and the contract names it (ADR 1352); before, the read refused it and `generate`
stopped. Ranger Defense of the Ancients 705094 and Blood-Cursed Armor 685028 (both 390 armor + 25 per level above 30)
read 1140 each at level 60, so with `relation: "additive"` the combined armor is the baseline plus 1140, not 2280.

`party_stat_ratio` takes an optional `label_suffix`, appended to its label (`<spell> behaviour_party_stat_ratio
<suffix>`) so a second entry of the spell reads another quantity, and `raid: true`, which groups four filler players
(`ally2`..`ally5`) before the measured ally, so the harness converts the full party to a raid when the ally joins
and the ally is a raid member outside the caster's subgroup (ADR 0705). Witch Hunter: Monster Hunting 300872
`ranged` (the ally's ranged attack time, `metric_fields` `hand: 2`) and `raid`.

### Hit-ratio scenarios (`behaviour_hit_ratio`, `kind: "hit_ratio"`)

A percent bonus on the damage of one observed spell ("increases the damage of Chastise by 25% on enemies affected by
Tranquil Circle"): `hit_ratio_scenario` casts `observe_spell` at the dummy `trials` times in a control arm, then
`trials` times in a treatment arm, each arm with its own `auras` (`set_aura` before every trial) and `casts` (made
before every observed cast). It reads the cumulative `spell_damage_total` and `spell_damage_count` of the observed
spell at the dummy (`critical` filters hits) at the start of each arm and after every trial, so each trial gives
its own damage and hit count. `target_health_pct` holds the dummy at a health percent, `force_crit` forces melee, spell or
ranged crits (`ranged` sets `ranged_crit_rating` for a DmgClass 3 shot, ADR 0692), `learn` adds spells to learn, `label_suffix` names the label `<spell> behaviour_hit_ratio <suffix>`.
The trials must fit one scenario (`model.trial_limit`); a larger count is refused when the scenario is generated.
`cast_wait_ms` without a `cast_spell` (ADR 0203) waits that long after each cast of `observe_spell` itself, for an
observed spell whose hits are its own periodic ticks (Blade of Faith 803880, every 3000 ms: 3500 ms per trial).
`ally_distance` (ADR 0207) groups the ally with the caster and moves it that far before the trials, for an aura that
reaches party members within a radius; the ally must be the caster or the target (Fortified Body 300515: a self heal
of the ally at 30 yd and at 45 yd).
`force_crit: "weapon"` (hit_ratio only, ADR 1456, provisional) sets both `melee_crit_rating` and `ranged_crit_rating`: a
DmgClass 2 or 3 spell rolls the crit of its attack type (`Unit::SpellDoneCritChance`), and the Spell constructor picks
`RANGED_ATTACK` only for a ranged weapon spell, so a DmgClass 3 spell without the ranged slot (Lunar Lance 801132) may
roll the melee crit. `spell_crit_rating` does not reach either: Tyrande's Guidance 706572 read 0 critical hits of Lunar
Lance and Starfire Shot 804469 under `force_crit: "spell"` (lot S prove d05).
An arm `casts` item may be `{spell, target?, power?}` instead of a spell id (ADR 1226, provisional): the caster makes
that cast at `target` (`caster`, `dummy`, or `ally` when the ally is the scenario's caster or target; default the
dummy), with its power set to `power` right before it when stated, so a percentage cost does not drain the pool over
the trials. Bare ids and items without `target` and `power` generate the same steps; `crit_rate` refuses targeted
items (Sun Cleric Sacred Vessel 680648: Illumination 500143, an ally-target heal, cast at the caster).

The judge (`compare.behaviour_hit_ratio_verdict`, rules in `bonus.py`, ADR 0125) computes each arm's mean per hit
and the variance of that mean from the trials (`bonus.per_event_sample`), the bonus `(treatment / control - 1) x
100` and its 99% Welch half-width in points (`bonus.bonus_of`). The bonus passes inside the band of the owner's
ruling of 2026-11-11, the larger of 5% of the stated bonus and 2 points (`bonus.bonus_band`: "+20%" passes from +18%
to +22%, "+100%" from +95% to +105%):

- `alert` when the 99% interval lies outside the band, whatever the trial count;
- `insufficient_trials` when the half-width is above half the band (power), with `trials_needed` per arm;
- `insufficient_trials` when the interval holds 0 against a nonzero stated bonus (negative arm: the treatment arm
  is not told apart from the control arm);
- otherwise `ok` inside the band, `alert` outside it. There is no `tolerated` status.

Every judged verdict states the interval it actually excludes: a true bonus below `stated - band - half` or above
`stated + band + half` reads `ok` with less than a 0.5% chance (`bonus.excluded_text`). `detail.sized_trials` is the
trial count whose half-width would be 0.8 of the power limit; the `prove` pilot (`pilot.hit_ratio_pilot`) runs the
hit-ratio entries at 20 trials, then generates the judged runs at that size, capped at the trial limit; an entry's
`min_trials` floors that size (ADR 1255). Fewer hits
than half the trials in either arm is `unmeasured`.

The other ratio checks (`behaviour_ratio`, `behaviour_party_stat_ratio`, `behaviour_duration_ratio`,
`behaviour_metric_ratio_delta`, `behaviour_absorb_pierce_ratio`, `behaviour_group_stack_cap`,
`behaviour_crit_magnitude`) judge one reading each; their explanation and `detail.excluded` state the conformant
range they exclude outside (`compare.with_excluded_band`, the `tolerated` range included for `behaviour_ratio`),
without a sampling interval.

### Group-target scenarios (`behaviour_cast_condition`, `kind: "group_target"`)

"Place a blessing on a party or raid member" states who may receive a spell. `group_target_scenario` casts `spell` at
the `ally` player while it is ungrouped (`<spell> group_target outsider cast` must read `outsider_result`,
`SPELL_FAILED_BAD_TARGETS` 12 by default, and `outsider aura` 0), then groups it and casts again (`party cast` 0,
`party aura` 1), then, unless `raid` is false, adds three fillers and a fifth member, which converts the full party to
a raid (`group` action), and casts at that member (`raid cast` 0, `raid aura` 1). The outsider arm is the control:
the same cast refused without the group. Judged exactly (`compare.behaviour_cast_gate_verdict`).

### Cost-gate scenarios (`behaviour_cast_condition`, `kind: "cost_gate"`)

"Reduces the Energy cost of X by 5" and "Reduces the cooldown of X by 5 sec" state a reduction that decides whether
a cast goes through. `cost_gate_scenario` attempts `gated_spell` at the reduced level: `resource: "power"` sets the
caster's power to the reduced cost (rounded up; regeneration is off), `resource: "cooldown"` attempts it
`reduction` less than its cooldown plus `margin_ms` (500) after a priming cast. A cooldown gate whose `gated_spell`
has `SPELL_ATTR0_COOLDOWN_ON_EVENT` and a self aura (ADR 1364) cancels that aura right after each priming cast, so the
cooldown runs from there (Elude 801345). An optional `caster_health_pct`
(ADR 1197, 1-99, with `after_casts`) sets the caster to that percent of the health fixture before every arm's after
casts, so a heal among them is effective (a proc on an effective heal, Hope 300349). Arms, each with its own
`cast_failure` reading `<spell> cost_gate <gated>[ <label_suffix>] <arm>`. An optional `target_entry` (ADR 0737, dummy
target only) replaces the dummy's creature entry, for a gated spell that only some creature types accept (Brand of
the Unworthy 501380 on Kobold Vermin 6, a Humanoid); the steps and the judge are unchanged:

- `without`: the talent unknown, refused (`SPELL_FAILED_NO_POWER` 85 or `SPELL_FAILED_NOT_READY` 67): the control;
- `with`: the talent learned (or `talent_aura` set, whose presence is then read before each talent arm's attempt as
  `<label> aura`, expected 1), goes through (0);
- `next` (`next_arm`): a second attempt right after `with`, without the `setup_casts`, refused: only the next cast
  is reduced. A power gate whose gated spell has a cooldown clears it first (ADR 0675), so the cooldown the `with`
  cast started cannot refuse it (Vault 500085, 12000 ms, under Bringer of Darkness 500101); a `talent_aura` is then
  read absent (expected 0): the `with` cast consumed it;
- `beyond`: one power point below the reduced cost (two when the reduced cost is fractional), or `margin_ms` before
  the reduced cooldown, refused: the reduction is no larger than stated;
- `held` and `expired` (`aura_duration_ms`, power gates opened by `setup_casts` only): the attempt
  `duration_margin_ms` (300) before and after the stated end of the aura the setup cast grants, through and refused.

`setup_casts` (`[spell, target]` pairs) are cast before each arm's attempt, for a reduction granted by another cast
("Casting Benediction now reduces the cost of your next Temple Guardian"). A `target` of `ally` adds the ally
player, and the caster steps back `CHARGE_OFFSET_YD` before each attempt of a spell that closes the distance. A
reduction that leaves no level only it separates (`beyond` below 0, the reduced level at or above the base, or a
cooldown wait under the global cooldown) is `NotModelled`. Judged exactly (`compare.behaviour_cast_gate_verdict`).

`cast_auras` (ADR 0674) has the class-file field's shape (`[{spell, auras, reason}]`) on the entry itself: each
listed aura is set on the caster before every cast of that spell in the scenario (setup, priming, after and attempt
casts), for a caster aura that CoA code requires at load while the raw DBC has `CasterAuraSpell` 0 (Trapper 681180:
the four Trap launchers need Trap Launcher 802272, `AscensionWitchHunterCompletion.cpp:114-119`). An item may carry
`stacks` (a positive integer, default 1) for an aura that must hold several stacks (Solar Power 500149 at 20 stacks
before Dawn 804584). The class-file field stays with value and hit scenarios, so an entry without it is unchanged.

`talent_cast` (ADR 0677, a `talent_aura` set once) grants the `talent_aura` by a real cast of it at the caster, after
learning it, instead of `set_aura` (Dawn Knight 680497: 681390 makes the next Dawn Blade free).

`after_casts` (`[spell, target]` pairs, cooldown gates only) are cast `after_wait_ms` after the priming cast, each
after a reset of its own cooldown; the cooldown wait is shortened by the same `after_wait_ms`, so every arm is still
timed from the priming cast. An after cast that is the entry's own `spell` is cast and learned only in the arms with
it; every other after cast is learned at the start and cast in the `without` arm too, so the control differs from the
talent arms in the talent alone (Eternally Devoted 573452 casts Righteous Upheaval in all three arms). It is for an
active that cuts a running cooldown:
Profound Enlightenment 680953 "reducing the remaining cooldown of Testaments by $s1%" is cast 20000 ms after Testament
of Faith 801478, when 160000 ms remain, so `reduction` is 80000; a cut of half the full cooldown would let the
`beyond` attempt through. A power gate, or an `after_wait_ms` not below the `beyond` wait, is refused.

The `after_casts` spells are learned with the gated spell (One With The Light 504807: Righteous Upheaval 572027
after the priming cast of a Libram, Force of Golganneth, Divine Force or Testament of Will). `talent_aura_each_arm`
sets the `talent_aura` afresh (stacks 0, then 1) before every talent arm with a setup, for a buff shorter than the
cooldown wait (Libram of Zeal 801466, 20000 ms, gating Righteous Upheaval's 20000 ms cooldown).

`target_health_pct` (ADR 0205, the dummy only) sets the dummy to that percent of its health once before the arms, for a
gated spell with a target health aura state (Titanstrike 806521, below 20%, under Testament of Strength 300514).
`charges` (ADR 0211, a cooldown gate of a `talent_aura`) attempts the gated spell again after the `with` arm, at the
same wait and without a fresh aura or a cooldown reset: casts 3 to `charges + 1` go through and cast `charges + 2` is
refused (labels `... cast_<n>`; Testament of Strength's next 3 Titanstrikes).
On a power gate (ADR 1538; `talent_aura_each_arm`, no next, unset or duration arm) the `with` arm's attempt is cast
1; the gated spell is attempted again at the same reduced power after each global cooldown, its cooldown reset,
without a fresh aura: casts 2 to `charges` go through, the talent aura is read absent after cast `charges` (label
`... cast_<charges> aura`) and cast `charges + 1` is refused 85 (Heroism 707822, ProcCharges 2: the next 2 Pulverizes
or Broad Sweeps are free).

A cooldown gate may wait up to the accelerated cap (`hits.MAX_ACCELERATED_SCENARIO_MS`, ADR 0152), as expiry
scenarios may; a power gate keeps the ten-minute budget. Eternally Devoted 573452 gates Libram of Tenacity 801461's
180000 ms cooldown and waits 549400 ms, so it runs only on the accelerated clock.

A power gate whose reduction leaves the cost at 0 ("free of cost") has no `beyond` arm: no level lies below 0 (ADR
0185). A setup cast at the `ally` adds the ally player whatever the entry's `target`; a setup cast that closes the
distance is preceded by the step back, and `restore_charges` restores its charges first. Determined 705256: Holy
Cleave 573049 at 0 Energy is refused without it, goes through after a Temple Guardian 803792, is refused on the next
attempt, and goes through 300 ms before and is refused 300 ms after the 5000 ms end.

A negative `reduction` on a cooldown gate states a longer cooldown ("and its cooldown by 5 sec", Patience 712678 on
Interdict 560116). The arms are then `without` (through `margin_ms` after the base cooldown, the control), `base`
(with the talent, refused at that same wait), `with` (through `margin_ms` after the lengthened cooldown) and `beyond`
(refused `margin_ms` before it). An increase not above twice `margin_ms` is `NotModelled`; next, duration and
after-cast arms are refused.

`area_dummies` (ADR 1218, provisional; a list of 1 to 9 distances in yd, cooldown gates whose `after_casts` all
target the dummy, no `resets`) adds the copies of the dummy that the `metric_delta` option of the same name adds
(`area1`, `area2`, ...), so an area after cast strikes several targets in the arms that make it. The entry states the
whole cut in `reduction` (the DBC per-target amount times the targets struck). Solar Nova 681433 `cd_conquest_area`:
three targets, 3000 ms of Conquest 800764's 30000 ms, `margin_ms` 60 excludes the cuts of two and four targets.
Absent, the scenario keeps its one dummy.

`resets: true` (cooldown gates with `after_casts` only) states a reset of the running cooldown: the two arms attempt
the gated spell `margin_ms` after the after casts, `without` refused (the control) and `with` through; there is no
`beyond` arm, since any later attempt goes through. Tome of Light 805422 resets Barrier of Light 805417
(`AscensionTemplarAuras.cpp:122-128`): Barrier is primed, Tome is cast 2000 ms later, Barrier is attempted at 2500 ms.

`refused_with: true` (only with `resets`, ADR 1203) states a reset that must not happen: the `with` arm expects the
refusal code, as `without` does, and also reads `cast_failure` of the entry's spell just before the attempt (label
`<spell> cost_gate <gated>[ <suffix>] with after_cast`, expected 0), so a refused after cast alerts instead of reading
as a refused reset. Solar Concord 301266 under the other phase's aura uses it.

`relocate_before_attempt` (`{"dx": yards}`, nonzero, at most 20, one harness `relocate` step, ADR 1278) adds a `relocate` step of the caster right
before each judged attempt of the gated spell, facing unchanged. It is for a cooldown cut by an after cast that moves
the caster (a dash past the dummy); with `only_arm` every arm starts from the fixture position, so one shift undoes the
dash. Reachwalker 705135 (Chaos Rush before Felhoof Charge) uses it.

`rooted_dummy` (`true`, dummy target only) roots the dummy once before the first arm with Self Root Forever 42716
(`set_aura` with the dummy as target and caster, as `aggro_redirect`'s `rooted`). `Spell::EffectKnockBack` skips a
rooted target, so a gated spell that knocks the dummy back leaves it in range for the next attempt. Ranger Snapseed
804027 (Effect[2] triggers the knockback 807167) uses it (ADR 1347).

`force_crit` (`melee`, `spell` or `ranged`; cooldown gates with `after_casts` and no `resets`, ADR 1483, provisional)
gives the caster's player fixture the forced crit rating of `metric_delta`'s `force_crit` (`FORCED_CRIT_RATING`) in
every arm, so an after cast whose crit feeds the cut strikes critically; the steps and the judge are unchanged.
Venomancer Protogenesis 707620: one critical Venom Fang brings Protogenesis 504404 (9 stacks set by `cast_auras`) to
its cap, and the consumption cuts Expulsion 807598 by 3000 ms.
A power gate opened by `setup_casts` takes `force_crit` too (ADR 1551, provisional), so a setup cast whose crit grants
the reduction strikes critically; it is refused there with `after_casts`, `next_arm`, `unset_arm` or `charges`, since
the forced crit of the gated cast itself could grant the reduction again. Guardian Valiant Knight 582937 `crit_free`:
a forced-critical Ram 573211, then Pulverize 800311 at 0 Energy, refused without the passive, through with it, through
300 ms before and refused 300 ms after the 6000 ms of Valiant Knight 583027.

`target_auras` (`[[aura, stacks], ...]`, positive whole numbers, dummy target only, ADR 1395) has the dummy set those
auras on itself (`set_aura` with the dummy as target and no `caster`, as `absorb_pierce_ratio`'s `target_auras`) right
before every cast of the gated spell, the priming casts and the judged attempts, so a gated dispel finds something to
remove each time instead of being refused with `SPELL_FAILED_NOTHING_TO_DISPEL` (86) in every arm. The arms, their
readings and the judge are unchanged. Reaper Reaver 807419 (Soul Shear 520862, Effect[0] 38 dispel magic at an enemy)
sets Power Word: Fortitude 1243 and Arcane Intellect 1459 (both Dispel 1).

`cooldown_from_cast_end` (`true`, cooldown gates only, ADR 1444, provisional) times the gate from the end of the gated
spell's cast: a spell with a cast time starts its cooldown when the cast ends, so every `cooldown wait` and every arm's
`global cooldown` wait grow by the gated spell's cast time (`SpellCastTimes` of its `CastingTimeIndex`; `SpellInfo::CalcCastTime`
no longer adds 500 ms to ranged-slot spells, and haste is not modelled). The arms, their levels and readings are unchanged. It refuses an instant gated spell and a gate with
`resets`, `after_casts`, a `strike`, `charges` or a cooldown that starts on aura removal. Moonmancer 680810 (Starcall
302569, 2000 ms cast, 12000 ms cooldown, -50%) needs it: timed from the cast start, the `with` attempt came 4500 ms
into the 6000 ms reduced cooldown and was refused.

`clear_excluding_aura` (`true`, cooldown gates only, ADR 1451, provisional) removes the caster's aura named by the
gated spell's `ExcludeCasterAuraSpell` (harness `set_aura` at 0 stacks) right before every cast of the gated spell,
the priming casts and the judged attempts, so a spell whose own aura forbids its recast meets only its cooldown. The
waits, arms, readings and judge are unchanged. It refuses a power gate, a gated spell without `ExcludeCasterAuraSpell`
and a cooldown that starts on aura removal. Star-Charged 500608 needs it on the Aspects (Aspect of the Moonwell
574360, Aspect of the Warden 801128: infinite own aura, `SPELL_ATTR0_NO_AURA_CANCEL`); without it the `with` and
`beyond` attempts read 22 (`SPELL_FAILED_CASTER_AURASTATE`).

`location` (`{"map", "x", "y", "z", "o"[, "ignore_access"]}`, the `metric_delta` `location` module's shape, ADR 1405,
provisional) starts the scenario at that position, so the dummy stands along x from it. `Spell::CheckCast` refuses a
dispel at a non-friendly target with `SPELL_FAILED_NOTHING_TO_DISPEL` (86) when the caster or the target is in a
sanctuary (Spell.cpp:6331-6340), and the default start, Northshire Valley (AreaTable 9, flags 0x4840), carries
`AREA_FLAG_SANCTUARY` 0x800. The steps, the arms and the judge are unchanged; the contract names the start. Reaper
Reaver 807419's Soul Shear arm uses the Elwynn Forest start of `TAKEN_HIT_PVP_LOCATION` and of Witch Hunter Purge Evil
572306 (map 0, -9617.06, -288.949, 57.3053; AreaTable 12 flags 0x40).

`forced_roll` (a talent id, ADR 0545) adds the forcing fixture of mentor ruling N-a1 to a cost gate whose opening
needs a proc: a SPELLMOD_CHANCE_OF_SUCCESS +1000% spell modifier mutant on that talent right after the learns, so its
roll lands on every setup or after cast, removed at the end and read gone (the `released` label, 0). It is for effect
claims only; the talent's chance stays with its proc entry. Refreshing Chill 300940 (`resets`, Command: Undead after
Ice Barrage) and Deadly Bond 704724 (a free next Command) use it.

`learn`, `shield_after_learn` and `strike` (ADR 0971, opt-in) give a cooldown gate the fixtures of `metric_delta`: `learn`
lists spells learned at the start; `shield_after_learn` (`{item, slot, rejected_before: false}`) adds and equips the
shield once after the learns, in every arm (Pavise 520865 under Dead and Gone 705524); `strike` (`metric_delta`'s
fields, none of `in_before`, `owned_entry`, `after_trigger_ms`) makes a striker cast at the caster `after_wait_ms` after
the priming cast in every arm, with `strike_victim_auras` (`[[spell, stacks]]`) set on the caster first (Vulnerable 213
for a guaranteed critical strike; Alertness 681152 on Witching Shroud 805770).

### Hit-ratio control exclusion

`control_excluded` (`{"residual": p}`, ADR 0722, mentor D-178) judges a plain percent bonus whose G-19 band holds 0
(+2% passes from 0 to +4): the one-sided `1 - p` bound of the bonus must exclude 0, the standard error must be at most
the stated bonus over `2 t` (else insufficient trials, with the trials needed), and the estimate must lie in the band.
A zero-effect server then alerts instead of being withheld. Dusk 300571 and Dawn 705484 use `p` 1e-4.

### Hit-ratio band on the stated value

`band_points` (a number above 0 and below 2) narrows the judged band of a hit ratio to that many points of the ratio
bonus, for a stated value whose G-19 band, mapped through a known formula, is tighter than two points of the ratio.
Vindicator 704938 states 10% of the armor ignored: at 5528 armor and K 5500 the G-19 band 8% to 12% maps to +4.18% to
+6.40% of damage, so the entry carries `band_points` 1.1 on the expected +5.28%. The verdict states "the band of the
stated value", and the pilot sizes the trials to it.

### Hit-ratio heals and actors

A `hit_ratio` entry may set `metric: "heal"` to read `spell_heal_total` and `spell_heal_count` instead of the damage
metrics, `caster` (default `caster`) for the player that casts the observed spell and takes the readings (the
harness reads a player's own heals), and `target` (default the dummy). An `ally` caster or target adds the ally
player. The arms' `auras` are still set on the caster, so a talent set in the treatment arm reaches healing done when
the caster heals and healing received when the ally heals the caster. The caster is armed for the observed rank
(`values.armed_for`), so a rank that needs a weapon class can be observed.
`cast_unit_auras` (`[[spell, stacks], ...]`, ADR 0494) are set on the casting unit before every cast in both arms,
the ally when it casts: a precondition fixture on the unit whose hits are read (Corpse Wagon 503738 party: 823764 on
the casting ally removes its partial resists). Swing entries refuse them.
`owned_auras` (`[[spell, stacks, entry], ...]`, ADR draft nf-e) need `caster_entry` and name it in every row: each aura is set on that
owned creature (harness `set_aura` with `owned_entry`) before every observed cast in both arms, a precondition fixture on the
creature whose hits are read (Witch Hunter 680255 `hound_crit`: 984954 forces the Shadowhound pet's 706332 crits).
Per arm (ADR 1599, provisional), the `control` or `treatment` object takes three owned-creature fields, each naming the
`caster_entry` and refused beside swings. `owned_auras` there sets its rows on that creature in that arm only, before
every observed cast; 0 stacks removes the aura, so a treatment trial starts without the aura its own cast is about to
apply (Machine Synergy 707278 on the Sentry Turret, 707277 `synergy_damage`). `gate` asserts that the creature holds a
named aura (`owned_creature_count` with `spell`, `min` 1, `within_ms` up to 30000): once before the arm's first read
after its `casts` (504680 `summon_damage`: the X-13's 524935 field on the turret), or with `each_trial_settle_ms` in
every trial, where both arms wait that long after the observed cast and read their hits there, and the judge counts
only the hits between that read and the trial's end read (`gate_pairs`). A once gate's `lasts_ms` is how long the
gated aura stands after the gate; the trial limit then holds only the trials whose waits from the gate to the last
read fit in it, so the pilot cannot size the arm past the aura. `retire` (`casts`, `entry`, `within_ms`) casts a
toggle such as Build: Sentry Turret 500239 and asserts that no such creature remains before the arm's warmup builds a
new one; the first arm refuses it, and it needs a `warmup`.
`target_auras` (`[[spell, stacks], ...]`, ADR 0542) are set on the cast target by the caster before every observed
cast in both arms: a precondition fixture on the unit that is hit, such as a frozen state for a crit claim "against
Frozen targets" (Chilling Presence 300958: Ice Lock 22856 on the dummy before every Ice Barrage). Swing entries and a
caster target refuse them.
With a player `target`, `target_health_pct` sets that player to the percent of the fixture maximum before every
observed and warm-up heal instead of holding the dummy once, for a heal whose script only reacts to a healed amount
(Light's Guidance 524765 casts nothing after a Benediction on a target at full health).
`read_target: "caster"` (ADR 1397, `spell_heal_total` only, the caster casting at another target) reads the heals
that land on the caster instead of on the cast target: the arms still cast at `target`, and only the `target` of the
heal total and count reads changes. A leech heals its caster for a cast at the dummy: Harvester's Scythe 805188 reads
Soul Strike 500646's heal 500522 on the caster. `crit_rate`, `rate`, `caster_entry` and a caster target refuse it.

A `hit_ratio` entry may also set `fixture` (`attack_power`, `ranged_attack_power`, `spell_power`: flat fixture bonuses
of the caster player, `README.md` player fixture fields) so the stat part of a formula dominates its die, and
`warmup` (spells cast at the start of each arm, after the arm's auras and before its start reading) so a stacking
damage over time is read at full stacks in both arms. A magic-school observation against the dummy sets the aura
823764 ("beeg spellpen", `SPELL_AURA_MOD_TARGET_RESISTANCE` -9999 on the magic schools) in both arms: the dummy's
level-based magic resistance (`Unit::GetEffectiveResistChance`, `UsesLinearMonsterResistance`) otherwise spreads the
hits by partial resists (Chastise: 269 to 408 per non-critical hit), which no trial count within one scenario
overcomes.

`off_hand_item` (an item of the class file's `off_hand_weapons`) wields that off hand beside the class file's
one-handed main hand: the main hand replaces the reference weapon and the off hand is equipped after the base steps,
with no Dual Wield grant unless the `off_hand_weapons` entry states `grants` (spell ids learned right before the
equip, ADR 1198; Sun Cleric 30754 with 707072). A spell carrying `SPELL_ATTR3_REQUIRES_OFF_HAND_WEAPON` then reads the off hand. A class
with `weapon_sets` (see [Weapon sets](reference-character.md#weapon-sets)) leaves `off_hand_item` out: the set of
the cast spell equips its own off hand. With
`swing_hand` (0 main hand, 1 off hand) and `metric: "melee_damage_total"` the arms observe auto attacks instead of a
cast: each trial attacks the dummy for one swing interval of that hand's weapon, stops, settles 100 ms and reads the
plain (not critical unless `critical` says so, not glancing) hits of that hand. Stopping before the reads keeps a
swing from landing between the total and the count. An off-hand `swing_hand` needs `off_hand_item`; a swing entry
takes no casts, warmup or target health, and has no `observe_spell` (ADR 0142).

`swing_cast` (ADR 1634, provisional; `hit_ratio_swing_cast.py`) on a `swing_hand: 0` entry with
`metric: "spell_damage_total"` names a spell carrying `SPELL_ATTR0_ON_NEXT_SWING_NO_DAMAGE` (Attributes 0x4,
`Spell::IsNextMeleeSwingSpell`): before every swing the caster casts it at the dummy (power set by `cast_power` or
its flat cost, cooldown reset, then the global cooldown wait), the cast queues and strikes on that swing, and the arms
read the damage and hits of that spell (the `critical` filter and `rate: "critical"` as for a cast entry) instead of
the main-hand melee hits. A trial whose swing lands no hit of it is not counted, and a refused cast voids the run as
`void_on_cast_failure` does. Refused with another hand, a spell without the attribute, `versus`, `expected_token`,
`scale_auras` or an `off_hand_item`; the swing mode's other refusals stand. Bloody Fighter 705167 on Brutal Swing
501001: +5 critical points over 253 parts of 50 swings per arm.

`void_on_cast_failure: true` (ADR 1223, provisional) voids the trial when the run's `cast_failures` lists a refused
cast: the verdict is `unmeasured`, never ok or alert, and the contract says so. Absent by default; it changes no
step, so a run without a refusal is judged as without the option.

`treatment_amounts: [[spell, effect, amount], ...]` (ADR 1372, provisional; `hit_ratio_amounts.py`) reads the caster's
`aura_amount` of each before every treatment observed cast, after the arm's casts and lead wait. Every read of every
part must equal its amount; otherwise the verdict is `unmeasured` ("the treatment cause was absent"), never ok or alert,
and when they hold the explanation counts the reads. It proves that the cause was present at each trial, which a
warmup or summon shorter than the arm cannot (mentor M-r17-1). Refused with swings or a rate. Guidance 532261: one
Dragonhawk counted, effect 0 = 1, before every treatment Quick Shot.

`mean_ratio: {"of": LABEL, "arm": "control"|"treatment", "expected": ratio, "band_points"?: n}` (ADR 1374,
provisional; `hit_ratio_mean_ratio.py`) adds a second expectation, `<label> mean_ratio`, that compares this entry's
per-hit mean on one arm with the same arm of another `hit_ratio` entry of the class file (another scenario, typically
another `weapon_set`), each pooled over its parts: the ratio of the two means against `expected`, with the hit_ratio
band (the larger of 5% of the ratio and 2 points, or `band_points`) and the Welch interval of two independent samples.
The partner must exist, differ from the entry and count the same metric, critical filter and observed spell; a
partner or own part that did not run, another metric or a missing read is `unmeasured`. Refused with swings, a rate,
versus, `expected_token` or stated parts. Flank 582530 Daggers set against Polearm set (Ranger claim 376): the
dagger doubling shows in the absolute means, which a within-entry ratio cancels.

`mean_ratio.per_cast: {"hits", "of_hits", "source", "shared_auras"}` (ADR 1423, provisional, opt-in) compares the
per-cast damage of two different spells: each side's per-hit mean times its stated landed hits per cast (`hits` for this
entry, `of_hits` for the partner, whole counts from 1; `source` says where they come from and goes into the contract).
With it the partner may observe another spell; metric and critical filter must still match, and both entries must
hold the same caster fixture (`weapon_set`, `fixture`, `caster`, `caster_entry`, `level`, `target_entry`) and every
`shared_auras` `[spell, stacks]` in the compared arm's `auras` (the stated attack power fixture). A trial that lands more
hits than its stated count is `unmeasured`; fewer (a miss) leaves the per-hit mean, so the ratio is of landed damage.
The verdict detail gives the landed hits per trial of both sides. Reaper claim 349 part 4: Shudder Scythe 801322 (5
strikes per cast) over Murder 504622 (1 hit) at the 35785 attack power arm, stated 1.0759
(`.agents/plans/reaper-conformance/flow/lot-a/design-349-part4.md`).

`stat_slope: {"stat": "attack_power"|"block_value", "coefficient": c, "source": text, "held"?: [stat, ...],
"done_factor"?: bool}` (ADR 1504, provisional; `hit_ratio_stat_slope.py`) judges a stat term of a damage formula instead
of a ratio. Before every observed cast of both arms the caster's `stat` and each `held` stat are read (`<label> <arm>
stat_slope <stat> <trial>`); the arms set two values of the stat with an arm aura and its `aura_amounts`. Each stat must
read one value per arm over all trials and parts, the `held` stats the same value in both arms, and the two arms
different values; otherwise, or with a read missing, the verdict is `unmeasured`. The judged value is the per-hit
difference of the treatment arm over the control arm against `c` times the read stat difference (the flat-difference
judge of `expected_token`: the band is the larger of 5% and 2 points), and the explanation gives the measured slope per
point with its 99% interval. With `done_factor` (a melee or ranged spell only) `melee_spell_damage_done_scripted` of a
1000 probe of the observed spell at its target is read before every observed cast, must read the same in both arms, and
scales the stated difference by its value over 1000 (a done modifier on the whole hit is read, not assumed). The entry
`expected` is `c`; the ratio of the arms is not judged. Refused with swings, a rate, versus, `expected_token`, stated
parts, `mean_ratio`, `second_hit_expected`, `control_excluded`, `band_points` or a caster other than the player. Absent,
the scenario and model are unchanged. Knight of Xoroth Shieldgore 301302 (rank 7 806874): `ap_slope`, QA Test +1000
Melee and Ranged AP 10031 effect 0 at 1000 and 3000 with block value held, coefficient 0.35 from the tooltip, done
factor read (800 of 1000 on this server); `block_slope`, QA Test +100 Block Value 10037 effect 0 at 1000 in the
treatment arm only with attack power held, coefficient 1 from the server (owner question Q-kx-1; not counted before the
ruling).

`spell_power` (ADR 1512, provisional) is a third stat: the entry names `"school": 1 to 6`, exactly when `stat` or `held`
holds `spell_power`, and the read is `spell_power` of that school (`Unit::SpellBaseDamageBonusDone`). `done_factor` on a
magic spell (DmgClass 0 or 1) reads `spell_damage_done` of a 1000 probe of the observed spell at its target
(`Unit::SpellDamageBonusDone`) instead of the melee probe, and the model records `"done_metric": "spell_damage_done"`;
a probe that moves with the spell power reads differently in the two arms, so the verdict is `unmeasured`. Knight of
Xoroth Seeking Flame 560668 `sp_slope`: QA Test +1000 SP 10030 effect 0 (aura 345, all schools) at 1000 and 3000, fire
(school 2) spell power read, attack power held, coefficient 0.336188 from the tooltip `$spfi*0.336188`.

`stamina` (ADR 1554, provisional) is a fourth stat, read as the caster's `stat` 2 (Stamina): a damage formula with a
Stamina term takes two Stamina values from an arm aura and its `aura_amounts`, with `attack_power` held. Guardian
Spiked Reinforcement 803131 `spike_sta_slope`: ${$STA*0.0375} of 653131's tooltip.

`ranged_attack_power` (ADR 1639, provisional) is a fifth stat, read as the caster's `ranged_attack_power`: a ranged
formula's `$RAP` term takes two values from an arm aura that raises melee and ranged attack power, with
`attack_power` held. Barbarian Maiming Spear 806892 `rap_slope` (0.365, QA Test +1000 Melee and Ranged AP 10031) and
Puncture Wound 805997 `bleed_rap_slope` (0.055 on the bleed 804143, with `done_factor`).

`spirit` (ADR 1694, provisional) is a sixth stat, read as the caster's `stat` 4 (Spirit): a formula's `$spi` term, or a
Spirit-to-ranged-attack-power conversion, takes two Spirit values from an arm aura and its `aura_amounts` (QA Test
+1000 Spirit 486). Chronomancer Wand Expert 574308 and Wand Mastery 806216 `spirit_slope` (0.2 per point of Spirit
through the wand's ranged attack power) and Discovery 704197 `spirit_slope` (0.25).

`armor: true` (ADR 1539, provisional; a Physical observed spell, SchoolMask 1, only) reads the target's `armor` and the
caster's `view_level` of it before every observed cast (`... stat_slope target_armor <trial>`, `target_level`); both
must read the same in both arms, and the stated difference is scaled by one minus `mitigation.armor_reduction` of that
armor and level at the class file's caster level (recorded as `caster_level` in the model). A Physical hit's armor
mitigation is then not taken for a smaller coefficient. Absent, nothing is read and the model is unchanged. Guardian
Heavy Blow 503125 and Hammer of the Law 707713 `ap_slope`: dummy armor 528 at level 60, factor 0.912409; coefficients
0.37 and 1 from the tooltips.

`done_effect: 0 to 2` (ADR 1548, provisional; needs `done_factor: true`) reads the done factor on the spell path of a
`SPELL_EFFECT_SCHOOL_DAMAGE` effect, whatever the DmgClass: before every observed cast `spell_damage_done` of the
observed spell's Effect[`done_effect`] at its target is read at base 1000 and at base 2000 (`... stat_slope done_probe
<trial>`, `done_probe_doubled`), and the factor is their difference over 1000. The difference cancels the probe's own
attack and spell power terms and flat modifiers and keeps every percent done modifier on that path (aura 79 on a
Physical spell, which `MeleeDamageBonusDone` skips, `SPELLMOD_DAMAGE` percent, the CoA victim modifiers). Each probe
must read one value per arm; the two arms' differences may differ by one point of truncation (more is `unmeasured`),
and their mean is used. Refused when Effect[`done_effect`] is not `SPELL_EFFECT_SCHOOL_DAMAGE`. Absent, the default
probes above are read and the scenario and model are unchanged. Guardian `ap_slope`: Shield of Denial 707704 (Effect[1],
factor 0.9 under Tower Formation 800317, coefficient 0.33), Harrowing Melody 572821 (Effect[1], Magic, factor 1;
its 0.42 attack-power term no longer moves the probe between the arms), Spear Throw 572145 and Hammer of the Law
707713 (Effect[0], factor 1).

`avoided_grant` (ADR 1285; `hit_ratio_avoided.py`) earns the treatment aura by the real dodge route instead of
setting it: `{"proc_aura", "striker_entry", "strikers", "striker_auras", "swing_ms", "grant_ms", "lead_ms"}`, `grant_ms` and
`lead_ms` whole numbers of `swing_ms`. The strikers of `proc_avoided` swing at the caster in both arms with the caster's dodge at 100%
and parry at 0; the passive (the entry's `spell`) is learned in the treatment arm only (`treatment.learn`), and no arm
may set `proc_aura`; the observed casts go to the first striker (`target: "striker"`). Before every observed cast of
both arms the strikers swing for `grant_ms` (`lead_ms` more before the first trial of each arm) and `proc_aura`
is read on the caster. The run is `unmeasured` when a
treatment trial reads it absent, a control trial reads it present, or a read is missing; otherwise the unchanged
hit_ratio judge pools the trials (`parts` allowed). Felsworn: Vengeance Is Mine 804822 `twin_slice_damage_earned`.

`versus_creature_type` (ADR 0782; main-hand swings, pooled `parts` allowed) judges attack power that a creature-type aura adds to
swings: `aura`/`effect` name an aura 102 effect (SPELL_AURA_MOD_MELEE_ATTACK_POWER_VERSUS) whose creature type mask is
read from the DBC; `treatment_entry`/`treatment_type` must lie in the mask and `control_entry`/`control_type` outside
it, the types as read from creature_template (`source`). The control arm swings at the control creature (the
`dummy`), the treatment arm at the treatment creature (`versus_dummy`, same level, health and place); a striker
(`striker_entry`) hits the caster with `strike_spell` `warmup_strikes` times before the arms and once before every
swing of both arms, the caster held at 10000 of 10000 health, then the caster's attack power and the aura effect's
amount are read. Both dummies' armor, level and magic resistances are read and must be equal, or the entry is not
judged. The expected difference per plain hit is `int(amount / 14 x weapon speed)` (float32, the stock done flat
benefit of Unit::MeleeDamageBonusDone) averaged over the counted treatment hits, times `1 - armor reduction` of the
read armor; both arms are first shifted to their common mean attack power (`attack power / 14 x weapon speed`, times
the same armor factor), so a decay tick between the arms does not bias the difference. Unbroken 707407 (claim 296.2).

`cast_spell` casts that spell in each trial in place of `observe_spell`, and `cast_wait_ms` waits after it before
the reads, for an ability whose hits are another spell's (ADR 0183): Righteous Tempest 807274's aura hits with
570205 at the cast and every second for 5 s. Its Oaths read +59.4% and +59.6% with two (1 + (30 + 30) / 100, additive)
and +29.5% to +29.8% with one, at 30 trials per arm.
A swing entry may also state a flat amount at a level (ADR 0193): `level` puts the caster and the target at that
level (at most the class level), `target_entry` picks the target creature, `refresh` sets the arms' auras again before
every swing, `expected_token` names the tooltip token read at that level (it must not depend on stats) and
`scale_auras` lists [spell, effect] whose percent amounts, read in each arm, multiply it. The judge then compares the
difference of the per-hit means with that amount inside the larger of 5% of it and 2. Holy Constitution 706323 swings
at Mindless Zombie 1501 at levels 50 and 60 with Brute Force 54678 removing its armor, scaled by the class tuning
887007.

A cast the server refuses unless the caster is mounted takes a mount first (ADR 0194): the class-file section
`cast_auras` (`[{"spell", "auras", "reason"}]`) sets its auras before a value scenario's cast, and `cast_applies_aura`
and `aura_presence` entries take `caster_auras`. `aura_presence` also takes `target_distance` (the grouped ally is
relocated that far) and `present: false` (the ally stays without the aura while a second expectation requires it on
the caster).

A `hit_ratio` entry may pool `parts` identical scenarios under one label (ADR 0195): the judge concatenates the
trials of every part and needs all of them to have run. `rate: "critical"` (critical over all hits of the observed
spell) or `rate: "proc"` (hits of `rate_spell` over them) with `expected_points` judges the arms' difference of rates in
percent points inside the larger of 5% of it and 2 points. Scourge-Defense Training 520608's crit chance pools 76 parts
of 166 Argent Blades per arm (`argent_blade_crit_rate`), the pooled proof after the 300-cast `crit_rate` step (ADR 0173).
A rate entry (non-swing, the caster's own casts at its own dummy) may set `streams` with an `isolation`, as the chance
rate kinds do (ADR 1048, provisional): each stream makes ceil(`trials` / `streams`) trials per arm and part, every read
carries its stream suffix, and the judge reads the isolation bounds and then sums the reads of the streams per label
(`summed_labels`), so the pooled per-part rates and their judge are unchanged.
`rate: "landed"` (ADR 1116, provisional) counts the observed spell's damage hits over its `spell_go_count` (every
cast packet, a miss included), the share of casts that land; the `fixture` may set `spell_hit_rating` (0 removes the
reference character's rating, which hides every miss). Staff of the Coven 807905 `hit_landed`: 96% to 100% against a
same-level dummy. `warmup_power` (ADR 1116) sets the power before every warmup cast (Eye of Kimbul 503714
`eye_damage`: five Hexfires in each arm).

`kind: "detection"` (ADR 0197) reads `can_detect` (`Unit::CanSeeOrDetect` of the caster for a dummy `distance` yd
away) with the dummy shown, hidden by each of `hide_auras`, with `reveal_aura` set on it by the caster, and with it
removed; hidden, revealed and unrevealed are each compared exactly. Its verdicts carry no contrast, so they count as
data. `can_detect` is a state metric (ADR 0723): a `metric_delta` on it counts as behaviour under a learned or own-cast
contrast when the claim says "seen", "detect..." or "stealth..." (Witch Hunter `680513 witchblood_seen`).
`temporary_spell_replacement` (`Player::GetTemporarySpellReplacement`, the spell standing in for `spell` on the
action bar) is a state metric too (ADR 0750): it counts as behaviour under a learned or own-cast contrast when the
claim says "transform...", "replac..." or "last ... consumed" (Witch Hunter `680513 last_witchblood`, `last_surging`).
`read: "client"` (ADR 0222) reads `nearby_creature_at_client` (`Player::HaveAtClient`, the caster's client-visible
set) instead. Before each read, the caster steps `step_yd` (3) aside and back, `step_wait_ms` (1000) apart, so the
server runs its own visibility update. The labels read `behaviour_detection client`, and the read counts as behaviour.

`kind: "source_stack"` (ADR 0199) has the caster and a grouped ally, both carrying `caster_auras`, cast the spell in
turn; `metrics` are read on the caster with no source, its own and both. Each stat one source moved must read the same
with both (`behaviour_source_stack`, behaviour evidence); a second copy the engine refuses is stated.

### Site-purchase scenarios (`behaviour_cast_condition`, `kind: "site_purchase"`)

"Pay a tithe of 1 silver to learn a special new ability" states a price and a place. `site_purchase_scenario`
teleports the caster to `outside` (away from every site), adds `price` copper and casts `spell` (`<spell>
site_purchase outside`: the first site's reward not known), teleports to the first site and casts (`paid`: known),
teleports to the second site, adds `price - 1` copper and casts (`spent`: the second reward not known, so the first
payment was taken), adds 1 copper and casts again (`topped_up`: known). Each reading is `knows_spell` of the reward,
judged exactly.

### Cast-applies-aura casts

A `cast_applies_aura` entry may name `cast_spell` (and `cast_target`) when the aura comes from casting another spell
than the entry's own, for example a talent whose aura a class ability grants: the talent is learned, `cast_spell` is
learned, its power and caster aura are set, and it is cast at `cast_target` (default `target`). The expiry pair is
timed from that cast.

`cast_target_health_pct` sets the `cast_spell` target to that percent of the fixture maximum right before each cast,
for an aura a heal grants only when it heals (Light's Guidance 524766 after Benediction 578276).
A `cast_target` of `ally` adds the ally player, grouped with the caster after the base steps, in the readback and in
the expiry scenario (ADR 0212): Binding Scripture 801457's 707307 on the caster after a heal of the ally.

`force_crit` (`melee`, `spell` or `ranged`, with a `cast_spell`) sets the forced crit rating on the caster in the readback and
in the expiry scenario, for an aura that only a critical hit grants (ADR 0182): Scarlet Champion 805415's 805416
after one forced-crit Argent Blade 807268, ending after 19500 and by 20625 ms against 20000.

`dummy_entry` (a creature entry above 0, with the dummy as `target` or `cast_target`) replaces the dummy's entry 36
in the readback and in the expiry scenario, and the contract names it (ADR 1350). Only the creature entry changes: a
spell whose effect needs the creature template's own state uses an entry that has it, cited in `observe_source`. A
disarm (`MECHANIC_DISARM`) needs an armed creature: `SpellInfo::CheckTarget` refuses an unarmed one with
`SPELL_FAILED_TARGET_NO_WEAPONS` (124), so Ranger Snatch 803115's disarm 803123 never lands on entry 36, and entry 38
loads item 1896 from its `creature_equip_template` row.

A passive that lengthens another spell's aura states its control arm as `control: {"expected_ms": <ms>,
"clear_auras": [<id>, ...]}` (ADR 0142). The expiry scenario then has two arms: `without`, the `cast_spell` cast
before the entry's spell is learned and ending at `control.expected_ms`, and `with`, cast again after the
`clear_auras` are removed (a lockout such as Sacred Restraint 102208), a cooldown reset and the learn, ending at
`expected_ms`. Both arms need the aura absent before the first cast. A `control` without a `cast_spell` is refused.
`label_suffix` names the labels `<spell> behaviour_cast_applies_aura <suffix>` and `<spell> behaviour_expiry
<suffix>`, so one passive can carry an entry per affected spell (Deep Secrets 705263: `libram` and `testament`).

A spell that lengthens an aura when it is cast, rather than when it is learned, adds `extra_cast: {"spell", "target",
"after_ms"}` to its `control` (ADR 0144). The entry's spell, and the extra cast's spell, are learned before both arms,
and the extra cast's target health is set for its `TargetAuraState`. The `with` arm casts `extra_cast.spell` at
`extra_cast.target` `after_ms` after the `cast_spell` cast, inside the arm, so the margins take its steps into
account; the arms differ by that cast only. The readback scenario makes the same extra cast before its second read,
which then expects `expected_ms` less `after_ms`. Titanstrike 806521: Condemn 804906 grants Oath Chain 704576
(15000 ms), and a Titanstrike 5000 ms later ends it at 18000 ms. `after_ms` must differ from the extension: with
5000 ms a refresh of the chain to its maximum would end it at 20000 ms, which the `with` arm excludes, while a
Titanstrike at 3000 ms would give 18000 ms either way. An `extra_cast` that does not name exactly `spell`,
`target` and `after_ms` is refused.

### Periodic-dispel scenarios (`behaviour_cast_condition`, `kind: "periodic_dispel"`)

"Each second you will also remove 1 disease effect from yourself" states a removal per period and a count per
removal. `periodic_dispel_scenario` sets every `debuffs` fixture (at least two, of the dispelled type) on the caster
and reads them after the whole window with no cast (`<spell> periodic_dispel control`: all present, the time-matched
control), removes and sets them again, casts `spell`, and reads them `margin_ms` (200) before the first `period_ms`
(`before_first`: all present) and `margin_ms` after each period (`after_<n>`: one fewer each time). The removal order
is not fixed, so each reading is the sum of the fixtures' `aura` values (`sum_labels`), judged exactly by
`compare.behaviour_cast_gate_verdict`. The fixtures must outlast the window. `power` sets the caster's power before the cast in place of the plain
cost, for a channel that also drains power per second (Testament of Fortitude: `ManaPerSecond` 15 on top of
`ManaCost` 15; at exactly the cost the channel ended at its first tick).

`label_tag` (ADR 1103) puts a tag after `periodic_dispel` in every label (`<spell> periodic_dispel <tag> <moment>`),
for a second arm of the same spell: Cleansing Idol 504840 `dispel_poison` (tag `poison`) beside its disease arm.

`party_pulse: {"radius_spell": id, "pulses": n}` (ADR 0930, `periodic_dispel_party.py`) judges a pulse that removes
every effect of the dispelled mechanics from party members inside a radius (Witching Idol 804051). The debuffs go on a
party member 3 yd away (`ally`) and one at the radius of `radius_spell`'s Effect[0] plus 15 yd (`ally_far`); labels
`<spell> periodic_dispel control` / `far_control` (no cast, all present), `after_0` (none left `margin_ms` after the
cast), `before_<n>` / `after_<n>` per pulse (all present, then none left; the near member's debuffs are set again after
each), and `far_after_<pulses>` (all present). Every fixture must carry a mechanic of `radius_spell`'s
`SPELL_EFFECT_DISPEL_MECHANIC` effects, all of them together, and outlast the window; `margin_ms` is required and
must bracket the period (`period - 2 * margin .. period + margin`) inside 10% of it (D-200).
The optional `party_pulse` fields `near_distance` (default 3 yd, inside the radius) and `far_margin` (default 15 yd,
above 0) place the two members (ADR 1001), so an entry can bracket the radius, for example 18 and 22 yd around a 20 yd
radius; a range check that adds the units' sizes reaches past the radius. Omitted, the generated scenario is
unchanged.

### Dispel-count scenarios (`behaviour_dispel_count`, `kind: "dispel_count"`)

"causes it to dispel 2 poison and disease effects" states a count per dispel type. `dispel_count_scenario` puts a
second level 60 player, the ally, beside the caster and gives it every `debuffs` fixture (`[[dispel type, [spell,
...]], ...]`; each fixture's `Dispel` must be that type in Spell.dbc). Each arm sets its `auras` on the caster, then,
for each of `trials` (3), sets the fixtures on the ally, reads each one's `aura` before and `wait_ms` (800) after a cast
of `cast_spell` at the ally, and removes them. An arm without auras is the control and is required. Each arm states
its `expected` count per type; the verdict `<spell> behaviour_dispel_count <arm> <type>` counts, per cast, the
fixtures of that type present before and absent after, and is `ok` only when every cast removes exactly that many
(`compare.behaviour_dispel_count_verdict`). A fixture missing before a cast makes the verdict `unmeasured`. The count
cannot show more removals than the fixtures of a type, so a type needs at least as many fixtures as its count.
Disciplined Mind 680399 / 681483 (ADR 0158) uses Frost Fever 55095 and Blood Plague 55078 (disease), Deadly Poison
2818 and Mind-numbing Poison 25810 (poison), and Benediction 578276.

An arm may state `learns` (spells learned before the arm and unlearned after it, for a claim whose own aura must not
be set with `set_aura`) and `cast: false` (the arm waits and reads the same way without casting, and expects no
removal: a no-cast control). The control arm is an arm without auras or learns, or a no-cast arm (ADR 1198).

ADR 1452 (provisional): when an `Effect[n]` 38 (SPELL_EFFECT_DISPEL) of `cast_spell` has a party or raid implicit target
(4, 20, 33, 34, 35, 37, 56, 57, 58, 61), the ally is grouped with the caster before any fixture is set, since
`TARGET_CHECK_PARTY`/`TARGET_CHECK_RAID` skip a unit outside the caster's group (Spell.cpp `IsInRaidWith`). `group`
(`true`) also groups for a dispel the tool cannot see (a triggered one); `group: false` is refused for a party or raid
dispel. `matched_wait` (`true`) makes a no-cast arm wait as long as a cast arm, the cast's own waits included. Every
entry is refused when a fixture's SpellDuration is not longer than the longest arm's read window (its cast waits plus
`wait_ms`) plus 500 ms: a fixture expiring there reads as a removal. Prayer of Elune 575334
(TARGET_UNIT_CASTER_AREA_RAID 56) read one "removal" per cast without grouping: Hammer of Justice 853 (3000 ms) expiring
in its 6200 ms window.

`target` (ADR 1621, provisional) is `ally` (the default, above) or `dummy`, for a spell that steals or purges
beneficial effects from an enemy. With `dummy` no ally is spawned or grouped (`group: true` is refused): the fixtures
are the dummy's own buffs (`set_aura` without a caster, so the dummy owns them), read on the dummy before and after
each cast of `cast_spell` at it, and the verdict counts the buffs it lost (the model carries `holder: "dummy"`).
Magic Feeder 705546: Leyfeed 520269 takes 2 of Arcane Intellect 1459, Prayer of Fortitude 21562 and Mark of the
Wild 1126 per cast without the talent and all 3 with it, a no-cast arm none. Leyfeed is a binary spell (a resist
removes the whole cast), so both cast arms carry spell penetration 823764.

`location` (ADR 1666, provisional; the `metric_delta` `location` shape) starts the scenario there, for a hostile
dispel the Northshire sanctuary refuses; the steps, model and judge are unchanged.

### Threat-tick periods

A `threat_tick_ratio` entry may set `ticks` (default 1) and `label_suffix`: the wait then lets that many periodic ticks
fire and the label reads `<spell> behaviour_metric_ratio_delta <suffix>`. Righteous Custodian holds three entries,
0 ticks at 600 ms (ratio 1, the control), 1 at 1200 ms (0.98) and 3 at 3200 ms (0.98^3 = 0.941192), which together
place the period in (800, 1067] ms.

An entry may also set `cast_target` (`"caster"` or `"ally"`; ADR 0263): the scenario learns `aura_spell` and casts it
on that unit instead of setting it, reads its `aura_duration_ms` before and after the cast
(`<spell> <aura> aura_duration_ms threat_tick_cast before|after`), and reads the threat baseline after the cast, since
the positive cast's own threat reaches the dummy (Spell::HandleThreatSpells). With `"ally"`, the ally is grouped with
the caster and both build threat by melee; `threat_unit` (default the cast target, else `"caster"`) names whose threat
toward the dummy is read. The verdict is `ok` only when the aura reads 0 before the cast and not 0 after it (-1 is a
permanent aura) and the ratio is within tolerance. Righteous Custodian casts 572808 in all five arms (rule 4 amendment
point 2b): the three tick-count arms on the caster, `ally` on a grouped ally (0.98 on the ally's threat) and
`ally_caster_control` (1 on the caster's threat over the same tick), which separates the blessed unit from the
blessing's caster (review I1).

### Expiry pairs (`behaviour_expiry`)

A stated duration is judged by its expiry pair (ADR 0126): the effect is present just before its stated end and
absent just after it, timed from the act that applies it. The remaining-time readbacks of the duration kinds above
(`aura_duration_ms` read by `behaviour_duration`, `behaviour_duration_ratio`, `behaviour_duration_refresh`,
`behaviour_cast_applies_aura` and the trigger `duration_delta`) stay data-conformant reads; the pair is the
behaviour proof. `expiry.py` builds one extra scenario per class-file entry of those kinds
(`conformance-<class>-expiry-...`, manifest kind `expiry`, label `<spell> behaviour_expiry`); the readback scenarios
are unchanged.

Each scenario has one arm per stated end, each arm one act:

- `cast_applies_aura`: one arm from the cast, ending at the applied aura's DBC duration; the aura is read absent
  before the cast.
- `duration_refresh`: without the passive, from the apply cast, ending at the DBC duration (the breaker must not
  refresh it); with it, from the breaker cast, ending at the DBC duration.
- `duration_ratio`: one landed vehicle cast per arm, the arms 17 s apart after the first end (diminishing returns
  reset), ending at the DBC duration, then at `expected_ratio` x the DBC duration.
- `duration` (a delta per crit): from the striker hit that sets the aura, ending at the DBC duration without the
  passive and at the DBC duration - `expected_ms` with it; one forced crit per arm (`melee_damage_count`, cumulative:
  1, then 2).
- trigger `duration_delta`: from the observed spell's cast, the trigger cast `decay_wait_ms` later, ending at the DBC
  duration without the passive and at it + `expected_delta_ms` with it.

The act step carries the label `<prefix> <arm> expiry act`; an assert right after it (`aura` >= 1, or the
duration kind's debt amount, within 2000 ms) bounds when the effect began. The harness runs one step per world tick
and records each step's `elapsed_ms` (`CoAGameplayTest.cpp` `Progress`, `RunStep`, `Tick`); the time between two
steps is at most one tick, `max_step_ms`. From the recorded steps the judge (`expiry.arm_reading`) bounds the time
from the effect's start to each reading: at least the summed `elapsed_ms` of the steps between, at most that sum plus
`max_step_ms` per step, plus the act's own window (one tick when the assert waited, the act step and the assert
otherwise). With `E` the stated end and `shift = max(5% of E, 50 ms)`:

- `unmeasured` when the before reading may come at or after `E`, or the after reading less than one tick after `E`
  (a correct server could read either way), when the before reading may come earlier than `E - shift + max_step_ms`
  or the after reading as late as `E + shift` (a server `shift` off could read the same), when a stated
  precondition reads otherwise (the crit count, the absence before the cast), or when the run has no step timing;
- `alert` when the effect is absent before or present after, or a reading is missing;
- `ok` otherwise. The verdict states the end interval it shows: after the before reading's lower bound and by the
  after reading's upper bound; every end outside it is excluded.

The readings are placed from the stated end at generation (`expiry.margins_of`): the before reading
`max(2.5% of E, (k + 4) x 25 ms + 1)` before `E` and the after reading `min(that, shift - (k + 7) x 25 ms - 1)`
after it, `k` counting the steps between the act and the readings (a wait counts twice, for its own overshoot). An end
too short for both conditions at 25 ms per step is `unmodelled` (about 4.5 s with no step between act and readings),
except for a single-arm `cast_applies_aura` whose cast spell applies its own aura within its cast step (cast time 0,
Speed 0, `expiry.lands_within_its_cast_step`; ADR 0143). That arm has no applied assert and is timed from the cast
itself (`expiry.act_anchored_arm`): the before reading `floor(shift) - 26` ms before `E`, the after reading 26 ms after
it (`expiry.act_margins_of`), which leaves a judgeable pair down to about 2.54 s. A `school_lockout` entry may set
`ten_percent_shift: true`: when 5% leaves no pair, the arm is retried once at the 10% shift
(`expiry.act_anchored_arm_widening`, D-200, ADR 1376): the before reading 174 ms before a 2000 ms end and the after
reading 26 ms after it, and the contract says that an end 10% off fails and one 5% off is not excluded; an end that
10% cannot bracket (1000 ms) stays `unmodelled`. Throatpunch 500617's 2000 ms lockout is read that way. Beckon
804914's 3000 ms taunt is
read on the dummy 2876 ms and 3026 ms after the cast. The same holds for an aura the instant cast spell triggers
through `SPELL_EFFECT_TRIGGER_SPELL` (64) when the triggered spell has cast time 0 and Speed 0: the trigger runs at
launch (`Spell::EffectTriggerSpell` handles only the launch modes), whatever the cast spell's own Speed (ADR 1348).
Ranger Snatch 803115 triggers its 4000 ms disarm 803123 and is read 174 ms before and 26 ms after the end;
Cutthroat 800359's 1000 ms stun 805958 stays `unmodelled` (a 50 ms shift is two steps).
An aura that travels to its target after the cast (`Speed` above 0) sets `read_after_ms` on the entry (ADR 0880):
`cast_applies_aura` waits that long, above 0 and below the cast spell's cast time plus the 500 ms band (ADR 0973),
before its after read, and the single-arm expiry polls the aura right after the cast, times the pair from that poll
with a 10% shift and states one poll period (25 ms) as `anchor_error_ms`, added to both sides of the bracket by the
judge. Chains of Darkness 680521's 3000 ms taunt on the dummy is read 126 ms before and 99 ms after the end.
The after reading must clear one step plus the anchor error (50 ms), or the judge cannot place it past the end
(`after_ms` below `E + 25`); when the conservative margin falls short of that and the pair still fits, the margin
is placed midway between that floor and the tight upper bound (`expiry.anchored_after`, ADR 1375). Toxic Dart
807330's 2500 ms silence is read 126 ms before and 74 ms after the end.
Heartseeking Bolt 807284 (3000 ms cast) reads its 807316 debuff on the dummy 3200 ms after the cast starts (it
lands at the cast end, about 2950 ms); its expiry's applied poll waits 2000 ms plus that cast time.
`ranged_slot_cast: true` (ADR 1453, superseded) is now refused because `SpellInfo::CalcCastTime` no longer adds 500 ms
to `SPELL_ATTR0_USES_RANGED_SLOT` spells and `SpellInfoCorrections` + `AscensionCompat` restore the live DBC cast times
while `Auto Shot 75` grants +33% ranged attack speed to CoA custom classes. Huntress Shot 680589 (2000 ms, 1503 ms with
Auto Shot), Moon Arrow 803925 (2000 ms, 1503 ms with Auto Shot), and Starfire Shot 804469 (2500 ms, 1879 ms with Auto Shot)
all complete within their restored baseline bounds.
`target_auras` (`[[aura, stacks], ...]`, ADR 1454, provisional) has the caster set those auras on the dummy (owned by
the caster) right before every cast of the cast spell, after the absent read, in the read and in the expiry pair; the
cast must target the dummy. On The Hunt 504006 puts 680811 on the dummy only when Starfire Shot 804469 hits a target
with a Scattered Star 804378, so its 8 s entry sets `[[804378, 1]]`.
A clause whose ledger entry lists the `behaviour_expiry` label is behaviour-proven by it; an `unmeasured` or `alert`
pair leaves the clause unproven.

An expiry scenario may wait up to two hours of game time (`hits.MAX_ACCELERATED_SCENARIO_MS`, ADRs 0139 and 1552), and
`generate` validates every scenario for the accelerated clock. An end past the real-pace cap, such as Righteous
Custodian's 30 minutes, therefore runs only through the default accelerated gameplay stage; its pair (1755 s and 1845 s
after the cast) took about 9 s of real time.

### Taken-hit scenarios (`behaviour_taken_hit`, `kind: "taken_hit"`)

A clause about damage the caster takes is read from a hit actually applied (ADR 0153). A passive, stationary
striker (creature `striker_entry`, default 36, at the class level, passive so that nothing but the strikes reaches
the caster) casts `strike_spell` at the caster `strikes` times per trial
(an arm may set its own `strikes`), `trials` trials per arm. `arms` lists named arms, the first the control; each
sets its `auras` on the caster, makes its `casts` (`[spell, target]`) before the strikes and its `after_casts`
after them, every trial. `caster_health_pct` with `caster_max_health` sets the caster's health, and maximum, at
the arm start and before every trial. An optional `caster_health_from_pct` (ADR 1197, another percent) opens each arm
at that percent instead, waits 1000 ms, sets `caster_health_pct`, waits 1000 ms again and turns health regeneration
off, so a health state kept with hysteresis is entered from above or below. After every trial the scenario reads the strike's `spell_damage_total` and
`spell_damage_count` (caster `striker`, target the caster), its `spell_absorb_total` and its `spell_log_count`:
a trial with fewer logs than strikes did not land and is left out; each arm needs half its trials landed.

- `judge: "damage_ratio"` takes exactly the arms `control` and `treatment`, reads non-critical strikes and is judged
  as a hit ratio (`behaviour_hit_ratio`, ADR 0125) against `expected`. Battlepriest 801202 holds the caster at 90%,
  50% and 10% of 100000 health: 880 against 1100 at 90% and 10%, 1100 against 1100 at 50%.
- `judge: "absorb"` compares every landed trial's absorbed amount exactly, per arm: `absorb: "none"` (0),
  `"formula"` (`absorb_constant` plus each of `absorb_terms`, a `coefficient` times the sum of its `reads`, stat
  metrics read on the caster at the arm start, computed in float in that order and truncated toward zero, as
  `int32(125 + .3f * Stamina + .25f * (dodge + parry))` is) or `"share"` with `share_pct` (floor of that percent
  of the strike's damage plus absorbed amount; one strike per trial).
- `debt_spell` with an arm's `debt_removed_pct` also reads that debt's periodic damage paid by the caster and its
  aura 500 ms before and 500 ms after the debt's duration from the strike: by the end the debt is gone and has
  paid the absorbed amount less floor(`debt_removed_pct`% of it). `debt_ends: true` also needs the debt present
  with less paid just before its end: the damage is taken over the whole duration. Each debt read also records the
  count of the debt's damage logs (`payments early`, `payments late`, `spell_damage_count`), which the judge does not
  use: it shows how many payments the debt was split into.

- `settle_ms` (default 500) is the wait after each trial's strikes, longer for a periodic strike's ticks or an
  internal cooldown. An arm's `refresh: true` removes its `auras` before setting them every trial, so an aura
  shorter than the arm does not run out mid-arm (`set_aura` keeps the remaining duration of an aura it finds).
- `striker_race` (default 0, a creature striker) makes the striker a player of that race and the caster's class,
  both PvP-flagged at the scenario `location` of `TAKEN_HIT_PVP_LOCATION` (Elwynn Forest, the location of the
  catalog PvP scenarios); the striker learns `strike_spell` and casts it through the client cast opcode, so the
  strike needs no cost, cooldown or global cooldown in its trials. Libram of Tenacity 801461 "($s3% against
  players)" uses an orc striker.
- An arm's `unlearn` and `learn` (spell ids) unlearn and learn those spells on the caster at the arm start, before its
  `checks` (ADR 0540): a passive the class grants is removed by a real unlearn in the control and applied again by a
  real learn in the treatment, with no `set_aura`. `critical: true` (`damage_ratio` only) reads the critical strikes
  instead of the non-critical ones, and `striker_force_crit: "spell"` (or `"melee"`, a player striker and a critical
  read only) gives the player striker 100000 crit rating of that kind, so every strike crits. Resilient Constitution
  552011 uses both against an orc striker.
- An arm's `reduction: "formula"` (absorb judge, a `control` arm and `absorb_terms` required) judges a flat
  damage-taken reduction applied before the strike's mitigation: the control strikes must read one damage `C`, and
  each landed strike of the arm must lie between floor((B - R) x C / B) and ceil((B - R) x (C + 1) / B) - 1, with
  `B` the strike's fixed base (`strike_base`, its one SPELL_EFFECT_SCHOOL_DAMAGE effect's base points plus die
  sides of at most 1) and `R` the formula. The control's mitigation is thereby carried over without modelling armor.
- `returned_spell`, with every arm's `returned_pct`, reads that spell's damage, absorbed and resisted amounts and its
  logs from the caster onto the striker after each trial: an arm at 0 must return nothing; otherwise each landed
  strike answered by one non-critical hit must have returned exactly floor(`returned_pct`% of the strike's logged
  damage) as damage plus absorbed plus resisted; a strike the striker avoided is left out, and half the trials must
  be judged.

Strikes the class file uses: Light of the Naaru 41394 (1100 Holy, DmgClass 1 magic), Void Zone 92559 (1000
Physical, DmgClass 0 none: it rolls the magic hit table, 4% miss against a target of its level, and does not crit),
Holy Nova 101350 (2000 Holy around the striker, 15 yd, an area strike, magic), Lacerating Slash 42395 (1735 Physical
every 2 s for 18 s, a periodic strike that rolls the same hit table), Night Slaughter
23583 (67 Physical, DmgClass 2 melee: it can miss and crit) and Tetanus 8014 (a magic-class disease). A resist rate
needs a magic-class strike: a melee-class spell goes to `MeleeSpellHitResult`, which reads no debuff resistance. A strike heavier than the caster's health kills it: hold `caster_health_pct` and
`caster_max_health`.

- `health_loss: true` (ADR 0381, `damage_ratio` only, one strike per trial from `caster_health_pct`) reads the
  caster's health after each strike and judges the health lost instead of the logged damage, for a reduction a script
  applies after the log is built (Putrid Summoner 560595 with Undead: Pacify: 990 against 1100).
- `judge: "resist_rate"` with `expected_points` (ADR 0196) reads, 300 ms after each strike, whether its aura is on the
  caster and removes it; the arms' resisted shares, in percent, must differ by the stated points inside the larger of
  5% of them and 2 points. With `parts` the parts are pooled.
- Arm `prime_gap_ms` (ADR 1262, `resist_rate` only) starts each trial with a priming strike, waits that many ms,
  removes the strike's aura and then casts the judged strike: an arm per gap around an internal cooldown (Doomstride
  804613: 9000 and 11000 ms around the 10 s of 706818).
- `ratio_band_points` (ADR 1703, provisional; `damage_ratio` only, a number above 0 and below 2) narrows the judged band
  of the damage ratio to that many points of the ratio bonus, as `band_points` does for a `hit_ratio` entry
  ([Hit-ratio band on the stated value](#hit-ratio-band-on-the-stated-value)): the default band of two points covers a
  bonus of 0 when the stated one is about 1 point (Hands of Time 524856: -1.05% and +1.53%, both entries 0.5). A
  `band_points` key on a `taken_hit` entry stays ignored. Absent, the scenario, the model and the judge are unchanged.
- `striker_spell_hit: true` (ADR 1262) gives the creature striker a spell hit bonus of 100 (no natural spell miss);
  `striker_untriggered: true` casts each strike untriggered, for a script that ignores triggered casts (Felbane 525001).
  Both are creature-striker fixtures, refused with `striker_race`.
- Arm `absorb: "capped_share"` with `cap_pct` (ADR 1262) judges `share_pct` of each strike until the arm's absorbed
  total reaches `cap_pct` of `caster_max_health`, then only what is left (one strike per trial, the caster held at
  100%). The verdict is `unmeasured` unless one judged trial is below the cap and one is held by it.
- `judge: "counts"` (ADR 1262) reads `count_reads` (`{name: {metric, ...fields, actor?, state?}}`) before the first
  trial and after each one. A trial is judged when the deltas of `count_total` reach its strikes and every arm
  `require` state (a `state: true` read, taken as read and not as a delta) holds; each judged trial must read the
  arm's `counts` exactly, `equal` pairs equal, and `rising` reads rise strictly from arm to arm in the listed order.
  Fewer than half the trials judged in an arm leaves the verdict `unmeasured`. Felbane 525001 (reflected strikes),
  Warlock Training 560641 (critical strikes under Crippling Pain), Tyrannical Resolve 804823 (closing leech).
  An arm `bands` (`{name: [low, high]}`) holds the delta of a read, not counted exactly, inside the edges in every
  judged trial. An arm `sum_bands` (same shape; ADR 1673, provisional) holds the sum over the arm's judged trials
  instead, so a chance spread over many short trials is judged by its pooled total and not trial by trial; a state
  read has no sum. Both refuse a read the arm counts exactly. Stormcloak 804833 `half_counts`: the absorbed total of
  the half-damage hits.

The control arm is the negative arm: without the talent nothing is absorbed or reduced.

An arm cast may target `ally` (ADR 0212): the scenario then adds the ally player, grouped with the caster after the
learns, and `ally_health_pct` sets the ally to that percent of the fixture maximum before every cast at it, so a heal
is effective. Binding Scripture 801457 heals the ally with Testament of Faith 801478 before each strike: one heal
reads 0.95, four heals 0.85 (3 stacks); a heal of the caster itself reads 1.00.

`struck: "ally"` (ADR 0763, absorb judge, creature striker) aims the strikes at the ally grouped with the caster
and reads the logs of `strike_spell` on the ally. `transfer_spell` with each arm's `transfer_pct` reads the damage and
absorbed amount of that spell the caster takes from the striker after each strike: one log adding up to
floor(`transfer_pct`% of the strike's damage plus absorbed amount), none at 0. Gaze of the Black Knight 802138
`gaze_transfer`: 25% of a party member's damage moved to the caster.
`struck: "ally"` also takes the `damage_ratio` judge (ADR 1115, provisional; no caster health or `health_loss`): the
non-critical strike logs on the ally are judged as a hit ratio (Big Bad Voodoo 802719 `ally_taken` 0.80, One Armed Waltz
705909 `waltz_taken` 0.75, both under one real cast in the treatment arm while the caster is immune).

### Threat-redirect scenarios (`behaviour_threat_redirect`, `kind: "threat_redirect"`)

The ally, grouped with the caster and relocated next to a REACT_DEFENSIVE dummy, melee-attacks it for `swings`
swing intervals (default 3); the caster then casts `spell` at itself and, `settle_ms` later (default 3500, past a
periodic redirect trigger), the ally attacks again. The dummy's `threat` on the ally and on the caster is read
before and after each attack. `ok` when, without the spell, the ally gains threat and the caster none, and, with
it, the ally gains none and the caster some: the whole of the ally's threat goes to the caster.

`direction` (ADR 1619, provisional) is `to_caster` (the default, above) or `to_target`, for a redirect of the
caster's own threat to the party member it targets (Effect 130 at TARGET_UNIT_TARGET_PARTY). With `to_target` the
caster is relocated next to the dummy and is the attacker, and it casts `spell` at the grouped ally; `ok` when,
without the spell, the caster gains threat and the ally none, and, with it, the caster gains none and the ally some.
The model carries `redirect: {attacker, receiver}`. Leyline Adjustment 561265: control caster 524, ally 0; treatment
caster 0, ally 564.

### Script-cast hits (`hit_mean`, `kind: "script_hit"`)

The class file key `tooltip_corrections` (`{"<spell>": {"text": ..., "ruling": ...}}`, ADR 1211, provisional) replaces the Description that a script hit reads its amount from, only for a spell with a recorded ruling and only when the text is the DBC Description with `+` operators inserted; anything else is refused. Sun Cleric: Protector of the Flame 560492 (D-166). No finished class uses it.

A tooltip may state the amount of a hit that a class script casts on an event, such as a pulse on a heal or a
strike when a shield breaks (ADR 0160). `hit_spell` is the spell the script casts and `spell` the passive whose
tooltip shows its amount. Every trial sets `caster_auras` on the caster, holds the caster at `caster_health_pct`
of 10000 health, makes the `casts` (`[spell, target]`, after their power, cooldown and required-aura fixtures)
and, with `strike_spell`, has a passive, stationary striker (creature `striker_entry`, default 36) cast it at the
caster; with `caster_avoidance` (`{"dodge": percent, "parry": percent}`, ADR 1198) it instead sets the caster's
avoidance with `set_combat_avoidance` at the start of every trial while a hostile, stationary melee striker (creature
`striker_entry`, `reaction` 2) swings at it, so an avoided swing can set off the script, and the striker can be the
`receiver` (refused with `strike_spell`). The caster engages that striker once with its auto attack for 2800 ms before the control trials (ADR 1211, provisional, round B design 2: without it the striker never swings), and its own melee swings after the engage must be 0 at the end, or the run fails before its reads; it then waits `settle_ms` (default 500). `trials` trials run without
`spell` known (the control arm,
whose `hit_spell` hits on the `receiver` must count 0) and `trials` with it. The `receiver` is the dummy or the
striker; its armor, view level and resistances are read for the mitigation model. `weapon_only: true` (ADR 0742,
design D-16) models a `hit_spell` whose only damage effect is one weapon percent effect, with no school damage
effect, as that weapon part alone (armor-mitigated, the attack power bonus of the weapon roll; Surging Blade 681788,
280%); without it such a spell stays unmodelled. The mean non-critical hit is
judged by the hit judge (`compare.judge_hit`) against the tooltip value of `hit_spell`'s tokens in `spell`'s
tooltip, read with the measured stats and re-indexed to `hit_spell`'s effects (`hits.triggered_readout`), each
roll of the hit's die read again through that tooltip, then the known modifiers and mitigation. At least
`minimum_hits` hits are needed. When the hit's effect has a fractional per-level term, the stock engine truncates
it before the sum (SpellInfo.cpp:497, ADR 0147): a mean outside the tooltip model is `ok` only inside the engine
model's 99% interval, the verdict names that known engine rounding and `detail['per_level_rounding']` holds both
means; a mean neither model explains alerts. Disciplined Blows 680397 (pulse 680398 on Benediction 578276),
Pulverizing 524620 (524619 on Condemn 804906's damage) and Armor of Faith 804930 (801546 when Staffguard 706583
breaks under the striker's Light of the Naaru 41394) use it.
`control_casts` (ADR 0206) replaces the control arm's `casts` (an empty list makes none), and `spell` is then known in
both arms: for a hit the spell itself sets off, the control is the same trial without that cast (Crusader's Brand
300513 on the striker, Divine Charge 527023) or with another cast (Argent Blade 807268 against Righteous Lunge 570233).
A hit of one school damage effect and one weapon percent effect adds the weapon part, read from the tooltip's percent
of that effect, to the school part (ADR 0208, the Scourgebane strike 801832 from 92111's tooltip); `value_spell` and
`value_effect` read the hit's value from another spell's effect token onto its school effect (Divine Charge's trample
527269 from `$527270m3`). `value_rolls: true` (ADR 0996, only with `value_spell`) rolls the die of `value_spell`'s
`value_effect` instead of the hit spell's, one modelled value per roll (Shadow Rage 680275 `$m3`, 57..58, struck by
567570); without it the hit spell's die is rolled, as before.
`level_points: true` (ADR 1150) reads the hit effect's points with the `SpellEffectInfo::CalcValue` per-level term at
the caster level (clamped to BaseLevel and MaxLevel), not at the client level of a helper `$m1` (ADR 0014): each roll
is forced to base + roll + that term and read again through the tooltip, and the engine model truncates the term
(Spirit Volley 503712 `volley_hit`: 389.0 with the 18 points of 504582 at level 60, 371.0 without; mentor ruling
M-46). Weapon, normalized and value-spell hits refuse it.
`strikes_per_cast` (ADR 1007, with a minion `caster_entry` and casts) reads that minion's casts of the hit spell before
each treatment call and after its settle; the verdict alerts unless every call cast that many, and lists per run the
casts, landed (any outcome), usable, critical and not-landed strikes (Houndmaster's Call 802273: two per call).
`stat_auras` (ADR 0210) are set on the caster before its stats are measured, so the hit model reads the stats they
leave; `label_suffix` names a second entry of the same hit (Divine Charge `no_power`: Demoralizing Shout 1159613 holds
attack power at 0, so only the trample's base term is read).
`caster_entry` (ADR 0320) reads the hits of a minion of that creature entry instead of the caster's, through the
harness filter of the same name, so a control arm without the minion reads 0; `hit_effect` models one effect of a hit
spell with a damage and a heal effect (Raise: Ghoul 500971: Command: Ghouls 801514's damage, effect 0, and its heal on
the owner, effect 2).
`cast_power` (ADR 0401) sets that power, in each cast's own power type, before every cast of a trial, for a cast whose
cost is paid after a cast time while the power decays (Ice Barrage 501997, 1000 Runic Power).
`trial_position` (`{"map": id, "x", "y", "z": yards, "o": radians}`, `o` default 0; ADR 1252, provisional)
starts the scenario at that position (`location`, so the dummy stands `dummy_distance` yards along x from it) and
begins every trial of both arms with the harness `teleport` of the caster back there, before the trial's auras and
casts, for a cast that moves the caster (Fel Torpedo 500610 dashes it 10 yd through Chaos Rush Jump 802028). The
caster's `position_x` and `position_y` are then asserted within 0.5 yd (`within_ms` 2000, labels `SETUP position`),
so a trial whose caster is not back fails the run, and the dummy's position is read. It needs casts and the dummy
`receiver`; the judged expectation is unchanged.
`target_entry` (a positive `creature_template` entry; ADR 1528, provisional) replaces the creature entry of the dummy
receiver, as `crit_guarantee` and `metric_delta` do, for a hit whose script reads the receiver's creature type (Spiked
Chains 704987: "increased by $s2% on Humanoids"); the entry author cites the entry's `creature_template.type`, and
`multiplier` carries the stated factor. It needs the dummy `receiver`; the hit model is unchanged.
`multiplier` judges the mean hit against that share of the tooltip figure, for a script that splits the figure over
several hits (0.5 for two hits per leap); `contract_note` adds the reason to the scenario contract (Houndmaster
705450 `one_leap`: one cast, one hound, one leap, a window under the 20 s auto-leap).
`creature_cast: true` (ADR 1594, provisional; with `caster_entry`, without `multiplier`) leaves the class file's
`known_auras` out of the reference and measured models, for a hit cast by a creature: a class tuning aura modifies
only the damage the player is credited with (Tinker M-5-1). Spider Bomb 500535 `bomb_hit` (801982 by 226012, 291) and
Firepot Drone 500600 `drone_hit` (500601 by 226112, 221).

`normalized_value: true` (ADR 0762, with `value_spell` and `value_effect`) models a strike with one
SPELL_EFFECT_NORMALIZED_WEAPON_DMG and no school damage effect: the hand's weapon roll plus attack power / 14 x its
normalized speed, times 0.5 for an off-hand strike (`UNIT_MOD_DAMAGE_OFFHAND` TOTAL_PCT), plus the points the value
spell's tooltip passes (halved and truncated on the off hand), then the hit's school mask mitigation. A non-physical
off-hand strike is unmodelled (the engine skips the factor there; the expectation is not settled).
`value_overrides: true` (ADR 1700, provisional; with `value_spell`, and refused without `normalized_value` by ADR
1703: the rolled values of any other hit read the raw base points) reads the value spell's points with the class
file's `effect_overrides` base points (as value scenarios do), in the reference and the measured model, for a token
whose tooltip omits a term the server applies; a `value_spell` effect with no such base point leaves the hit
unmodelled. Discovery 704197 `disc_base`: the bonus hit 806201 rolls the main-hand staff (DmgClass 1 without
SPELL_ATTR2_AUTO_REPEAT is BASE_ATTACK) plus `$806201m1` read as 63 (base point 62, ruling G-44) and its stat terms.
`creature_weapon` (ADR 1603, provisional; with `creature_cast`, `normalized_value` and `caster_entry`) rolls the
weapon of the casting creature in place of the player's: `{"min_per_level", "max_per_level", "rap", "intellect",
"attack_time_ms", "source"}` give `Creature::CalculateMinMaxDamage` (level x per-level damage plus attack power / 14,
times the attack time; damage modifier and variance 1), with the creature's attack power and attack time read after
the hits (`owned_creature_attack_power`, `owned_creature_attack_time_ms`) and its weapon minimum
(`owned_creature_weapon_damage_min`) read as a witness: a minimum that differs from the modelled one by more than 0.01
leaves the hit unmodelled. The reference model sets the attack power to `int(rap x RAP + intellect x Intellect)`. A
physical strike is unmodelled. `setup_casts` (`[[spell, target], ...]`) are cast once, after the learns and the
target reads, before the control arm (a pet the trials need). Mechsuit: Laser Beam 807291 `pet_charge` (Sprocket
Strike 805459 by ZIGGI-6K 500481, summoned once by 524840).
`effective_school: true` (ADR 0810, only with `normalized_value`) is required for a raw mask that mixes the physical
bit with a magic school, and refused otherwise: the engine loads such a mask without the physical bit
(`SpellMgr.cpp:3936-3941`), so neither hand takes the off-hand factor and each hit loses min(resistance roll, armor
reduction) (`Unit.cpp:2729-2735`). Purifier's Edge 802434 `main_hand` (803357) and `off_hand` (803517), raw mask 5.
`normalized_percent: true` (ADR 0990, only with `weapon_only`) models a main-hand physical `hit_spell` with one
SPELL_EFFECT_WEAPON_PERCENT_DAMAGE followed by one SPELL_EFFECT_NORMALIZED_WEAPON_DMG of 0 flat points and no school
damage effect: the weapon roll plus attack power / 14 x the weapon's normalized speed (`Unit::GetAPMultiplier`),
truncated per bound, times the tooltip percent and truncated, then the modifiers and armor
(`hits.script_normalized_percent_model`). Any other shape (a flat part, a school part, a non-physical mask, the off
hand) is unmodelled. Vengeful Intent 705534's strike back 520265, 75% ($520265s1). On the default one-hander (item 2027) the
normalized speed 2.4 and the actual speed 2.3 are close, so a pair does not separate the two speed terms (review14 M-1);
the 75% is what the pair excludes 70% and 80% against.
The same option (ADR 1281) also models the engine's other order, one SPELL_EFFECT_NORMALIZED_WEAPON_DMG with a flat
part (one die side, no points per level) followed by one SPELL_EFFECT_WEAPON_PERCENT_DAMAGE: the flat part times the
hand's factor, truncated, is added to the roll before the percent applies (`SpellEffects.cpp:4732-4747`), so
int((roll + flat) x percent / 100). `hand: "off"` (only with `normalized_percent`) states the hand the tooltip names,
in place of the DBC's hand, for that order only: the off-hand weapon of the entry's set, with the off-hand factor 0.5
(`UNIT_MOD_DAMAGE_OFFHAND` `TOTAL_PCT`, `Unit.cpp:519`) on the roll and on the flat part. The expectation follows the
tooltip; a server that strikes with the other hand reads about twice the hit and alerts. Without `hand` the DBC hand
applies (`profile.attack_hand`). Betrayer 300476's strike back 804336, "$804336s2% off-hand Weapon Damage".
ADR 1371 widens both orders: a flat part may carry points per level, the engine's `CalcValue` term
int(points per level x (level - max(BaseLevel, SpellLevel))) with the level clamped by MaxLevel and BaseLevel
(`SpellInfo.cpp:479-498`, `hits.calc_value_term`), named in the model's displayed terms; and a weapon percent effect
followed by a normalized weapon damage effect with a non-zero flat is modelled in that order: the engine handles every
weapon effect at the last one (`SpellEffects.cpp:4454-4468`) but then walks them in effect order ("Sequence is
important", `SpellEffects.cpp:4743-4762`), so the percent applies to the roll first and the flat is added after it,
int(roll x percent / 100) + flat. `hand` stays refused for that order. Hawkeye 800358's arrow 801192: 75% of the
roll, then a flat 1 + int(0.75 x (60 - 13)) = 36 at level 60 (tool13 prove-01: 67.6 and 69.3 per hit against 62.0
with the flat inside the percent, 68.5 with it after).

### Taken-outcome scenarios (`behaviour_taken_outcome`, `kind: "taken_outcome"`)

`attackers` aggressive, stationary creatures (default 8, entry `attacker_entry`, default 36, at the class level)
stand 3 yd in front of the caster; each may carry `attacker_auras` (set once, from itself) and is engaged by one
caster swing before the caster stops attacking. The caster's health is reset to 1000000 every `refresh_ms`
(default 4000). Two arms of `arm_ms` each follow: the control, then the treatment, where `aura` is set on the caster
at `stacks` stacks every `refresh_ms`, removed first because `set_aura` keeps the remaining duration of an aura
it finds (a first run that only set the stacks again let 560651's 5000 ms run out between refreshes). Each arm
reads, at its start and end, `melee_attacks_taken` and
`melee_attacks_taken` with `victim_state` (the `VictimState` of `SMSG_ATTACKERSTATEUPDATE`, 3 for a parry). The
judge takes the outcome rate of each arm, needs 100 swings in each, and compares the difference in points, with its
99% normal interval, to `expected_points` under the percent bonus band (the larger of 5% of it and 2 points,
`bonus.bonus_status`): the interval must not lie outside the band, its half-width must be at most half the band,
and the reading must lie inside it (ADR 0161). Parry Dance 804912 sets 560651 at 5 stacks (15 points) without
learning 804912, so that its own parry rating from Agility stays out of the contrast; Graceful Fighter 705303 is
known in both arms, since the caster parries only once it or a parry-percent aura sets `CanParry`; its attackers
carry Self Root Forever (No Visual) 42716, because `stationary` did not keep them in front (a diagnostic read three
of eight behind the caster, where no swing is parried), and Molten 62531 and Enrage 2116852 to swing four times as
often. `state_metric` (here `parry_chance`) is read
once per arm, after the first refresh, and reported, not judged.

`remove_control: true` (ADR 0420) ends a permanent aura (no finite duration) by removing it with `set_aura` before
the control casts, in place of waiting for its expiry: Lich Form 500981's fear and sleep immunities.

`arm_casts: {"control": [spell, target, cycle ms], "treatment": [...]}` (ADR 0761, the cycle optional, default
`refresh_ms`, with `caster_avoidance: {"dodge": %, "parry": %}`, `stacks` 1 and `expected_points` at least 2) replaces
the aura: every cycle of the arm the avoidance is set (`set_combat_avoidance`, a named fixture of both arms) and the
arm's spell is cast at the caster, an attacker or the dummy (placed at the spell's range), the counts start 200 ms after
the arm's first cast and `casting` is read at each cycle's end (a 0 leaves the verdict unmeasured). The `above_control`
judge passes when the 99% Newcombe interval of the outcome-share difference lies at or above `expected_points`, alerts
when it lies below. `label_suffix` names the label and scenario. Twilight Frenzy 805751 `channel_dodge` /
`channel_parry` (every 600 ms) against Witchbane 574320 at the dummy (every 2000 ms), an ordinary channel that zeroes
dodge and parry (`Unit::RollMeleeOutcomeAgainst`).

### Charm-immunity scenarios (`behaviour_immunity`, `kind: "charm_immunity"`)

A charm immunity is proven with a real charm (ADR 0163). The dummy (with `spell_hit_bonus` 100) casts `charm_spell`
at the caster through the harness `cast` action (the creature's own `Unit::CastSpell`), once without `spell` (the
control: the charm aura must be present) and once after the caster has cast `spell` on itself (the charm aura must
be absent). Each charm aura is read 500 ms after the cast, inside the charm, and the charm is then removed with
`set_aura` `stacks: 0` from the dummy. After each arm the scenario asserts, each within 15000 ms and failing the
scenario otherwise: no charm aura, `charmed` 0 (no charmer), `controls_self` 1, the caster's `faction` equal to its
snapshot before the first charm, and a dummy whose `victim` is not the caster. The dummy's `combat` is read and not
asserted: a passive fixture keeps its PvE combat reference with the caster after a hostile spell
(`CreatureAI::UpdateVictim`, CreatureAI.cpp:364-377, never evades while in combat), and no harness action ends it.
Testament of Resolve 804228 uses Domination 37122 (aura 6 SPELL_AURA_MOD_CHARM, Mechanic 1, 10 s).

### Uncapped areas and controlled leech ratios

A `fixed_count` entry may set `cast_target: "caster"` for an area centred on the caster (a heal on itself that
triggers a pulse): every dummy, the primary included, stands inside `radius` of the caster and the far dummy
`FIXED_COUNT_FAR_MARGIN_YD` beyond it. `cast_target_health_pct` sets the cast target's health before every cast,
`learn` adds spells to learn, and `uncapped: true` offers no headroom dummy and states every offered candidate
(model `all_offered`): Disciplined Blows 680397's pulse 680398 must hit all four dummies inside 5 yd and not the
one at 10 yd.

A `cast_leech_ratio` entry may name `cast_spell` (the damage spell cast, default the entry's spell), `auras` set on
the caster before the judged cast, and `label_suffix`. With `auras`, a first cast without them is the control: it
must heal nothing with `heal_spell`, and its damage and healing are taken off the judged cast's. A heal spell with
`SPELL_ATTR6_IGNORE_HEALTH_MODIFIERS` skips the caster's percent healing modifiers (`Unit::SpellPctHealingModsDone`),
as one with `SPELL_ATTR3_IGNORE_CASTER_MODIFIERS` does. Glory 801481's Downfall 801482 and Redemption 801483 heal
for half the damage of a Sacred Swing.

`damage_also_spell` (ADR 0970) names a second strike the same cast lands: its `spell_damage_total` on the dummy is
read as `<prefix> damage also` and added to the cast spell's damage before the ratio is judged, and the verdict names
both reads. It cannot be combined with `auras`. Dusk Blade 802258 heals through 574335 for 25% of the damage of its
main-hand hit plus its off-hand strike 803502.

`prelude_casts` (ADR 0972) lists buff spells cast for real on the caster between the control arm and the treatment
arm, with a learn and a cooldown reset each, instead of a `set_aura` fixture. Like `auras` it adds the control cast
(which must heal nothing) and cannot be combined with `damage_also_spell`. Vampiric Tonic 802276 heals through 802271
for its stated share of the Physical damage dealt by a Heartseeking Bolt cast inside its window.

`damage_spell` (ADR 1436) names the spell whose `spell_damage_total` on the dummy is the damage read, in both arms,
when the cast spell deals none itself (default the cast spell); it combines with `auras` and `prelude_casts`.
Endbringer 800922's Dirge 803839 deals no damage: Effect 142 triggers the strike 801311 per hand, and each 801311 hit
heals through Endbringing 520419. `wait_ms` (ADR 1436, default 0) adds a wait after every cast, before its reads, for
a heal that comes with periodic ticks: Deathwind 502994's leech (aura 53, amplitude 2000, 10 s) heals 25% of each
tick. Without either field the scenario is unchanged.
Under mentor ruling M-r4-5, a `damage_spell` other than the cast spell must be triggered by a Spell.dbc effect of the
cast spell (`EffectTriggerSpell`; Dirge 803839 Effect[0] and Effect[1] 142 -> 801311): generation refuses it otherwise
and the contract cites the link. A zero damage read in either arm leaves the entry `unmeasured` (the control's damage,
or the judged cast's damage beyond it). The first run of an entry with `wait_ms` counts only when its damage read
shows nonzero periodic (aura 53) tick damage.

`periodic_damage: true` (ADR 1404, provisional) judges a periodic damage share of a hit instead of a heal: the
`heal_spell` read becomes that spell's `spell_damage_total` on the dummy, no heal-done modifier is folded in, and the
band, control rule and ratio are otherwise unchanged. `heal_spell` must be named by an `EffectTriggerSpell` of the
entry's spell or of the cast spell (the contract cites the link), `wait_ms` must cover its duration, and it cannot be
combined with `damage_also_spell`. A judged periodic total at or below 0 (control taken out) is `unmeasured`: ticks
must be shown before a ratio counts. Anima Ambusher 705424 (claim 201): Spectre Stride 803742 cast without and with
705424 (`auras`), Anima Ambush 705425 (Spell.dbc 705424 Effect[0] -> 705425; aura 3, amplitude 1000, 5000 ms; each tick
25% of the hit, `AscensionReaperAnimaAmbusher.cpp:21-35`) totalled over `wait_ms` 5500 against the hit: expected 1.25
(5 ticks x 25%).

### Templar entries

| Passive | Kind | Quote | Expected | Mechanism |
|---|---|---|---|---|
| Pious Sweep 520034 (`label_suffix: "tranquil_circle"`) | hit_ratio | "on enemies above 75% health or affected by Tranquil Circle." | +25% (ratio 1.25) | 520034 `Effect[1]` aura 107 `SPELL_AURA_ADD_FLAT_MODIFIER`, `EffectMiscValue[1]` 23 (`SPELLMOD_EFFECT3`, SpellDefines.h:99), $s1 25, on Tranquil Circle 801205, whose `Effect[2]` aura 271 `SPELL_AURA_MOD_DAMAGE_FROM_CASTER` is 0 on its own; the treatment arm casts 801205 at the dummy before every Chastise 503141, the dummy is held at 50% health so the `Effect[0]` aura 303 versus `AURA_STATE_HEALTH_ABOVE_75_PERCENT` (SharedDefines.h:1416) half stays closed, non-critical hits only. Not cited by the clause ledger until it is proven |
| Scarlet Judicator 525024 | count | "strikes 2 additional enemies near the primary target" | 2 | Divine Force 807805's school-damage effect (`TARGET_UNIT_TARGET_ENEMY`, `DmgClass` 2/melee) always routes through `Spell::SelectImplicitChainTargets` (`Spell.cpp:1905-1923`), which applies Scarlet Judicator's `SPELLMOD_JUMP_TARGETS` flat modifier to `ChainTarget` and searches a 10-yard jump radius for a melee spell with no `JumpDistance` override (`Spell.cpp:2200-2213`) |
| Justice 712437 | count | "strikes 1 additional nearby target" | 1 | scripted hook `templar_casts::OnSpellBeforeEffects` (`AscensionTemplarAbilities.cpp:95-102`): casting Interdict 560116 with Justice known adds exactly one unit from `Nearby(primary, 8.0f)`; the DBC's own effect 1 (`PROC_TRIGGER_SPELL` to 712364, Sacred Oath's own trigger) does not implement this sentence at all and is not used |
| Interdict 560116 (`variant: "undead"`/`"demon"`/`"control"`) | heal_block | "If they are an Undead or Demon they are unable to be healed for the duration." | 561309 present on Undead/Demon, absent on the control | round10 `cc-dispel-movement` — **confirmed defect, fixed this round**: 561309 "Atone for your Sins!" (the `EffectTriggerSpell[1]` the silence effect triggers) applied its `SPELL_AURA_MOD_HEALING_PCT -101` heal-block unconditionally, to every Interdict target regardless of creature type; `Spell::EffectTriggerSpell` (`SpellEffects.cpp`) has no generic creature-type gate, and no CoA script referenced either spell id before this fix. Fixed in `AscensionTemplarAbilities.cpp`'s `templar_casts::OnSpellCalculatedTarget`: `hit.missCondition = SPELL_MISS_IMMUNE` for the 561309 cast when the target's `GetCreatureType()` is neither `CREATURE_TYPE_UNDEAD` nor `CREATURE_TYPE_DEMON`. Creature entry 201 (Brittlebones Skeleton, type 6 Undead) and 416 (Imp, type 3 Demon) prove the block holds (561309 measured present); entry 36 (Harvest Golem, type 9 Mechanical, `DUMMY_ENTRY` elsewhere in this tool) is the positive control proving 561309 stays absent when neither type matches — pre-fix, this control entry alerted (561309 present when it should not be) |
| Final Prayer 705268 | ratio | "Doubles the healing done to you" | 2.0 | two named targets: Testament of Faith 501606 (a direct heal, `SPELL_AURA_MOD_HEALING_RECEIVED` taken-side, method `"taken"`, measured with `spell_healing_taken`; round8/round9 found method `"cast"`/`spell_healing_done` structurally blind to this aura — `Unit::SpellHealingBonusDone` is the healer's own caster-side multiplier and never reads a taken-side aura of the healed unit, so it measured the same 800 before and after regardless of whether the server doubles the heal) and Testament of Fortitude 500678 (a `SPELL_AURA_PERIODIC_TRIGGER_SPELL_WITH_VALUE` self-heal whose doubling is a `SPELLMOD_EFFECT1` percent modifier read inside its own effect-0 `CalcValue`, needing no cast at all, method `"effect_value"`, measured with `spell_effect_value {spell: 500678, effect: 0}`) |
| Testament of Resolve 804228 | cast_state | "Usable while feared." | control 34, state 1, spell 0 | 804228 `AttributesEx5` `SPELL_ATTR5_ALLOW_WHILE_FLEEING`; `Spell::CheckCasterAuras` (Spell.cpp:7143-7144) refuses a fleeing caster with `SPELL_FAILED_FLEEING` (34) otherwise; state Fear 12096 from the dummy, control Testament of Strength 300514 |
| Testament of Resolve 804228 | immunity | "granting immunity to fear, charm, and horrify effects" | fear and horrify fixtures absent after the cast, present again once 804228 has expired | `Effect[0]` aura 147 misc 512 (bit 9, `SPELL_AURA_MOD_FEAR` aura-type immunity, SpellInfo.cpp:2738-2739), `Effect[2]` aura 77 misc 24 (`MECHANIC_HORROR`); fixtures Fear 12096 and Psychic Horror 64044. Charm has no fixture and no 804228 effect names it |
| Faith Guard 705259 | threat_slope | "High Threat Holy damage" | 2 | Faith 706466 cast at a fresh dummy, flat 100 from its `Effect[1]` 63; spell_threat pctMod 2 (rev_20261103_01_templar_faith_threat.sql); owner ruling 2026-11-10 |
| Testament of Resolve 804228 | cast_applies_aura | "Applies Sacred Restraint for" | 60000 ms | `Effect[1]` 64 `SPELL_EFFECT_TRIGGER_SPELL` 102208 on the ally target (the caster here); no CoA code casts 102208 for 804228; proven by its expiry pair |
| Light's Guidance 524765 (`label_suffix: "next_benediction"`) | hit_ratio (heal) | "now causes your next Benediction to heal for" | 1.25 | 524765 set in the treatment arm, ally at 50% before each Benediction 578276, a warm-up Benediction per arm; `AscensionTemplarAbilities.cpp:279-280` casts 524766 (aura 108 `SPELLMOD_DAMAGE` +25%, one charge) after a healing hit |
| Light's Guidance 524765 | cast_applies_aura (`cast_spell` 578276 at the caster, `cast_target_health_pct` 50) | "to heal for" | 30000 ms | 524766 `DurationIndex` 9 |
| Warrior of Dawn 560648 | proc_reset | "chance to reset the cooldown and reduce the Energy cost of your next Argent Blade by" | cooldown 0 after a proc, the next Argent Blade 807268 at 25 Energy instead of 50 | `AscensionTemplarEvents.cpp:71-72` (melee damage, not periodic) and `:152-154` (`Reduce(player, 804929, INT32_MAX)`, `Cast(player, player, 561156)`); 561156 `Effect[0]` aura 108 `SPELLMOD_COST` -50%, one charge (`AscensionTemplarAuras.cpp:116-120`), dropped by the next Argent Blade (`AscensionTemplarAbilities.cpp:26-27`). 561167's effect 195 is not on the path |
| Holy Tempest 301339 | spread (`first_tick`) | "spreads Condemn on affected enemies to a nearby enemy" | 1 of 2 after the first tick | `AscensionTemplarAbilities.cpp:294-295` (`OnSpellHitResult`): on a confirmed hit of Righteous Tempest's periodic damage (ranks `805410`/`570200..570205`) with the passive known, `AscensionTemplar.cpp:224-257` (`SpreadCondemn`) copies the Condemn aura already present on the hit target onto the first valid, non-already-afflicted, line-of-sight enemy within `Nearby(target, 10.0f)` - a hardcoded radius, not read from any DBC field |
| Armor of Faith 804930 | trigger | "Whenever the absorption shield from Staffguard breaks, inflict" | 1 | `AscensionTemplarAuras.cpp:213-216` (`aura_ascension_templar_lifecycle::Remove`): when Staffguard 706583's absorb effect is fully depleted (`GetAmount() <= 0`) by `AURA_REMOVE_BY_ENEMY_SPELL` (an enemy's own damage, not an expiry or manual cancel) while the player is alive and knows 804930, it casts Armor of Faith's damage spell 801546 on the player, whose own nearby-enemy Holy damage effect then lands; the amount stays the pre-existing `$801546ppl1` open conformance check (`questions.md:368-374`), unchanged by this entry. Staffguard's absorb is Holy-only (`SchoolMask` 2), so the scenario's striker casts Smite 48123 (`breaker_spell`) directly at the caster rather than swinging at it |
| Tyr's Guard 560649 | metric_delta | "now summons an additional copy of yourself" | 3 | a plain stock `SPELLMOD_EFFECT1` aura (effect 2 of 560649, `EffectSpellClassMask[6]` matching Testament of Hope 1397742's family flags): the engine's own `Player::ApplySpellMod`/`SpellInfo::CalcValue` path adds 1 to Testament of Hope's summon effect's base points (1 -> 2, `CalcValue` 2 -> 3) with no CoA-specific code involved; `owned_creature_count` of the copy entry 50250 is the metric, before (2, no 560649) and after (3, 560649 learned) |
| Spiritual Abdicator 803219 | metric_delta | "reduces damage taken by an additional 5% per copy" | -15 | `AscensionTemplarContracts.cpp:278-281` (`templar_scaling::ModifySpellEffectBaseValue`): when the copy's owner (the Templar) has aura 803219, the copy's own owner-area aura 704409 effect 1 (`MOD_DAMAGE_PERCENT_TAKEN`, base `CalcValue` -10, confirmed by the existing Testament of Hope regression scenario) is overridden to -15 at load, the "additional 5%" the tooltip states on top of 704409's own 10%; 803219's own effect 0 is a pure marker (`dummy()` rewrites its `ApplyAuraName` to `SPELL_AURA_DUMMY` at load, no gameplay value of its own); `aura_amount` of spell 704409 effect 1 is the metric, before (-10, no 803219) and after (-15, 803219 learned) |
| Battlepriest 801202 | health_ratio | "take 20% reduced Magic damage" | 0.8 at 90%/10% health, 1.0 at 50% | the DBC's own mechanism (a periodic trigger casting a conditional `MOD_DAMAGE_PERCENT_TAKEN` aura, `CasterAuraState`-gated on `AURA_STATE_HEALTHLESS_20_PERCENT`/`ASCENSION_TARGET_HEALTH_ABOVE_80_PERCENT`) is `dummy()`-nulled at load (`AscensionTemplarContracts.cpp:151-154`); the real implementation is a direct multiplier in `templar_scaling::Mitigation` (`AscensionTemplarContracts.cpp:242-255`), `factor *= .8f` when the school is magic and the player both knows 801202 and is strictly above 80% or strictly below 20% health (`Unit::HealthAbovePct`/`HealthBelowPct`), called from `ModifySpellDamageTaken`/`ModifyPeriodicDamageAurasTick`/`ModifyMeleeDamage`'s hooks; `script_spell_damage_taken` with `probe_spell` Fireball 133 (magic school, no `TemplarCopies` attribute exemption) exercises the same `ModifySpellDamageTaken` hook the real pipeline uses |
| Titanfall 300607 | leech_ratio | "now heals you for twice the damage dealt" | 1.0 before, 2.0 after (before the known-modifier factor) | a plain data-driven `SPELLMOD_VALUE_MULTIPLIER` (`EffectMiscValue` 27) `ADD_PCT_MODIFIER` passive on Titanstrike's family mask (`EffectSpellClassMask` bit 4, `SpellFamilyName` 25), `EffectBasePoints` 99 (+100%); Titanstrike's own `SPELL_EFFECT_HEALTH_LEECH` effect has `ValueMultiplier` 1.0, run through the generic `Player::ApplySpellMod(SPELLMOD_VALUE_MULTIPLIER)` pipeline (`SpellInfo::CalcValueMultiplier`, `Spell.cpp:2929`) with no CoA-specific code involved; Titanstrike also requires its target below 35% health (`TargetAuraState` 13, `AURA_STATE_HEALTHLESS_35_PERCENT`, a flag `Unit::Update` recomputes every tick from current health, not a settable aura) |
| Sacred Oath 712346 | duration | "remove 1 sec from the duration of" | 1000 ms on top of the `CAST_SETTLE_MS` wait | `spell_proc` row for 712346 (`rev_20260909_04_templar_completion.sql`): `ProcFlags` 1048575, `Chance` 100, overriding the DBC's own `ProcFlags` 0; `aura_ascension_templar_event::Check` case 712346 (`AscensionTemplarEvents.cpp:84-85`) requires `damage && crit && player->HasAura(803237)`; `::Proc` (line 169-170) calls `ReduceDebt(player, 0, true)`, which only ever calls `effect->ChangeAmount(...)` on Oathkeeper 803237's own debt effect or, if the one-tick share would exceed what remains, `aura->Remove()` — it never calls `aura->SetDuration(...)`. An exploratory `coa-verify --ram` run confirmed this reading: with two forced crits in one window, `aura_duration_ms` read `0` (the aura removed outright by debt depletion), not `-1000` beyond the natural decay; a crit's own contribution to the aura's remaining duration is the debt-tick side effect described above, never a direct shortening of the timer the tooltip's "removes 1 sec" literally claims. The harness forces the striker's `spell_hit_bonus` to 100 so the debt-settle assert cannot flake on a missed Smite swing (round3/sacred-oath-flaky-spec.md; round2 misdiagnosed this as a wait-margin issue) |
| Finesse (Rank 1) 705271, effect 1 | duration_ratio | "reduces the duration of disarm effects against you by" | 0.85 | stock engine `SPELL_AURA_MECHANIC_DURATION_MOD` (232), `EffectMiscValue` 3 (`MECHANIC_DISARM`), no CoA code involved; vehicle Melt Weapon 301235 (`Mechanic` 3, `DurationIndex` 32 = 6000 ms), the striker's disarm landing on the caster's own equipped weapon (`class_file`'s `weapon`, already equipped by `base_steps`) |
| Finesse (Rank 2) 707851, effect 1 | duration_ratio | "reduces the duration of disarm effects against you by" | 0.70 | same mechanism and vehicle as Rank 1 |
| Courage (Rank 1) 707754, effect 1 | duration_ratio | "reduces the duration of movement slowing effects on you by" | 0.90 | stock engine `SPELL_AURA_MECHANIC_DURATION_MOD` (232), `EffectMiscValue` 11 (`MECHANIC_SNARE`), no CoA code involved; vehicle Hamstring 1715 (`EffectMechanic[0]` 11, `DurationIndex` 8 = 15000 ms); `MECHANIC_SNARE` is exempted from `ModSpellDuration`'s duration-mod reduction only when the applied spell's own mechanic mask also carries `MECHANIC_DISORIENTED`, which Hamstring does not |
| Courage (Rank 2) 712466, effect 1 | duration_ratio | "reduces the duration of movement slowing effects on you by" | 0.80 | same mechanism and vehicle as Rank 1 |
| Whirling Tempest 301340, effect 1 | metric_delta | "you now cannot be slowed" | 1 (immune) | round6 `owner-rulings-2026-11-09.md` — **confirmed defect, fixed this round**: `AscensionTemplarContracts.cpp`'s `id == 301340` branch unconditionally zeroed effect 1 (`info->Effects[1].Effect = 0`), discarding the raw DBC's own `SPELL_EFFECT_APPLY_AURA` there with no substitute mechanism anywhere in the Templar files. Fixed by setting that effect to `SPELL_AURA_MECHANIC_IMMUNITY`/`MECHANIC_SNARE` instead (the same per-class idiom already used by `AscensionStarcallerContracts.cpp`/`AscensionPrimalistBoulder.cpp`); the stock `AuraEffect::HandleModMechanicImmunity` grants the immunity for exactly 301340's own application window, which `AscensionTemplarAuras.cpp`'s `aura_ascension_templar_lifecycle` already ties to Righteous Tempest 805409's apply/remove, so no new Templar lifecycle code is needed. The metric is the harness's own `spell_effect_immune` probe (`player->IsImmunedToSpellEffect`) against Hamstring 1715's own snare effect (effect 0), not an actual landed cast of it: an exploratory run cross-checked that an *actual* Hamstring cast at a caster carrying 301340's effect 0 (`SPELL_AURA_MOD_SPEED_ALWAYS`) never lands at all regardless of this fix (`1715 present` reads `0` with the fix applied and with it reverted alike — the same `SPELL_AURA_MOD_SPEED_ALWAYS` aura type, cross-checked with the equal-magnitude but differently-typed Courage Rank 2 712466 (`SPELL_AURA_MOD_INCREASE_SPEED`), which does not reproduce it), an unrelated engine/harness interaction this round did not chase further since the direct immunity probe sidesteps it entirely and is the more precise signal anyway. `gate_spell: 300504` learns the real parent passive between phases (301340 is never itself learnable: the server only casts it internally); `trigger_spell: 805409` is cast in both `cast_steps()` calls so the "before" phase still proves the probe can read `false` while 300504 is unknown. Pre-fix, this entry reads `0` (not immune) after 300504 is learned, against `expected` 1 — an alert; post-fix it reads `1`, matching exactly. Follow-up (2026-11-10, measured with a real slow): catalog scenario `templar-whirling-tempest-slow-immunity` has a hostile creature cast Slow 31589 at the Templar during Righteous Tempest; without 300504 its snare effect 0 lands (amount -60, run speed 0.40), with 300504 the snare is not applied (run speed 1.20, 0.48 if it were) while Slow's unmechanised haste effects still land, and after the window the snare lands again (0.40) |
| Blessing of Aggramar 300502 | duration_refresh | "now refreshes the duration of Blade of Faith on all nearby enemies." | 30000 ms (`SpellDuration.dbc` id 9) | `AscensionTemplarAbilities.cpp` `Breaker(info)`: `player->HasAura(300502) && spell->GetScriptValue(704576) >= 10` refreshes every nearby Blade of Faith 803872 aura to its own max duration; matches the already-working 9-vs-10-stack threshold the issue scenario `templar-blessing-of-aggramar-blade-refresh-7806.json` (#7806) proves, varying the passive's presence instead of the stack count |
| Righteous Custodian 572808 (`variant: "before_tick"`/`"period"`) | threat_tick_ratio | "every" | 1.0 at 600 ms, 0.941192 at 3200 ms | `EffectAmplitude[0]` 1000 ms, 572809 at -2% per tick (`ThreatManager.h:150` multiplies) |
| Righteous Custodian 572808 | group_target | "Place a blessing on a party or raid member" | outsider 12/0, party 0/1, raid 0/1 | `EffectImplicitTargetA[0]` 57 `TARGET_UNIT_TARGET_RAID`; `SpellInfo::CheckExplicitTarget` (`SpellInfo.cpp:2186-2197`) |
| Holy Upheaval 572547 (`variant: "talent"`/`"without_talent"`) | hit_ratio | "Increases the effectiveness Righteous Upheaval gains per trigger of Zealotry by" | 7.0 with the talent and 30 stacks of 807764, 4.0 without | `Effect[0]` aura 108 `SPELLMOD_EFFECT1` on 807764 (10% per stack); 807764 multiplies `SPELLMOD_DAMAGE`; observed rank 501562 |
| Sacred Style 705278 (`variant: "done"`/`"received"`) | hit_ratio (heal) | "Increases your Holy healing done and received by" | 1.08 each | `Effect[1]` aura 136 for the caster's heal of the ally, `Effect[0]` aura 118 for the ally's heal of the caster; Chakra of Light 803845 (fixed heal) |
| Grace of Aman'thul 301059 (`variant: "righteous_lunge"`/`"sacred_swing"`) | cost_gate (power) | "Reduces the Energy cost of Righteous Lunge by" / "and Sacred Swing by" | 35 and 10 Energy | aura 107 `SPELLMOD_COST` -5 on 570233 (40), -10 on 572769 (20) |
| Battle Hardened 706309 | cost_gate (cooldown) | "Reduces the cooldown of Righteous Upheaval by" | 15000 ms | aura 107 `SPELLMOD_COOLDOWN` -5000 on 572027 (`CategoryRecoveryTime` 20000) |
| Profound Enlightenment 680953 | cost_gate (cooldown, `after_casts`) | "reducing the remaining cooldown of Testaments by" | 80000 ms of Testament of Faith 801478's 180000 ms, cut 20000 ms after the priming cast | `AscensionTemplarAbilities.cpp:377-388` (Enlighten, bound at :424-425) replaces the three effect-192 effects: `ModifySpellCooldown(-CalculatePct(remaining, 50))` on each known Testament rank |
| Guardian of the Light 707364 | cost_gate (power, next, duration) | "Casting Benediction now reduces the cost of your next Temple Guardian by" | 8 Energy for 6000 ms, next cast only | 712378 aura 108 `SPELLMOD_COST` -50% for 6000 ms, one charge (`AscensionTemplarAuras.cpp:116-121`, `AscensionTemplarAbilities.cpp:227-229`) |
| One-Punch Man 705284 (`variant: "oath_breakers"`/`"condemn"`/`"titanstrike"`) | hit_ratio | "Increases the the damage of Oath Breakers, Condemn, and Titanstrike by" | 1.2 each | `Effect[0]` aura 108 `SPELLMOD_DAMAGE` (masks 16/64/128), `Effect[1]` `SPELLMOD_DOT` on Condemn; fixture power, resistance fixture for Holy |
| Judgement 300520 (`variant: "titanstrike"`/`"scourgebane"`/`"scarlet_hammer"`) | hit_ratio | "Increases the damage of Scourgebane, Scarlet Hammer, and Titanstrike by" | 1.25 each at 10% health | `AscensionTemplarAbilities.cpp:140-142` (launch damage) and `AscensionTemplarContracts.cpp` `ModifySpellDamageTaken` (Titanstrike's leech damage) |
| Pious Sweep 520034 (`variant: "above_75"`/`"below_75"`) | hit_ratio | "Increases the damage of Chastise by" / "on enemies above 75% health or affected by Tranquil Circle." | 1.25 at full health, 1.0 at 50% | aura 303 on `AURA_STATE_HEALTH_ABOVE_75_PERCENT`, Chastise mask (`AscensionTemplarContracts.cpp:152-156`) |
| Force of Golganneth 500694 | cost_gate (`talent_aura`) | "While active, your Temple Guardian spell has its Energy cost reduced by" | 8 Energy while the aura is up | aura 108 `SPELLMOD_COST` -50% |
| Testament of Fortitude 500678 | cast_applies_aura | "Meditate for" | 15000 ms | `DurationIndex` 8 |
| Beckon 804914 | cast_applies_aura | "Taunt an enemy to attack you for" | 3000 ms on the dummy | `DurationIndex` 27, `Effect[1]` aura 11 `SPELL_AURA_MOD_TAUNT` at `TARGET_UNIT_TARGET_ENEMY`; instant, Speed 0, so the pair is timed from the cast (ADR 0143) |
| Testament of Fortitude 500678 | periodic_dispel | "Each second you will also remove 1 disease effect from yourself." | 2 without the spell, 2 at 800 ms, 1 at 1200 ms, 0 at 2200 ms | Frost Fever 55095 and Blood Plague 55078 (15000 ms each); 500690 `Effect[2]` `SPELL_EFFECT_DISPEL` disease, every 1000 ms |
| Pious Sweep 520034 (`variant: "circle_without_talent"`) | hit_ratio | "on enemies above 75% health or affected by Tranquil Circle." | 1.0 | the Tranquil Circle arm without Pious Sweep learned: the without-talent control of the circle claim |
| Staffguard 705295 | cast_applies_aura (`cast_spell` 572769) | "for" | 8000 ms | `AscensionTemplarAbilities.cpp:239-243`, 706583 `DurationIndex` 31 |
| Tithe 804781 | site_purchase | "Pay a tithe of 1 silver to learn a special new ability" | 100 copper, Light's Hope Chapel then Strahnbrad | `AscensionTemplarTithe.cpp` (`TITHE_COST`, site table) |
| Warrior of Tyr 301253 | metric_delta | "Periodic damage dealt now generates" | 10 (Energy, power type 3) | `AscensionCustomResourceData.h:475` `NativePowerGainRules` (`ClassId 19, PowerType 3, InternalAmount 10, Event PeriodicDamageTick, RequiredAuraSpellId 301253`), consumed by `AscensionCompat.cpp:3632-3680` `OnPeriodicDamageTick`; Condemn 567541 (periodic damage, 3000 ms ticks) is cast as a real tick source, with the scenario's own mana-cost fixture resetting Energy to a known baseline immediately before each cast; matches the already-written issue scenario `templar-5163-warrior-of-tyr-energy-generation.json` (#5163, #4432). No code or SQL fix needed — the prior `triggers` entry for 301253 (removed) searched only the `ProcFlags`/`spell_proc` path and missed this separate native-resource-rule path |
| Sacred Resistance 301309 | metric_delta | "now increases your Armor by" | 1 (aura present) | round4 `scripted-script-aura` investigation (2026-11): `talent(301309, 680870)` inside `OnSpellCast`'s generic `talent` helper (`AscensionTemplarAbilities.cpp:152-153`), `if (Named(info, 805421)) talent(301309, 680870)` i.e. `if (player->HasAura(301309)) Cast(player, player, 680870)` whenever the player casts a Reckoning rank (805421, family 25, `SpellFamilyFlags[2]` bit 128 set); `680870`'s own armor-percent and duration tokens are already `ok` (`301309 effect_value 680870e0 #0`, `301309 spell_duration 680870 #1`). 301309's own effect 0 (`BasePoints`/`MiscValue` both 0) is a pure flag, read nowhere by value: the metric is `aura {spell: 680870}` before and after learning 301309, around a cast of Reckoning's max rank 572741 (`EffectImplicitTargetA[0]` 6, TARGET_UNIT_TARGET_ENEMY, so `target: "dummy"`) |
| Keeping the Oath 92109, effect 1 | metric_delta | "you no longer consume your Oaths with Oath Breakers" | 1 (aura present) | round4 `scripted-script-aura` investigation (2026-11): `AscensionTemplarAbilities.cpp:174`, `if (!player->HasAura(92109) && !player->HasAura(803149) && !Named(info, 805409)) ClearOaths(player);` inside the `Breaker(info)` block, run on every cast satisfying `Breaker` (`SpellFamilyFlags[2]` bit 128, or `Named(info, 805409)`, Righteous Tempest); `ClearOaths` removes Oath Chain 704576 among others. Reckoning 572741 (max rank) satisfies `Breaker` through the `SpellFamilyFlags[2]` bit, not through `Named(info, 805409)`, so it exercises the 92109 gate specifically rather than the separate, always-exempt Righteous Tempest case; the scenario measures `aura {spell: 704576}` before and after learning 92109, around a Reckoning cast whose own `required_aura_steps` fixture re-grants Oath Chain fresh immediately before each cast (shared with the Sacred Resistance entry above, same `trigger_spell`) |
| Scourgebane 92111 (`trial_spell: 801832`) | crit_guarantee | "This is guaranteed to critically strike against Undead enemies." | ratio 1.0 | `AscensionTemplarAbilities.cpp:120` (`OnSpellCalculatedTarget`): `if (info->Id == 801832 && (target->GetCreatureType() == CREATURE_TYPE_UNDEAD || spell->GetScriptValue(806523))) hit.crit = true;` — against `target_entry` 1501 (Mindless Zombie, `creature_template.type` 6, Undead), 100 auto-attack swings measured 28 critical of 28 triggered 801832 hits in one run and 22 of 22 in a second, independent run; `ok` both times |
| Transcending Strikes 804897 | metric_delta | "Your Divine Force will now trigger a" | 112994 ms (Divine Force `cooldown_ms`) | round4 `trigger-lot-r4-6` investigation (2026-11): 804897's own effect 0 is dummied at load (804897 is in `TemplarCastDrivers`); the real effect is `AscensionTemplarAbilities.cpp:327-333` (`OnSpellCast`): `if (Named(info, 806153) && player->HasAura(804897) && !spell->GetScriptValue(804918))` and the target carries the caster's own Blade of Faith 803872, `Reduce(player, 806153, 4000)` cuts 4000 ms off every known Divine Force rank's cooldown, unconditionally, once per cast. `setup_casts: [803872]` casts Blade of Faith at the `dummy` fixture immediately before each timed Divine Force cast in both phases; `before_expected`/`expected` are Divine Force's own 120000 ms `CategoryRecoveryTime` minus the 3000 ms `wait_ms` minus a steady 6 ms simulated-clock processing delta (confirmed identical, a clean 4000 ms drop, across two independent gameplay runs); the tooltip's own duration token belongs to a different, unrelated spell (804918) and is out of this entry's scope. **Open owner question, not fixed this round** (`owner-decisions.md`): the tooltip's own displayed token (`$/1000;804918s1`, already confirmed `ok` at 30000 ms by a separate `effect_value` check) disagrees by 7.5x with the 4000 ms this entry measures and confirms the server actually applies; this check deliberately verifies the server's own coded mechanism (so it can alert if that mechanism itself regresses), not whether 4000 ms is the number the tooltip promises — that is a tooltip-vs-server discrepancy this round does not settle |
| Transcending Strikes 804897 (`variant: "target_gate"`) | metric_delta | "when used on enemies affected by Blade of Faith" | 86994 ms (116994 before) | round10 `proc-chains` (ADR 0058): isolates the other half of `AscensionTemplarAbilities.cpp:327-333`'s AND condition from the entry above it: `setup_only_after: true` keeps 804897 known throughout both phases and instead withholds Blade of Faith 803872 from the dummy in the first phase (no reduction, same 116994 reading as the passive-gated entry's own unreduced baseline) and casts it in the second (the full 30000 ms reduction, 86994), proving the clause's target-condition half independently of the passive-known half |
| Whirling Tempest 300504 | metric_delta | "you gain 20% increased movement speed" | 1.20 | round4 `tooltip-fixes-b` (2026-11): 300504's own `EffectTriggerSpell[0]` (`ApplyAuraName` 42) is dummied at load (300504 is in `TemplarCastDrivers`); the real wiring is `AscensionTemplarAuras.cpp:154-158` (`aura_ascension_templar_lifecycle::Apply`), which casts the hidden 301340 on the player whenever Righteous Tempest 805409 applies while 300504 is known, copying 805409's own 3000 ms duration onto it. 301340's effect 0 (`SPELL_AURA_MOD_INCREASE_SPEED`, `BasePoints 19`) is read by `Unit::UpdateSpeed`'s `main_speed_mod`; `run_speed_rate` is the metric, `wait_ms` 500 (not the 3000 ms default, since 805409/301340's own duration is exactly 3000 ms and the default would measure at or past expiry) |
| Whirling Tempest 300504 (`variant: "stacks_with_courage"`) | metric_delta | "stacks with Courage" | 1.32 (1.10 before) | round4 `tooltip-fixes-b` (2026-11) — **confirmed defect, fixed this round**: Courage Rank 1 707754 (`SPELL_AURA_MOD_INCREASE_SPEED`, `BasePoints 9`, +10%) and 301340 were both aura type 31 before this fix, so `Unit::UpdateSpeed`'s `main_speed_mod` (`GetMaxPositiveAuraModifier`, a max, not a sum) gave only `max(10%, 20%) = 20%` with both active, contradicting this clause. Fixed in `AscensionTemplarContracts.cpp`'s `id == 301340` branch by moving 301340's effect 0 to `SPELL_AURA_MOD_SPEED_ALWAYS` (129), which `UpdateSpeed` reads as a separate, multiplicative `stack_bonus` (`GetTotalAuraMultiplier`) on top of `main_speed_mod`; Courage's own aura type is untouched. `setup_actor_aura: 707754` applies Courage via `set_aura` before each phase's cast; `before_expected` 1.10 is Courage alone, `expected` 1.32 is `1.10 (main_speed_mod) x 1.20 (stack_bonus)` once the fix lands — pre-fix this entry reads `~1.20` against 1.32 and alerts, the failing case this check exists to catch. 301340's own `Description[enUS]` ("While Righteous Tempest is active you now cannot be slowed.") is a separate clause from 300504's speed/stacking claim and is now covered by its own `metric_delta` entry below (round6, `owner-rulings-2026-11-09.md`: confirmed defect, fixed) |
| Righteous Lunge 570233 | aura_grant | "and granting an Oath" | +1 stack, Oath aura present | `AscensionTemplarAbilities.cpp:155-165` (`OnSpellCast`, `Family(info, 2, 1)` block): chains to root 801443, `GrantOath(player, 804904)` ("Oath: Righteous Lunge"); the Oath Chain 704576 stack went 0 -> 1 and 804904 was present after the cast in two independent runs, both `ok` |
| Holy Cleave 573049 | aura_grant | "and granting an Oath" | +1 stack, Oath aura present | same `GrantOath` block; chains to root 801445, oath 804903 ("Oath: Holy Cleave"); 0 -> 1 and 804903 present in both runs, `ok` |
| Vindication 573324 | aura_grant | "and granting an Oath" | +1 stack, Oath aura present | same `GrantOath` block; matches neither the 801443 nor 801445 nor 804906 cases, falling to the ternary's `else` branch, oath 805332 ("Oath: Vindication"); 0 -> 1 and 805332 present in both runs, `ok` |
| Condemn 804906 | aura_grant | "and granting an Oath." | +1 stack, Oath aura present | same `GrantOath` block; `Named(info, 804906)` matches directly, oath 804922 ("Oath: Condemn"); 0 -> 1 and 804922 present in both runs, `ok` |
| Righteous Upheaval 572027 | oath_consumption (`oath_spell: 804904`) | "Consumes your Oaths, dealing additional damage for each consumed." | ratio 1.365 | 804904 ("Oath: Righteous Lunge") carries two `SPELLMOD_DAMAGE`-keyed `ADD_PCT_MODIFIER` effects whose class mask matches 572027's own `SpellFamilyFlags[2]` bit 128 (`Family(info, 2, 128)` == `Breaker`); ground-truthed with the `spell_modifier` metric (base 1000, op 0): 1000 -> 1364.9998779296875, i.e. 1.365 — not the 1.29 a naive `Spell.dbc` `EffectBasePoints` read would give (`4`/`29`, missing the `DieSides == 1` roll's `+1`); 800 (base) -> 1091-1092 measured in two independent runs, both `ok` |
| Chastise 503141 | oath_consumption (`oath_spell: 804904`) | "Consumes your Oaths, dealing additional damage for each consumed." | ratio 1.365 | same mechanism and ground-truthed ratio as Righteous Upheaval; `ok` in both runs |
| Benediction 578276 | oath_consumption (`oath_spell: 804904`) | "Consumes your Oaths, dealing additional healing for each consumed." | ratio 1.365 | same mechanism, the healing side (`Unit::SpellHealingBonusDone`, the same `SPELLMOD_DAMAGE` op list); `ok` in both runs |
| Blade of Faith 803872 | oath_consumption (`oath_spell: 804903`, `periodic: true`) | "Consumes your Oaths, dealing additional damage for each consumed." | flat +25 | 803872 is a periodic-damage spell, so its formula reads `SPELLMOD_DOT` instead of `SPELLMOD_DAMAGE`; only 804903 ("Oath: Holy Cleave") carries a `SPELLMOD_DOT`-keyed `ADD_FLAT_MODIFIER` effect matching 803872's `SpellFamilyFlags[1]` bit 2048 (the other 4 Oaths' matching effect is `SPELLMOD_DAMAGE`-keyed, never consulted by a DOT formula read); ground-truthed with `spell_modifier` (base 1000, op 22): 1000 -> 1025 exactly; `ok` in both runs, independent of the open dot-overshoot question (`round10/questions-judging.md`), which concerns 803872's own base `periodic_total` value, not this Oath delta |
| Reckoning 805421 (`trigger_spell: 572741`, its max rank) | oath_consumption (`oath_spell: 804904`) | "Consumes your Oaths, dealing additional damage for each consumed." | ratio 1.365 | same mechanism and ground-truthed ratio as Righteous Upheaval, proven via 805421's own max castable rank, 572741, the same spell the class file's existing headline-damage checks for this clause already use; `ok` in both runs |
| Righteous Tempest 805409 | oath_consumption_removal (`oath_spells: [804904, 804922]`) | "Consumes your Oaths, dealing additional damage for each consumed." | `aura_script_value` == summed `aura_amount` (both Oaths read 30 each, ground-truthed live, not hand-derived) | `aura_ascension_templar_lifecycle::Calculate` bakes the sum of the two fixtured Oaths' own `EFFECT_2` `aura_amount` into 805409's own aura `SetScriptValue(805409, ...)` at cast time; both Oaths' `aura_stacks` still read 1 immediately after the cast (not consumed by casting) and 0 once the aura expires naturally 3000 ms later plus margin (consumed only by `::Remove`); `ok` in both runs |
| Disciplined Blows 680397 | internal_cooldown_gate (`trigger_spell: 578276`, `internal_cooldown_ms: 500`) | "Only occurs once every 0.5 sec." (streamed; the DBC reads "Cnly occur") | no new event 250 ms after the first fire, exactly 1 new event 750 ms after that | `AscensionTemplarEvents.cpp:74-76,157-159`'s `State(player).cooldowns` timer, not `spell_proc.Cooldown`; `ok` in both runs |
| Untainted 705298 | internal_cooldown_gate (`trigger_spell: 803792`, `internal_cooldown_ms: 15000`, `restore_charges: true`) | "Can only occur every 15 sec." | no new event 7500 ms after the first fire, exactly 1 new event 8000 ms after that | same `State(player).cooldowns` timer mechanism; 803792's own `SPELL_EFFECT_CHARGE` pulls the caster to melee range of the ally on every successful cast, so `icd_gate_attempt_fixtures` relocates the caster +10 yd before every attempt (not once), matching the 5-30 yd range its `SpellRange.dbc` entry needs; a first attempt without the per-attempt relocate measured two real `SPELL_FAILED_TOO_CLOSE` cast failures; `ok` in both runs |
| Scarlet Champion 805415 | internal_cooldown_gate (`trigger_spell: 807268`, `internal_cooldown_ms: 1000`, `force_crit: melee`) | "Can only occur once per sec." | no new event 500 ms after the first fire, exactly 1 new event 1000 ms after that | same `State(player).cooldowns` timer mechanism; `ok` in both runs |
| Temple Guardian 803792 | charge_recharge | "3 Charges, 35 sec recharge" | 3 charges, 35000 ms recharge | round10 `formula-value-scaling`: Spell.dbc's own charge fields for 803792 are all zero (`ProcCharges`/`RecoveryTime`/`Category`, `coa-dbc-viewer record --table Spell --id 803792`); the real numbers come from `SpellCharges.dbc` (`Spell=803792 -> Category=251`) and `SpellChargesCategory.dbc` (`ID=251, MaxCharges=3, RecoveryTime=35000`), applied to `SpellInfo` by `ApplyClientSpellCharges` (`AscensionClassMechanics.cpp:1082-1096`), called unconditionally for every spell — a class-agnostic native system, no Templar script involved. Target `"ally"` reuses the same relocate-and-charge fixture the existing 804571/705256/705298 trigger entries above already exercise on this same spell (803792's effect 0 is `SPELL_EFFECT_CHARGE`) |
| Titanstrike 806521 | cast_gate | "Only usable on enemies below 35% health." | refused (111) above the gate, succeeds below it | `SpellInfo::CheckTarget` (`SpellInfo.cpp` ~2135-2141) returns `SPELL_FAILED_TARGET_AURASTATE` when the target lacks `AuraStateType(TargetAuraState)`; 806521's own `TargetAuraState` (DBC field) is 13 (`AURA_STATE_HEALTHLESS_35_PERCENT`), the same state `values.py`'s `required_target_health_steps` already fixtures to 30% for the unrelated `effect_value` scenario, which never itself asserted the gate refuses a higher-health target |
| Testament of Strength 300514 (`bypass_spell` of the Titanstrike entry above) | cast_gate | "are usable regardless of your target's health percentage," | succeeds at full target health once 300514 is cast | `Unit::HasAuraState` (`Unit.cpp` ~8522) checks `Caster->GetAuraEffectsByType(SPELL_AURA_ABILITY_IGNORE_AURASTATE)` before consulting the target's own state, returning `true` (gate satisfied) for any matching effect whose `IsAffectedOnSpell(spellProto)` holds, regardless of the target; 300514's own effect 2 (`EffectApplyAuraName[2]` 262, `SPELL_AURA_ABILITY_IGNORE_AURASTATE`) is exactly this bypass, scoped to Titanstrike by its own `EffectSpellClassMask`. No CoA-specific code is involved; this is the stock engine path |
| Divine Charge 527023 | cast_condition | "Can only be used outdoors." | refused (93, `SPELL_FAILED_ONLY_OUTDOORS`) indoors, succeeds outdoors | stock engine `Spell.cpp:5857-5859`: `m_spellInfo->HasAttribute(SPELL_ATTR0_ONLY_OUTDOORS)` (527023's own `Attributes` DBC field carries this bit) returns `SPELL_FAILED_ONLY_OUTDOORS` when `!caster->IsOutdoors()`. No CoA-specific code is involved; this is the stock engine path |
| Crusader's Presence 562302 | cast_condition | "Can only be used while Mounted." | refused (91, `SPELL_FAILED_ONLY_MOUNTED`) unmounted, succeeds mounted | round10 `cast-conditions-cooldowns` investigation (2026-11): no attribute, `CasterAuraState`/`CasterAuraSpell` field or Templar script enforced this clause before this round — 562302's own `Attributes` carries only `SPELL_ATTR0_ALLOW_WHILE_MOUNTED` (which permits casting *while* mounted, bypassing the generic dismount-exempt check at `Spell.cpp:6189-6197`, and is unrelated to requiring it) and `CasterAuraState`/`CasterAuraSpell` are both 0. **Confirmed defect, fixed this round**: an unmounted cast was reproduced succeeding (no refusal) before the fix. Fixed by a new `OnSpellCheckCast` hook on the existing Templar-scoped `templar_casts` `AllSpellScript` (`AscensionTemplarAbilities.cpp`, `SpellFamilyName == 25`), `if (info->Id == 562302 && !player->IsMounted()) result = SPELL_FAILED_ONLY_MOUNTED;` — the same per-class `AllSpellScript`+`SPELL_FAILED_ONLY_MOUNTED` idiom `AscensionTinkerAbilities.cpp`'s `tinker_spells::OnSpellCheckCast` already uses for an analogous Tinker-only mounted-form gate, scoped here to Templar's own `SpellFamilyName` so no other class's cast check is touched |
| Crusader's Presence 562302 (`variant: "mounted_speed"`) | metric_delta | "Increases mounted movement speed by $s1%" | 2.40 (1.60 before) | round10 `cast-conditions-cooldowns` investigation (2026-11), ADR 0052: `cast_in_before: false` (`trigger_spell == spell`, 562302's own cast is what the clause measures). `setup_actor_aura: 458` (Brown Horse) grants `IsMounted()` the same fixture way the `cast_condition` entry above already proves. `Unit::UpdateSpeed`'s `MOVE_RUN` + `IsMounted()` branch (`Unit.cpp` ~12410-12415) reads 458's own `SPELL_AURA_MOD_INCREASE_MOUNTED_SPEED` (type 32, `+60%`) as `main_speed_mod`, and 562302's own three `SPELL_AURA_MOD_MOUNTED_SPEED_NOT_STACK`/`MOD_FLIGHT_SPEED_MOUNTED_NOT_STACKING`/`MOD_FLIGHT_SPEED_NOT_STACKING` effects (all `+50%`) as `non_stack_bonus` (type 172 alone, since no other type-172 aura is present); the final speed (`Unit.cpp` ~12497-12498, `speed = max(non_stack_bonus, stack_bonus); AddPct(speed, main_speed_mod)`) is `max(1.0,1.0)*1.60=1.60` mounted alone and `max(1.5,1.0)*1.60=2.40` once 562302 is also cast. `run_speed_rate` is the metric; no server defect, stock engine math, unaudited by any existing scenario before this entry |
| Divine Charge 527023 (`variant: "mount_grant"`) | mount_grant | "You and your party members leap upon a divine steed," / "While active, casting does not dismount you or your allies." | `mount_display_id` 14584 on the caster and a grouped ally, both before and after an unrelated cast | round10 `cast-conditions-cooldowns` investigation (2026-11): `AscensionTemplarAuras.cpp`'s `aura_ascension_templar_lifecycle::Apply` (`id == 527023`) casts each live player target's own 527272/527270 the first time 527023's own `TARGET_UNIT_DEST_AREA_PARTY` aura (effect 0, `EffectRadiusIndex[0]` 9 -> `SpellRadius.dbc` `RadiusMax` 20.0 yd) applies to it while unmounted; 527272's own `Apply` calls `GetTarget()->Mount(14584)` directly. The persistence clause is `Spell.cpp:6189-6197`'s own Divine-Charge-named bypass: `m_caster->IsOnDivineSteed()` (`Unit.cpp` ~18925, true when `GetAura(527272)`'s caster is a class-19 player — `CLASS_MONK` is this engine's enum name for the class whose in-game title is Templar, `SharedDefines.h:145` — and `GetMountID() == 14584`) exempts any non-passive cast from the generic `IsMounted()`-forces-`SPELL_FAILED_NOT_MOUNTED` gate, for the caster and, independently of the ally's own class, for the ally too, since `IsOnDivineSteed()` only inspects 527272's *caster*. The scenario casts the already-proven Crusader's Presence 562302 (`persist_spell`) as the unrelated cast; no server defect, both clauses are stock-engine/CoA-script behaviour unaudited by any existing scenario before this entry |
| Spiritual Ascension 500688 | cast_combat | "Usable while in combat." | `combat` reads 1 (real fight), `cast_failure` reads 0 at a dead ally while fighting | round10 `cast-conditions-cooldowns` investigation (2026-11): 500688's own `Attributes` DBC field carries `NOT_SHAPESHIFTED`/`AURA_IS_DEBUFF`/`ALLOW_WHILE_SITTING`/`NO_AURA_CANCEL` only, no `SPELL_ATTR0_NOT_IN_COMBAT_ONLY_PEACEFUL` - unlike a stock combat-blocked resurrection spell such as Redemption 7328, whose own `Attributes` carries exactly that one flag. The stock `CheckCasterAuras` path that would otherwise refuse the cast with `SPELL_FAILED_AFFECTING_COMBAT` therefore never triggers for 500688; no CoA-specific code is involved, no server defect |
| Beckon 804914 | aggro_redirect | "Taunt an enemy to attack you" | the gated dummy's `victim` switches from `ALLY` to `CASTER` | round10 `cast-conditions-cooldowns` investigation (2026-11), ADR 0056: `EffectImplicitTargetA` all `TARGET_UNIT_TARGET_ENEMY` (single explicit target); `Effect[0]` 114 `SPELL_EFFECT_ATTACK_ME` (`Spell::EffectTaunt`) + `Effect[1]` 11 `SPELL_AURA_MOD_TAUNT`. Stock engine path, no CoA-specific code, no server defect |
| Absolution 800424 | aggro_redirect | "Taunt all enemies within 8 yds" | dummies at 3.0/6.0 yd switch `victim` to `CASTER`; one at 20.0 yd does not | round10 `cast-conditions-cooldowns` investigation (2026-11), ADR 0056: `EffectImplicitTargetA[0]` 22 `TARGET_SRC_CASTER` + `EffectImplicitTargetB[0]` 15 `TARGET_UNIT_SRC_AREA_ENEMY`, `EffectRadiusIndex[0]` 14 (`SpellRadius.dbc` `RadiusMax` 8.0) — a self-centred area taunt (`Effect[0]` 6 `SPELL_EFFECT_APPLY_AURA`, `EffectApplyAuraName[0]` 11 `SPELL_AURA_MOD_TAUNT`) matching the tooltip's own figure. A dummy at 10.0 yd (just past the nominal radius) measured redirected too, read as area-search hitbox padding around the boundary rather than a defect in the 8-yard figure (ADR 0056); the "outside" target was moved to 20.0 yd to prove the clause unambiguously instead. Stock engine path, no CoA-specific code, no server defect |
| Condemnation 704175 (`variant: "oath"`) | metric_delta | "Increases the critical strike chance gained through Condemn by $s1%" | melee crit 10.146 before, 13.146 after (7.146 without the Oath) | `Effect[0]` aura 107 `SPELLMOD_EFFECT1` +3 on Oath: Condemn 804922's `Effect[0]` aura 290 (+3% crit chance), granted by a Condemn 804906 cast through `GrantOath`; `melee_crit_chance` is the state the clause names |
| Condemnation 704175 (`variant: "talent_without_oath"`) | metric_delta (`gate_timing: start`, `trigger_only_after`) | "Increases the critical strike chance gained through Condemn by $s1%" | refreshed melee crit 7.146 with the talent and no Oath, 13.146 after a Condemn cast | the arm the `oath` variant leaves out: no crit gained without Condemn |
| Condemnation 704175 (`variant: "periodic_crit"`) | metric_delta | "allows its periodic damage to critically strike" | 0 before, 3 after | `Effect[2]` aura 286 on Condemn 804906; Condemn is a melee-class DoT, so its tick crit chance is the melee crit percentage, forced on the caster; critical ticks 10500 ms after the cast |
| Deep Secrets 705263 (`variant: "libram"`/`"testament"`) | cast_applies_aura with control | "Increases the duration of your Librams and Testaments by $/1000;s1 sec." | Libram of Zeal 801466 20000 then 30000 ms; Testament of Resolve 804228 10000 then 20000 ms | `Effect[0]` aura 107 `SPELLMOD_DURATION` +10000; the testament arm removes Sacred Restraint 102208 before its second cast |
| Norgannon's Wrath 524739 | event_delay | "After a short delay, you blast them with immense holy force" | 1500 ms from the cast to the cast of 524740 | `Effect[1]` 183 `SPELL_EFFECT_ASCENSION_TRIGGER_SPELL_DELAYED`, points 1500, `EffectTriggerSpell[1]` 524740 (`Speed` 30, its flight read from its own cast packet); no CoA code names 524739 |
| Titanstrike 806521 | cast_applies_aura with an extra-cast control | "extending the duration of your Oath Chain by $/1000;707896s1 sec." | Oath Chain 704576 15000 ms without, 18000 ms with a Titanstrike 5000 ms after Condemn 804906 (a refresh to the maximum would give 20000 ms) | `Effect[1]` triggers 707896, whose `Effect[0]` 177 `SPELL_EFFECT_ASCENSION_MODIFY_AURA_DURATION` adds 3000 ms to the caster's own 704576 |
| Tyr's Blessing 705285 | metric_delta (`setup_wait_ms`) | "Condemn now stacks $s1 additional time." | Condemn 804906 `aura_stacks` on the dummy 3 before, 4 after five casts | `Effect[0]` aura 107, `EffectMiscValue[0]` 31 `SPELLMOD_MAX_AURA_STACKS`, read by `SpellInfo::CalcMaxAuraStacks` on every stack increase |
| Barrier of Light 805417 (`variant: "received"`) | hit_ratio | "increasing the healing received by nearby party and raid members by $s3% for $d" | 1.40 | `Effect[2]` area aura 319 `SPELL_AURA_ASCENSION_MOD_HEALING_RECEIVED_PCT`, read by `Unit::SpellHealingBonusTaken` (Unit.cpp:10898); the ally's Chakra of Light 803845 heals the caster, who casts Barrier before every treatment heal |
| Oath Flow 705283 | cast_applies_aura with control | "Increases the duration of Oath Chain by $s1%." | Oath Chain 704576 15000 then 18000 ms | `Effect[0]` aura 108 `SPELLMOD_DURATION` +20%; `GrantOath` sets the chain to `GetMaxDuration()` after a Condemn 804906 cast |
| Chivalric 705272 (`variant: "spell"`/`"ability"`) | hit_ratio | "Increases your critical damage with Holy spells and abilities by $s1%." | 1.15 | `Effect[0]` aura 163 Holy; forced crits of Reckoning 572741 (magic) and Titanstrike 806521 (melee), critical hits only |
| Blade Sermon 572548 / 572554 (`variant: "off_hand"`) | hit_ratio | "Increases the Weapon Damage dealt by Zealotry by $s1%" | 1.125 / 1.25 | Zealotry 801450 cast with the off hand wielded; its weapon percent 80 becomes 90 / 100 |
| Bursting Impact 705276 (`variant: "swing"`/`"zealotry"`/`"blade_sermon"`/`"empty_off_hand"`/`"share"`) | hit_ratio | "Increases your off-hand weapon damage by $s1%." | swing 1.25, zealotry 1.25, blade_sermon 1.5625, empty_off_hand 1.0 | `Effect[0]` aura 122 on the off-hand `TOTAL_PCT` for plain swings; for Zealotry 801450, whose Holy hit skips `TOTAL_PCT`, the Templar hook sets its weapon damage multiplier when an off-hand weapon is equipped (owner ruling 2026-11-11, ADR 0146); `blade_sermon` multiplies with Blade Sermon 572554; `share` judges the same 1.25 at 313 attack power with the narrow-range off-hand Cudgel 2492; Zealotry's own 80% without the talent follows from the Blade Sermon rank 2 ratio, (p + 20) / p |

The 10-yard and 8-yard fixture radii above are both read from server source, never guessed, per each entry's own
`radius_reason`.

Measured on 2026-11-09 (simulated clock, `coa-verify --ram`, exploratory native execution of each scenario alone,
not combined verification): Blessing of Aggramar 300502 `ok` (without the passive, 25991 ms before the breaker
cast and 25979 ms after, continuing to decay; with it learned, 21955 ms before and 30000 ms after, exactly its own
full duration); Warrior of Tyr 301253 `ok` (0 Energy before the learn, 10 after, exact). Blessing of Aggramar's
breaker spell Righteous Upheaval 501562 needs the alternate one-handed weapon (`EquippedItemSubClassMask` 41105
excludes the reference Walking Stick's subclass 10, the same exclusion the hit-scenario machinery already
documents for Vindication 573324): the first pass of this scenario, equipping only the reference weapon, measured
the breaker cast failing with `SPELL_FAILED_EQUIPPED_ITEM_CLASS` (29) every time, so `duration_refresh_scenario`
arms the whole scenario with `armed_for(class_file, records, breaker_spell)` (both 803872 and 501562 accept the
alternate weapon's subclass 4, confirmed by DBC read, so one weapon serves the whole scenario). Warrior of Tyr's
first pass (without `disable_regeneration`) measured Energy regenerating roughly 10/sec of real time during the
3300 ms wait (33 before the learn, 43 after — the +10 delta already correct, but the absolute reads this check's
exact-equality judge needs were not), matching standard Energy regen and the same contamination the issue
scenario `templar-5163-warrior-of-tyr-energy-generation.json` avoids with its own `allow_regeneration: false`
player fixture field; `metric_delta`'s new `disable_regeneration` field reuses that same harness field.

Measured on 2026-11-09 (round4 `scripted-script-aura`, simulated clock, `coa-verify --ram`, exploratory native
execution of each scenario alone, not combined verification): Sacred Resistance 301309 `ok` (aura 680870 read 0
before learning 301309, 1 after, exact); Keeping the Oath 92109 `ok` (aura 704576 read 0 before learning 92109 —
the Reckoning cast cleared the fresh Oath Chain, as Breaker spells do by default — and 1 after, exact: with 92109
known the clear is skipped and the freshly re-granted Oath Chain survives the cast). Both reuse Reckoning's max
rank 572741 as `trigger_spell`, which satisfies `Breaker(info)` through its own `SpellFamilyFlags[2]` bit 128, not
through `Named(info, 805409)` (Righteous Tempest, which the code exempts from clearing Oaths regardless of 92109),
so the scenario exercises the 92109 gate itself rather than that unrelated exemption.

### Auras set around behaviour casts (ADR 0170)

Four kinds can set auras around their casts. Without the fields every scenario is unchanged.

- `metric_delta` `phase_auras` and `after_auras`: lists of `[spell, stacks, on, by]`, with `on` and `by` each
  `caster` or `dummy` (the holder and the aura's caster). `phase_auras` are set at the start of both phases,
  `after_auras` at the start of the after phase only, before the phase auras; a stack count of 0 removes the aura.
  Crusader's Brand 300513: Courage 707754 on the dummy before and after a brand cast (`speed_cap`), and a fear 12096
  set on the caster by the dummy in both phases with the brand set on it in the second (`flee`). `on` and `by` may
  also be `striker` when the entry has a `strike` (ADR 1228; refused otherwise): Heaven's Appraisal 300353 sets QA
  Test 100% Parry 10019 on an aggressive striker that turns to the caster. `on` and `by` may also name an area dummy
  (`area1`, `area2`, ...) that the entry's `area_dummies` creates (ADR 1624; refused otherwise): Surging Slash 705579
  sets Stun 2880 on `area1` in the after phase, and 803736 no longer chains to it.
  `on` and `by` may also be `enemy` when the entry has `enemy_player_race` (ADR 1671; refused otherwise): the aura is
  set on the enemy player before `enemy_casts_before` runs, so a class state the enemy needs for its own casts exists
  first. Overload Mechanical 707365 `player_ends` sets Scrap 801816 x100 on an enemy Tauren Tinker, which then casts
  Build: Mechsuit 801384 (it needs Scrap) to be a Mechanical player.
  `on` may also be the `as` id of the
  entry's [`bind_owned`](metric_delta_options/bind_owned.md) creature (ADR 1579, provisional): Turret Upgrade Z-15
  524979 sets 573269 at 5 stacks on the bound Sentry Turret (`z15_crit`). `on` and `by` may also be `ally` when the
  entry's `ally_arm` has that ally (ADR 1583, provisional; refused otherwise): Combat Symbiosis 805305 hastes the ally
  with Molten 62531 and Unholy Frenzy 27995 in the after phase, so its swings spend the 20 charges inside the
  aura's duration (`charges_end`).
- `fixed_count` `auras`: `[spell, stacks]` set on the caster before every cast. Libram of Consecration 803893 is held
  before each Chastise, so 804148 strikes the primary and 4 nearby enemies.
- `absorb_pierce_ratio` `target_auras`: `[spell, stacks]` set on the dummy before both casts. Blessed Resilience
  33143 (aura 197, -1000% attacker crit chance) keeps either cast from critting, which read 1.5 instead of 1.
- `group_stack_cap` `value_spell`, `swing_ms`, `marker_spell` and `tolerance`: the own percent is read from
  `value_spell`'s effect when the learned spell only casts the aura (Devotion of Khaz'goroth 560096 casts 567572).
  With `swing_ms`, each of the three phases casts `marker_spell` on the caster, swings at the dummy for `swing_ms`
  and reads `event_interval_median_ms` of the main-hand hits since the marker (an event read); the judge divides the
  baseline interval by each haste factor (`relation: inverse`) within `tolerance` ms.
- `taken_hit` arm `opening_casts`: `[spell, target]` cast once before the arm's first read, followed by a 1500 ms
  settle. Testament of Hope 1397742 summons its two copies once, before the treatment arm's strikes.
- `taken_hit` arm `striker_casts` (ADR 0999): spells the striker casts once at the struck unit at the arm's start,
  after its auras, 300 ms apart, removed from it at the arm's end; with them the striker holds `spell_hit_bonus` 100.
  `opening_settle_ms` replaces the 1500 ms settle after the opening or striker casts. An arm aura may name its caster
  as a third element (`[spell, stacks, "dummy"]`, the dummy is then added), set and removed with that caster. Vampire
  Hunter 803638: the striker's Curse of Tongues 1714 is the enemy curse; Light of the Naaru 41394 hits 1100 in the
  control arm (same curses, talent unlearned) and 935 / 880 / 825 under one / two / three curses; held and gone
  windows 900 to 300 ms before and 200 to 800 ms after the stated 10 / 12 / 14 s read ratios of the reduction and 1.

### School lockouts and positioned taken hits (ADR 0171)

- `school_lockout` (`expiry.school_lockout_scenario`): an interrupt's school lockout on a creature, judged as an
  expiry pair. The dummy channels `channel_spell` on itself (refused unless its PreventionType is silence and its
  ChannelInterruptFlags hold the interrupt flag); the caster then casts `cast_spell`, an instant spell, at it. The
  stated end is the DBC duration of `interrupt_spell`, timed from the cast (an act-anchored arm), and read with the
  harness metric `school_prohibited` (`Creature::IsSpellProhibited`) for the channel's school mask. The pair needs
  the dummy channelling and its school free just before the cast. A `cast_spell` with a cast time is `unmodelled`
  unless the entry sets `lockout_from_cast_end: true` (ADR 1617, provisional): an assert then polls
  `school_prohibited` after the cast until it reads 1 (within the cast time + 2000 ms), and the pair is timed from
  that poll (`expiry.expiry_arm`), retried at 10% with `ten_percent_shift`; Ley Lock 800995 (500 ms cast, 2500 ms
  lockout) is locked 2399-2474 ms and free 2574-2699 ms after the poll that saw it begin.
  Optional `talent_arm` (`{"effect", "source"}`, ADR 1614, provisional): the entry `spell` is a talent (not the cast
  or interrupt spell) whose `effect` is a flat SPELLMOD_DURATION modifier (aura 107, MiscValue 1) of the interrupt
  spell (same family, class mask overlaps its family flags, no per-level or dice points). The scenario then runs two
  arms: `without`, before the talent is learned, judged at the DBC duration; `with`, after the talent is learned, the
  dummy channelling again and the cast's cooldown reset, judged at the duration plus the effect's DBC points. Each arm
  keeps its own reads (`<prefix> <arm> channel before cast`, `... lockout before cast`). Not with `tamed_pet`. Ley
  Lock talent 802669 (Effect[0] +500): 2500 ms without, 3000 ms with.
  Divine Force 806153: 807805 casts
  SPELL_INTERRUPT_NONPLAYER 32747 at a creature target; Evocation 12051's Arcane school is locked 2876 ms after the
  cast and free 3026 ms after it, against 3000 ms. The 6 s stun of the same cast does not change that read.
  Optional `target_auras` (`[[spell, stacks], ...]`, Witch Hunter ADR 0019): fixture auras set on the dummy before
  its channel, for a cast whose own stun would stop the channel first; with it, the pair also needs the dummy not
  `stunned` and no longer `casting` after the pair. Darkslayer's Lantern 802139 with Shattered Eyes 57290 (stun
  immunity): locked 2876 ms after the cast and free 3026 ms after it, against 3000 ms. With `target_auras` the
  expiry model carries `fixtures`, and the verdict explanation ends with "fixture: aura 57290 (1 stack) set by harness
  set_aura on the dummy (a precondition, not the claim's subject)" (ADR 0992, guide 3.4); the judgement is unchanged.
- `taken_hit` `targets` (`[[id, distance], ...]`, extra stationary dummies at that distance) and arm fields
  `select` (one of those ids, selected by the caster after the opening casts), `select_settle_ms` (wait after the
  selection) and `checks` (harness asserts after it, each a metric with a bound; a failed check fails the
  scenario). Testament of Hope 1397742's copies attack the owner's selected enemy, so selecting a dummy places them:
  within 16.5 yd with `near` (16 yd) selected, beyond 20 yd with `far` (24 yd); the strike hits 890 near and 1100
  far, judged as 1 / 0.81.

### Crit-rate scenarios (`behaviour_crit_rate`, `kind: "crit_rate"`, ADR 0173)

`crit_rate` uses the hit_ratio fields (`observe_spell`, `control` and `treatment` auras or casts, `learn`, `trials`,
default 300) and refuses a forced crit, a crit filter and swings (another cast spell: `cast_spell` below). Each arm
sets its auras before every cast and counts the landed hits of `observe_spell` and the critical ones between a start and an end read
(`spell_damage_count`, then with `critical: true`); the scenario uses the accelerated cap. The judge takes the 99%
Newcombe interval of the difference of the critical shares (Wilson per arm) against `expected` points with the
5%-or-2-points band: ok inside the band, alert outside it, `measured` across its edge ("effect present, interval
stated, not final", with the hits per arm an interval inside the band would need). Scourge-Defense Training 520608:
300 Argent Blades per arm with Warrior of Dawn 561156, 520608 set first in the treatment.

An arm may name its own `observe_spell` and a `wait_ms` (0 to 30000) slept after each of its casts (ADR 0498). The arm
then casts and counts that spell, and `model['observed']` names each arm's spell. A natural-rate check compares the
periodic ticks of a damage over time with a direct spell of the same caster at `expected` 0 points: Flesh to Worms
500338 ticks (treatment, `wait_ms` 3000) against Lichfrost 801722 hits (control). A tick share far from the direct
share alerts, which catches "always crits"; an interval inside the 2-point band needs the pooled hit counts the verdict
states.

`treatment_share: P` (ADR 0760, equal to `expected`, 0 < P <= 100) judges the treatment arm's critical share alone:
ok when its 99% Wilson lower bound reaches P minus the G-19 band and the control arm's upper bound lies under it,
alert when the treatment's upper bound lies under that floor, `measured` otherwise. An arm `learn` list is learned at
the arm's start and unlearned at its end, with `knows_spell` of every arm-learned spell read at each arm's start (a
read that disagrees leaves the verdict unmeasured); `cast_power` sets the power before every cast; `dummy_distance`
places the dummy (absent: the 3 yd default). Deal With The Devil 680255 `guaranteed_crit`: 160 Quickdraws per arm,
680255 learned in the treatment only, power 165 (150 x 1.10 from its own cost aura).

An arm takes `refresh: true` (default false, ADR 1358, provisional; it needs the arm's `auras`): the arm removes each of
its auras (`set_aura` with `stacks` 0) right before setting them for every cast. The harness `set_aura` gives an aura
without a duration 60 s once and never refreshes an existing one, so an aura such as Skirmish 802039 would otherwise
vanish for one cast in every 17th cycle (Brutal Shot 570014 `skirmish_crit`, fix note N13). Other kinds refuse the field.

An observed spell with a `TargetAuraState` gets the DBC's own fixture once, at the start of the first arm that
observes it, and never again (`required_target_health_steps`: `set_health_pct` 15 and a 1000 ms wait for state 2, 30
for state 13, Frost Nova for the frozen state; the harness refuses a `set_health_pct` that raises health; arms needing
different fixtures are refused; ADR 1370, provisional), and the contract names it. Without it, Assault 503103 (TargetAuraState 2) was
refused 111 on every cast (Instinctual Combatant 707319 `assault_first`).

`cast_spell` (ADR 1449, provisional) counts the hits of an observed spell that only another cast starts: every trial of
both arms casts `cast_spell` at the dummy, the reads stay on `observe_spell` (or an arm's own), `cast_spell` is learned
instead of the observed spells, its `TargetAuraState` fixture is the one used, and
`model['cast_spell']` names it. `target_auras` (`[spell, stacks]`) are set on the dummy by the caster before every cast,
of `cast_spell` or, without it, of the observed spell itself (ADR 1461, provisional: a state the observed spell's own
hit needs, such as a Burning target for Lunar Lance 801132 with 561062, which no DBC TargetAuraState describes). The wait after each cast stays the arms' `wait_ms`; `cast_wait_ms` is
refused. Pouch of Stardust 504694 `star_crit_chance`: Lunar Lance 801132 with one Scattered Star 804378 on the dummy,
counting the Scattered Star hits 804995, 504694 set in the treatment only.

An arm may name its own `cast_spell` and `target_entry` (ADR 1567, provisional). An arm `cast_spell` replaces the
entry's `cast_spell` (or the arm's own observed spell) for that arm only: the arm casts it and counts the hits of
its observed spell, every arm's cast spell is learned instead of the observed spells, and `model['cast_spells']`
names each arm's cast. An arm `target_entry` adds a second creature of that entry beside the dummy (id
`dummy_<entry>`, same distance and fixture); the arm casts at it, sets the `target_auras` on it and reads its hits
there, and `model['target_entries']` names each arm's entry (the default dummy is entry 36, Mechanical). The arms
must still differ (auras, observed spell, cast spell or target entry). Spanner Smash 805656 `mechanical_crit`: 5 parts
of 32 casts per arm, the control at creature 6 (Humanoid), the treatment at the Mechanical dummy, `treatment_share`
100. Air Strike 801744 `always_crit`: the treatment casts 801744 and counts its strike 801745 7500 ms later, the
control casts Bomb Toss 547209 (same damage class and school) at the same dummy.

### Selected dummy and lower bound in metric_delta (ADR 0174)

`metric_delta` `select_dummy` (default `false`) adds the dummy fixture and selects it at the start of both phases;
`after_at_least` (default none) judges the after read as at least that value instead of equal to `expected`, while
the before read stays exact. Testament of Hope 1397742 `combat`: the copies attack the selected dummy, 0
`owned_creature_damage_count` before the cast and at least 1 hit 6000 ms after it (6 in the diagnostic).

### Energize ratios in hit_ratio (ADR 0500)

`hit_ratio` takes `metric: "spell_energize_total"`: each arm reads the caster's own energizes of `observe_spell`
(`spell_energize_total` and `spell_energize_count`, any target), and the judge compares the mean energize per event of
the two arms. Energizes carry no critical flag, so `critical`, `force_crit` and `rate: "critical"` are refused. A
`cast_spell` casts the spell whose triggered energize is observed. Lichfrost's Runic Power with Bone Legion 707006:
`cast_spell` 501978, `observe_spell` 804112, `expected` 1.25.

### A strike repeated in the uncast before phase (ADR 0499)

`metric_delta` `strike.in_before` (default `false`) repeats the strike (its `dx` relocation, the health fixture and the
striker casts) in a before phase that does not cast the trigger, right after that phase's setup casts. It needs
`cast_in_before: false`, the default `between` gate timing, `setup_in_before` where the setup must exist in both
phases, and no `setup_only_after`, `attack_swings` or `after_trigger_ms`. Ritual Return 807098 after Summoning Ritual
805038: both phases place the circle and move the caster 15 yd; only the after phase casts Ritual Return, so the
before read is the moved caster and the after read is the return.

### Stat-gain scenarios (`behaviour_metric_delta`, `kind: "stat_gain"`, ADR 0213)

A `stat_gain` entry judges what a real cast adds to a stat of its target against the caster's own stats. It names
`cast_spell`, `cast_target` (`caster` or `ally`; the ally is grouped, ADR 0212, and `target_health_pct` sets its health
before each cast), the target `metric` and `fields`, `terms` (a `coefficient` times the sum of its `reads`, stat metrics
read on the caster), `clear_auras` (removed from the target before each cast), `wait_ms` (default 500) and `arms`. Each
arm learns its `learn` spells, sets its `auras` on the caster, reads the terms and the target metric, casts, waits and
reads the metric again. An arm with `gain` must gain exactly that; an arm without it must gain the formula on the
stats it read, inside floor(x) to ceil(x). Improved Benediction 705287: the grouped ally's armor gains 0 without the
talent, Agility + Stamina with it, and again with Agility 58451 and with Stamina 48101 set; Libram of Fervor 805423:
Holy spell power +30% of Agility and attack power +30% of Intellect, at the reference stats and with Agility 58451 or
Intellect 48100 set.

An entry has an `attribution` (ADR 0258) when two things hold:
- the cast spell is the entry's spell with its aura in `clear_auras`, or the first arm lacks the entry's spell,
  states its control `gain`, and a later arm learns the spell;
- the metric has a named read in `STAT_GAIN_READS`, which the verdict reports as `read`.

Each arm then reads these on the cast target:
- before and after the cast, the `clear_auras` and the auras the DBC says the cast applies, plus
  `applied_aura_count` and the caster's `spell_cast_count` of the cast spell (the cast landed);
- after the `clear_auras` are removed, the stat again (`return`).

The judge stamps `contrast: learned` when all of the following hold in every arm:
- the cast landed;
- the attributed auras read absent before the cast, and present after it in every arm except the withheld control
  arm;
- no unlisted aura appeared;
- any other applied aura comes with an arm without the spell;
- the stat returns to its reading before the cast.

Otherwise it stamps `condition`, and coverage keeps the state read at data. `applied_auras` in the detail lists what
each arm's cast applied.

### An enemy player in metric_delta (ADR 0214)

`enemy_player_race` adds `enemy`, a player of that race and the caster's class, at `TAKEN_HIT_PVP_LOCATION`; both
players are flagged for PvP after the base steps. The entry's `target` and `measure_actor` may then name `enemy`, and
only then. Tranquil Circle 801205's Tranquil State 850010 lasts 8000 ms on an orc in the circle (read 9800 ms and
10200 ms after the cast, its first tick at about 2000 ms) and 40000 ms on the dummy.

### Two read-only harness reads (ADR 1209, provisional)

- `school_mask` (1 to 127) in the `fields` of a `spell_damage_count` or `spell_damage_total` read keeps the damage events
  whose packet school mask equals it (`SMSG_SPELLNONMELEEDAMAGELOG` carries `log->schoolMask`; Physical 1, Holy 2, Fire 4,
  Nature 8, Frost 16, Shadow 32, Arcane 64). Absent, the read is unchanged. Periodic damage events carry no mask and
  never match. Justice 572848: the main-hand strike 572850 reads 1 event at mask 1 and 0 at mask 4, the off-hand strike
  572045 the reverse, each beside an unfiltered count of 1 so that the 0 is not a missed hit.
- the state metric `unit_flag_set` (`fields.target` a unit, `field` 1 for `UNIT_FIELD_FLAGS` or 2 for
  `UNIT_FIELD_FLAGS_2`, `mask`) reads 1 when every bit of the mask is set on the unit, else 0. Calm 804057: on an Imp
  `UNIT_FLAG_DISARMED` 0x00200000 and `UNIT_FLAG2_DISARM_OFFHAND` 0x80 read 1 after the cast and 0 before, the ranged
  flag `UNIT_FLAG2_DISARM_RANGED` 0x400 is read beside them.

### A fixed-count dummy behind the caster (ADR 0223)

A `fixed_count` entry may set `behind_yd` (inside `radius`) for a cone: every dummy spawns `2 x behind_yd` further
out, one more dummy spawns `behind_yd` from the caster, and the caster is relocated `2 x behind_yd` along its facing
before the first cast, so that dummy stands `behind_yd` behind it and must stay unhit (model `behind_label`). Sacred
Swing 572769, "Swing at enemies in front of you": the four dummies 1.2 to 4.8 yd in front hit, the one 11 yd away and
the one 3 yd behind never.

### Cost-gate unset arm, fixed_count settle and layout, avoided casts (ADR 0216-0218)

- `cost_gate` `unset_arm: true` adds an arm `unset` after `with`: the talent known, the cooldown reset and the gated
  spell primed, but the `setup_casts` skipped; the attempt at the reduced level is refused. Transcending Strikes 804897:
  Divine Force 806153 primed at a dummy without Blade of Faith keeps its full 120000 ms cooldown.
- `fixed_count` `settle_ms` waits after each cast (the timeout then covers the waits), and `layout: "caster"` places the
  dummies around the caster while the cast still targets the primary dummy. Pulverizing 524620: five Condemns 804906
  at the primary, 21500 ms each; its pulse 524619 at the Templar's position hits the four dummies within 5 yd and never
  the one at 10 yd. Norgannon's Wrath 524739: `settle_ms` 2500 for the delayed strike.
- `metric_delta` `evidence_metric` (ADR 0616) names the metric the verdict stamps in place of `metric` (a metric of
  `coverage.METRIC_EVIDENCE`, usually gated by `CONTRAST_PROOF`); the read itself is unchanged.
- `metric_delta` on `spell_done_crit_chance_scripted` (ADR 1188) is `NotModelled` when the probed spell rolls its crit
  on another attack than the probe's base attack (`DmgClass` 3, an auto-repeat wand spell, or a melee spell that
  requires the off hand), when the read is on another actor than the player, without `expected_gain` (each arm
  names its gain, which the coverage partner gate reads), and with an `evidence_metric` that differs from `metric` when
  either names `spell_done_crit_chance_scripted`. A pet, totem or guardian spell read as the player is not
  detectable from the DBC: the entry's `observe_source` states the real caster and the review checks it.
- `metric_delta` `enemy_player_class` (ADR 0561) sets the enemy player's class (with `enemy_player_race`; omitted, the
  enemy keeps the class file's class), for controls against another class.
- `fixed_count` `post_cast_auras` (ADR 0560, `[[spell, stacks]]`) sets precondition auras on the caster right after
  each cast, before the read wait (Command: Bonefreeze area: Undead: Pacify 500983 keeps the Skeletal Mage from
  breaking the freezes with its splash; omitted, the generated scenario is unchanged).
- `fixed_count` `gate` (ADR 0724, `{arm, metric, spell}`, with `uncapped` and `count_primary`) judges an outcome that
  needs at least `expected` enemies struck. Arm `below` places `expected` - 1 dummies inside the radius, arm `at` exactly
  `expected`; every one must be struck, and `metric` of `spell` on each must read 0 below the gate and above 0 at it
  (Feast of Talons 500056: the crows 500564 after Darkflock; omitted, the generated scenario is unchanged).
- `fixed_count` `swing_cleave` (ADR 0950, `{entry, aura, arm_wait_ms, control_ms}` and an optional `creature_spells`,
  one cast, a positive `settle_ms`) judges a creature's melee cleave per landed hit. After the cast at the primary and a
  pet attack command, a control phase of `control_ms` runs without `spell`; then `spell` is learned, `arm_wait_ms`
  pass and an arm phase of `settle_ms` runs. Each phase reads `target_rank` on every dummy,
  `owned_creature_damage_count` of `entry`, `spell_damage_count` of each `creature_spells` id by `caster_entry`, and
  `owned_creature_count` of `entry` on the primary with and without `aura`. The landed melee hits are the
  `owned_creature_damage_count` delta minus the `creature_spells` deltas. The extra dummies' hits must equal `expected` per landed swing, with none on the primary,
  beyond the radius or in the control; no swing or a wrong aura state is unmeasured (Rampaging Hounds 570726, the
  Shadowhound 50124 and Rampaging Frenzy 562027; omitted, the generated scenario is unchanged).
- `fixed_count` `swing_cleave` `dummy_auras` (ADR 0991, a list of `{spell, effect, amount}`, exactly those fields) sets
  each fixture aura by `set_aura` with that effect amount on every extra dummy only, never on the primary or the far
  dummy, before the attack, and reads its `aura_amount` at each phase moment; a read off its amount makes the check
  unmeasured, never ok. The model then carries `fixtures`, and the verdict explanation names them (ADR 0992). Rampaging
  Hounds 570726: 984584 effect 0 at -500 (SPELL_AURA_ASCENSION_SUPPRESS_AVOIDANCE, dodge, parry and block off) and
  530014 effect 1 at 100 (SPELL_AURA_MOD_ATTACKER_MELEE_HIT_CHANCE, the miss chance clamped to 0), so an avoided swing
  cannot hide a missing cleave. Omitted, the generated scenario and model are unchanged.
- `fixed_count` `swing_ms` (ADR 1000, a positive time in ms, with `cast_target` the primary and no `layout`,
  `swing_cleave` or `gate`) replaces each cast of `cast_spell` by the caster's own auto attack on the primary for
  `swing_ms`, then a `stop_attack`; everything else (dummies, reads, per-cast model, judge) stays as for a cast, so a
  spell that only a landed swing triggers is counted per window. Flourish 805365: Flames of Sin 802850, cast directly,
  carries no copied damage and its jumps log nothing; on a real swing they do. Omitted, the generated scenario and
  model are unchanged.
- `cast_condition` `condition: "avoided"` (with `learn`) adds an aggressive, rooted attacker in front of the caster. The
  blocked attempt comes before any attack; the allowed one after Evasion 26669, one engaging swing interval and 6000 ms
  of the attacker's swings (the dodges are read). The attempts set no caster aura. Sacred Swing 572769 with Keeping the
  Oath 92109: 22 before, 0 after.
- `cast_condition` `condition: "out_of_combat"` (ADR 1321; optional `target` `'caster'`/`'dummy'` and optional `corpse`
  `{entry, health, distance, kill_spell}`) verifies `SPELL_ATTR0_NOT_IN_COMBAT_ONLY_PEACEFUL` (`0x10000000`) on non-resurrect
  spells ("Cannot be used in combat."). The out-of-combat arm runs first (`combat == 0`, `cast_failure == 0`), cancels
  `spell`'s aura and waits `max(GCD_WAIT_MS, duration_ms + CAST_MARGIN_MS)` for channeled spells (`5500 ms` on Blood Feast
  `706605`) or `GCD_WAIT_MS` otherwise, then attacks the dummy (`combat == 1`) and attempts `spell` again expecting
  `SPELL_FAILED_AFFECTING_COMBAT` (`1`) before `stop_attack`. Each expectation carries `priming_void` on its `combat`
  measurement so an arm that never reached the expected combat state is judged `unmeasured` rather than `ok` or `alert`.
  `engage_after_cast: true` (ADR 1618, provisional; `out_of_combat` only, a spell with a cast time) makes that wait at
  least the cast time + `CAST_MARGIN_MS`, so the attack comes after the allowed cast ends: Homebound Runestone 560316
  (5000 ms cast) waits 5500 ms. Without it a long cast is still running at the attack and `combat` reads 0.
  Likewise, `metric_delta` `attack_swings` with `gate_cast: true` on a `SPELL_ATTR0_NOT_IN_COMBAT_ONLY_PEACEFUL`
  `gate_spell` casts `gate_spell` first while out of combat (`after`), cancels its aura, and then swings without it
  (`before`) using a symmetric `swing_interval + CAST_MARGIN_MS` (`500 ms`) window (refusing `forced_chance`,
  `expected_gain`, and `expected_ratio` because `after` precedes `before`).
  Bloodmage: Moon Gaze 562723 and Blood Feast 706605.
- `cast_condition` `condition: "not_in_arena"` (optional `target` `'caster'`/`'ally'` and optional
  `dead_target: true` for `target: 'ally'`) verifies `SPELL_ATTR4_NOT_IN_ARENA_OR_RATED_BATTLEGROUND` (`0x10000`) or
  the 10-minute default arena cooldown rule (`Spell.cpp:6195-6199`, `SPELL_FAILED_NOT_IN_ARENA = 151`). The outside-arena
  control arm runs first (`in_arena == 0`, optional dead ally `alive == 0`, `cast_failure == 0`, then `ally` accepts the
  resurrection so it can enter the War Game). Teri Glozilk (`9990001`) then starts a private Nagrand Arena War Game
  against a consenting `rival` (grouping `caster` and `ally` when `target == 'ally'`, no global arena queue), kills
  `ally` inside the arena when `dead_target` is set, verifies `in_arena == 1` (and `alive == 0`), and attempts `spell`
  again expecting `151`. Each arm voids via `priming_void` if its arena or target-life precondition did not hold.
  Venomancer: Spawn 807675.
- `script_hit` `receiver: "caster"` reads a heal the script casts on the caster (a damage hit on the caster is refused);
  `model_auras` names auras the treatment casts put on the caster, which the hit model then counts among its modifiers
  (they must be cast by the entry), and `unresisted: true` drops the resistance mitigation for a hit that ignores it.
  The hit model now reads SPELL_AURA_MOD_DAMAGE_PERCENT_DONE (79) and SPELL_AURA_MOD_HEALING_PCT (118) modifiers of
  those auras (ADR 0219, ADR 0220), and, for the caster's own hit, their SPELL_AURA_MOD_DAMAGE_FROM_CASTER (271) on
  the target as a taken modifier after the done truncation, kept to the school mask and to the family and class mask
  `SpellInfo::IsAffected` checks (ADR 1151; the record names them in `taken_auras`: Veil of Darkness 802100
  `veil_tick`, the pulse under the Veil's own +15%, 235). Libram of Grace 801463's Grace 804150 on the Templar under its own +20% healing
  received, Eternal Blessing 705300's 707111 under its own +15% Holy damage, Norgannon's Wrath's 524740 unresisted.

### fixed_count cap arms (ADR 0221)

The harness admits sixteen creatures (ADR 1337; twelve before it, eight before ADR 0221). `fixed_count` `headroom`
sets how many candidates beyond the stated count a capped entry offers, `far_dummy: false` places no dummy beyond the
radius, and `primary_distance_reads: true` reads each additional dummy's `distance_2d` to the primary before the
casts, judged under `radius` (a dummy outside alerts).
Norgannon's Wrath 524739 `cap`: twelve dummies, each cast strikes the primary and exactly 9 others (10 in all);
`cap_control`: ten dummies, all struck. Their labels take the suffix after the spell id, as every `fixed_count`
`label_suffix` does (ADR 0240): `524739 cap behaviour_fixed_count`.

A `fixed_count` entry with `metric: "aura"` and a `caster_entry` (ADR 0422) reads `target_rank` on each dummy
whatever its caster, since the minion casts it: Command: Bonefreeze 504489's freeze 504845, cast by the Skeletal Mage
on every enemy within 8 yd of the target.

`cluster_yd` (ADR 0254), on a target-centred entry with `primary_distance_reads`, places the additional dummies within
that distance of the primary instead of within `radius`, and judges their reads under it. Norgannon's Wrath 524739
`cap_cluster`: twelve dummies within 2.5 yd of the primary, six casts.

### Blade of Faith ticks and crit (ADR 0243)

Blade of Faith's periodic ticks can crit since ADR 0243. Its crit entries force melee crit (it is a melee-class spell),
and the control forces 0 with Reduce Critical Strike Chance -100% 64481; every scenario that reads a Blade tick value
sets 64481 in both arms instead of only selecting non-critical ticks.

### Aggro-redirect range arms and cast auras in hit scenarios (ADR 0244, ADR 0245)

- `aggro_redirect` `rooted: true` roots every dummy (Self Root Forever 42716) before the engagement and reads its
  `distance_2d` to the caster right before the cast; a read more than 0.25 yd from the placed distance alerts.
  `label_suffix` names a second entry of the same spell. Absolution 800424 `range`: dummies read at 7.5 and 8.5 yd.
- `aggro_redirect` `geometry: true` (rooted entries only, ADR 0253) also reads, before the cast, every dummy's
  `combat_reach` and `position_z` and the caster's `combat_reach`, `position_z` and `run_speed_rate`, as information
  for the edge arithmetic; nothing is judged on them. Absolution 800424 `edge` brackets the engine's edge (11.6-12.35
  yd), `cap` places six dummies within 8 yd against MaxAffectedTargets 5, and the stock Challenging Shout 1161 `edge`
  (9.5 yd, then 13.6-14.35 yd) is the control. Controls live in `controls/<class>.json` (`class_id`, `behaviours`,
  each entry with `control_for`), outside the class file, its ledger, coverage and score; `generate --controls`
  writes only them, with the same scenario keys (ADR 0255).
- A class-file `cast_auras` entry now also sets its auras before every cast of the rank's hit and periodic-total
  scenarios. Blade of Faith's ranks set Reduce Critical Strike Chance -100% 64481, so their tick reads stay at a 0 crit
  chance.

### Cost-gate weapons, raised costs and removed cooldowns; fixed-count suffixes; resurrections (ADR 0233-0236)

- `cost_gate` arms the gated spell's weapon (an alternate weapon when the reference one does not fit: Vindication
  573324 under Radiance 706318). `arm_wait_ms` lengthens the wait before every arm, for a gated spell whose own aura
  would still be running (Righteous Tempest 807274, 5500). `cast_power` sets a cooldown gate's power before each cast
  (Justicar of the Light's cooldown arm, whose talent also raises Benediction's cost).
- A negative `reduction` on a power gate is a raised cost: `without` at the base cost goes through, `base` with the
  talent there is refused, `with` at the raised cost goes through, `beyond` one point below it is refused (Justicar of
  the Light 707663: Benediction 20 -> 30). A cooldown gate whose `reduction` equals the cooldown is a removal: both arms
  are attempted `margin_ms` after the global-cooldown wait, refused without the talent and through with it, and there
  is no `beyond` arm.
- `fixed_count` `label_suffix` puts the suffix after the spell id in the count and every dummy read, for two entries
  of one talent (Holy Edge on Scourgebane and Scarlet Hammer, with `learn` and expected-0 controls).
- `cast_combat` `resurrect: true` (with `cast_spell` and `label_suffix`): the dead ally answers the resurrection
  (`client_packet` 348) before the cast, and must stay dead, and after it, and must be alive (Spiritual Ascension
  500688, rank 500758).
- `cast_combat` gives the caster the cast spell's `Reagent[0..7]` and `Totem[0..1]` items (`reagent_steps`, as the
  other kinds) right before the cast (ADR 1655): Reborn from Ash 807679 needs item 7068. No finished class's
  `cast_combat` spell has a reagent, so their scenarios are unchanged.

### Fall damage and removed-cooldown limits (ADR 0237, ADR 0238)

- `fall_damage` (`behaviour_fall_damage`): `cast_spell`, `height`, `receiver` (`ally`, the default, grouped, or
  `caster`). The receiver is set to 10000 maximum health and lands from `height` through the harness `fall` action
  (a harness-simulated landing through `Player::HandleFall`), before and after a real cast of `cast_spell`; its health
  is read right before and right after each landing, and the aura on it after the cast. The loss with the aura must be
  at least 0 and below the loss without it. Harmonic Disposition 560653: 2973 and 1173 from 30 yd.
  A feather-fall aura is admitted on the receiver (ADR 1265): `Player::HandleFall` itself skips the damage, so a
  Reckoning 802058 landing reads 0 against the control's loss above 0.
- A cost gate that removes a cooldown states, in its verdict, the time of the second cast, the spell's global
  cooldown and that a cooldown left below that time reads the same as none.
- `hit_ratio` `stated` (`bonus`, `parts`, ADR 0239) judges a talent that scales other effects in the talent's own unit:
  the measured ratio is read back as the bonus with prod(1 + part x (1 + bonus)) / prod(1 + part), and the band applies
  to it (Combat Training 706320, 20% on an Oath's +30%: 18-22%). A cost gate's `removal_wait_ms` attempts the second
  cast that long after the first, past the spell's own global cooldown, and reads the remaining cooldown right after the
  first cast (0 with the talent).

### A stated bonus read through int32 amounts (ADR 0241)

`hit_ratio` `stated` `truncated: true` scales each part as `SpellEffectInfo::CalcValue` does, int32 toward zero
(the integer-truncation ruling of 2026-11-11), so the ratio is a step function of the bonus. The expected ratio must
be the stated bonus's step. The judge reads the 99% interval back as the bonuses whose int32 amounts give it. Only
the stated step passes (amendment of 2026-11-12): `ok` when the interval holds one step and its amounts are the ones
the engine computation gives at the stated bonus, `insufficient_trials` when it holds the stated step and another,
and `alert` otherwise (between two steps, another step, or several steps without the stated one). Radiant Blade
524822 and 525080 (+25% and +50% on Oath: Righteous Lunge's +5% and +30%): amounts 6 and 37, 7 and 45, against the
Oath alone.
`stated` `band: true` with one truncated part (ADR 0571) judges in the G-19 band instead: the ratio is read as the aura amount on the part,
(ratio x (1 + part / 100) - 1) x 100, and its 99% interval against the int32 amount of the stated bonus in 5% of that amount
(Plague Protection 570046 on Fetid Ward: 11, band 10.45 to 11.55).

### Minion stats in metric_delta (ADR 0341)

`metric_delta` takes `learn`, spells learned with the trigger spell (Life Force capacity passives), and three
read-only harness metrics read the live unit: `owned_creature_attack_time_ms` (`entry`), the minion's swing interval;
`owned_creature_crit_chance` (`entry`, `target` the victim), its melee crit chance; and `owned_aura` (`spell`), whether
the actor owns an aura it may not hold itself (a summons-only aura). The two creature reads are `state` promised by
haste and crit words, so a learned contrast is behaviour; `owned_aura` is a readback. Army of the Dead 525600 reads the
Ghoul's swing interval and crit chance with an Abomination raised in both phases, and its condition arm raises the
Abomination in the second phase only (`setup_only_after`).

### Stat attribution for stats (`stat_gain`, `attribute_stat`, ADR 0385)

`attribute_stat: true` on a `stat_gain` of the `stat` metric adds the attribution reads (the auras around each cast,
the return after their removal) with `Unit::GetStat` as the named read: Bone Ward 681529's Stamina.

### Humanoid targets (ADR 0402)

`metric_delta` takes `target_entry`, the creature entry of its dummy (as ADR 0381), and `fixed_count` takes
`dummy_entry`, the creature entry of every dummy it places: Mass Grave 803741 affects Humanoids only, read on Kobold
Vermin 6.

### Phase power and counted primary (ADR 0403)

`metric_delta` takes `phase_power` `[power, before, after]`, set right before each phase's cast (Mass Grave 803741's
cast state at 500 and 520 Runic Power). `fixed_count` takes `count_primary`, which judges the nearest dummy with the
others, for a spell centred on the caster that picks its targets at random.

### Items before a metric-delta cast (ADR 0405)

Create Bone Reliquary 803771's reagent 37201 reaches the caster's bags right before every trigger cast through the
cast's own reagents (`reagent_steps`, ADR 0361); the merged branch has no separate `items` field. `reagent_steps` also
grants one of each `Totem[0..1]` item the spell names (Drag Through Hell 804773: `Totem[0]` 5565, without which
`Spell::CheckCast` returns `SPELL_FAILED_TOTEMS`, ADR 1515). `item_count` is a
state read promised by a clause that names a creation.
`caster_health` (`[value, maximum]`) sets the caster's health at the start of each phase (Bone Reliquary 803767 restores
30% of the missing health).

### Strikes at an owned creature, aura amounts, pooled item cooldowns in combat (ADRs 0530, 0533, 0534)

A `metric_delta` `strike` may name `owned_entry` (ADR 0530): the striker casts its spell at the caster's owned creature
of that entry (the harness creature cast's test-only `target_owner` / `target_owned_entry`), in the after phase only.
A `strike` may name `striker_entry` (ADR 0771), the striker's creature entry instead of 36 (Harvest Golem), when the
claim depends on the attacker's creature type (Unbroken 707407: Demon, Undead and other strikers).
A `strike` may set `reaction` (ADR 0654), the striker's react state: 0 passive, 1 defensive (the default), 2
aggressive. A passive striker swings only through its scripted casts (Ghoul Mastery 503740: the Ghoul's Command: Ghouls
801514 hits the striker, and a defensive striker could daze the Ghoul before the control reading).
A `strike` may set `attack_after: true` (ADR 1426): after its strikes in each phase the striker melees the caster
(harness `creature_attack`), so a striker that must swing at the caster engages only after the setup (an aggressive
striker engages at spawn and the weapon set equip is refused in combat). It needs a strike at the caster (no
`owned_entry`) and a reaction other than 2; `cost_gate` refuses it. Spiritual Reflexes 705436: dodged swings at 30%
health against Soul Harvest 573050 hits (`ratio_to_metric` increments).
A `strike` may set `melee_hit_bonus: true` (ADR 1471): the striker fixture carries `melee_hit_bonus` 100, so its
melee-class strikes skip the miss roll (`spell_hit_bonus` 100 does not reach a melee spell's miss chance). Agitation
705969: three strikes at a caster with dodge 100 must all reach the dodge roll.
A `strike` may set `crit: true` (ADR 1613, provisional; `cost_gate` strikes too): before each block of strikes the
striker holds aura 34640 with Effect[0] (SPELL_AURA_MOD_WEAPON_CRIT_PERCENT) set to 100000, which
`Unit::SpellDoneCritChance` adds to a creature's melee or ranged damage class strike, and after the block an assert
reads no non-critical landed hit of the strike spell by the striker on the caster (cumulative, so a plain landed
strike fails the scenario). A magic or none damage class strike spell, or one with SPELL_ATTR2_CANT_CRIT, is
refused, and so is `owned_entry`. A dodged or parried strike is not caught by the assert; pair it with the caster's avoidance where the
claim needs every strike landed.
A `strike` may name `actors` (ADR 1592, provisional), distinct `ally_arm` allies struck instead of the caster: with
`after_trigger_ms`, in the after phase only, each set to `health` of `max_health` right before the strikes; the before
phase only sets their health (no `in_before`, `owned_entry`, `attack_after` or `dx`). Auto Resuscitation Device 520445
`rescue_heal` (claim 99): ally (device) and ally2 (none) at 500 of 10000 struck by 41394, 4500 and 0; Cybernetic
807748 `shield_cap_absorb` (claim 435): 41394 at ally2, absorbed 0 without the talent and 1000 (the 10% cap) with it.
A `strike` may set `triggered: false` (ADR 1536): the striker's casts are untriggered (`TRIGGERED_NONE`) instead of
the harness default `TRIGGERED_FULL_MASK`. A triggered strike never reaches a taken-damage proc whose `spell_proc`
row lacks `PROC_ATTR_TRIGGERED_CAN_PROC` and whose aura lacks `SPELL_ATTR3_CAN_PROC_FROM_PROCS`
(`Aura::GetProcEffectMask`). Shield Unit 804891: Light of the Naaru 41394 untriggered gives 572158 and AP 408 -> 463;
the same strike triggered reads 408. Absent, the cast steps are unchanged.
A `script_hit` entry may name `strike_owned_entry`: the striker casts `strike_spell` at that owned creature in the
treatment arm only, after the arm's casts and one `settle_ms`, while the control arm waits the same time unstruck, so
`control_casts` may repeat the casts (Raise: Abomination 500335: the cloud fires when the Abomination is attacked).
A `hit_ratio` arm's `aura_amounts` (ADR 0533) sets an effect of one of the arm's auras to an amount before every trial
(Glacial Impact 707402: 984954's aura 57 at +2 or +22 holds the Frost spell crit sheet at 5.28% or 25.28%).
Its `target_aura_amounts` (`[spell, effect, amount]`, ADR 0695) sets an aura on the cast target, cast by the caster,
with that effect amount before every trial of that arm only, and removes it after the arm; any arm that sets one adds
an `armor` read of the target at the end of each arm (`<label> <arm> target armor`, the model's
`target_armor_reads`). Stake 681350 uses it for its armored contrast: Lesser Armor 673 (aura 22, armor) at 5000 on the
dummy, with Darkslayer as the non-ignoring physical control.
A swing arm takes `target_aura_amounts` too (ADR 1631, provisional): the auras are set on the dummy before every
swing of that arm and removed after it (refused with `versus`). `armor_probe_spell` (a physical spell) adds a read
`<label> <arm> target armor armor_reduced_damage`: `armor_reduced_damage` of that spell from the caster at the target
(per 1000, through `Unit::CalcArmorReducedDamage`, so the viewer's armor and the caster's penetration count), after
the `armor` read of each arm while the arm's auras are held, listed in the model's `target_armor_probe_reads`. It is a
diagnostic and needs a `target_aura_amounts` fixture. Runemaster claim 216: Lesser Armor 673 at about 5500, 706520 in
the treatment arm.
The `item_cooldown_gate` part of ADR 0534 is on [its kind page](kinds/item_cooldown_gate.md).

## Behaviour kind modules

A behaviour kind can live in its own module `kinds/<kind>.py` (ADR 0581), found at run time by
`kinds.kind_modules()` (`pkgutil.iter_modules` over the package, on first use). A module states:

- `KIND`, the entry's `kind`, and `ORDER`, its place after the built-in `behaviours.KINDS` in
  `behaviours.behaviour_kinds()` (the list `packets.py` prints; new kinds take the next number);
- `scenario(class_file, entry)`, the entry's scenario and expectations, consulted before the
  `behaviour_scenario` chain;
- optionally `JUDGES` (`{check: judge(base, run, model)}`, used for a model whose `kind` is `KIND`, before the
  `compare.judged_behaviour` chain), `POOLED_JUDGE` (`judge(base, runs, model)` for pooled `parts`), `label(entry)`
  (its P5 link labels, merged into `passives.BEHAVIOUR_LABELS`) and `EVIDENCE`, `METRIC_EVIDENCE`,
  `STATE_PROMISES` rows (merged into the `coverage` tables, which stay closed: a check or metric without a row still
  fails, ADR 0120).

Its tests are `kinds/test_<kind>.py`, run by `test_kinds.py` (one `conformance` suite command, which also checks that
every module imports, names its kind and has a test file); its page is `docs/kinds/<kind>.md`. Kinds with a module:

- [`attacker_miss_share`](kinds/attacker_miss_share.md): the share of attackers' swings that miss the caster
  without and with a hit-chance aura from a real cast, pooled over parts (ADR 1189, provisional)
  `relocate_dx` moves the caster along x once before counting (ADR 1234, provisional)
- [`aura_expiry`](kinds/aura_expiry.md): how long a forced, rolled minion aura lasts, in game time (ADR 0485)
- [`aura_fed_effect`](kinds/aura_fed_effect.md): a proc-granted aura's effect with the aura earned by a real
  `cast_until_aura` feed and read before each judged cast (ADR 1195, provisional)
- [`aura_keep_rate`](kinds/aura_keep_rate.md): the chance that a consumable aura survives the cast that consumes
  it, pooled over parts (ADR 0672, provisional)
- [`aura_tick_period`](kinds/aura_tick_period.md): the tick period of a foreign or passive aura from stamped damage,
  heal, energize or cooldown-modify events, with a control arm without the talent (ADR 1473, provisional)
- [`aura_window`](kinds/aura_window.md): a cast's aura duration on the dummy without and with a talent, from stamped
  windows (ADR 0551)
- [`block_charge_strikes`](kinds/block_charge_strikes.md): how many real blocks a block-charge aura lasts without and
  with a talent, block forced by `set_combat_avoidance` (ADR 1195, provisional)
- [`block_extension_trials`](kinds/block_extension_trials.md): whether one blocked strike on a fresh aura extends
  it by the stated time, every trial judged on game-time stamps (ADR 1216, provisional)
- [`bounce_amounts`](kinds/bounce_amounts.md): the per-hit amount of each enemy a bouncing spell strikes, against
  its jump multiplier (ADR 0587)
- [`cast_period`](kinds/cast_period.md): a minion's cast period from game-time stamped polls (ADR 0535)
- [`caster_aura_gate`](kinds/caster_aura_gate.md): a cast refused without its CasterAuraSpell and allowed once a
  forced ability crit earns it (ADR 0694, provisional)
- [`chase_halt`](kinds/chase_halt.md): a hooked enemy's chase against an unhooked one; unmeasured until enemies can
  be moved (ADR 0596)
- [`cooldown_cut_series`](kinds/cooldown_cut_series.md): a percent cut of a running cooldown per tick and its
  period, from game-time stamped remaining-cooldown reads against a control series (ADR 1026, provisional)
- [`cooldown_reset_rate`](kinds/cooldown_reset_rate.md): a talent's chance to reset a cooldown, from the
  clear-cooldown packets per trigger hit (ADR 0603)
- [`corpse_per_raise`](kinds/corpse_per_raise.md): the corpses a periodic raise leaves, against the raises (ADR 0595)
- [`counter_transform`](kinds/counter_transform.md): a spell replaced after the stated count of casts or critical
  strikes, against a control without the talent, and cleared once cast (ADR 1357, provisional)
- [`disease_copy`](kinds/disease_copy.md): a disease copied by a snapshot ability, its amount and duration kept against
  a fresh cast after a spell power raise (ADR 0622)
- [`effectiveness_delta`](kinds/effectiveness_delta.md): an effect cast without and with the modifier that raises its
  effectiveness (ADR 0601; a slow read as the run speed rate, ADR 1160, provisional; armor, haste and spell crit
  reads, ADR 1663, provisional)
- [`energize_range`](kinds/energize_range.md): an energize amount range read from single-event intervals (ADR 0549)
- [`extra_strikes`](kinds/extra_strikes.md): the strikes an off-hand proc adds, counted per proc against a control
  without the talent (ADR 0693, provisional)
- [`extra_target_direction`](kinds/extra_target_direction.md): the non-critical hits of one spell on an extra enemy
  strictly below the primary's in the same casts, a direction with no amount (ADR 1689, provisional)
- [`fed_charge_casts`](kinds/fed_charge_casts.md): a proc-granted cast-time aura earned for real, then its charged
  casts timed by stamped polls: the stated cut on the charged casts and none on the next (ADR 1272)
- [`heal_sum`](kinds/heal_sum.md): one heal's counts summed over the caster, ally players and assistable friendly
  creatures against a stated target cap, or one heal's amount paired with another unit's healing (ADR 1118,
  provisional)
- [`hit_period`](kinds/hit_period.md): a cast's hit period on the dummy, judged as a cast period (ADR 0552)
- [`item_cooldown_gate`](kinds/item_cooldown_gate.md): an item's use cooldown through the item-use handler, shared and
  in combat (ADR 0492, ADR 0534)
- [`last_application_expiry`](kinds/last_application_expiry.md): an aura's duration from its last application, in
  stamped game time (ADR 0593)
- [`minion_range_arms`](kinds/minion_range_arms.md): a caster-centred minion effect inside and beyond its radius (ADR
  0594)
- [`minion_swing_arms`](kinds/minion_swing_arms.md): a minion's plain swings with and without a damage aura, in
  alternating windows (ADR 0630)
- [`minion_swing_ratio`](kinds/minion_swing_ratio.md): a minion's command strike against its own plain swing, as a hit
  ratio (ADR 0541, ADR 0547, ADR 0631)
- [`minion_travel_ratio`](kinds/minion_travel_ratio.md): a slowed minion's travel speed against an unslowed one (ADR
  0594)
- [`npc_repair`](kinds/npc_repair.md): repair at an owned creature through the real repair handler, per requester (ADR
  0384)
- [`offensive_dispel_resist_rate`](kinds/offensive_dispel_resist_rate.md): survival rate of a positive Magic buff on the
  caster or a grouped ally under enemy dispels through `Aura::CalcDispelChance` (ADR 1294, provisional)
- [`owned_spawn_pickup`](kinds/owned_spawn_pickup.md): an owned creature consumed by a grouped ally placed inside its
  pickup radius and left alone by the same ally beyond it, with the pickup's heal or speed and duration (ADR 1356,
  provisional)
- [`parried_restore`](kinds/parried_restore.md): a restore of a percent of the missing health and Rage per
  parried swing, one swing per cycle at a set state (ADR 0801; judged window ADR 0850)
- [`power_term_direction`](kinds/power_term_direction.md): the direction of a power term without a figure, from four
  arms crossing the passive with two attack power levels (ADR 1192, provisional)
- [`pulse_targets`](kinds/pulse_targets.md): the targets of each area pulse of one creature, against the stated cap (ADR
  0550)
- [`pushback_reduction`](kinds/pushback_reduction.md): the share of spell pushback a talent removes, from game-time cast
  ends (ADR 0543, ADR 0546, ADR 0570)
- [`pick_effect`](kinds/pick_effect.md): each aura of a random pick, read for its stated change in the trials of a
  real cast that left it and for no change in the others (ADR 1163, provisional)
- [`portal_single_cast`](kinds/portal_single_cast.md): per-summon exact single direct cast from an allowed set and
  post-cast despawn strictly before summon lifetime, with direct/channeled despawn branching and optional rolled feed
  (ADR 1296, provisional)
- [`radius_edge`](kinds/radius_edge.md): an area radius bracketed by dummies 0.5 yd inside and beyond its edge (ADR
  0592; `caster_auras` set before each cast, ADR 1627, provisional)
- [`regen_tick_ratio`](kinds/regen_tick_ratio.md): the out-of-combat health regeneration tick without, with and
  again without a regeneration aura, judged against a stated ratio with the tick's truncation (ADR 1642, provisional)
- [`shot_ramp`](kinds/shot_ramp.md): each shot of a chained channel against its first, by the stacks the earlier
  shots added (ADR 0910, provisional)
- [`spawn_front`](kinds/spawn_front.md): a summoned creature without an owner GUID stands in front of its caster,
  from the caster's position and facing and a relocation onto the creature (ADR 1488, provisional)
- [`spawn_fuse`](kinds/spawn_fuse.md): the time from a summoned creature's first spawn to its first fuse cast,
  read on an encounter timeline (ADR 0602; owner fuse, talent-less and anchored forms ADR 1487, provisional)
- [`spawn_placement`](kinds/spawn_placement.md): how many owned creatures a cast, talent or kill summons, each copy's
  distance to the target within a DBC radius and its victim, against an uncast, unlearned or critter-kill arm (ADR 1477,
  provisional)
- [`strike_bursts`](kinds/strike_bursts.md): a minion's scripted strikes per Command at falling dummy health (ADR 0383)
- [`summon_edge`](kinds/summon_edge.md): a summon-centred field or pulse bracketed by two players placed at its edge
  from the summon itself, with the layout read back (ADR 1111, provisional)
- [`summon_lifetime`](kinds/summon_lifetime.md): a proc-summoned creature's lifetime from bracketed polls, pooled over
  parts (ADR 0544, ADR 0546)
- [`swing_reset_rate`](kinds/swing_reset_rate.md): a talent's chance to reset a cooldown, from the clear-cooldown
  packets per landed auto-attack hit, pooled over parts (ADR 1187, provisional)
- [`threat_above_control`](kinds/threat_above_control.md): threat per damage of one hit strictly above a control
  hit's, every sample, a direction with no amount (ADR 1280, provisional)
- [`timer_spacing_arms`](kinds/timer_spacing_arms.md): an internal timer bracketed by two real hits cast
  `ignore_gcd` on either side of it, judged on the measured spacing (ADR 1195, provisional)

## Metric-delta option modules

A `metric_delta` option can live in its own module `metric_delta_options/<field>.py` (ADR 0582) instead of a
`MetricDeltaSpec` field, found at run time by `metric_delta_options.option_modules()`. A module states `NAME` (the
entry field), `ORDER` (the order in which options of one entry apply), `parse(raw)` (its parsed value, stored in
`MetricDeltaSpec.options`) and, when it has them, `check(spec, value)` (called for every entry after the built-in
checks, `value` `None` when the field is absent) and `fixtures(class_file, spec, value, scenario)` (called after the
player ratings, before the striker creature is added). An option that needs another point of
`metric_delta_scenario` (a step inside a phase, a model field) adds that named point in its own ADR. Its tests are
`metric_delta_options/test_<field>.py` (run by `test_kinds.py`), its page `docs/metric_delta_options/<field>.md`.
Options with a module:

- [`cancel_aura_after_ms`](metric_delta_options/cancel_aura_after_ms.md): the client cancel of a caster aura
  `ms` after the treatment's trigger cast, the reading kept at `wait_ms` (ADR 1657)
- [`after_start_reads`](metric_delta_options/after_start_reads.md): a caster aura read at the start of the after phase,
  a mismatch is `unmeasured` (ADR 1208)
- [`after_setup_reads`](metric_delta_options/after_setup_reads.md): a caster aura read after the last setup cast of
  each phase, a mismatch is `unmeasured` (ADR 1227)
- [`after_setup_stacks`](metric_delta_options/after_setup_stacks.md): an exact stack count on the caster or the dummy
  after the last setup cast of each phase, a mismatch is `unmeasured` (ADR 1257)
- [`after_setup_auras`](metric_delta_options/after_setup_auras.md): a stack-count fixture on the caster or the dummy
  right after a named setup cast of each phase, for a cap no real feed reaches in time (ADR 1391, provisional)
- [`after_setup_owned_auras`](metric_delta_options/after_setup_owned_auras.md): an aura fixture on the caster's own
  creature that a named setup cast summoned, right after that cast of each phase (ADR 1610, provisional)
- [`setup_cast_targets`](metric_delta_options/setup_cast_targets.md): one target per setup cast, the named point
  `setup_cast_target` (ADR 1256)
- [`before_trigger_reads`](metric_delta_options/before_trigger_reads.md): a unit aura (caster or dummy) read before the
  trigger cast of each phase that casts, a mismatch is `unmeasured` (ADR 1233, provisional)
- [`same_arm_ratio`](metric_delta_options/same_arm_ratio.md): a second metric read right after each reading, the
  gain of the reading per gain of that metric over the after arm judged against a stated ratio (ADR 1237)
- [`apply_stamp`](metric_delta_options/apply_stamp.md): an encounter timeline stamps the aura apply and the trigger
  cast in one time base, and the after reading's bracket from the apply is judged against a window (ADR 1236); `applied`
  `after_trigger` stamps an aura the trigger applies after its cast completes (ADR 1284, provisional)
- [`attack_power_arms`](metric_delta_options/attack_power_arms.md): a control and a learned arm read again at a
  higher attack power (a fixture aura, its gain read), the learned gain positive and strictly larger at the higher
  attack power, no coefficient (ADR 1284, provisional); `recast` repeats the treatment cast at the higher attack
  power on a running maximum, and an event log is refused without it (ADR 1652, provisional)
- [`stat_arms`](metric_delta_options/stat_arms.md): direction-only strict monotonicity over three or more measured stat
  values with an unrelated-stat control in `passive` or `active_recast` mode, forbidding any expected figure (ADR 1295,
  provisional)
- [`stack_feed`](metric_delta_options/stack_feed.md): a stack cap fed by chance, judged over repeated trials polled
  after every feed cast, a trial without cap + 1 applications inside the duration void (ADR 1249, provisional)
- [`after_gate_cast`](metric_delta_options/after_gate_cast.md): a real cast of the gate at the caster at the start of
  the after phase instead of an aura fixture, its aura read after it (ADR 1251, provisional)
- [`shifted_control`](metric_delta_options/shifted_control.md): a resist chance with the gate learned judged equal to
  the control at a resistance lowered by the gate's DBC points (ADR 1281, provisional); its `modified` key takes the
  points of a flat modifier of a penetration effect instead (ADR 1577, provisional)
- [`enemy_regeneration_off`](metric_delta_options/enemy_regeneration_off.md): the enemy player stops regenerating,
  so a power or health it loses stays lost until the reading (ADR 1578, provisional)
- [`corpse`](metric_delta_options/corpse.md): a creature corpse a real setup cast kills in the treatment phase (ADR
  0493)
- [`player_spell_power`](metric_delta_options/player_spell_power.md): the caster's spell-power fixture (ADR 0364)
- [`forced_roll`](metric_delta_options/forced_roll.md): a talent's roll forced for the scenario, without a creature
  read, the named point `model` (ADR 0588)
- [`phase_aura_amounts`](metric_delta_options/phase_aura_amounts.md): an effect amount on a phase or after aura
  fixture, the second named point `phase_steps` (ADR 0585)
- [`swing_phase_aura_amounts`](metric_delta_options/swing_phase_aura_amounts.md): the `phase_aura_amounts` steps in
  each auto-attack phase too, opt-in, the named point `attack_phase_steps` (ADR 1470, provisional)
- [`extra_corpses`](metric_delta_options/extra_corpses.md): more corpse fixtures, each killed by its own setup cast
  in the treatment phase (ADR 0620)
- [`area_dummies`](metric_delta_options/area_dummies.md): more dummies beside the dummy, struck by an area cast and
  read through `fields.target`, never a setup target (ADR 0995)
- [`area_sum`](metric_delta_options/area_sum.md): the entry's metric read on the dummy and every area dummy and
  judged as one sum, for a stated target count (ADR 0998)
- [`attacker_attempts`](metric_delta_options/attacker_attempts.md): two attempts of a spell by 8 passive attackers per
  trial, an aura set on them in one arm, read per attempt and judged by its own verdict (ADR 0997)
- [`after_trigger_strike`](metric_delta_options/after_trigger_strike.md): a strike at the caster after the treatment
  cast only, the fourth named point `after_trigger_steps` (ADR 0606)
- [`after_trigger_swings`](metric_delta_options/after_trigger_swings.md): the caster melees the dummy for a set time
  after the trigger cast of both phases, a phase with fewer swings than stated unmeasured (ADR 1550, provisional)
- [`strike_landed`](metric_delta_options/strike_landed.md): the strike's damage logs read after the after reading, no
  landed strike is unmeasured, the fifth named point `verdict` (ADR 0625)
- [`owned_damage_landed`](metric_delta_options/owned_damage_landed.md): the damage the caster's creatures of one entry
  dealt, read after each reading, an after phase that adds less than `least` is unmeasured (ADR 1401, provisional)
- [`setup_only_before`](metric_delta_options/setup_only_before.md): with `setup_in_before`, the setup casts are made
  in the before phase only, the after phase casts the trigger on the state they left (ADR 1403, provisional)
- [`ghost_before_after_read`](metric_delta_options/ghost_before_after_read.md): the caster dies and releases its
  spirit after the after phase's trigger, the after reading of the ghost is the last step (ADR 1406, provisional)
- [`after_trigger_auras`](metric_delta_options/after_trigger_auras.md): auras set right after each trigger cast, no
  cast step, such as the caster's periodic damage on the dummy (ADR 1407, provisional)
- [`dummy_walk_out`](metric_delta_options/dummy_walk_out.md): a movable dummy runs out by a stated offset in the uncast
  before phase and after the trigger, back before it, the caster-to-dummy distance read (ADR 1408, provisional)
- [`ally_setup_casts`](metric_delta_options/ally_setup_casts.md): a grouped ally of the caster's class casts stated
  spells at itself for real in the after phase only, before the trigger (ADR 1409, provisional)
- [`lurker`](metric_delta_options/lurker.md): a second stationary creature with self-set auras, the caster's
  `can_detect` of it or its `can_detect` of the caster (ADR 1410, provisional)
- [`far_target`](metric_delta_options/far_target.md): a second stationary creature at a stated x offset; the caster
  moves to it in relocate steps of at most 20 yd right before the one trigger cast, which targets it (ADR 1428,
  provisional)
- [`aura_state_before_trigger`](metric_delta_options/aura_state_before_trigger.md): a wait of at least 100 ms, then
  a unit's `has_aura_state` read right before each trigger cast, a mismatch is unmeasured (ADR 1414, provisional)
- [`target_reaction`](metric_delta_options/target_reaction.md): the dummy's react state, defensive or aggressive
  instead of the harness's passive default (ADR 1417, provisional)
- [`vehicle_landed`](metric_delta_options/vehicle_landed.md): the strike spell's aura applications on the caster
  counted outside every timed interval, a phase whose strikes did not all apply is unmeasured (ADR 1231)
- [`before_aura_absent`](metric_delta_options/before_aura_absent.md): an aura the owned creature must not hold at
  the before reading, else unmeasured, through the named point `verdict` (ADR 0653)
- [`trigger_reset_after_setup`](metric_delta_options/trigger_reset_after_setup.md): the trigger's cooldown cleared
  again after the last setup cast, through the named point `setup_cast_steps` (ADR 0670)
- [`crit_field_refresh`](metric_delta_options/crit_field_refresh.md): the melee crit field recomputed at the start of
  both phases, a missing refresh read is unmeasured (ADR 0678)
- [`hour`](metric_delta_options/hour.md): the scenario's realm-local hour, for a day or night branch (ADR 0699)
- [`before_auras`](metric_delta_options/before_auras.md): an aura fixture set in the control phase only, before the
  gate learn, through the named point `phase_steps` (ADR 0690)
- [`moving_before_trigger`](metric_delta_options/moving_before_trigger.md): the caster's movement flag held from each
  trigger cast to the reading after it (ADR 0731)
- [`airborne_before_reading`](metric_delta_options/airborne_before_reading.md): the caster's falling flag set, then
  cleared, right before each judged reading, so the server sees it airborne and then landed (ADR 1593, provisional)
- [`relocate_during_wait`](metric_delta_options/relocate_during_wait.md): the caster moved back and forth at fixed
  intervals after each trigger cast, through the named point `after_trigger_steps` (ADR 0993)
- [`target_health_refresh`](metric_delta_options/target_health_refresh.md): the dummy's health set back to a percent
  of its maximum at fixed intervals after each trigger cast, so a long reading outlasts the spell's own damage to it
  (ADR 1596, provisional)
- [`teleport_site`](metric_delta_options/teleport_site.md): the caster teleported once, right after the base steps,
  to cited coordinates, such as a flying area for a flight form (ADR 1474, provisional)
- [`binder_activate`](metric_delta_options/binder_activate.md): with `teleport_site`, an innkeeper summoned at the
  site and the caster's home moved to it in the after phase, before a self-cast teleport to the home bind cast 40 yd
  away in both phases (ADR 1696, provisional)
- [`submerge_arms`](metric_delta_options/submerge_arms.md): pairs `teleport_site` at surface water with an identical
  `control` player arm, submerges both by `dive_dz` (after casting the form on `caster` only), proves submersion on
  both arms and form survival on `caster`, and checks `SMSG_START_MIRROR_TIMER` (473, `BREATH_TIMER = 1`)
- [`player_attack_power`](metric_delta_options/player_attack_power.md): the caster's attack-power fixture; with
  `player_spell_power` `hit_arm`, the spell power a hit ran at recorded on its verdict (ADR 0734)
- [`caster_avoidance`](metric_delta_options/caster_avoidance.md): the caster's dodge and parry set right before each
  strike (ADR 0735)
- [`expiry_below_after`](metric_delta_options/expiry_below_after.md): the expired reading judged below the after
  reading and at or above its floor, for a decay without a stated rate (ADR 0738)
- [`before_at_least`](metric_delta_options/before_at_least.md): the before reading judged as at least a floor at or
  below `before_expected`, the mirror of `after_at_least`, for a before value the tooltip does not state (ADR 1698,
  provisional)
- [`refill_power_after_setup_casts`](metric_delta_options/refill_power_after_setup_casts.md): the caster's power set to
  `cast_power` after every setup cast, refused for a claim about a resource (ADR 1207)
- [`summoned_pet_power`](metric_delta_options/summoned_pet_power.md): the current pet's power set after the last setup
  cast of each phase, before the trigger and the read (ADR 1511, provisional)
- [`summoned_pet`](metric_delta_options/summoned_pet.md): a pet summoned once by a real cast before both phases,
  then sent at the dummy with its stance in each phase and set passive after; a missing pet is unmeasured (ADR 1530,
  provisional); optional `pet_auras` set on the pet once after the summon (ADR 1609, provisional) and `pet_health`
  set on it in each phase before the trigger (ADR 1649, provisional); optional `attack_until_aura` sends the pet in
  the treatment phase until the caster holds an aura (ADR 1683, provisional)
- [`second_strike`](metric_delta_options/second_strike.md): a second strike no table avoids after the treatment
  cast, the state it meets read first, a missing state or strike is unmeasured (ADR 1222, provisional)
- [`without_item`](metric_delta_options/without_item.md): destroys the equipped item (and resets the trigger's
  cooldown) before the second cast of a `cast_failure` entry (ADR 1225).
- [`hold_power_during_wait`](metric_delta_options/hold_power_during_wait.md): the caster's power set to `cast_power`
  every `every_ms` after the trigger, refused for a claim about a resource (ADR 1207)
- [`void_on_cast_failure`](metric_delta_options/void_on_cast_failure.md): the verdict `unmeasured` when a setup, step
  or trigger cast was refused (ADR 1207)
- [`displacement`](metric_delta_options/displacement.md): the judged readings replaced by the caster's 2D
  displacement from right before each trigger cast (ADR 0739)
- [`before_absent_recipient`](metric_delta_options/before_absent_recipient.md): a target-pet heal or energize total
  whose control has no pet, the before read replaced by a recipient count that must be 0 (ADR 0860)
- [`shield_after_learn`](metric_delta_options/shield_after_learn.md): a shield added and equipped inside the phases,
  refused before the talent that teaches its proficiency and accepted after it (ADR 0861)
- [`phase_power_in_uncast_before`](metric_delta_options/phase_power_in_uncast_before.md): `phase_power`'s before
  value also set at the start of a before phase that does not cast the trigger (ADR 0870)
- [`player_ranged_attack_power`](metric_delta_options/player_ranged_attack_power.md): the caster's ranged
  attack-power fixture, for a `$RAP` term (ADR 0863)
- [`rage_per_damage`](metric_delta_options/rage_per_damage.md): one hit per phase at two damage levels, the Rage per
  point of damage judged equal in both phases, by its own verdict (ADR 1004)
- [`rage_per_swing`](metric_delta_options/rage_per_swing.md): auto-attack Rage judged over the stock
  `Unit::RewardRage` formula from the phase's melee damage and landed hits, 1 without the passive (ADR 1523)
- [`select_ally`](metric_delta_options/select_ally.md): the caster selects an ally player right before every trigger
  cast, for a spell that reads the caster's selection (ADR 1526, provisional)
- [`ally_accepts_summon`](metric_delta_options/ally_accepts_summon.md): a grouped ally answers a summon with
  `CMSG_SUMMON_RESPONSE` accept, in the control phase with none pending and after the trigger cast once a
  `summon_pending` read is 1, else unmeasured (ADR 1661, provisional)
- [`stop_shooting_after_ms`](metric_delta_options/stop_shooting_after_ms.md): the caster moved out of range a set
  time after an auto-repeat shot, its hits read so no shot fires after the move (ADR 1005)
- [`ally_arm`](metric_delta_options/ally_arm.md): grouped ally players to read or target, their health and casts at
  the ally in both phases, a timed no-cast control, and stated extra reads judged beside the main one (ADR 1186),
  or held as preconditions that void the trial when off (ADR 1199)
- [`enemy_shooter`](metric_delta_options/enemy_shooter.md): the enemy player casts a shot or an ability at the caster in
  an uncast control window and again under the trigger, its casts read, void trials stated (ADR 1209)
- [`use_time_contrast`](metric_delta_options/use_time_contrast.md): an opt-in learned contrast for a cast time or
  power cost read, judged with the partner arms the entry names (ADR 1194)
- [`script_count`](metric_delta_options/script_count.md): an opt-in count read of an aura script value, refused unless
  the quote states the count, real casts drive it and the before arm lacks or changes the driving cast (ADR 1258,
  provisional)
- [`ended_read`](metric_delta_options/ended_read.md): a third reading after unlearning the gate, past the triggered
  aura's DBC duration, that must equal the before reading of the same scenario (ADR 1247)
- [`ratio_to_metric`](metric_delta_options/ratio_to_metric.md): each judged reading divided by a second metric of the
  same unit, for a stated share (ADR 1030, provisional)
- [`skill_line`](metric_delta_options/skill_line.md): a skill line given to the caster at the start of the before
  phase, for an aura that modifies a line (ADR 1030, provisional)
- [`target_attack_window`](metric_delta_options/target_attack_window.md): the dummy melees the caster, its swings
  counted over a window in each phase, for an enemy that a debuff stops attacking (ADR 1027, provisional)
- [`refusable_target_casts`](metric_delta_options/refusable_target_casts.md): dummy casts after each trigger that may
  be refused with one stated code, their results read (ADR 1027, provisional)
- [`after_trigger_casts`](metric_delta_options/after_trigger_casts.md): real casts by the caster after the treatment
  trigger, at a unit or at a unit's position (ADR 1028, provisional); per cast also in the control phase and with
  its cooldown left running (ADR 1161, provisional); a cast by the pet, and a cast inside the pet attack window
  (ADR 1575, provisional)
- [`after_trigger_casts_landed`](metric_delta_options/after_trigger_casts_landed.md): the SMSG_SPELL_GO count of
  each `after_trigger_casts` spell, marked before the trigger and read after the after reading; fewer than the casts
  made is unmeasured (ADR 1587, provisional)
- [`ally_player`](metric_delta_options/ally_player.md): a grouped ally player of another class as the trigger target
  and measured unit, its power emptied per phase (ADR 1162, provisional)
- [`phase_since`](metric_delta_options/phase_since.md): each judged reading and its ratio base counted from right
  before its own phase's trigger cast (ADR 1130, provisional)
- [`after_target_health`](metric_delta_options/after_target_health.md): the dummy's health set in the treatment phase
  only, for a kill by the cast (ADR 1131, provisional)
- [`relog_before_read`](metric_delta_options/relog_before_read.md): a relog with a stated offline time before each
  judged reading, read as a share of the pre-logout read (ADR 1133, provisional)
- [`phase_caster_level`](metric_delta_options/phase_caster_level.md): the caster level set per phase (ADR 1136,
  provisional)
- [`engage_and_select`](metric_delta_options/engage_and_select.md): every dummy engaged and one selected per phase
  (ADR 1137, provisional)
- [`required_aura_stacks`](metric_delta_options/required_aura_stacks.md): a CasterAuraSpell precondition fixture set
  to a stated stack count (ADR 1138, provisional)
- [`use_gameobject_after`](metric_delta_options/use_gameobject_after.md): the caster uses the gameobject its
  treatment cast created, with the gameobject reads' evidence rows (ADR 1139, provisional)
- [`dummy_casts_at_caster`](metric_delta_options/dummy_casts_at_caster.md): the dummy casts a spell at the caster in
  each phase as an ordinary, untriggered cast (ADR 1112, provisional)
- [`before_reference`](metric_delta_options/before_reference.md): the before read of an absent summon replaced by a
  reference read, the summon count 0 before and 1 at the after read (ADR 1172, provisional)
- [`bind_owned`](metric_delta_options/bind_owned.md): an owned creature named by the harness `bind_nearby` step
  right before its first read, optionally summoned by one real cast first, so aura and stack reads are taken on it
  (ADR 1576, provisional); its creature may hold the entry's phase and after auras (ADR 1579, provisional)
- [`aura_timeline`](metric_delta_options/aura_timeline.md): an encounter timeline opened in the after phase judges
  the recorded applications and expiries of one aura on one unit, a stack cap held or a duration from the last
  application (ADR 1580, provisional), or each recorded stack step equal to a stated gain (ADR 1605, provisional)
- [`dummy_power_after_trigger`](metric_delta_options/dummy_power_after_trigger.md): the dummy's power set after each
  trigger cast, for a regeneration read (ADR 1173, provisional)
- [`grouped_ally`](metric_delta_options/grouped_ally.md): a second friendly player beside the caster, grouped or
  not (ADR 1174, provisional)
- [`enemy_casts_before`](metric_delta_options/enemy_casts_before.md): the enemy player casts spells at itself once,
  before any trigger cast, for a form or lasting state the trigger needs (ADR 1113, provisional)
- [`enemy_cast_before_trigger`](metric_delta_options/enemy_cast_before_trigger.md): the enemy player starts a
  cast at the caster right before each trigger, for a claim on spell pushback (ADR 1643, provisional)
- [`action_buttons`](metric_delta_options/action_buttons.md): spells put on the caster's action buttons in the
  treatment phase only, for a spell that casts from the action bar (ADR 1113, provisional)
- [`locked_item`](metric_delta_options/locked_item.md): a locked container granted, the treatment cast aimed at it
  and the container opened before each `loot_count` read (ADR 1590, provisional)
- [`locked_gameobject`](metric_delta_options/locked_gameobject.md): a locked door or chest summoned in front of
  the caster and the treatment cast aimed at it, read by its state or the loot window (ADR 1604, provisional)
- [`step_out`](metric_delta_options/step_out.md): the caster stepped to one side of a range edge for a hold after the
  trigger, the layout read back, off its side unmeasured (ADR 1119, provisional)
- [`target_order`](metric_delta_options/target_order.md): each target's plain damage and position read per cast,
  the mean damage per distance rank judged strictly falling (ADR 1276)
- [`channel_lengths`](metric_delta_options/channel_lengths.md): the channel ended by `cancel_aura` at set times and
  its aura read at once (void if still up), the end damage judged rising without overlap across lengths (ADR 1276)
- [`uncritical_casts`](metric_delta_options/uncritical_casts.md): the treatment cast repeated, each cast whose
  recorded damage event is critical dropped, the rest judged one by one, below a stated minimum unmeasured (ADR 1288,
  provisional)
- [`game_time_anchor`](metric_delta_options/game_time_anchor.md): the game time also read before the treatment's last
  cast of a named setup spell, the after and expired readings judged in windows from that cast (ADR 1389, provisional)
- [`trigger_target_item`](metric_delta_options/trigger_target_item.md): the trigger cast at an item the caster
  carries instead of a unit, with the `item_enchantment` read as state evidence (ADR 1541, provisional)
- [`swing_cast`](metric_delta_options/swing_cast.md): a next-swing spell cast before every `attack_swings` swing,
  each swing a window of half the swing interval, a phase without one landed hit per swing unmeasured, the named
  point `swing_steps` (ADR 1636, provisional)
- [`swing_caster_health_pct`](metric_delta_options/swing_caster_health_pct.md): the caster set to a health percent and
  read back before each `attack_swings` phase, a read above it unmeasured (ADR 1637, provisional)
- [`control_wait`](metric_delta_options/control_wait.md): the uncast before phase waits the treatment's interval
  before its reading, a timed no-cast control on the caster without an ally arm (ADR 1611, provisional)
- [`own_cast_position`](metric_delta_options/own_cast_position.md): a position or map read after the caster's own
  cast, the uncast before phase its contrast, judged as the state `own_cast_position` (ADR 1692, provisional)
- [`recorded_shift`](metric_delta_options/recorded_shift.md): the caster moved, and optionally its health and mana
  set, around a setup cast that records them, so the trigger's restore reads apart from the phase start (ADR 1693,
  provisional)
- `single_target` (`target_entry`, `cast_power`, ADR 1328): optional hostile-target mode for `SPELL_ATTR5_LIMIT_N`
  crowd control; when `target_entry` is set, spawns two hostile creatures (`dummy`, `dummy2`) of that entry at 5 yd
  instead of two grouped allies, with optional explicit `cast_power` before each cast. Omitting both reproduces the
  grouped-ally scenario byte-for-byte.

A `hit_ratio` arm may set `target_auras` (`[[spell, stacks], ...]`, ADR 1680, provisional): the auras are set on the
cast or
swing target by the caster before every observed cast or swing of that arm, after the entry-level `target_auras`, and
removed after the arm, so a debuff on the target is contrasted between the arms (Flurry 707543 `debuff_damage`: 807464
on
the dummy in the treatment arm). Refused with a caster target or a versus pair.
A `taken_hit` entry with a creature striker may set `striker_distance` (3 to 40 yd, ADR 1682, provisional): the striker
stands that far from the caster, for a ranged strike the 3 yd default refuses (Shoot 6660: cast failed 128, too close).
With `judge: "counts"`, the casts the striker made (`spell_go_count`, `caster: "striker"`) as `count_total` and the hits
that landed (`spell_log_count`) read the outcome of a ranged attack: Storm Barrier 707204 `cage_ranged_taken`.
