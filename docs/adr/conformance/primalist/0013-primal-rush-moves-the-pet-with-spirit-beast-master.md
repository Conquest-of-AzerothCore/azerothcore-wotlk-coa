# 0013. Primal Rush moves the pet with Spirit Beast Master

- Status: accepted (provisional number, numbered at merge; G-37 auto-settled alert #18, 2026-11-29)
- Date: 2026-11-29

## Context

Primal Rush (500696 chain, rank 502724 at level 60): "`$?s92148[You and your pet r][R]ush` forward `$a2` yd through
enemies in a line". 92148 is Spirit Beast Master. `Spell.dbc` 502724 `Effect[1]` is `SPELL_EFFECT_CHARGE_DEST`
(`TARGET_DEST_CASTER_FRONT`, 20 yd); `Spell::EffectChargeDest` moves the caster only, and no script moved the pet.
Conformance `502724 pet_rush` measured the pet 19.79 yd from the caster after the rush against `[-1, 5]`. Rylak's Bite
already rushes caster and pet (`spell_ascension_rylaks_bite`).

## Options

- Cast a pet charge spell. Rejected: no pet helper exists for Primal Rush in the DBC, and live logs show no separate
  pet spell after 502724; inventing a spell ID is not allowed.
- Move the pet with `MotionMaster::MoveCharge` to the caster's charge destination when the effect launches. Chosen.

## Decision

New `spell_ascension_primal_rush_pet` (`AscensionPrimalistRylaksBite.cpp`), bound to `-500696` by
`rev_20261129_31_primalist_primal_rush_pet.sql` next to the existing `spell_ascension_running_instinct` binding. On
the `EFFECT_1` launch, a Primalist who knows 92148 and has a living pet in the world that is neither rooted nor
stunned sends the pet to the same destination at charge speed (`SPEED_CHARGE`), shortened to the first collision
when the pet has no line of sight to it, as `Spell::EffectChargeDest` does for the caster.

## Consequences

- Without 92148, or with a rooted, stunned or dead pet, only the caster rushes (the tooltip's `[R]ush` branch).
- After the charge the pet resumes its previous movement (follow or attack).
- Regression: `502724 pet_rush` (prove archive `fix-wave/P3/prove-final`).
