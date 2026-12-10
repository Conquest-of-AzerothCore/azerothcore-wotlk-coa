# 0006. Chop Shop counts Demon's Blood stacks

- Status: accepted (mentor M-4-A2, 2026-12-02)
- Date: 2026-12-02

## Context

Chop Shop `704953`, claim 121: "Each stack of Demon's Blood now increases the critical strike chance of Sever and
Meatsaw by $s2%". Spell.dbc (`/srv/coa/server-data/dbc`, sha256 `4e4ed9ba`) Effect[1] BasePoints 0 + 1 = 1. The class
contract rebuilds Effect[0] as a flat SPELLMOD_CRITICAL_CHANCE modifier on the Sever and Meatsaw class mask, and
`AscensionXoroth::Refresh` sets its amount to a stack count. That count read Demonfire `500906`, while Demon's Blood
is `800999` (Spell.dbc name "Demon's Blood"). Commit 713582777a (#4845) meant Demon's Blood and took the Demonfire id.
Lot W's prove p18 read +0 with 5 Demon's Blood stacks and +5 with 5 Demonfire stacks, both runs. No live read (the
passive logs no event).

## Options

- Keep the Demonfire count (contradicts the tooltip).
- Count Demon's Blood `800999` in `Refresh`.

## Decision

`Refresh` sets the Chop Shop modifier amount to the Demon's Blood `800999` stack count. Only the class code changes.

## Consequences

- Sever and Meatsaw gain 1% critical strike chance per Demon's Blood stack; Demonfire stacks no longer count.
- Hand of Doom `704186` still reads the Demonfire count (`10 * Count(500906)`); not reported, not changed.
- Regression: catalog scenario `knight-of-xoroth-chop-shop-blood-crit` sets Demon's Blood `800999` (4 and 6 stacks)
  and adds a Demonfire-only control (+0); the lot W behaviours `704953 blood_stacks` (+5) and `demonfire_stacks` (+0)
  pass, both runs of lane F2 prove f1.
