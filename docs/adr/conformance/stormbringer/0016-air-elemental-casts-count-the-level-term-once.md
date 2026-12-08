# 0016. The Air Elemental's Flurry and Skyfall casts count the level term once

- Status: accepted
- Date: 2026-12-08
- Mentor decision: M-15 (F-33), confirmed defect, no owner card

## Context

Flurry 707543 says "Command your Air Elemental, causing its next instance of damage to unleash a flurry of air on your
target, dealing ${($807555d*1000/$807555T1)*($807555m1+$807555ppl1+$spn*.2)} Nature damage over $807555d,". In
Spell.dbc, 807555 Effect[0] is PERIODIC_DAMAGE every 3000 ms for 21000 ms, BasePoints 58 + DieSides 1 and 2.5 points
per level above SpellLevel 40: 109 a tick at level 60. The Air Elemental's Invigoration proc
(`aura_ascension_air_invigoration::Invigorate`, `AscensionStormbringerPet.cpp`) has the pet cast 807555, and since
ADR 0013's amendment the Skyfall strike 807133 (2667 + 1, 15 per level above 59: 2683 at level 60), with
`SPELLVALUE_BASE_POINT0` = Effect[0] `CalcValue(owner)` + the owner's spell-power term. `Spell::SetSpellValue` stores
that value minus the die (`CalcBaseValue`), and `SpellEffectInfo::CalcValue(pet, bp)` adds the per-level term and the
die again, so both casts counted the level term twice. Measured before the change (fixture gear's PvE power 1.019):
Flurry ticks of 162 = floor(159 x 1.019) at 0 spell power (lot P p09 and a lane F probe), against 109 by the DBC; the
Skyfall strike 3573 = floor(floor(2698 x 1.30) x 1.019) with Invigoration at 10 stacks, against 2683 by the DBC.

## Options

- Pass `CalcValue(owner)` minus the pet's level term: two level readings for one amount.
- Pass the amount before the caster's level (`CalcValue()` without a caster: BasePoints + die) plus the spell-power
  term, and let the engine add the level term of the casting pet once, as it does for any cast.

## Decision

Both branches of `Invigorate` pass `AmountBeforeCasterLevel(spell)` (Effect[0] `CalcValue()` without a caster) plus the
owner's spell-power term (Nature x 0.2 for Flurry, Arcane x 1 for Skyfall). The engine adds the level term of the pet,
which is summoned at its owner's level, once.

## Consequences

- Flurry ticks 111 at 0 spell power (109 x 1.019) and 4225 at 20000; Skyfall strikes 3553 at 0 and 30047 at 20000
  spell power (Invigoration at 10, crits excluded). Measured by lane F round 12.
- The Flurry ticks carry a small residue of about 0.0019 per point of the owner's spell power (3 / 9 / 38 a tick at
  1000 / 5000 / 20000, linear): about +1% of the `$spn*.2` slope, inside the 5% tolerance. Its source is one stack of
  Invigoration on the pet (see the amendment); there is no pet-side spell-power term.
- Regression: class file `707543 dot_sp0` / `dot_sp20000` and `804830 strike_sp0` / `strike_sp20000` re-banded to the
  new reads, the spell-power arm of scenario `stormbringer-skyfall-strike`, and scenario
  `stormbringer-flurry-dot-level-term` (7 ticks of 111, then 2219 at +1000 spell power).
- ADR 0013's amendment carries a correction: the strike's base did not move from the pet's level to the owner's; the
  amendment counted the level term twice.

## Amendment (2026-12-08, ADR 0018)

The Flurry route also lands the curse 807464 on the target, and its Magic damage taken modifier counts on the DoT
ticks: the reads above (111, 4225, 2219 at +1000) carry the curse's DBC -2%. Under ADR 0018 (+2%) the same ticks read
116 and 4398 (812 / 30786, 2310 at +1000), a ratio of 1.02 / 0.98. "111 = 109 x 1.019" was therefore a coincidence of
rounding. The spell-power residue is traced (mentor M-16b-1): `Invigorate` casts Generate Invigoration 500348 before
the DoT, and its trigger Invigoration 680918 (aura 79, misc 126, BasePoints 2 + 1 = +3% a stack) is on the pet when the
DoT snapshots, one stack after a cleared start. A tick is floor(floor(floor((109 + 0.2 x SP) x 1.03) x 1.019) x c),
1.019 the fixture gear's PvE power and c the curse (0.98 before ADR 0018, 1.02 after): 111 / 317 / 1139 / 4225 and
116 / 330 / 4398 at 0 / 1000 / 5000 / 20000 Nature spell power, every stored read to the point; with the pre-fix base
159 the same formula gives 162 and 4276. The base is the DBC's 109.
