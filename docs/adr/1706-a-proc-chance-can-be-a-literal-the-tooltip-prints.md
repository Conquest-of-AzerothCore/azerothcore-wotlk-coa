# ADR 1706 — A proc chance can be a literal the tooltip prints

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-14
- **Decided by:** owner ruling, 2026-12-14 (#13229, Terrasmash 60%); shared tool change, mentor review pending
- **Extends:** the `procs` entry of the conformance class file (`docs/proc-rates.md`)

## Context

- The owner ruled that Terrasmash 706220 procs at 60%, from the live patch of 20-22 August 2026 ("Terrasmash now
  has a 60% chance to proc up from 30%."), while Spell.dbc keeps `ProcChance` 30.
- The server reads the chance from `spell_proc` `Chance` (now 60). The client resolves `$h` from Spell.dbc, so the
  streamed Description (`coa_client_spell_description`) prints the literal `60%` in place of `$h`.
- `procs.py` `proc_chance` only read a `$h`/`$<id>h` token from the tooltip, and the tooltip reader resolves `$h`
  from Spell.dbc: it would expect 30, or fail with no token in the streamed text.

## Considered options

1. Keep `$h` in the text: the client would keep showing 30%, against the ruling.
2. A formula such as `${$h*2}`: the reader classes it as a percent value, not a chance, and it encodes the ruling as
   arithmetic on a value the ruling replaced.
3. Accept a literal `<n>%` as `chance_token` when the tooltip prints `<n>% chance`. Chosen.

## Decision

- `chance_token` may be a literal `<n>%`. `proc_chance` then requires the tooltip it reads (streamed text first) to
  contain `<n>% chance` and uses `<n>` as the base chance; modifiers and per-stack terms apply as before.
- Only the plain chance kind takes a literal; `applied_by` percent tokens and `chance_reduction` are unchanged.
- The judge follows the same rule: `compare.py` `stated_chance` reads a literal `chance_token` through the
  generator's `literal_chance`, so a literal chance is judged against the value the generator expected.

## Consequences

- Terrasmash 706220 is judged against 60% from its streamed text.
- Entries with `$` tokens generate unchanged; no other finished class uses a literal.
- Tests: `test_literal_chance.py` (loaded by `test_procs.py`): the Terrasmash literal reads 60, a literal the
  tooltip does not print is refused, and `$h` is no longer found in the streamed text.
