# 1537. Resilient Constitution 560034: PvP crit reduction and melee avoidance

- Status: accepted
- Date: 2026-12-05

## Context

CoA players previously held Bronzebeard's Resilient Constitution `552011` (`-50%` PvP non-crit damage taken and `-20%` crit
damage taken, `40%` total crit damage kept) instead of CoA's own Resilient Constitution `560034` (issue `#13811`). Live CoA's
`560034` reduces PvP critical strike damage by `25%` (`0.5 * 0.75 = 37.5%` total crit damage kept vs `40%`), and carries a
client tooltip and DBC effect (`aura 248`, `SPELL_AURA_MOD_COMBAT_RESULT_CHANCE`, amount `-8`) decreasing the chance that a
holder's melee attacks are dodged or parried by players by `8%`. Applying `560034` raw from DBC would leak aura `248` into
PvE creature combat, and Bronzebeard's `552011` effects would alter modifiers if left active.

## Decision

- Switch CoA's shared constant in `src/server/game/Entities/Unit/AscensionResilientConstitution.h` to `Aura = 560034`, keep
  `LegacyAura = 552011`, set `DefaultCriticalReductionPct = 25`, and add `MeleeAvoidanceReductionPct = 8`; match the default
  in `src/server/coa/conf/coa.conf.dist` (`CoA.ResilientConstitution.CriticalReductionPct = 25`).
- In `src/server/game/Spells/SpellInfoCorrections.cpp`, neutralize `552011` (`EFFECT_0`, `EFFECT_1`) and all effects of
  `560034` to `SPELL_AURA_DUMMY` so DBC aura `248` never leaks into PvE, and set `SPELL_ATTR3_ALLOW_AURA_WHILE_DEAD` on `560034`.
- In `src/server/game/Entities/Unit/Unit.cpp` (`RollMeleeOutcomeAgainst` and `MeleeSpellHitResult`), subtract
  `ResilientConstitution::MeleeAvoidanceReductionPct * 100` (`800` basis points) from dodge and parry chances strictly when
  `victim->IsPlayer() && HasAura(ResilientConstitution::Aura)`.
- Migrate all class baselines (`AscensionLiveBaselineData.h`, `AscensionCustomClassData.h`) and world DB rows
  (`data/sql/updates/pending_db_world/rev_20261205_02_coa_resilient_constitution_560034.sql`) from `552011` to `560034`, have
  `SynchronizeProgression` (`AscensionCompat.cpp`) strip `552011`, and remove the old Necromancer `552011` workaround from
  `AscensionNecromancerContracts.cpp`.

## Consequences

- `ResilientConstitutionTest` verifies the `25%` critical reduction constants (`8/8` unit tests pass).
- Standalone scenario `coa-ranged-autoshot-haste-and-resilient-constitution` proves relog migration `552011 -> 560034`,
  `50%` PvP non-crit reduction (`1089 -> 544`), `25%` PvP crit reduction (`1633 -> 612` = `37.5%`), full `1100` PvE strike
  damage, `-8%` PvP melee dodge/parry (`8 -> 0` over 150 swings at `8%`), and untouched PvE avoidance (`8` dodges / `8` parries).
- Affected conformance class files (`necromancer`, `primalist`, `felsworn`, `reaper`, plus `excluded_extra_spells` across the 12
  classes) and `battleground-*` / standalone Resilient Constitution scenarios are updated to `560034` and `0.375`.
