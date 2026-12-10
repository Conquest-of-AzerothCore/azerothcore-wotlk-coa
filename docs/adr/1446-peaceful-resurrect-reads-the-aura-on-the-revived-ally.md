# ADR 1446 — Peaceful resurrect reads the aura on the revived ally

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02

## Context

- Celestial Awakening 803617 (Starcaller) resurrects a dead ally (effect 0, `SPELL_EFFECT_RESURRECT_NEW` 113) and
  gives it `$s2%` mana regeneration (effect 1, aura 110 at `TARGET_UNIT_TARGET_ALLY`). The value scenario casts it at
  a dead ally and never answers the offer, so `803617 aura_amount e1 #1` reads 0: the fixture, not the server.
- `peaceful_resurrect` (ADR 1022) already accepts the offer and reads alive, health and mana, never an aura.
- Finished classes use the kind (Witch Doctor, Cultist, Primalist, Sun Cleric, Bloodmage); their generation must not
  change.

## Decision

- `peaceful_resurrect` takes an `aura` claim with an entry-level `aura_effect`. After the accepted out-of-combat
  resurrection it reads `aura` and `aura_amount` of the spell on the ally (caster the caster), expected 1 and the
  effect's `Spell.dbc` points at the class level, judged exactly with the control, the cast and alive readings.
- Generation refuses an effect that is not an aura application on a friendly target, rolled points, a claim without
  the field or the field without the claim.

## Consequences

- An entry without the claim is byte-identical; the source stage regenerates the finished classes against their
  digests.
- Whether an aura applied by the resurrection cast survives the acceptance is the server's answer: a 0 alerts.
- The remaining duration is not judged.
- Tests: `kinds/test_peaceful_resurrect.PeacefulResurrectAuraTests`.
