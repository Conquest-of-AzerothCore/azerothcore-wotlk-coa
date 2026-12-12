# 0017. Burning means any harmful Fire periodic aura (owner Q-kx-2 a)

- Status: accepted (owner ruling Q-kx-2 a, 2026-12-03; mentor M-12-A2)
- Date: 2026-12-03

## Context

Claim 8: Seething Strikes `300375`, "Increases the damage of $?s800710[Brimstone Bludgeon][Sever] by $s1% against
Burning targets" ($s1 = 30). The class contract dummies 300375, and the Xoroth `Factor` applied the bonus only when the
target held aura state 30 (`target->HasAuraState(AuraStateType(30), info, player)`). No data or code sets that state, so
the bonus never applied. The Knight's Inferno Blast ranks (`805697`, `807899`) use the same Burning condition through
the engine (class ADR 0024).

## Options

- A target is Burning only while it holds one of the Knight's own Fire damage-over-time auras.
- A target is Burning while it holds any harmful Fire aura with SPELL_AURA_PERIODIC_DAMAGE or SPELL_AURA_PERIODIC_LEECH,
  from any caster.

## Decision

The owner chose any harmful Fire periodic aura from any caster (Q-kx-2 a). `AscensionXoroth::Burning(Unit const*)`
returns true when one of the unit's applied auras is negative, has the Fire school and carries
SPELL_AURA_PERIODIC_DAMAGE or SPELL_AURA_PERIODIC_LEECH. It is a copy of the Starcaller predicate, not a link to it,
under the no-cross-class-links rule. `Factor` uses it in place of the aura-state test for Seething Strikes.

## Consequences

- Sever deals 30% more against a Burning target with 300375 known. `Sever()` covers the Sever chain (500904) and
  Brimstone Bludgeon (520005), so the `$?s800710` branch is covered: with 800710 known Sever is replaced by Brimstone
  Bludgeon, which then receives the bonus.
- Regressions: `300375 behaviour_hit_ratio burning_own` (the Knight's Smolder 805701 on the dummy) and
  `burning_foreign` (Flickering Flames 53504 cast by the dummy on itself through Darting Flames 53496), each against a
  control with Shadow Word: Pain 589 (a non-Fire periodic aura): ratio 1.30.
- Class ADR 0024 cites this definition.
