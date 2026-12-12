# ADR 1603 — Script hits rolled with the casting creature's weapon

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker designs-m9, lane T6 item T6-f (claim 403); shared tool change under O-12
- **Extends:** `script_hit` (`normalized_value`, `creature_cast`)

## Context

- Mechsuit: Laser Beam 807291 "forcing your pet to charge to the enemy for ${$805459m2+$805459ppl2} Physical
  Damage" (claim 403): the 805372 family script makes every Permanent device cast Sprocket Strike 805459 at the target
  (PetCast, AscensionTinkerAbilities.cpp:355-360). 805459 is CHARGE + NORMALIZED_WEAPON_DMG (24 points), DmgClass 2,
  SchoolMask 4 (Fire).
- `normalized_value` rolled the player's hand weapon with the player's attack power. The strike is the device's:
  Scale sets its attack power to 0.4 x RAP + 0.4 x Intellect and its base weapon damage to level x 1.0 .. x 1.5
  (AscensionTinkerSummons.cpp:119-124); the device aura 707698 routes its damage through
  `Creature::CalculateMinMaxDamage` (StatSystem.cpp:1286-1340, 1547-1552), which multiplies the weapon and the attack
  power term by the attack time (2000 ms: creature_template 500481 BaseAttackTime 0 loads as BASE_ATTACK_TIME,
  ObjectMgr.cpp:1302-1303; DamageModifier 1, BaseVariance 1).
- The harness reads a creature's attack power, attack time and weapon minimum (`owned_creature_*`), not its maximum.
- No step summoned a pet once before the arms of a script hit.

## Options

1. Read the maximum through a new harness metric: a CoAGameplayTest.cpp change (G-39, owner go).
2. Model the range from the server formula with the measured attack power and attack time, and keep the measured
   weapon minimum as a witness that the formula holds (flat and percent damage modifiers absent).
3. Leave 403 a gap.

## Decision

Option 2: an optional `creature_weapon` entry key (`script_hit_creature.py`, `hits.creature_normalized_value_model`)
and `setup_casts` cast once before the control arm. A witness mismatch over 0.01, a physical strike or a creature
weapon outside `normalized_value` is unmodelled. Entries without the keys generate the same steps, rules and records.

## Consequences

- Diagnostic 2026-12-06: device attack power 121 = int(0.4 x 236 + 0.4 x 68), weapon minimum 137.2857 = (60 + 121/14)
  x 2.0, as modelled.
- Prove f1 (2026-12-06): 184.32 over 25 hits and 185.74 over 31 hits against the model mean 191.0 ((137 + 197) / 2 +
  24), ok in both runs; the control arm counted 0 hits. All three readings (with the diagnostic's 188.9 over 9) sit
  1-3.5% under the model mean, inside the 99% interval; no unmodelled factor was found.
- The tooltip says Physical; the DBC school is Fire, which the model and the dummy's resistance read follow.
- Seeded tests and mutants in `test_script_hit_creature.py` (run from `test_behaviours.py`).
