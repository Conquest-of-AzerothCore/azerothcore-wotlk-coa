# 0024. Dispelling Lethargy makes the dispeller Lethargic

- Status: accepted (mentor decision D-22, 2026-12-01)
- Date: 2026-12-01

## Context

Lethargy 804979 (applied by Wilt under Lethargy 573307): "... Dispelling this effect increases the dispeller's resource
costs by $801013s1% for $801013d." Lethargic 801013: Effect[0] aura 72 SPELL_AURA_MOD_POWER_COST_SCHOOL_PCT,
MiscValue 127, amount 100; DurationIndex 28 = 5000 ms; TargetA 6 (enemy). 804979 is Dispel 3 (Disease).

No code cast 801013: no reference in `src/server` or `data/sql`, no script bound to 804979 (rootcause c8 item 3). FX7
built the route first: a real Wilt applies Lethargy to an enemy player, which dispels it with Cure Disease 528 at
itself. On the class-head worldserver (sha256 0dd4cfc2, prove `measure3`, both runs) the dispel was accepted, yet
801013 read 0 on the dispeller and its Cure Disease cost stayed 182.

## Options

- Add `AfterDispel` to `aura_ascension_venomancer_lifecycle`. Rejected: binding 804979 to the lifecycle script would
  also run its apply, remove, amount and periodic hooks on Lethargy.
- A dedicated Venomancer AuraScript with only `AfterDispel`. Chosen: the Witch Doctor pattern
  (`AscensionWitchDoctorAuras.cpp`, `Cast(player, dispel->GetDispeller(), Misery)`), written as Venomancer code.

## Decision

- `aura_ascension_venomancer_lethargy` (`AscensionVenomancerAuras.cpp`): after a dispel of Lethargy, the Venomancer
  who applied it casts Lethargic 801013 (triggered) at the dispeller when the dispeller is a valid attack target, so a
  friendly cleanse lands nothing, as 801013's enemy target requires.
- `rev_20261201_32_venomancer_lethargy_dispel.sql` binds it to 804979 in `spell_script_names` (standing SQL
  authorization O-3 for binding rows).

## Consequences

- Regressions (spell 573307): `dispel_lethargic` (801013 from the caster on the dispeller: 0 before the learn,
  1 after), `dispel_cost` (the dispeller's Cure Disease cost 182 to 364, gain +182, tolerance 0) and its zero arm
  `dispel_cost_control` (Lethargy kept, no dispel: 182 to 182), judged together by `use_time_contrast` (ADR 1194).
- Reruns: every 573307 entry (applies, enemy_applies, enemy_hit, enemy_spell_hit), since Lethargy gains a script.
- Gameplay change: an enemy who dispels Lethargy pays twice the resource cost for 5 s.
