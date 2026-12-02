# 1486. A proc chance modifier can be cast for real

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-01
- Rulings: guide 3.4 (a harness-set aura is never the subject), ADR 0586 (chance modifiers)

## Context

Noxious Empowerment 804964 (Venomancer, claim 436.0): "Enrage for $d, increasing your chance to trigger Venoms by
$s1%". Its Effect[0] is a flat SPELLMOD_CHANCE_OF_SUCCESS (aura 107, MiscValue 18, 50) on SpellFamilyFlags[2] of the
Venoms, so the core ProcChance roll of an active Venom (Blight Venom 805776, 30%) rises to 80% for 12 s. `chance_modifiers`
(ADR 0586) learns a passive modifier; for a modifier held while active it needs `attempt_auras`, which would set the
subject itself by harness (wave c5-B4).

## Decision

An opt-in `procs` key `modifier_casts` (`{"spell", "power", "source"}`, a `cast` trigger without `critical_trials`) names
one of the entry's `chance_modifiers` that is an active spell with a duration. It is still learned with the aura (never
in the baseline) and is cast for real at the caster (cooldown reset, `power`, its CasterAuraSpell) before the first
attempt of each part and before each block of attempts its duration covers (duration less 1500 ms less its cast wait,
over the attempt spacing). After every block an assert reads its aura on the caster. The plan budgets the casts. The
expected chance stays the aura's chance plus the modifier's token.

## Consequences

- Absent, the attempts are unchanged; finished classes regenerate byte-identically.
- Exploratory run 20261201-084635: 246 of 307 and 241 of 307 trigger casts procced (80.1%, 78.5%) with 804964 cast
  every six Venom Fang casts and held through every block.
- Tests: `test_proc_held.py`.
