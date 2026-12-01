# 0031. Tormented Souls energizes Runic Power once per consumed Reaped Soul

- Status: accepted (owner decision of 2026-12-01 on fix note F-ex-1)
- Date: 2026-12-01
- Decided by: the owner, during the Reaper (class 30) conformance pass

## Context

Tormented Souls `500483`: "Create $?s561100[2][1] Tormented Soul$?s561100[s][] and generate Runic Power for each
Reaped Soul active." In Spell.dbc, 500483 Effect[0] 64 TRIGGER_SPELL and Effect[1]/[2] 183
ASCENSION_TRIGGER_SPELL_DELAYED all name the buff `500481`, whose Effect[2] 64 TRIGGER_SPELL is Energize Runic Power
`355461` (70..130 raw).

`spell_ascension_reaper_tormented_souls` counts the Reaped Souls `500363` before the cast, prevents Effects 1 and 2
(they would reapply the buff) and sets the buff's stacks to the soul count. The buff is therefore cast once, and so is
its 355461: the focused pair 20261130-220920 / -221033 read 1 energize with 3 Reaped Souls (expected 3) and 1 with 1
soul. No live log carries a Reaper energize line; the DBC (three triggers) and the tooltip (per soul) agree at 3 souls.

## Options

- Cast 355461 once more for each counted soul beyond the first, in the script that already counts them.
- Let the DBC's delayed triggers run again and stop them from reapplying the buff.
- Keep one energize per cast.

## Decision

The first option, the owner decision of 2026-12-01 on F-ex-1. After the buff is created, the script casts 355461 on
the caster for each counted Reaped Soul beyond the first; the buff's own Effect[2] gives the first. The count follows
the Reaped Souls only: Soulfused Constitution `561100` (two Tormented Souls per soul) and `525013` (+2 Tormented
Souls) change the buff's stacks, not the energizes. The change stays in `AscensionReaperTormentedSouls.cpp`.

ADR 0030 settles the amount of the four Soul Infusion spenders, an owner ruling on data; this ADR fixes a script that
contradicts its tooltip. They change different files and are proven by different labels, so they are separate
records.

## Consequences

- With N Reaped Souls a cast energizes N times through 355461 (N rolls of 70..130 raw).
- The class file labels `rp_three_souls` (exactly 3 energizes), `rp_one_soul` (exactly 1), `rp_amount_one_soul`
  (one roll) and `rp_amount_three_souls` (total 210..390) prove it; the catalog scenario
  `reaper-tormented-souls-runic-power` adds 1 then 3 energizes with a no-cast control.
- The three energizes land in one server tick, so the harness cannot read each amount alone; the total of three
  rolls and the single-roll entries bound them.
