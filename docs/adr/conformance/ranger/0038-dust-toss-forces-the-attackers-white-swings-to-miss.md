# 0038. Dust Toss forces the dusted attacker's white swings to miss

- Status: accepted (mentor decision M-r35, G-38 derivation from the Witch Hunter ADR 0022 ruling)
- Date: 2026-11-29

## Context

Dust Toss `807820` (server Spell.dbc 4e4ed9ba): "Generates 1 Advantage. Throw dust in an enemy's eyes, reducing their
chance to hit by 100% and dazing them for $d." Effect[0] is aura 333 `SPELL_AURA_ASCENSION_MOD_HIT_CHANCE_ALL_PCT` with
BasePoints -1001 and DieSides 1, so -1000, on a 4000 ms aura (DurationIndex 35).

`AuraEffect::HandleAscensionModHitChanceAll` reaches `HandleModHitChance`, which on a creature adds the amount to
`m_modMeleeHitChance`. `Unit::MeleeSpellMissChance` subtracts it, then clamps the miss chance to 0..60%
(`Unit.cpp:17005`, stock AzerothCore).

Measured before the change (tool17 prove-02, counted pair 20261128-043718 / -043800, worldserver 74035d08): one
stationary attacker meleeing the caster missed 6/181 and 8/181 swings without the aura (3.3%, 4.4%) and 116/203 and
128/201 with Dust Toss held (57.1%, 63.7%; 99% intervals 48.2-66.1 and 54.9-72.4) against the stated 100%. Alert in both
runs. The cause is the stock clamp, not Ranger code. Witch Hunter ADR 0022 met the same aura 333 at -100 and the same
clamp (58.8%).

## Options

- (a) Force the miss in a Ranger `OnBeforeRollMeleeOutcomeAgainst` override, which runs after the clamp, for an attacker
  that carries `807820` (chosen). Same route as Witch Hunter ADR 0022 option (a), approved by mentor D-373 and
  validated by the owner as built (O-35).
- (b) Lift or bypass the clamp in `Unit::MeleeSpellMissChance`: a shared engine edit that reaches the 26 effects at
  -100 or below of aura 333 and aura 54 in the server Spell.dbc, in every class. Rejected.
- (c) An id gate inside `Unit.cpp`, as Witch Doctor ADR 0025: an engine-file edit. Rejected.
- (d) Keep the stock clamp: the tooltip's "100%" stays false at about 60%. Rejected.

## Decision

`ranger_dust_toss_miss::OnBeforeRollMeleeOutcomeAgainst` (`src/server/coa/AscensionRangerSecondary.cpp`, a `UnitScript`
registered for `UNITHOOK_ON_BEFORE_ROLL_MELEE_OUTCOME_AGAINST`) sets the miss chance to 10001 when the attacker carries
`807820`. A miss needs `roll < miss` against the inclusive `urand(0, 10000)` of `Unit::RollMeleeOutcomeAgainst`, so
10001 holds against every roll. No caster check, as in ADR 0022: `807820` comes only from the Ranger spell. The aura is
not consumed: Dust Toss lasts its full 4000 ms. No SQL: a `UnitScript` needs no `spell_script_names` row. No engine
file.

## Consequences

- An enemy carrying Dust Toss misses every white swing for the aura's duration.
- Scope is white swings only: the hook is reached only by `Unit::RollMeleeOutcomeAgainst` (`Unit.cpp:3300-3341`).
  Melee and ranged special attacks of a holder still meet the 60% clamp in `MeleeSpellHitResult`, and spells keep the
  stock 1% hit floor (about 99% misses). Both are unmeasured observations, not changed here; a later entry that
  measures special attacks near 60% is a second fix note on the Witch Hunter ADR 0022 amendment route.
- Hook order: CoA scripts register before module scripts, so the mod-skinpeelerquest Vaelthara hook, which sets her own
  miss chance, still overrides this one for that boss. No module is changed.
- Other aura 333 and aura 54 spells keep the stock clamp (no cross-class effect).
- Regression: class file entry `807820 attacker_miss` (kind `attacker_miss_share`, full reduction, one attacker, two
  parts, control arm without the cast) reads ok in both runs of prove n416-01 (runs 20261129-100734 and
  20261129-100914, build `e2932a3d3f74+`, worldserver e5079266): 100.0% of 207 and 206 treatment swings missed against
  expected 100 (band 5), control 4.4% in both. The other eight Dust Toss labels read ok in both runs.

## References searched

- Combat logs (coa-history spell 807820): 4 casts in 4 logs. Log 2026-08-25-21.53.55: the dusted Anvilrage Footman
  swung 3 times during the 4.3 s aura, all missed; log 2026-08-04-15.08.00: a dusted Arcane Bolt missed. 3 of 3 cannot
  separate 100% from 60%; consistent, not discriminating.
