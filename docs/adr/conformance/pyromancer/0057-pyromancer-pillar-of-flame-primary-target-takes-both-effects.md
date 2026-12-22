# 0057. Pyromancer Pillar of Flame primary target takes both effects

- Status: accepted
- Date: 2026-12-19
- Reverses: commit `f146be6c4a` (#7802)

## Context

Pillar of Flame (`805496`, ranks `807406`–`807410`) has two `SPELL_EFFECT_SCHOOL_DAMAGE` entries in `Spell.dbc`
(`/srv/coa/server-data/dbc`):

- `EFFECT_0` (`TARGET_UNIT_TARGET_ENEMY`): `bp=122+d20, ppl=0.7232` plus `0.3124 * SP` at rank `807410`.
- `EFFECT_1` (`TARGET_UNIT_DEST_AREA_ENEMY`): `bp=630+d157, ppl=1.3259` plus `0.34364 * SP` at rank `807410`.

Commit `f146be6c4a` (#7802) added `spell_ascension_pyromancer_pillar_of_flame::FilterPrimaryTarget` to strip the
primary target from `EFFECT_1`, assuming the primary target was double-dipped by the splash. That left the primary
target with only `EFFECT_0`, cutting its damage by ~70% compared to nearby splash targets (`309–374` on the primary
target vs `896–1,294` non-critical on nearby adds in server boss logs).

Archived Ascension Live logs show 65 Pillar of Flame casts (no double-hit on any target across all 65 casts):
single-target boss hits land at `883–1,025` non-critical (`807410`), and multi-target clusters hit the primary
target for `876–990` vs `687–830` on nearby targets (`2–9` targets) and `566–609` vs `354–488` (`18–33` targets).
On live, the primary target receives `EFFECT_0 + EFFECT_1` summed into a single `SPELL_DAMAGE` event.

## Options

- Keep `FilterPrimaryTarget`: contradicts Ascension Live data and leaves Pillar of Flame primary target damage
  ~70% below live and below its own splash hit.
- Remove `FilterPrimaryTarget` hook registration in `spell_ascension_pyromancer_pillar_of_flame` while keeping the
  script class registration empty so existing `spell_script_names` SQL rows stay valid with no SQL migration.
  `Spell::AddUnitTarget` merges `EFFECT_0` and `EFFECT_1` into a single `TargetInfo`, and `Spell::EffectSchoolDMG`
  sums `m_damage += damage`, emitting one combined `SPELL_DAMAGE` hit on the primary target and `EFFECT_1` alone on
  nearby enemies.

## Decision

The second option. Remove `FilterPrimaryTarget` from `spell_ascension_pyromancer_pillar_of_flame` and keep an empty
`Register()`.

Regression: `scenarios/pyromancer-pillar-flame-primary-splash-7802.json` verifies the primary target takes exactly
one `SPELL_DAMAGE` event, the nearby enemy takes the splash, and the primary target hit exceeds the splash hit.

## Consequences

- `pyromancer.json` `807410` `primary_sp0` and `primary_sp1000` measure `EFFECT_0 + EFFECT_1` instead of `EFFECT_0`
  alone; their recorded expectations and class snapshot digest are updated.
- No engine file and no SQL change.
