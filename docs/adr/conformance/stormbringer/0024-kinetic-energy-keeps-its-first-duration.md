# 0024. Kinetic Energy keeps the duration of its first application

- Status: accepted
- Date: 2026-12-08
- Mentor decision: M-3-1 (F-5), confirmed defect, no owner card

## Context

Kinetic Energy 806410 (granted by 806409) says "Additional applications do not refresh the duration". Lot M read two
stacks 11518 and 13518 ms after the second cast started, where an aura of 12000 ms that is not refreshed reads 0.
Stock `Aura::ModStackAmount` refreshes the timers of any stackable aura that gains a stack, and no script named
806410 or 806409. No DBC field carries the sentence (48 descriptions hold it with unrelated attribute sets), so live
scripted it per spell. The aura is not logged, so live logs cannot decide; the tooltip stands. The server already
does the same for Earthshaping 680441 (`AscensionCompat.cpp`) and Flamecasting 804301
(`AscensionPyromancerAbilities.cpp`).

## Options

- Change `Aura::ModStackAmount` in `SpellAuras.cpp`: a shared engine file, for one spell.
- A `spell_script_names` binding: SQL, which needs an owner card.
- A class `UnitScript` on `UNITHOOK_ON_AURA_APPLY` that puts the remaining duration of the first application back
  after each new stack.

## Decision

The third option: `stormbringer_kinetic_energy_duration` (`AscensionStormbringerTalents.cpp`). For a class-16 player's
self-cast 806410, the first application stores its apply sequence and its game-time deadline in the unit's
`CustomData`; a later application of the same aura sets the duration back to the time left. `ScriptMgr::OnAuraApply`
fires after `ModStackAmount` in `Unit::_TryStackingOrRefreshingExistingAura`, and the duration block of
`Spell::DoSpellHitOnUnit` only rewrites the duration when the maximum changes, so the restored value holds.
`GameTime` follows the simulated clock.

## Consequences

- The stack count still rises to 3; the aura ends 12 s after its first application.
- Scenario `stormbringer-kinetic-energy-keeps-first-duration` reads 11987, 7966 and 4948 ms after stacks 1, 2 and 3,
  and the aura gone 4950 ms later. The merged scenario `stormbringer-fix-torrential-wrath-family-kinetic-energy`
  expected the refresh ("12 sec after the last cast"); it was an incorrect test and now reads the stack at once and
  the remaining duration. Commit `1e72aca4a3`.
