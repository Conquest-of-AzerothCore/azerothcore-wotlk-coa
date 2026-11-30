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
  receives a negative, timed unit aura that the Primalist owns and whose mechanics, read over all of the aura's
  effects and the spell's own mechanic, include one of the five incapacitate mechanics. It recomputes the
  strongest mechanic duration modifier as `Unit::ModSpellDuration` does (aura 232 summed per mechanic, aura 234 strongest
  per mechanic, the strongest of the two, snare skipped when disoriented is present), once as the engine saw it and
  once with Bearskin's `Effect[1]` amount (`$s2`, -30) added to each incapacitate mechanic, and rescales the aura's
  duration by `(100 + with Bearskin) / (100 + engine)`. The value is read from the aura, not a constant.

No shared file, DBC or SQL change.

## Consequences

- Root, stun and the five incapacitate mechanics last 30% shorter under Bearskin; fear is no longer shortened (OD-14 A).
- A mechanic already covered by another aura-232 or aura-234 effect combines exactly as a fourth Bearskin aura-232
  effect would. The hook runs when the aura's first effect is applied, so it reads the mechanics of every aura
  effect, as `Unit::ModSpellDuration` does for the spell hit: an aura with a stun or root on one effect and an
  incapacitate on another is shortened once (x0.7), not twice (x0.49).
- Area auras owned by another unit and persistent area auras owned by a dynamic object are shared by every unit
  they reach, and the engine does not apply `Unit::ModSpellDuration` to them for each target. The hook leaves them
  unchanged, so a Primalist entering such an effect never changes its duration for the owner or for other targets.
  Root and stun from these auras are not shortened either, as in the engine.
- Known limitation: an aura applied without a spell hit (`Unit::AddAura`, for example by a script or a fixture)
  never passes through `Unit::ModSpellDuration`, and the hook cannot tell that path from a spell hit. It still
  rescales by `(100 + with Bearskin) / (100 + engine)`. With no other aura-232 or aura-234 on the aura's mechanics
  this gives the intended x0.7. When the target has another such modifier on an incapacitate mechanic the result is
  neither the engine's value nor the intended one: with a -20% modifier it is `(100 - 50) / (100 - 20)` = x0.625
  instead of x0.5. Root and stun on that path are not shortened at all, as in the engine.
- Regressions: `800094 root_duration_gone`, `root_duration_held`, `incapacitate_duration_gone`,
  `incapacitate_duration_held`, `polymorph_duration_gone`, `polymorph_duration_held` (Polymorph 118, mechanic 17), with
  `stun_duration_gone` and `stun_duration_held` unchanged (class entries applied by P5 from
  `fix-wave/P3/fix-1-entries.json`), and the catalog scenario `primalist-bearskin-leaves-shared-smoke-duration`
  (a Witch Hunter's Smoke Grenade 805756, a persistent area aura with mechanic 2, keeps its duration on the
  Primalist, on another enemy and on its dynamic object).
