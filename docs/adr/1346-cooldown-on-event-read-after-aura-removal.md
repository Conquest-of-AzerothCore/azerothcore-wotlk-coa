# 1346. A cooldown-on-event rank reads its cooldown after cancelling its own aura

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Rulings: G-39 (tool extensions); Ranger c1 triage group L

## Context

The value scenario reads `cooldown_ms` right after the cast. A spell with `SPELL_ATTR0_COOLDOWN_ON_EVENT`
(0x02000000, `SpellInfo::IsCooldownStartedOnEvent`) holds a placeholder cooldown while its aura is up and starts the
real cooldown on removal (`Aura::_UnapplyForTarget` calls `Player::SendCooldownEvent`). Ranger Elude 801345
(infinite stealth aura on the caster) read 2591999994 ms against 10000 (triage group L).

## Options

- A class-file opt-in: unnecessary, no rank of a finished class has the attribute with a cooldown (scan of the
  seven class files at 1c5cf3880b: only Ranger 801345 and 534605), and their snapshot checks stay green.
- Mark the cooldown unmeasurable: rejected, the cooldown is measurable after removal.
- Read the cooldown after a `cancel_aura` of the rank. Chosen.

## Decision

- `values.cooldown_starts_on_aura_removal(records, rank, facts)`: the attribute is set and an effect applies an
  aura to the caster (implicit target 0 or 1).
- For such a rank, `value_scenario` moves the `cooldown_ms` read after every other read, behind a
  `cancel_aura` step (actor caster, spell the rank), and appends `COOLDOWN_ON_EVENT_RULE` to the rule.
- The category flag `SPELL_CATEGORY_FLAG_COOLDOWN_STARTS_ON_EVENT` is not read.

## Consequences

- Run 20261127-163456: `801345 cooldown_ms` ok (9997 vs 10000). No ledger claim names that label; the alert leaves.
- Feral Pressure 534605 also gets the cancel step; its cast still fails with `SPELL_FAILED_BAD_TARGETS`.
- Finished classes regenerate byte-identical.
- Tests: `test_values.RangerToolFlagsTest` (Elude reads after the cancel with the rule suffix; Crippling Shot, no
  attribute, keeps its read without a cancel).
- No new check or metric: no evidence row. Mutant: the pre-extension alert of the baseline run 20261127-161254 (Ranger
  c0b, build 1c5cf3880b, Spell.dbc 4e4ed9ba): `801345 cooldown_ms` read 2591999994 ms (the placeholder held while the
  aura is up) against 10000.
