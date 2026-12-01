# 1424. Resilience does not reduce self-inflicted damage

- Status: accepted (owner answer Q-r7-1 `shared_fix`, 2026-11-30; reflected spells keep the reduction, owner ruling
  on review finding I-1, 2026-12-01); provisional number, renumbered at merge
- Date: 2026-11-30
- Decided by: the owner, on the Reaper conformance fix lane (claim 280, Reaper ADR 0014)

## Context

Every CoA class (12-32) learns Resilient Constitution `552011` at level 1 (`AscensionCustomClassData.h`); its tooltip
reads "Damage taken from other players is reduced." `Unit::ApplyResilience` halves the damage
(`CoA.ResilientConstitution.DamageReductionPct`, default 50) and applies the stock resilience-rating damage
reduction whenever the victim (or a pet's owner) is a player and the attacker `CanApplyResilience()`. No caller
compared the attacker with the victim, so a spell that damages its own caster was halved too.

Masochistic Rage `570097` (Reaper ADR 0014) is such a hit: the fix lane 6 diagnostic measured 343 / 1114 per cast at
attack power 394 / 5394 with `552011` and 686 / 2229 with it unlearned (runs `20261130-145151` and `-145428`).
In the Ascension combat logs the live self hit over (660 + 0.36 x attack power) x 0.9 lies between 0.63 and 1.04 in
every log, above the 0.5 the halving allows: the live self hit was not halved.

## Options

- Keep the shared rule (the self hit halved).
- Exempt Masochistic Rage alone in Reaper code.
- Exempt every self-inflicted hit from the resilience damage step (owner answer `shared_fix`).

## Decision

The resilience damage step is skipped when the attacker is the victim, unless the hit is a reflected spell:

- `Unit::CalculateSpellDamageTaken` (melee/ranged and magic damage classes) requires `victim != this` or a reflected
  hit (`SpellNonMeleeDamage::reflected`, set by `Spell::DoAllEffectOnTarget` when the spell came back from a
  reflect); `Unit::CalculateMeleeDamage` requires `victim != this` (melee is never reflected);
- `AuraEffect::HandlePeriodicDamageAurasTick` and `HandlePeriodicHealthLeechAuraTick` require the target to differ
  from the aura's caster (by GUID, so a tick whose caster has left is judged the same way) or an aura applied by a
  reflected spell (`Aura::IsReflected`, set by `Spell::DoSpellHitOnUnit` while the reflection is resolved).

A reflected spell lands on its caster, so it has attacker equal to victim, but it comes from another player's (or
creature's) reflect. The owner ruled on 2026-12-01 that it keeps the resilience reduction, as the same spell does on
its intended target.

`Unit::ApplyResilience` itself (its comment now names the "another unit" precondition), the critical-chance
reduction calls (`Unit::GetUnitCriticalChance`, `Unit::SpellTakenCritChance`) and the Twin Val'kyr script are
unchanged.

## Consequences

- Impact search (fix lane 10, `.agents/plans/reaper-conformance/flow/fix10/`): every spell of the ledgers and
  class files of the finished classes (Templar, Necromancer, Witch Hunter, Sun Cleric, Felsworn, Cultist, Bloodmage,
  Primalist, Witch Doctor, Ranger) and the Reaper, with their trigger closure, in the server DBC set; a damage effect
  (2, 9, 17, 31, 58, 121, or aura 3, 53, 89) aimed at a target that can be the caster: Crusader's Brand `573020`
  (Templar), Frost Wyrm Breath `807339` (Necromancer, cast at an enemy), Cursed Blood damage `806163` (Bloodmage) and
  Masochistic Rage `570097`. `AscensionTemplarContracts.cpp` retargets `573020` and `AscensionBloodmageSecondary.cpp`
  retargets `806163` to the enemy target (the proc also requires victim != caster); the runtime retargets to
  `TARGET_UNIT_CASTER` in the finished classes' contract files hold no damage effect; the 316 self-casts in their
  scripts that resolve to a damage spell all aim at an area enemy target (TargetB 15 or 16) or a nearby enemy.
  The finished classes' scripted self damage (Oathkeeper `803237` ticks in `AscensionTemplarAuras.cpp`, and the
  `Unit::DealDamage(x, x, ...)` calls in `AscensionFelsworn*.cpp`, `AscensionWitchHunterDefenses.cpp` and
  `AscensionWitchDoctorAuras.cpp`) calls `Unit::DealDamage` directly and never reached `ApplyResilience`.
  Result: no finished-class measurement changes; the only class spell that changes is Masochistic Rage.
