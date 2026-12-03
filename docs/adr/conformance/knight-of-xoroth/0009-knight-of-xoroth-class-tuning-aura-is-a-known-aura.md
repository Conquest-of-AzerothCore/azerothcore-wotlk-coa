# 0009. The Knight of Xoroth class tuning aura 887005 is a known aura

- Status: accepted (mentor M-6-A1, 2026-12-02)
- Date: 2026-12-03

## Context

Every Knight of Xoroth damage read against the dummy came out at 0.8 of the tooltip formula: the C0 `hit_mean` alerts
of 804169, 503365, 501505, 501518, 804702 and 560668 read 0.797 to 0.803, the 804169 periodic total 0.798, and the
probe 1000 read 800. ADR 1504 recorded the Shieldgore 0.8 as untraced.

`Unit::SpellPctDamageModsDone` and `Unit::MeleeDamageBonusDone` start from
`GetAscensionNormalTuningDamageMultiplier`, which multiplies every `SPELL_AURA_ASCENSION_MOD_PVE_DAMAGE_DONE_PCT`
(aura 341) of the class tuning ids against a non-player victim. `AscensionClassTuningData.h` lists 887005 for
class 17. Spell.dbc (`/srv/coa/server-data/dbc`, sha256 `4e4ed9ba`) 887005 "CoA Aura - Knight of Xoroth Class":
Effect[0] aura 341, MiscValue 127 (all schools), BasePoints -1 (0 after the +1), RealPointsPerLevel -0.4,
BaseLevel 10, MaxLevel 60: at level 60, 0 - 0.4 x (60 - 10) = -20%, a factor of 0.80. Effect[1] (aura 87) and
Effect[2] (aura 136, healing done) carry 0. The spec auras 887037, 887038 and 887039 follow the active specialization
and are absent on the reference character.

The Templar precedent (ADR 0011, 887007) lists its class aura in `known_auras` so that `known_modifiers` folds it into
hit means and periodic totals. The Knight class file had `known_auras: []`.

## Decision

The class file lists `known_auras: [887005]` and `probe_auras: [887037, 887038, 887039]`. Absolute damage amounts
are judged as the tooltip formula x 0.80; ratios and slopes are unaffected. This is intended server tuning, not a
defect, and ADR 1504's "untraced" 0.8 is the same aura.

## Consequences

- Every generated class 17 scenario reads the four auras (manifest and scenarios change only by these asserts).
- Focused counted pair `t5-1` (30 hit and periodic scenarios, two runs, build `62fcc2ef`): 804169, 503365, 501505,
  501518, 804702, 560668 hit means and the 804169 periodic total read ok in both runs (887005 present in 30 of 30
  runs, 887037-887039 in 0 of 30). Claims 53, 224, 246, 312, 325 and 370 take the `hit_mean` label.
- The other C0 `hit_mean` alerts remain once 0.8 is folded: 524897 about 1.98, 573448 about 1.50 and 803900 about
  1.40 of the model mean. They are left to the claim lots.
