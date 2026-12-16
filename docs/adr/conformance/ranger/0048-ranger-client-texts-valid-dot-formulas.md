# 0048. Client spell descriptions use valid DoT expressions without o1

- Status: accepted (owner ruling `q-15625` option `A`, issues `#15625` and `#14222`; amends ADR 0043, ADR 0045, and ADR 0046)
- Date: 2026-12-15

## Context

- `rev_20261129_04_ranger_client_texts.sql` (delivered under ADR 0045) added `coa_client_spell_description` overrides for Poison Quiver (`800260`: `${$500104o1+$RAP*0.03*5}`) and Barbed Quills (`800077`: `${$801472o1+$RAP*0.045*4}`).
- Neither the WoW 3.3.5a client expression parser (`MathState`) nor Ascension `Extensions.dll` (`AscSpellTokens`) supports `o1` inside `${...}`. When `LookupMathVariable` fails, `SpellParserExpression` has already consumed through `}`, so the client emits a literal `"$"` (`"dealing $ Nature damage"`, `#15625`).
- In addition, `$500104m1` inside `${...}` evaluates only the base points without per-level scaling because `Extensions.dll` detours `Spell_C_GetSpellLevel` to `0` during tooltip parsing (`$500104ppl1` and `$801472ppl1` are required to include per-level scaling, `#14222`).

## Decision

- `rev_20261215_03_ranger_client_texts_dot_formulas_15625.sql` updates `coa_client_spell_description` for both spells:
  - **Poison Quiver (`800260`)**: `${($500104d*1000/$500104t1)*($500104m1+$500104ppl1+$RAP*0.03)}` (5 ticks: `15000 / 3000`, `AttributesEx5 = 0`).
  - **Barbed Quills (`800077`)**: `${(($801472d*1000/$801472t1)+1)*($801472m1+$801472ppl1+$RAP*0.045)}` (4 ticks: `9000 / 3000 + 1` for `SPELL_ATTR5_EXTRA_INITIAL_PERIOD`).
- Both formulas use only supported math variables (`d`, `t1`, `m1`, `ppl1`, `RAP`) and are verified parseable without fallback `$` via `apps/coa-gameplay-test/conformance/tooltip.py`.

## Consequences

- `apps/coa-gameplay-test/conformance/classes/ranger_clauses.json`, `ranger.json`, and `snapshots/ranger.json` update their text sources and clauses for `800260` and `800077`.
- All other `rev_20261129_04_ranger_client_texts.sql` overrides (`557325`, `557328`) are unchanged.