- Other reachable self hits: the challenge curses (`cursed-damage-ignores-resilient-constitution`) already skipped
  resilience through `AscensionInheritsResolvedAmount`; stock self periodic damage such as Hellfire `1949` and the
  Shadow Word: Death backlash `32409` now skips the stock resilience-rating reduction (and Resilient Constitution
  when a CoA class reaches them).
- Resilient Constitution still halves damage between two distinct players, and a reflected spell on its caster (its
  direct hit and, for a reflected periodic aura, its damage and leech ticks). Before the reflection state was carried
  (review finding I-1, `.agents/plans/reaper-conformance/review/fable-review.md`), the attacker == victim test also
  removed the reduction from reflected spells (code read, not measured before the fix): the reflect auras of the
  CoA spells Rebuke `525026`, Reflect Magic `801440`, Reflective Shield `300927`, Reverse Magic `570231`, Ley
  Reflection `500500` and Hellskin `704192` return such hits.
- `resilient-constitution-reflected-damage`: two level 60 Reapers cast Damage 100 (TEST) `2653` and Blaze `16898` at
  an enemy Reaper under Rebuke `525026`; every cast is reflected. With `552011` the caster takes 45 per hit and 4 per
  tick, with it unlearned 90 and 9 (Reaper PvP tuning `887118`, x 0.90; 10 x 0.90 x 0.50 = 4.5 truncated). Five
  focused runs with the three scenarios above (`20261201-113622`, `-113739`, `-113854`, `-114010`, `-121150`, VERIFY
  ALL: PASSED, 4/4 each) read exactly these values; `reaper-masochistic-rage-power-arms` still landed 686 / 2229 (self
  damage unreduced) and `battleground-templar-tuning` 36 and 45 per hit.
- Runs (build `20261130-161552`, gameplay `20261130-161934` and `-162237`, VERIFY ALL: PASSED both, 3/3):
  `reaper-masochistic-rage-power-arms` landed 686 / 2229 per cast at attack power 394 / 5394 (expected 686.3 /
  2226.9 = (660 + 0.36 x AP) x m x 5500 / (5500 + 274), m = 0.89855), landed slope 0.30860 against 0.30813, absorbed
  and resisted 0; `cursed-damage-ignores-resilient-constitution` (Sun Cleric) passed unchanged;
  `battleground-templar-tuning` (Templar against a Necromancer player) still reads 36 per hit after the 0.50
  Resilient Constitution step.
- `check_reaper_power_coefficients.py` judges `570097` on the landed hit again (slope against 0.36 x m x armor factor,
  and each arm's landed mean against (660 + 0.36 x AP) x m x armor factor, +-5%); its `read: probe` mode is removed.
- Finished-class snapshot digests are generation-only and do not read the engine (ADR 0590). Section 14.5 of the
  class conformance guide asks for a per-class generation rerun after an engine-file change. It was run for the
  finished classes: fresh generations of the nine finished class files and the Templar stack matched their committed
  digests, and every generated scenario naming Resilient Constitution `552011` or a self-hit spell of the impact
  search (Templar 2, Necromancer 9, Primalist 4) ran with the three catalog scenarios above, after the self-hit fix
  (gameplay `20261130-215708`) and again after the reflection fix (gameplay `20261201-123129`); VERIFY ALL: PASSED,
  18/18 each, 0 alerts in the class compares.
