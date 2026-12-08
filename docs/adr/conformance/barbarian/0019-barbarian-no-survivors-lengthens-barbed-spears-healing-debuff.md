# 0019. No Survivors lengthens Barbed Spear's healing debuff

- Status: accepted
- Date: 2026-12-07
- Mentor decision M-10-5, fix note F-bb-19 (no owner question)

## Context

No Survivors `805864`: "Increases the duration of Maiming Spear and Barbed Spear by `$/1000;s1` sec." Effect[0] aura
107 `SPELLMOD_DURATION` +5000 ms on family word 0 5120 (Barbed Spear 1024, Maiming Spear 4096). Maiming Spear's slow is
its own spell `806892`, which carries the flag. Barbed Spear's duration is that of its triggered healing debuff
`560879` (DurationIndex 1 = 10000 ms), which has no SpellFamilyFlags; `Aura::CalcMaxDuration` applies the modifier
with the aura's own id, so the debuff kept 10 s. The debuff is hidden from the combat log: no live reading.

## Options

- A: add the talent's amount to the debuff's maximum duration in Barbarian class code.
- B: give `560879` the family flag 1024: every other modifier that selects that flag
  would reach the debuff too.
- C: change nothing.

## Decision

A. `barbarian_casts::OnCalcMaxDuration`: for `560879` with a positive duration whose caster is a Barbarian holding
`805864`, the amount of `805864` Effect[0] (read from the aura effect, 5000) is added to the duration. No family flag
on `560879`.

## Consequences

- Barbed Spear's healing debuff lasts 15 s with the talent, 10 s without; Maiming Spear is unchanged (native path).
- Scenario `barbarian-no-survivors-extends-barbed-spear`: without the talent 9494 ms left 500 ms after the cast and
  gone at 10.5 s; with it 14488 ms left, still on at 14 s, gone at 15.5 s; Maiming Spear's slow 14875 ms left, on at
  14 s, gone at 15.5 s.
- `classes/barbarian.json`: `805864` `barbed_survivor_lasts`, `barbed_survivor_ends`, `maiming_survivor_lasts`,
  `maiming_survivor_ends` (row 360); the no-talent arm is `560558 healing_reduced` (10000 ms).
