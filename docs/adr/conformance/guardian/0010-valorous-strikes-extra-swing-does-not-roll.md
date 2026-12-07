# 0010. The Valorous Strikes extra swing does not roll the proc

- Status: accepted (owner Q-gd-12 B, no SQL, 2026-12-04).
- Date: 2026-12-04

## Context

Valorous Strikes `524932`: "Auto attacks now have a $h% chance to strike an additional time and reduce your target's
chance to hit by $572714s1% for $572714d." ProcChance 20. Effect[0] is aura 107 ADD_FLAT_MODIFIER with an empty class
mask (it modifies no spell); Effect[1] is aura 42 PROC_TRIGGER_SPELL `572714`, whose Effect[1] is ADD_EXTRA_ATTACKS.
Live logs hold no event of `524932` or `572714` (186 logs).

The class script `aura_ascension_guardian_event` handles `524932`: its Check accepted every outgoing direct hit and its
aura-level Proc casts `572714`. The stock rule in `AuraEffect::CheckEffectProc` ("extra attack abilities can no longer
chain proc themselves") clears Effect[1] on the extra swing `572714` grants, but the no-op Effect[0] kept the aura
eligible, so the extra swing rolled 20% again. Lane T7 measured 0.250 and 0.252 extra strikes per primary swing (0.20
over every swing, extra ones included), where the stock data predicts 0.20. Upper Hand `802295`, a pure aura-42 proc on
the same engine path, does not chain, and its live logs show extra swings that do not roll (mentor M-5-3).

## Options

- Keep chaining: every swing, extra ones included, rolls (owner option A).
- No chaining in the class script: the Check refuses the swing granted by `572714` (option B).
- No chaining in data: `spell_proc` DisableEffectsMask 1 for `524932` (SQL).

## Decision

The `524932` case of the Check in `AscensionGuardianEvents.cpp` also requires
`owner->GetLastExtraAttackSpell() != 572714`, the same test the stock rule applies to its own trigger. No SQL.

## Consequences

- The extra swing of Valorous Strikes no longer rolls the proc: 0.20 extra strikes per primary swing.
- The test reads only `572714`, as the stock rule does: an extra swing granted by another spell (Upper Hand `802289`)
  may still roll Valorous Strikes, and Valorous Strikes' extra swing may still roll Upper Hand.
- `801774` and `520651` shared the case and are not changed here.
- Regression: class-file proc `524932` (primary-swing reading, less 1 extra attack per proc, expected 0.20), proven
  ok in two runs (0.1984 and 0.2041, about 15950 trials each); Upper Hand `802295` unchanged and still ok (0.2048,
  0.1988).
