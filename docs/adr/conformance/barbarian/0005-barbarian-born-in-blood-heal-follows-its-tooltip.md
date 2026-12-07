# 0005. Barbarian Born in Blood heal follows its tooltip

- Status: accepted
- Date: 2026-12-07
- Mentor decision: M-2-1 (fix F-bb-4, 2026-12-07)

## Context

Born in Blood `560521` says "Battle fuels your vitality, restoring `${($d*1000/$T1)*($m1+$AP*0.05)}` health and
`$o2` Energy over `$d`." Eight Barbarian spells grant it (`560205`, `560883`, `705202`, `707389`, `712468`, `800943`,
`801549`, `803814`); `AscensionBarbarianCompletion.cpp` and `AscensionBarbarianEvents.cpp` cast it. In the server
Spell.dbc, Effect[0] is `SPELL_AURA_PERIODIC_HEAL` with BasePoints 4, DieSides 1, RealPointsPerLevel 0.5, BaseLevel
and SpellLevel 10, amplitude 1000 and a 4000 ms duration; no `spell_bonus_data` row names it.

Conformance lot H2 measured 30 per tick (120 per application) for a level 60 Barbarian at melee attack power 379 and
at 1180: the heal was the per-level value alone, and the `$AP*0.05` term was not delivered. Issue #14478 reports a heal
that does not keep up with the character. Combat logs from live (M-2-1) show 98.6% of 86,779 ticks above 30.

## Options

- Keep the heal flat and change the tooltip.
- Add the attack power term the tooltip states.

## Decision

`barbarian_scaling::ModifySpellEffectBaseValue` adds `0.05 x` melee attack power to Effect[0] of `560521`, through the
class's `StatTermReader` like the neighbouring stat terms. `SpellEffectInfo::CalcValue` calls the hook once per
application, before `AuraEffect::CalculateAmount` multiplies the amount by the stack count, so the term is truncated
with the base and doubles with the second stack Bloody Fighter `570235` allows. The Brutal Form term (`705235`,
`0.1 x` Agility) is unchanged.

## Consequences

- Per tick the heal is `int(flat + 0.05 x AP)`; at AP 379 and 1180 the two differ by 41 per tick, 164 per
  application.
- The Energy half (3 per tick, 12 per application) is unchanged.
- Only Barbarian code casts `560521`, and the hook returns for any other class.
- Scenario `barbarian-born-in-blood-heal-attack-power-14478` asserts the attack power difference, the unchanged Energy
  and the stack doubling.
- Out of scope, observations only: the aura tooltip `$o1` shows the flat part alone; battleground stat-term scaling
  of converted spells (watch list C-3) applies through `StatTermReader` as for the other Barbarian stat terms.

## Flat part

- Owner ruling: Q-bb-4 A (O-h, 2026-12-07)

The tooltip shows `$m1` as 5: BasePoints 4 plus DieSides 1, with no per-level points
([ADR 0014](../../0014-level-scaled-tooltip-values-use-the-skill-rank.md)). `SpellEffectInfo::CalcValue` added
`0.5 x (60 - 10) = 25` at level 60, so the flat part was 30. Following the displayed-value rulings O-37, Cultist
Q-cu-19 ([ADR 0027](../cultist/0027-horrific-revelation-follows-displayed-base-heal.md)) and Primalist OD-06/OD-08,
the owner chose the tooltip: `ApplyContracts` sets `RealPointsPerLevel` of Effect[0] of `560521` to 0. This part is a
separate commit so it can be reverted alone.

- Per tick the heal is `int(5 + 0.05 x AP)`: 92 per application at AP 379 (95.8 before truncation) and 256 at AP 1180,
  against 120 for both before the fix.
- The scenario also asserts these two totals.
