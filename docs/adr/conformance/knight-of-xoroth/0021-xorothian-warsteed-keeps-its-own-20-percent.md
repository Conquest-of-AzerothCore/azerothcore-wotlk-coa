# 0021. Xorothian Warsteed keeps its own 20% against the riding-skill rule

- Status: accepted (owner Q-kx-4 a, 2026-12-03; mentor M-12 A4)
- Date: 2026-12-03

## Context

Claim 327: Xorothian Warsteed `804703`, "Mount your Xorothian Warsteed, increasing movement speed by $s1%." Claim 341:
Hellfire Stirrups `804785`, "Increases the mount speed of Xorothian Warsteed by $s1% for $d."

In Spell.dbc (`/srv/coa/server-data/dbc`, sha256 `4e4ed9ba`) `804703` Effect[0] is aura 32
SPELL_AURA_MOD_INCREASE_MOUNTED_SPEED with BasePoints 19, DieSides 1: `$s1` is 20. The shared rule
`LearnedMountSpeed::OnAfterAuraEffectCalculateAmount` (`AscensionMountSpeed.cpp`) rewrites the amount of every learned
mount's aura 32 to the speed of the riding skill (`GetRidingGroundMountSpeed`: 100 from a riding skill of 150). It runs
after the Knight's own `DoEffectCalcAmount` hook (`SpellAuraEffects.cpp` script hooks, then the UnitScript hooks), and a
Knight UnitScript on the same hook would register earlier than the mount rule (`CoAScriptLoader.cpp:582` Xoroth,
`:917` mount speed) and lose too. The Warsteed therefore read 100 on a real cast, and Stirrups, which added the live
Warsteed amount, read 175 instead of 95.

The owner's answer to card Q-kx-4 is option a: the Warsteed gives its written 20%, and Stirrups' 75% adds to it
("Warsteed +20%, Stirrups +95% for 5 sec").

## Options

- A one-spell exception for `804703` in the shared `AscensionMountSpeed.cpp`: a shared CoA file, which prints the
  finished-class rerun.
- Keep the Knight's own amount in `AscensionXorothAuras.cpp` (chosen).

## Decision

`AscensionXorothAuras.cpp` only. Effect 0 of `804703` sets `canBeRecalculated` to false in its calculate hook. The
effect 1 apply hook of `804703` (`REAL_OR_REAPPLY`) puts effect 0 back to the spell's own value
(`Amount(804703, EFFECT_0)`, 20) with `AuraEffect::ChangeAmount` when it differs, before `UpdateSpeed`.
`ChangeAmount` handles the effect with `AURA_EFFECT_HANDLE_CHANGE_AMOUNT` only, so it does not re-enter that apply hook
(`AuraScript::EffectApplyHandler::Call` filters on the hook's `REAL_OR_REAPPLY` mask), and `RecalculateAmount` honours
the flag (the battleground hook calls it). Stirrups' calculate hook adds `Amount(804703, EFFECT_0)` instead of the live
Warsteed amount, so its 95 does not depend on the order in which the amounts are fixed.

## Consequences

- The mounted run speed is 1.2 with the Warsteed and 1.95 with Stirrups, for any riding skill; the amount of effect 0
  reads 20 after a real cast.
- The shared mount rule is unchanged: every other learned mount still takes the riding-skill speed, and the finished
  classes' files are not touched.
- Regressions (lot F9b): `804703` `amount_e0` and `mounted_speed` (real cast, riding rule active) and `804785`
  `stirrups_speed` (1.2 to 1.95, Warsteed learned). The `804785` data label `aura_amount e0 #0` is dropped: its expected
  75 is the clause's increment, not the stored sum, which mounted speed takes as the maximum aura-32 modifier
  (`Unit.cpp:12617-12621`).
