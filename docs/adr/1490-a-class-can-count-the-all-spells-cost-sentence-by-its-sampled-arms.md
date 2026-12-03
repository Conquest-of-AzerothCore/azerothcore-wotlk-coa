# 1490. A class can count the all-spells cost sentence by its sampled arms

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-01
- Amends: [ADR 1194](1194-an-opted-in-use-time-read-proves-its-claim-with-its-named-arms.md) (the plain-sentence
  exemption of the use-time gate) and the `mana_regen_interrupted` promise words of `coverage.STATE_PROMISES`
- Decided by: Venomancer mentor decision D-22 (4)

## Context

Venomancy Expert 706027: "Reduces the cost of all spells and abilities by $s1%." Effect[0] aura 72
SPELL_AURA_MOD_POWER_COST_SCHOOL_PCT, MiscValue 127, BasePoints -6 + 1 = -5. `AuraEffect::HandleModPowerCostPCT` adds
-0.05 to `UNIT_FIELD_POWER_COST_MULTIPLIER` for every school, and `SpellInfo::CalcPowerCost` applies that multiplier to
every power type, truncating `int32(cost x (1 + multiplier))`.

ADR 1194 counts an opted-in `spell_power_cost` read as behaviour only with a zero-gain arm, unless the sentence is the
plain "Reduces the cast time of <Name> by $s1%.", and left the cost form to a separate decision. An unconditional
"all spells" sentence has no honest zero arm: only a free spell or another unit's spell would read 0, which proves
nothing about the claim. The claim stayed data although its reads are real use-time reads.

Hallucinogenic Venom 560188, "Allows $s1% of your mana to regenerate while in combat.", reads
`mana_regen_interrupted` with a learned contrast (0.50 with the passive, 0 without), but the promise words
`mana regenerat\w*` do not match "mana to regenerate".

## Options

- Extend the exemption for every class. Rejected: it would move the evidence of finished classes without their review.
- Keep the claim as data. Rejected by D-22: a working behaviour read exists (guide 2, 11.1).
- An opt-in class key. Chosen.

## Decision

- Class key `use_time_plain_cost` (boolean, default false, `metric_delta_options/use_time_contrast.py`
  `plain_cost_class`). With it, an opted-in `spell_power_cost` entry carries `plain_cost: true` in its
  `use_time_contrast` model, hence in its verdict detail; the generated scenario does not change.
- `coverage.use_time_partners_hold` also accepts, without a zero arm, the sentence
  "Reduces the cost of all spells and abilities by $s1%." (`PLAIN_COST_SENTENCE`) when the judged verdict carries
  `plain_cost` and reads `spell_power_cost`. Every other condition of ADR 1194 holds: every named arm conformant,
  learned, opted in, judged on its declared gain, measured inside a band narrower than half the smallest non-zero gain.
- The arms sample each power type the class spends (reviewed, as the arms of ADR 1194 are).
- `mana_regen_interrupted` promise words become `mana regenerat\w*|mana to regenerate` (additive).

## Consequences

- Venomancer (29) sets the key: 706027 `cost_mana` (Serpent's Fang 552783, Mana), `cost_energy` (Venom Fang 502903,
  Energy, 35 to 33) and `cost_rage` (Chitin Rush 803570, Rage, 150 to 142), each the engine's truncated -5%.
- Finished classes set no key and no ledger clause of theirs contains "mana to regenerate"; their generated scenarios
  regenerate byte-identically.
- Tests: `test_coverage.py` `PlainCostClassKeyTest` (three arms with the key, without it, another cost sentence, a
  cast-time read, a missing arm, a mutant without the sentence) and `ManaRegenPromiseTest`;
  `metric_delta_options/test_use_time_contrast.py` (the key marks a cost read only, the scenario is unchanged, the key
  is a boolean).
- The Hallucinogenic Venom "while in combat" sense stays an owner question (Q-v-11); the words only let the measured
  read be judged.
