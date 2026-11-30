# 0026. A Skullpiercer at full Advantage and 10 Skydiver stacks resets Backstep's cooldown

- Status: accepted (mentor decision 13, M-r19-2; owner question Q-rg-20 on the 705034 gate stays open)
- Date: 2026-11-28

## Context

Backstep `800685` (server Spell.dbc, `$?s705034` branch): "Skullpiercers used with 5 stacks of Advantage with 10
stacks of Skydiver will reset the cooldown of Backstep." Backstep has RecoveryTime 20000, Category 0 (no category
cooldown) and StartRecoveryTime 0. Skullpiercer 501721 has CasterAuraSpell 804329 (Advantage), so it runs through the
Ranger Advantage consumer branch of `HandleAscensionClassMechanicsCast` (`AscensionClassMechanics.cpp`), which already
checks full Advantage for Phoenix Plumes before the Advantage is spent.

No data or Ranger code touched Backstep's cooldown. Measured before the change (fix lane owner7, two runs within
3 ms): 18702 ms at +50 ms and 18431 ms at +300 ms after a Skullpiercer at 5 Advantage with 10 Skydiver stacks,
against an expected 0; both controls (about 5 stacks; 4 Advantage) kept running.

Since Ranger ADR 0025, the Skullpiercer consumes Skydiver at launch (`Spell.cpp:4142`), before `OnSpellCast`
(`:4203`), where the Advantage consumer branch runs. A check there cannot read the stacks any more.

## Options

- (A) Capture the Skydiver stacks before launch in the Skullpiercer cast and decide the reset at `OnSpellCast`, after
  the consumer gate and before the Advantage is spent.
- (B) Decide everything in `OnSpellBeforeEffects`: it would run before `DidRangerAdvantageConsumerSucceed`, so a
  refused consumer could still reset.
- (C) Add a second Woodland Stalker 705034 check: Skydiver stacks exist only for 705034 holders (Ranger ADR 0024), so
  the gate would be a second copy of that rule.

## Decision

Option (A), in this order within one Skullpiercer cast:

1. Capture: `ranger_secondary_hits::OnSpellBeforeEffects` (`AscensionRangerSecondary.cpp`) stores the caster's own
   Skydiver 800684 stack amount as the spell's script value `800684`, for a non-triggered Ranger family-27 cast of the
   Skullpiercer chain 802036 (the hook already stores the Advantage duration for 804712).
2. Bonus and consumption at launch (Ranger ADR 0025).
3. Reset: `HandleAscensionRangerBackstepReset` (`AscensionRangerTalents.cpp`), called right after Phoenix Plumes in
   the Advantage consumer branch, calls `Player::RemoveSpellCooldown(800685, true)` when the chain is Skullpiercer,
   `HasFullAdvantage(player)` reads 5 stacks and the stored stacks equal 800684's `StackAmount` (10) read from its
   SpellInfo.

No engine file, no SQL, no client text.

## Consequences

- Only Backstep's cooldown is cleared. Whatever Q-rg-20 decides about the 705034 gate changes one place, the
  Skydiver lifetime of Ranger ADR 0024.
- A Skullpiercer that misses resets nothing: the consumer gate returns before the Advantage is spent, and "used with
  5 stacks of Advantage" is read as an Advantage spend. No text states the opposite.
- Precision Shot, which also consumes Skydiver, does not reset Backstep: the sentence names Skullpiercers only.
- Regressions in the class file (`800685`), Advantage set by a `set_aura` precondition fixture and Skydiver only from
  a real Backstep, each read 175 ms after the cast: `backstep_reset` (1200 ms, 5 Advantage: 0), `backstep_reset_early`
  (400 ms, about 5 stacks: still running) and `backstep_reset_adv4` (1200 ms, 4 Advantage: still running), each with
  companions `_hit` (the Skullpiercer hit at the same moment) and `_advantage` (the Advantage spent).

## References searched

- Combat logs (coa-history): Ranger ADR 0024 counts no Skullpiercer within 3 s of the 16 logged Backsteps, so the logs
  hold no reset case. Nothing found for the reset.
- Snapshots: sidekick carries the raw `$?s705034[...]` text only. No Ranger video index.
