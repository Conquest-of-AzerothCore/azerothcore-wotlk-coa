# ADR 1704 — The engine honours the no-partial-resists attribute

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-09
- **Decided by:** owner card Q-ch-25 = A (2026-12-09): honour the attribute in the engine for every class, in its own
  issue and PR
- **Related:** Chronomancer class ADR 0042 (the class-only version), Witch Hunter class ADRs 0014 and 0016, ADR 0744

## Context

- `SPELL_ATTR5_NO_PARTIAL_RESISTS` (AttributesEx5 `0x00800000`, bit 23) was read nowhere in `src/server`.
  `Unit::CalcAbsorbResist` rolled the partial resist for every magic spell unless it had
  `AscensionIgnoreAbsorbAndResistance` or `SPELL_ATTR4_NO_CAST_LOG`.
- 201 records of the server `Spell.dbc` carry the bit (98 with SchoolMask `0x7c`, 103 others). The ID set matches the
  last live `Spell.dbc` (patch-T, 2026-09-03). CoA classes that own flagged spells: Chronomancer 66, Witch Hunter 22
  (Dawn Blade, Dusk Blade, Desecrate), Pyromancer 12 (Echo of Nozdormu, Pyroclasm, Phoenix Charge), Primalist 5
  (Magma Fissure), Templar 1 (Forcefield, no damage).
- Live (279 combat logs, May to September 2026, player damage on creatures):
  - Chromatic spells: 280 partial resists in 18,116 hits before the bit was added to them (between 2026-08-07 and
    2026-08-10), 0 in 34,437 hits after it.
  - The 18 flagged magic spells that are not chromatic: 0 partial resists in 14,882 hits, although the same casters
    were partly resisted on the same targets by unflagged spells of the same school (Ignite 4,682 hits on such
    targets, Desecrate 1,777, Dusk Blade 293; Noctis Blade, same class and DmgClass without the bit, was resisted).
- Full resists (`SPELL_MISSED` with `RESIST`, from `Unit::MagicSpellHitResult`) also exist on live: 26,319 against
  creatures in the same logs. Flagged spells show none, but neither do their unflagged neighbours:
  - Witch Hunter strikes without the bit (DmgClass MELEE): 0 full resists in 9,427 hits;
  - chromatic spells before they had the bit: 0 in 18,116 hits.
  So the logs do not show whether the bit also prevents full resists.

## Options

- Skip only the partial resist roll in `Unit::CalcAbsorbResist` for a spell with the bit. Absorbs and the hit roll
  are unchanged.
- Also skip the debuff and binary resist chances of `Unit::MagicSpellHitResult`, as `SPELL_ATTR4_NO_CAST_LOG` does.
  Not chosen: the live counts above cannot tell it apart from the first option, and the bit names partial resists
  only.
- Keep the per-class lines only (Chronomancer ADR 0042, Witch Hunter ADRs 0014 and 0016). Not chosen by the owner:
  every other flagged spell stays partly resisted against live.

## Decision

`Unit::CalcAbsorbResist` adds `!spellInfo->HasAttribute(SPELL_ATTR5_NO_PARTIAL_RESISTS)` to the conditions of its
partial resist block. Nothing else changes.

## Consequences

- The 201 flagged spells take no partial resist from any victim; absorbs still absorb them.
- Spells that already skipped the roll through a class contract (Desecrate and Dusk Blade through
  `SPELL_ATTR4_NO_CAST_LOG`, Pyroclasm `520826` through `AscensionIgnoreAbsorbAndResistance`, the Chronomancer line of
  class ADR 0042) do not change. The class lines become redundant for the partial roll; they still also skip the
  full resist chances, which this change does not.
- Spells that change: Dawn Blade (Witch Hunter), Echo of Nozdormu (Pyromancer), Magma Fissure (Primalist) and the
  flagged spells of non-CoA families and creatures, for example the creature spell Chromatic Mutation `2111024`
  (live: 0 partial resists in 272 hits after the bit, 115 in 256 before).
- Regression: gameplay scenario `engine-no-partial-resists-attribute-skips-the-partial-resist`. Magma Fissure rank 5
  `803829` strikes three dummies at 75% average Fire resistance and reads 0 resisted on each; the control Flare Bolt
  `502018` (no bit) reads a resisted amount on each of its three hits. At 75% the roll never draws 0, so neither read
  depends on chance.
- `SharedDefines.h` keeps the generated title "Unknown attribute 23@Attr5"; the enum name already says what it does.
