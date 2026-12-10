# Cooldown reset rate (`behaviour_metric_delta`, `kind: "cooldown_reset_rate"`, ADR 0603)

A talent's chance to reset another spell's cooldown on each hit of a cost-free trigger. `reset_spell` and
`trigger_spell` are learned; `trigger_spell` is cast at the dummy `control_casts` times before `talent` is learned and
`casts` times after, `cast_wait_ms` apart. A reset is a `SMSG_CLEAR_COOLDOWN` (0x1DE) whose first field is
`reset_spell`, counted by `server_packets` with `row`; trials are the trigger's damaging hits on the dummy
(`spell_damage_count`). A control reset alerts; the treatment rate is judged as a proc rate (Wilson 99% interval, the
G-20 band of `chance_pct`). An entry with fewer `casts` than the band needs, or a trigger with a cost, is refused.

Necromancer: Unholy Runes 561353, Blight 500237 resetting Corpse Explosion 533236 at 5% (claim 137.0).

An optional `cast_power` sets the trigger's power to that value before every cast, so a trigger with a flat cost can
repeat (ADR 0703); it must cover the cost and is refused for a percent or per-level cost. Without it a costly
trigger is refused as before. Each cast then takes three steps, so the 10000-step limit caps the casts near 3300.

An optional `attempt_auras` (`[{"spell", "stacks", "source"}]`) sets each caster aura right before every trigger cast,
after the power refill (ADR 0719): a trigger whose CasterAuraSpell is consumed by its own cast (Desecrate and
Desperation 803166) repeats. Each cast then takes one more step per aura, inside the same step limit. Witch Hunter:
Wicked Intent 504645 (Desecrate 681211 at 400 raw Rage with 803166 before every cast, resetting Noctis Blade at 15%;
claim 68.0), pooled over several cases (`pool_cases`) because one case cannot hold its trials.

