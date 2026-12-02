# 0009. Maiev's Guard strikes inherit the resolved Astral Blade hit

- Status: accepted (mentor M9-2, 2026-12-02)
- Date: 2026-12-02

## Context

Maiev's Guard `707635`: "Critical strikes with Astral Blade now strike 2 additional times, one for $s1% of the damage
dealt and the other for $s2% of the damage dealt." (40% and 20%). `AscensionStarcallerAbilities.cpp` casts `807672`
twice through `Copy()` with 40% and 20% of the critical Astral Blade `805563` damage. Live log 178 shows the copies at
exactly 0.39993 and 0.19980 of the critical hit after its resist, with no further modifier.

The first Astral Blade leaves its +15% debuff (`805563` Effect[1], aura 271 `MOD_DAMAGE_FROM_CASTER`) on the target, and
`Unit::SpellDamageBonusTaken` applied it to the copies: `SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS`, which the
Starcaller contracts set on every copy, is honoured there only for the Barbarian family and three ids. The CoA
mechanism for a copy of a resolved hit is `SpellInfo::AscensionInheritsResolvedAmount`, which the Starcaller never set.
A lane F counted pair on the pre-fix build (forced critical Astral Blade, spell penetration 823764, the increase of
the `807672` damage over the increase of the `805563` damage in the same phase) read 0.68899 in both runs against 0.60.

## Options

- Extend the `SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS` id list in `Unit.cpp` (core code, per spell).
- Set `AscensionInheritsResolvedAmount` on `807672` in the Starcaller contracts, as Ranger Dirty Blades does.

## Decision

`807672` sets `AscensionInheritsResolvedAmount`. The copies skip the taken modifiers, resilience and the battleground
catch-up that the resolved hit already had, and keep their own partial resist.

## Consequences

- The two strikes deal 40% and 20% of the critical Astral Blade damage, 0.60 together.
- Regression: class-file behaviour `707635 behaviour_metric_delta strikes_share` (0.60, tolerance 0.005) with
  `extra_strikes` (2 strikes).
- The other Starcaller copies (`801129`, `805357`, `707759`, `524703`, `804736`) carry the same unhonoured attribute;
  they change only through their own report and regression.
