# 0017. Reliquary of the Lost consumes Shattered Blood

- Status: accepted (mentor M-r8-3, 2026-11-30)
- Date: 2026-11-30

## Context

Bloodshatter `505326` (claim 95): "Your next Reliquary of the Lost within $525304d now triggers a $525304s1% reduced
cooldown." Effect[1] triggers Shattered Blood `525304`: DurationIndex 1 (10000 ms), Effect[0] aura 108
SPELLMOD_COOLDOWN (MiscValue 11) BasePoints -26 (-25%) on Reliquary of the Lost `500631` (RecoveryTime 20000).
`525304` has ProcCharges 0 and AuraInterruptFlags 0, and no code named it, so the modifier was never consumed: the
aura stayed for its full 10 sec after the Reliquary it shortened. The cooldown cut itself works (claim 95 proven at
14925 ms). Live Ascension logs (coa-history fight 1625) remove Shattered Blood at the same millisecond as the Reliquary
cast in 4 of 4 casts made while it was up; the other removals are expiries 9.3-10.0 s after the last application. The
owner rule of 2026-11-30 puts live logs first.

## Options

- Keep the aura for its 10 sec (DBC silence).
- Give `525304` one charge at load so the spell modifier drops it on use.
- Remove `525304` in the Reliquary spell script after the cast.

## Decision

`spell_reaper_reliquary_of_the_lost` (`AscensionReaperReliquary.cpp`) removes the caster's own `525304` in an
`AfterCast` handler. `Spell::_cast` sends the cooldown (`SendSpellCooldown`) before the `AfterCast` handlers run, so
the Reliquary cast that removes the aura still gets the 25% cut. A charge at load was not chosen: whether a cooldown
modifier consumes a charge depends on the core's spell-mod bookkeeping, and the script states the rule directly.

## Consequences

- The first Reliquary cast within the 10 sec consumes Shattered Blood; a later Reliquary in the same window gets no
  cut. Without a Reliquary cast the aura ends with its 10 sec duration.
- Catalog scenario `reaper-shattered-blood-consumed-by-reliquary.json`: two Reapers hold Shattered Blood; one casts
  Reliquary. Pair `20261130-155250` / `20261130-155325` (both runs): cast arm Shattered Blood 0 50 ms after the cast,
  Reliquary cooldown 14938 ms; control arm Shattered Blood present at about 50 ms and 9 s, gone after its 10 sec.
