# 1349. spell_bonus_data terms are modelled on a fixed effect_value read

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Rulings: G-39; Ranger c1 triage C1; extends ADR 0679 and 0688

## Context

ADR 0679 adds a `spell_bonus_data` row's terms to each rolled `CalcValue` read (`compare.judge_roll`). A fixed-die
token (`DieSides` 0 or 1) with a power term was judged on the bare read: Viper's Bite 803106 (`${$803106m1+
$803106ppl1+$AP*.25}`, row ap_bonus 0.25, effect `SCHOOL_DAMAGE`) read 600 against 672.75.

## Decision

- `compare.judge_token`, fixed path of an `effect_value` token without ticks: `modelled_bonus` as on the rolled path.
  Terms: the read plus `terms.total` is judged (`deterministic`, or the per-level judge), `detail['bonus_data']`
  set. `NotModelled` (another effect type, a periodic row, a family coefficient modifier, unreadable table):
  `not_measured` with the reason. No row or no terms: unchanged.
- The clause-ledger rule of ADR 0683/0686 applies unchanged: a claim matched to a modelled bonus verdict needs a
  conformant applied hit among its labels.

## Consequences

- Run 20261127-165716: 803104 `effect_value 803106e0 #2` ok (600 + 72 vs 672.75); 806359 `effect_value 560808e0 #2`
  not_measured (560808 is a heal, effect 10, outside the modelled direct-damage path).
- A scan of the seven finished classes' generated manifests found no fixed-die power-term token with a bonus row, so
  their verdicts cannot change; their snapshots stay green (generation untouched).
- Tests: `test_compare` (`test_a_fixed_read_plus_the_bonus_data_terms_is_ok`, the no-row/zero-row/lowered-read
  alerts as mutants, the heal effect not measured).
- Pre-extension verdict: the baseline run 20261127-161254 (Ranger c0b, build 1c5cf3880b, Spell.dbc 4e4ed9ba) judged
  `803104 effect_value 803106e0 #2` alert (600 against 672.75).
- The compare output is outside the snapshot digests: the finished classes' archived verdict sets are re-audited
  with this rule (guide 14.5) before the PR.