Pooled cases (ADR 0720): with `parts` N (the behaviour generator's identical cases, `... part 1` to `part N`), each
case casts `casts` times and the judge sums the control and treatment hits and resets over every part; `casts` x N
must reach the band's trials. A control reset in any part alerts, and a missing part leaves the claim unmeasured
(`compare` runs the pooled judge only when every part ran). The contract states the pooled count and its residual
failure probability (at most 1%, the Wilson 99% interval). The case limit is the accelerated cap (two hours since
ADR 1552), so a 1.5 s global cooldown trigger holds fewer than 4,760 casts per case.

An optional `dummy_distance` (0 to 100 yd) places the dummy at that distance, for a ranged trigger with a minimum range
(Witch Hunter: Expulsion of Evil 139778, Shadowblast 680269 at 17.5 yd; claim 8.0, 2 pooled parts).

Options for a trigger with a cooldown and a percent cost (ADR 1192, provisional), all optional and absent by default:

- `residual_target` and `min_detectable`: the residual sizing of proc entries (`procs.residual_sizing`, ADR 0781); the
  judge takes Wilson at that confidence, the minimum trials are the larger of the band's and the residual's, and the
  verdict states the residual probabilities.
- `reset_between_attempts`: a harness `reset_cooldown` of the trigger before every cast. That fixture sends one
  `SMSG_CLEAR_COOLDOWN` of the trigger itself, so when `reset_spell` is the trigger the control must read exactly one
  packet per fixture reset (else alert, "fixture packets not 1:1") and the treatment fixture resets are subtracted.
- `base_mana_per_attempt`: the caster's mana is set to the class file's `base_mana` before every cast
  (`hits.base_mana_steps`); it lifts the refusal of a percent-cost trigger and is refused without such a cost.
- `trial_casts`: the trials are the trigger's completed casts (`spell_cast_count`), for a handler that rolls on the
  cast, hit or not.

- `prime_casts` and `prime_wait_ms` (ADR 1646, provisional): a non-empty list of distinct spell ids other than the
  trigger, and a positive wait. Before every trigger cast (control and treatment) the harness resets each prime's
  cooldown and the caster casts it at the dummy, `prime_wait_ms` after the previous step, then the power and aura
  refills and the trigger follow; the primes are learned with the trigger. Use it for a handler that resets only a
  spell already in the cooldown map. Each fixture reset sends one `SMSG_CLEAR_COOLDOWN` of the prime, so when
  `reset_spell` is a prime the control must read exactly one packet per fixture reset (else alert) and the treatment
  fixture resets are subtracted, as for `reset_between_attempts`. Refused without `trial_casts`. Each cast then takes
  three more steps per prime, inside the 10000-step limit. Barbarian: Spear Thrower 574321 (Throw Weapon 572614
  priming Headhunter's Spear 503406, 30%, 9 pooled parts).

Sun Cleric: Piety 300367 on Horusath Blast 572801 (11 parts) and Rapture 806477 (19 parts), 20%, with all four,
`residual_target` 0.001 and `min_detectable` 4 (twice the 2-point band).

Two-rate contrast with a non-zero baseline (ADR 1305, provisional), all optional and absent by default:

- `base_learn`: a non-empty list of distinct positive prerequisite spell ids learned before the control arm (in
  addition to `trigger_spell` and `reset_spell`).
- `control_chance_pct`: expected baseline proc chance in `(0, 100)` during the control arm. Requires `base_learn` and
  disjoint G-20 bands from `chance_pct` (`|chance_pct - control_chance_pct| > band(control) + band(treatment)`). When
  `residual_target` and `min_detectable` are set, the per-pair target splits equally across both arms (per-arm
  confidence `1 - target / 4`, `z = residual_z(target / 2)`), and `control_casts * parts` must reach the control arm's
  minimum trials just as `casts * parts` reaches the treatment arm's. The judge checks both arms inside their G-20
  bands and requires strictly non-overlapping Wilson intervals.
- `control_attempt_auras`: optional caster auras set before each control cast instead of `attempt_auras`, only for a
  condition contrast where `talent` is already in `base_learn` (refused when `control_attempt_auras == attempt_auras`,
  and refused on a learned contrast where `talent` is not in `base_learn` so the two variables are never confounded).

Cultist: Horrific Visions 707753 on Dark Revelation 300313 (`6%` -> `16%`, 9 pooled parts, `9,000` control and
`19,800` treatment hits, `residual_target` 0.001, `min_detectable` 4): learned contrast at 41 Insanity and condition
contrast at 40 vs 41 Insanity.

An optional `cast_target: "caster"` (ADR 1695, provisional) aims the trigger casts and the `prime_casts` at the
caster instead of the dummy, for a trigger that only accepts a friendly unit (TARGET_UNIT_TARGET_ALLY). It needs
`trial_casts` (no hit lands on the dummy) and states the target in the contract and in the model; without the key the
scenario is unchanged. Chronomancer: Orderly Protector 806162 on Fabric of Time 806299 (TargetA 21), 2 % per stack
of 704482.

An optional `clear_packets_per_reset` (an integer of at least 2, ADR 1699, provisional) is the number of
`SMSG_CLEAR_COOLDOWN` of `reset_spell` one reset sends, for a reset spell that also clears the reset spell's category
(`SPELL_EFFECT_ASCENSION_RESET_COOLDOWN` with MiscValueB 1: `ResetAscensionCooldown` sends one packet for the spell and
`Player::RemoveCategoryCooldown` one more for every spell of the category, the reset spell included). In every case the
packets beyond the fixture resets must be a multiple of it (else alert), and the judge counts one reset per that many
packets. The contract and the model state it; without the key the scenario, the model and the judge are unchanged.
The key is refused (ADR 1703, provisional) unless `reset_spell` has a Category in `Spell.dbc` and some
`SPELL_EFFECT_ASCENSION_RESET_COOLDOWN` effect (195) of the DBC names it in its MiscValue with MiscValueB 1.
Chronomancer: Orderly Protector 806162 (`712444` resets 806299 with MiscValueB 1, category 19: 2 packets per reset).
