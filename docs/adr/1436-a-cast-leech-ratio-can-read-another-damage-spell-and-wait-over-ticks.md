# 1436. A cast leech ratio can read another damage spell and wait over ticks

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, under mentor batch M-r3 (tool task T1, claims 265 and 254); shared tool change under
  O-12; approved as opt-in with conditions by mentor ruling M-r4-5
- Extends: ADR 0970 (`damage_also_spell`) and ADR 0972 (`prelude_casts`)

## Context

`cast_leech_ratio` reads the cast spell's own `spell_damage_total` and the heal spell's `spell_heal_total` right after
the cast's wait.

- Endbringer 800922 (Reaper claim 265): "For the duration, Dirge will heal you for $801341s1% of its damage dealt."
  Dirge 803839 deals no damage itself (Effect 142 triggers the strike 801311 per hand); each 801311 hit heals through
  Endbringing 520419. A direct 801311 cast dealt 0 (lot B gap G-2), and `damage_also_spell` refuses `prelude_casts`,
  so the real Endbringer cast between the arms could not be combined with a read of the strike.
- Deathwind 502994 (Reaper claim 254): "healing you for ${$e1*100}% of the damage dealt." Its leech is aura 53
  (`SPELL_AURA_PERIODIC_LEECH`, amplitude 2000): the totals read right after the cast were 0 (lot D prove-08,
  unmeasured both runs).

## Options

- Lift the `damage_also_spell` refusal: its added read is summed with the cast spell's, and a control arm would then
  need a second baseline label.
- Opt-in `damage_spell` (the spell whose damage is the damage read, in every arm) and `wait_ms` (a wait after every
  cast, before its reads).

## Decision

`cast_leech_ratio` takes `damage_spell` (default the cast spell) and `wait_ms` (default 0, a whole number of ms).
`damage_spell` replaces only the spell of the damage reads (control and judged); `wait_ms` adds a labelled wait
(`<prefix> ticks`) after every cast's own wait. The judge, its band, the heal-modifier factor and the control rule are
unchanged. Without either field the scenario and its expectation are identical.

### Conditions (mentor ruling M-r4-5)

- Each entry with a `damage_spell` other than the cast spell cites the Spell.dbc link from the cast spell to it.
  Generation enforces it: an effect of the cast spell must name `damage_spell` in `EffectTriggerSpell` (Dirge 803839
  Effect[0] and Effect[1] 142 -> 801311), else the entry is refused, and the contract states the link.
- A zero damage read in either arm makes the entry `unmeasured`. The leech ratio judge already does so: a control
  damage at or below 0, or a judged damage at or below 0 once the control's is taken out.
- The first run of an entry with `wait_ms` counts only when its damage read shows nonzero aura-53 tick damage
  (Deathwind 502994, `SPELL_AURA_PERIODIC_LEECH`).

## Consequences

- Tests (test_behaviours.py, `CastLeechRatioScenarioTests`): the damage spell read in both arms of a prelude with its
  DBC link in the contract, an unlinked damage spell refused, a zero damage read in either arm unmeasured, the wait
  after every cast before its reads (and invalid waits refused), and the unchanged scenario without the fields.
- Finished-class entries set neither field; their generation and snapshot digests do not move.
- Documented in `apps/coa-gameplay-test/conformance/docs/behaviour-scenarios.md` (controlled leech ratios).
