# 0004. The Starfire burn keeps its DBC duration

- Status: accepted (mentor M-3-2, 2026-12-02)
- Date: 2026-12-02

## Context

Lo'sho Amplification `500205` (claim 27) and Starfire Shot `804469` behind `$?s500205` (claim 387): "Starfire Shot:
Burns the target, dealing $561122o1 Spellfire damage over $561122d. Enemies affected by your Starfire cannot stealth."
In Spell.dbc (`/srv/coa/server-data/dbc`) the burn `561122` has DurationIndex 32 (6000 ms) and Effect[0] aura 3
PERIODIC_DAMAGE, BasePoints 119 (+1), amplitude 1000 ms: 6 ticks of 120, 720 over 6 sec. Effects 1 and 2 (aura 41
DISPEL_IMMUNITY, MiscValue 5 and 6) carry the stealth part. No live log holds `561122`; the community snapshots carry an
older `500205` text with no burn duration.

`AscensionStarcallerContracts.cpp` set the burn's DurationEntry to SpellDuration 1 (10000 ms): 10 ticks, 1200 damage.
The line came with commit 46bf8121e5 (2026-09-09) with no issue, PR or recorded reason, and no GitHub issue discusses
the duration. The C0 compare read 10000 against an expected 6000 (`500205 spell_duration 561122 #1`).

## Options

- Keep the 10 sec override (needs a live source; none exists).
- Restore the DBC duration.

## Decision

The override is deleted; `561122` keeps DurationIndex 32, 6 sec, as the DBC and the tooltip state.

## Consequences

- One burn deals 720 instead of 1200 and the target is Burning for 6 sec instead of 10, which shortens the window of
  Burning-gated Starcaller effects (for example `707751`, "+10% Starfire Shot against Burning targets").
- No other class references `561122`.
- Regression: the generated value scenario `conformance-starcaller-value-500205` (label
  `500205 spell_duration 561122 #1`), with `starcaller-losho-amplification-starfire-eclipse` (its no-`500205` arm is the
  control: no burn) and `starcaller-starfire-eclipse-level14-5815`, the two scenarios that read `561122`. Lane F pair on
  worldserver `c3ae380d6455`: runs `20261202-001149` and `20261202-001228`, gameplay 3/3 passed each, compare
  `spell_duration 561122` ok at 6000 in both.
