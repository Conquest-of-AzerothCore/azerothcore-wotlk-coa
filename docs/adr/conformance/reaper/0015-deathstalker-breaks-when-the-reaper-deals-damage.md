# 0015. Deathstalker breaks when the Reaper deals damage

- Status: accepted (mentor M-r7-3, 2026-11-30)
- Date: 2026-11-30

## Context

Deathstalker `804054` (claim 309): "Mark an enemy target and increase your speed by $807775s1% while within $807776a2
yds of them for $d. Dealing damage will break the effect." Effect[0] triggers the caster's speed `807775` (aura 31 +40%,
aura 228, 15000 ms), Effect[1] triggers Anxiety `807776` on the target (a Humanoid only, Reaper ADR 0010) and Effect[2]
puts the mark (aura 4, 15000 ms) on the target. `807775` has AuraInterruptFlags 0, and 3.3.5 has no damage-dealt
interrupt flag (`SpellDefines.h`), so the sentence is a DBC silence: no code broke the effect. Live logs hold no
`804054` or `807775` event. The fix lane reproduced it before the change (exploratory run `20261130-150113`): 500 ms
after a Murder `504622` hit on the marked target, `807775` was still on the caster.

## Options

- Leave the effect running for its 15 sec whatever the caster does.
- Break it in Reaper code when the caster deals damage.

## Decision

`reaper_deathstalker_break` (UnitScript `OnDamage`, `AscensionReaperSecondary.cpp`): when a Reaper holding its own
`807775` deals damage greater than 0 to another unit, it loses `807775` and its `804054` mark (on the damaged unit, else
on the units within its visibility range that carry its mark). Anxiety `807776` is a separate 15 sec debuff and stays;
self damage (Masochistic Rage) does not break the effect.

## Consequences

- A Reaper loses the Deathstalker speed and mark on its first damaging hit on another unit; a Reaper who deals no
  damage keeps them for the full 15 sec.
- Catalog scenario `reaper-deathstalker-breaks-on-damage.json`: two Reapers enter Underwalk and cast Deathstalker on
  their own Kobold Vermin 6; one casts Murder `504622` after the global cooldown. Pair `20261130-151611` /
  `20261130-151645` (both runs): hit arm `807775` 0, mark 0, Anxiety 1 500 ms after the hit; control arm speed and
  mark present at 2.1 s and 14 s, speed remaining 14470 ms at 0.5 s, gone at 15.6 s.
