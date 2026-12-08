# 0012. Bronze Timeways grants 2 Endless Sands per Correct the Mistake cast

- Status: accepted
- Date: 2026-12-08
- Renumbered: 0006 -> 0012 at integration (lane FB wrote it as 0006; commit cc20fc9c8d cites it as ADR 0006)
- Mentor rulings: M-1e-3 H2-1 (confirmed defect, lane F13, no owner card)

## Context

Bronze Timeways `807309` says: "Casting Correct the Mistake now grants 2 stacks of Endless Sands." Server `Spell.dbc`
(sha256 `4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`): two aura 42 effects, both triggering
Endless Sands `806728` (StackAmount 5, 15 s). The `spell_proc` row of
`rev_20260919_74_chronomancer_bronze_timeways_proc.sql` (family mask word 1 `2048`, SpellPhaseMask 2) fires on each
heal hit, so every healed unit fired both effects: lot H2 read 2 / 4 / 5 / 5 stacks for 0 / 1 / 2 / 3 allies (b3,
b4, two runs). Word 1 `2048` also matches Orderly Protector `707602` and `712444`.

Live (mentor M-1e-3; logs with Correct the Mistake `572360` heals: 94, 98, 99, 183, 192, 193, 224, 260; 22 casts):
15 casts start at 5 stacks, 4 show no gain (no talent), and three casts of log 94 (2026-08-08), each healing 5 units,
show a gain: 2 -> 4 and 1 -> 4 in one dose event, 0 -> applied (count not logged). With 2 per healed unit all three
would end at the cap. Live excludes the per-target rule and fits "+2 per cast" once; the +3 is not explained
(Wonders of Time can add a stack on a heal). Direction only, one caster.

## Options

- Keep the hit-phase proc. Rejected: it gives 2 per healed unit.
- Move the row to the cast phase (a new `pending_db_world` file). Not chosen: SQL is not authorised for this change.
- Neutralise the two proc effects in the class contract and grant the stacks from the class cast hook. Chosen (the
  shape of class ADR 0007, Caverns of Time).

## Decision

- `chronomancer_secondary_metadata` turns each effect of `807309` that is aura 42 triggering `806728` into
  `SPELL_AURA_DUMMY` with no trigger spell, so the existing row procs nothing.
- `chronomancer_bronze_timeways` (`ALLSPELLHOOK_ON_CAST`, end of `Spell::_cast`) casts `806728` on the caster once per
  neutralised effect of the caster's `807309` aura (two) after each completed, non-triggered cast of a Correct the
  Mistake rank (the `572352` chain, ranks 1 to 6). The gain does not depend on how many units the heal reaches.
  Endless Sands' own stack limit (5) caps it.

## Consequences

- Regression `chronomancer-bronze-timeways-two-stacks-per-cast`: without the talent 0; caster + 1 ally 2; caster + 3
  allies 2; from 4 stacks 5. Each arm checks that every grouped ally was healed. The 0-ally cast stays
  `chronomancer-bronze-timeways-endless-sands` (2).
- Recorded, not judged: a cast that heals nobody but the caster grants 2.
- Claim 372.
