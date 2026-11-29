# 0018. Bearskin shortens root, stun and incapacitate effects

- Status: accepted (provisional number, numbered at merge; owner decision OD-14 option A and owner answer OQ-1,
  2026-11-29)
- Date: 2026-11-29

## Context

Bearskin 800094: "Reduces all damage taken by `$s1%` and reduces the duration of root, stun, and incapacitate effects
on you by `$s2%` for `$d`." `Spell.dbc` 800094: `Effect[0]` aura 87 -60% damage taken, `Effect[1]` aura 232
`SPELL_AURA_MECHANIC_DURATION_MOD` -30% on MiscValue 5 (`MECHANIC_FEAR`), `Effect[2]` aura 232 -30% on MiscValue 12
(`MECHANIC_STUN`). Root and incapacitate effects were not shortened: conformance `800094 root_duration_gone` (Chains of
Ice 29991, mechanic 7) and `incapacitate_duration_gone` (Blind 2094, mechanic 2) still held the effect at 7200 ms of
10000 ms.

The owner chose to follow the tooltip (OD-14 A) and set "incapacitate" to the widest set (OQ-1):
`MECHANIC_KNOCKOUT` 14, `MECHANIC_SAPPED` 30, `MECHANIC_POLYMORPH` 17, `MECHANIC_SLEEP` 10 and `MECHANIC_DISORIENTED`
2, each -30% like root and stun. All three effects of 800094 are in use, and no carrier spell may be invented.

## Options

- Root: remap `Effect[1]` from fear to root. Chosen (OD-14 A replaces fear by root).
- Incapacitate through an existing aura-232 spell rewritten as a companion aura. Rejected: five mechanics need two
  more spells of three effects each, and rewriting existing spells changes them for every other user.
- Incapacitate through an engine change in `Unit::ModSpellDuration`. Rejected: `Unit.cpp` is a shared engine file
  (ADR 0591 reruns) for a Primalist-only effect.
- Incapacitate through a CoA-side duration hook on aura application. Chosen.

## Decision

In `AscensionPrimalistUrsoc.cpp`:

- `primalist_ursoc_metadata` sets 800094 `Effect[1].MiscValue` to `MECHANIC_ROOT` while that effect is still the DBC
  aura 232 on `MECHANIC_FEAR`.
- `primalist_bearskin_incapacitate_duration` (`UNITHOOK_ON_AURA_APPLY`) acts when a Primalist player with Bearskin
  receives a negative, timed aura whose mechanics include one of the five incapacitate mechanics. It recomputes the
  strongest mechanic duration modifier as `Unit::ModSpellDuration` does (aura 232 summed per mechanic, aura 234 strongest
  per mechanic, the strongest of the two, snare skipped when disoriented is present), once as the engine saw it and
  once with Bearskin's `Effect[1]` amount (`$s2`, -30) added to each incapacitate mechanic, and rescales the aura's
  duration by `(100 + with Bearskin) / (100 + engine)`. The value is read from the aura, not a constant.

No shared file, DBC or SQL change.

## Consequences

- Root, stun and the five incapacitate mechanics last 30% shorter under Bearskin; fear is no longer shortened (OD-14 A).
- A mechanic already covered by another aura-232 or aura-234 effect combines exactly as a fourth Bearskin aura-232
  effect would, so an aura with both a stun and an incapacitate mechanic is not shortened twice.
- Auras applied without a spell cast (`Unit::AddAura`) skip `Unit::ModSpellDuration` in the engine but still get the
  Bearskin factor here.
- Regressions: `800094 root_duration_gone`, `incapacitate_duration_gone`, with `stun_duration_gone` and
  `stun_duration_held` unchanged (prove archive `fix-wave/P3/prove-final`).
