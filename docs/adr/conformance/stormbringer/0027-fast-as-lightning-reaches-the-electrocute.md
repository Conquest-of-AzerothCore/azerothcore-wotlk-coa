# 0027. Fast as Lightning reaches the Electrocute that uses up Electrocutioner

- Status: accepted
- Date: 2026-12-08
- Mentor decision: M-5-1 (F-11), confirmed defect, no owner card

## Context

Fast as Lightning 570057 says "$s1% increased damage" (20). In the DBC, 570057 Effect[0] is a flat modifier on
SPELLMOD_EFFECT3 (+20) masked on Electrocutioner 804592, whose Effect[2] is a percent SPELLMOD_DAMAGE on Electrocute
501428: the buff carries +20% Electrocute damage while it is up.

`stormbringer_talent_casts::OnSpellBeforeEffects` (added by #11288) removed 804592 in `Spell::cast` before
`HandleLaunchPhase`, where the school damage and its SPELLMOD_DAMAGE are computed. The modifier was gone before it was
read: lot L measured an Electrocute landed-hit ratio of 0.9988 / 1.0015 against 1.20, with a real 804592 cast in both
arms. The merged scenario `stormbringer-fast-as-lightning` read only `spell_modifier` with a harness aura and stayed
green.

## Options

- Remove 804592 at `OnSpellCast`: Electrocute is immediate (DBC Speed 0), so `OnSpellCast` runs after the hits and
  after the same cast's Electrocutioner roll, which would eat a buff granted by that hit.
- Mark the cast in `OnSpellBeforeEffects` and remove the buff at the cast's first `OnSpellHitResult`, before the
  Electrocutioner roll, with `OnSpellCast` as the path for a cast that hits nothing.

## Decision

The second option (`AscensionStormbringerTalents.cpp`): `OnSpellBeforeEffects` sets the script value of 804592 to
pending when the buff is held; `ConsumeElectrocutioner` removes 804592 at the first `OnSpellHitResult` or at
`OnSpellCast`, whichever comes first. No engine file.

## Consequences

- The buff is present through the launch phase and still used up by the cast; a buff granted by the same hit
  survives. The Never Strikes Twice? recast is cast before the removal (F-15, `405e17dc2f`, after this ADR's
  change) and takes the same +20%; see ADR 0015.
- Scenario `stormbringer-fast-as-lightning` gained a landed-hit step: 8 real 804592 + Electrocute casts per arm,
  ratio 1.1965 in a 1.14..1.26 band. The class file's `570057 electrocute_dmg` (hit_ratio 1.20) proves the same.
  `stormbringer-electrocutioner-consumed` and `stormbringer-electrocutioner-reset-keeps-gcd` stay green. Commit
  `394f9981b0`.
