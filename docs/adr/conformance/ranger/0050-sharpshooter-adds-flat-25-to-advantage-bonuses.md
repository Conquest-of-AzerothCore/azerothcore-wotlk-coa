# 0050. Sharpshooter adds flat +25 to Advantage bonuses (except Quills targets)

- Status: accepted (supersedes ADR 0042 relative scaling; retains Q-r22-3 `quills_one`)
- Date: 2026-12-20

## Context

ADR 0042 replaced Sharpshooter `582855`'s flat `+25` modifier (`SPELL_AURA_ADD_FLAT_MODIFIER`, `SPELLMOD_ALL_EFFECTS`,
BasePoints `24` + DieSides `1` = `25`) with a relative `+25%` multiplier on percentage effects of Advantage `804329`
and its companions `801429` and `801700` (while keeping Quills extra targets `801429` `EFFECT_1` at `+1` per stack and
duration effects at `+25 ms` per stack).

An audit of 82 live Ascension Archery combat logs (`coa-log-history`) comparing damage ratios across Advantage stack
counts disproves the relative scaling model and matches the stock DBC flat `+25` per stack bonus:

| Spell | Stack ratio | Live median | Flat `+25` predicted | Relative `+25%` (ADR 0042) |
|---|---|---|---|---|
| Incendiary Shot `524870` | `stk=3 / stk=5` (`n=13`) | `0.693` | `0.723` | `0.778` |
| Incendiary Shot `524870` | `stk=2 / stk=5` | `0.608` | `0.585` | `0.667` |
| Precision Shot `572113` | `stk=2 / stk=5` (`n=5`) | `0.538` | `0.541` | `0.571` |

Two other Archery suspects were checked against live logs and left unchanged because they already match Ascension
Live:

- **Corrosive Shot (`572372` -> `572419`)**: across 15 live Archery logs, Auto Shots trigger `1,146 / 22,875 = 5.01%`,
  matching the talent's DBC `ProcChance = 5` and existing conformance.
- **Hawkeye (`801192`)**: isolated Hawkeye hits in live logs do not trigger `Fire Arrows` (`681109`); earlier apparent
  matches overlapped other ranged shots landing within the same 500–1100 ms window.

## Decision

Keep `ranger_sharpshooter_contract` (`OnLoadSpellCustomAttr`) neutralizing `582855` `EFFECT_0` into `SPELL_AURA_DUMMY`
so `801429` `EFFECT_1` (Quills additional targets) stays at `+1` per stack (retaining Q-r22-3 `quills_one`) and keep
`ranger_sharpshooter_recalculation` recalculating held Advantage auras on learn/forget.

Update `ranger_sharpshooter_scaling` in `src/server/coa/AscensionRangerScaling.cpp` to add flat
`float(passive->Effects[EFFECT_0].CalcValue())` (`+25`) to every effect of `801429` (except `EFFECT_1`), `801700`, and
`804329` instead of scaling percentage effects relatively.

Per-stack and 5-stack values with Sharpshooter learned:

| Spell | Effect | Base / stack | ADR 0042 / stack | ADR 0050 / stack | 5 stacks (ADR 0050) |
|---|---|---|---|---|---|
| `801429` | e0 Precision Shot % | 40 | 50 | 65 | 325 |
| `801429` | e1 Quills targets | 1 | 1 | 1 | 5 |
| `801429` | e2 Incendiary Shot % | 20 | 25 | 45 | 225 |
| `801700` | e0 duration (ms) | 2000 | 2025 | 2025 | 10125 |
| `801700` | e1 chance | 20 | 25 | 45 | 225 |
| `801700` | e2 duration (ms) | 5000 | 5025 | 5025 | 25125 |
| `804329` | e0 Quills % | 50 | 62 | 75 | 375 |
| `804329` | e1 duration (ms) | 4000 | 4025 | 4025 | 20125 |
| `804329` | e2 % | 30 | 37 | 55 | 275 |

## Consequences

- `apps/coa-gameplay-test/scenarios/ranger-sharpshooter-adds-a-quarter-of-each-advantage-bonus.json` asserts the new
  5-stack flat amounts (`801429`: `325 / 5 / 225`, `801700`: `10125 / 225 / 25125`, `804329`: `375 / 20125 / 275`) for
  both pre-learned and late-learned Rangers, keeping plain and unlearn assertions unchanged.
- `apps/coa-gameplay-test/conformance/classes/ranger.json` updates three `582855` `hit_ratio` entries while preserving
  their existing `variant` and `label_suffix` identifiers (so `ranger_clauses.json` stays aligned) and keeping
  `targets_3_stack_sharpshooter` at `8`:
  - `incendiary_relative`: `3.25 / 2.0 = 1.625`
  - `quills_advantage_sharpshooter`: `4.75 / 3.5 = 1.3571`
  - `precision_relative`: `4.25 / 3.0 = 1.4167`
- `apps/coa-gameplay-test/conformance/snapshots.py write --class 21` updates the class 21 snapshot digest for the
  changed `582855` expectations.
- `docs/adr/conformance/ranger/0042-sharpshooter-adds-a-quarter-of-each-advantage-bonus.md` is left unmodified as the
  superseded historical record.
