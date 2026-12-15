# 0051. Pyromancer Fiery Passion spreads from a killed target

- Status: accepted
- Date: 2026-12-15
- Issue: #15668
- Source: owner ruling of 2026-12-15 (decision page, answer A)
- Extends: the Fiery Passion spread of PR #15263 (class entries `560525 spread_*`)

## Context

Fiery Passion 560525 reads "Fired Up! now causes your critical hits with Explode or Flames of Neltharion to spread your
periodic damaging effects from your target. This can only spread to one target per cast." The class spreads in
`OnSpellHitResult` (`AscensionPyromancerAbilities.cpp`): on a critical Explode 800792 or Flames of Neltharion 801915 hit
under Fired Up! 704823 it copies Ignite 800791, Blaze 805500, Scorched 680962, Infernus 706874 and Pyroclasm 520826 that
the caster has on the target to one enemy within the radius of Fiery Passion 573277 effect 0 (5 yd).

`Spell::DoAllEffectOnTarget` deals the damage (`DealSpellDamage`) before it calls `ScriptMgr::OnSpellHitResult`. A
killing blow runs `Unit::Kill`, then `setDeathState(JustDied)`, then `Unit::RemoveAllAurasOnDeath`, which removes the
target's periodic effects with `AURA_REMOVE_BY_DEATH` (each removal calls `ScriptMgr::OnAuraRemove`). When the class
reads the target, it carries none of them, so a critical hit that kills spreads nothing (#15668). The owner ruled that
the spread also happens when the critical hit kills the target.

## Options

- Spread before the damage for every hit: the surviving-target spread would lose the effects the same hit applies
  after its damage, and its proof (`560525 spread_*`) would test a different moment.
- Change the engine so the hook sees the auras of a dying target: a shared engine file, Tier 2 under 14.5.
- Keep, inside the class, a copy of the listed effects that the death removes, and spread that copy when the hit's
  target is dead.

## Decision

The third option, in the Pyromancer's own files. `pyromancer_scaling::OnAuraRemove` hands every aura removed with
`AURA_REMOVE_BY_DEATH` to `RememberFallenEffect`. For a Pyromancer who knows Fiery Passion, an aura the Pyromancer cast
whose spell is one of the five listed effects is stored by value (spell, stacks, maximum and remaining time, per-effect
amount, critical chance, percent modifiers and periodic timer, and the class's script values), with the dead unit's
GUID and the game time of the removal. `SpreadFieryPassion` replaces the generic `Spread` for this talent: on a living
target it reads the target's auras as before; on a dead target it uses the stored copy only when its GUID matches and
it was stored in the same world update, then clears it. The copy goes to one enemy in the same order, radius and line of
sight as before, with the same per-effect rule (an effect the enemy already has with as much time left is skipped).

A spell hits a unit only in the life state it had when the spell selected it (`Spell::DoAllEffectOnTarget`), so a
dead target reaching the spread was killed by this hit, and its effects were stored a moment before in the same update.
Effects a crit would apply to the target after its damage cannot land on a dead unit, so the copy holds what the target
carried when it died. The generic `Spread` (Overwhelming Flames 704813 from Lava Shard 803950) is unchanged and does
not read the stored copy.

Regression: `scenarios/pyromancer-fiery-passion-killing-blow-spread-15668.json`: Blaze on a 1-health target, then a
killing Explode under Fired Up!. With Cruelty 705109 at +100% critical chance the critical killing blow puts Blaze on
the neighbour 2 yd away, with the time the dying target's Blaze had left (within 1.5 s below a snapshot taken just
before the kill, not a fresh 15 s Blaze); with Cruelty at -100% the non-critical killing blow spreads nothing.

## Consequences

- The surviving-target spread is unchanged; its class entries (`560525 spread_explode`, `spread_ignite`,
  `spread_neltharion`, `no_spread_noncrit`, `no_spread_without_fired_up`, `one_target_explode`,
  `one_target_neltharion`) keep their expected values. No class entry or clause changes.
- Live data cannot confirm the kill case: the spread text is newer than the bindmysoul snapshot of 2026-07-22, and the
  15 archived logs with Fired Up! give 7 spread-like events in 46 critical kills against 0 in 19
  non-critical kills, too few to separate from other sources (decision card).
- No engine file, no SQL and no other class.
