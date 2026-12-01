# 1348. An aura an instant cast triggers without travel is timed from the cast

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Rulings: G-39; Ranger lot B gap E; extends ADR 0143

## Context

`expiry.lands_within_its_cast_step` accepted only the cast spell's own aura (cast time 0, Speed 0), so a
`cast_applies_aura` expiry of a triggered aura below about 4.5 s stayed unmodelled: Snatch 803115 triggers the
4000 ms disarm 803123 through Effect[2] `SPELL_EFFECT_TRIGGER_SPELL` (64). `Spell::EffectTriggerSpell` runs only
in the launch modes, and a triggered instant spell without Speed hits in the same update, so the aura lands in the
cast step whatever the cast spell's own Speed.

## Decision

- `lands_within_its_cast_step(records, spell, aura)`: the cast spell is instant; then either the aura is the spell
  (Speed 0, unchanged), or an effect of the spell is `SPELL_EFFECT_TRIGGER_SPELL` naming the aura and the aura spell
  is instant with Speed 0.
- The act-anchored pair (ADR 0143) then applies: Snatch is read 174 ms before and 26 ms after 4000 ms.

## Consequences

- Claim 357 gets a modelled pair. Run 20261127-164340: the disarm read absent right after the cast on dummy entry 36
  (cause not established; the server sets 803123's duration to 803115's at load, `AscensionRangerTalents.cpp:566`).
- Cutthroat 800359's 1000 ms stun 805958 is recognised but still unmodelled: the act-anchored pair needs about
  2.54 s at 25 ms per step.
- The seven finished classes regenerate byte-identical.
- Tests: `test_expiry.TriggeredAuraExpiryTest`, with the +/- 5% shifted end as the seeded mutant. The class sat
  after the file's `unittest.main()` guard when it landed (9c1f2d5564), so the source stage first ran it after
  d35fa4c97f moved it above the guard.
- A verdict resting on this pair is counted only after one run shows the triggered aura present at the
  act-anchored before reading (mentor decision M-r3-5).
