# 0018. Lunar Combatant adds all spell power to weapon damage

- Status: accepted (owner ruling Starcaller Q-sc-3, 2026-12-02)
- Date: 2026-12-02

## Context

Lunar Combatant `805828` reads "You gain Intellect equal to $s1% of your Strength and your weapon damage is
increased by your Spell Power." The DBC carries only the Intellect share (Effect[0] aura 327, 20% of Strength); the
weapon damage clause is class code in `Player::CalculateMinMaxDamage` (`StatSystem.cpp`), which added the Arcane spell
power times 0.2 to the weapon base value of a Starcaller with `805828`. The 0.2 had no DBC, tooltip or live source.

A lane F pair on the pre-fix build read, with the "Warden fixed" staff (40-40) and +20000 spell power, a minimum
weapon damage gain of 4000 when `805828` is learned, and 3650 per plain auto attack on the level 60 dummy, in both
runs.

## Options

- Keep the 0.2 factor and align the text.
- One weapon damage per spell power point, as the text reads (owner card Q-sc-3, option A).

## Decision

The owner chose A on 2026-12-02: the factor is 1. The gate (a Starcaller with `805828`, a usable attack type) is
unchanged.

## Consequences

- With `805828`, every point of Arcane spell power adds one point to the minimum and maximum damage of each usable
  weapon, before the weapon percent modifiers; spells that read weapon damage grow with it.
- Regression: class-file behaviours `805828 behaviour_metric_delta weapon_sp_min` (+20000 minimum weapon damage for
  +20000 spell power) and `weapon_sp` (+18353 per plain auto attack after the dummy's armor).
