# 0025. Skydiver is consumed by the next Skullpiercer or Precision Shot

- Status: accepted (mentor decision 13, M-r19-1)
- Date: 2026-11-28

## Context

Backstep `800685` (server Spell.dbc, `$?s705034` branch): "Your next Skullpiercer used before you hit the ground is
instant and deals $800684s2% increased damage for every $800685T2 second you were in the air, stacking $800684u
times." Skydiver `800684`'s own aura text: "Your next Skullpiercer or Precision Shot is instant and deals $S2%
increased damage per stack." Both modifiers sit on mask word 1 142606336 (Skullpiercer 134217728 + Precision Shot
8388608), so "next" covers both spells.

Skydiver has ProcFlags 0 and **ProcCharges 0**. `Aura` then does not use charges (`SpellAuras.cpp:373-374`), and
`Player::RemoveSpellMods` skips spell modifiers of auras without charges, so nothing spends Skydiver. Measured after
Ranger ADR 0024 (fix lane owner7, runs `20261127-235154` and `-235256`): 10 stacks at every read from 0 to 500 ms
after a Skullpiercer whose hit landed in that window. 800684 has no `spell_proc` row, so the `GetSpellProcEntry` skip
in `RemoveSpellMods` does not apply.

## Options

- (A) A Ranger class contract `ProcCharges = 1` on Skydiver: the engine drops the charge of every charged spell
  modifier that a cast used, as the CoA "next X" buffs already do (Chronomancer, Barbarian, Guardian, Primalist,
  Reaper contracts).
- (B) Remove Skydiver in `ranger_secondary_hits` after a Skullpiercer hit: it would keep Skydiver on a miss although
  the text says "used", needs a second path for Precision Shot and duplicates the engine rule.
- (C) Leave Skydiver reusable.

## Decision

Option (A). `ApplyAscensionRangerTalentContracts` (`AscensionRangerTalents.cpp`) sets `ProcCharges = 1` on 800684
when its SpellFamilyName is 27 and its ProcCharges is 0, and logs an error otherwise, as the neighbouring contracts do.
No engine file, no SQL, no client text.

Engine order within one Skullpiercer cast (read in the code by the mentor):

1. `Spell::_cast` sets the spell as the modifier taker (`Spell.cpp:4052`).
2. `HandleLaunchPhase()` (`:4058`) computes the damage; `SPELLMOD_DAMAGE` registers Skydiver in `m_appliedMods`.
3. `RemoveSpellMods` (`:4142`, delayed spell; Skullpiercer has Speed 60) drops the charge, and the last charge removes
   the aura with all its stacks (`SpellAuras.cpp:948-952`).
4. `OnSpellCast` (`:4203`) runs afterwards.

So the bonus is in the damage before the charge goes, while the arrow still travels.

## Consequences

- One Skullpiercer or Precision Shot per Skydiver build-up. While Backstep's aura lasts, its periodic creates a new
  one-stack Skydiver with one charge and rebuilds the stacks one tick at a time; Backstep itself is not ended. On flat
  ground the landing ends Skydiver before a second cast anyway.
- A missed Skullpiercer still consumes Skydiver (the engine rule for charged modifiers, matching "used").
- Anything that reads Skydiver after `Spell.cpp:4142` in the same cast, such as an `OnSpellCast` hook, sees it gone:
  a condition on its stacks must read them before launch.
- Regressions in the class file (`800685`): `skydiver_consumed` (10 stacks at 1200 ms after a real Backstep in the
  before phase; 0 to 1 stack 175 ms after a Skullpiercer in the after phase, after the hit), its companion
  `skydiver_consumed_hit` (the Skullpiercer hit counted at the same moment), and `skydiver_damage` re-run (+100% with
  one real Backstep per trial, so the bonus lands before the charge is dropped).

## References searched

- Combat logs (coa-history): see Ranger ADR 0024 (16 Backsteps, no Skydiver event, no Skullpiercer within 3 s).
  Nothing about consumption.
- Snapshots: sidekick carries the raw `$?s705034[...]` text; nothing else names Skydiver. No Ranger video index.
