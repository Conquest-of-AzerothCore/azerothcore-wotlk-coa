# 0011. Lethal Cunning grants an Advantage stack on entering Elude

- Status: accepted (owner ruling Q-rg-17 `at_entry`, 2026-11-27)
- Date: 2026-11-27

## Context

Lethal Cunning `704320` (server Spell.dbc): "Entering Elude generates 1 stack of Advantage and $704321s2 Focus every
$704321t1 sec for $704321d." On the Elude aura (`HandleAscensionClassMechanicsAuraApply`,
`AscensionClassMechanics.cpp`) the Ranger code casts `704321`, whose Effect[0] aura 23 triggers Advantage buffer
`524860` (`SPELL_EFFECT_TRIGGER_SPELL` Advantage `804329`) and Effect[1] aura 24 gives 10 Focus, both every 5000 ms
with no initial tick. The first stack came at 5 s (flow/la Q-la-2: Advantage 1 at 5700 ms, 2 at 10700 ms). No live
evidence exists (0 events for `704320`).

The owner ruled: one Advantage stack on entering Elude, then one every 5 s.

## Options

- Cast `524860` once in the same Elude hook, after `704321`.
- Set `SPELL_ATTR5_EXTRA_INITIAL_PERIOD` on `704321`: it would also give Focus at entry, which the ruling does not
  state.

## Decision

When the Ranger enters Elude with Lethal Cunning, the hook casts `704321` and then `524860` once (triggered). The
5 s period and its Focus are unchanged. No shared file changes.

## Consequences

- Advantage: 1 at entry, 2 at 5 s, 3 at 10 s (up to the 5-stack cap).
- Regression `apps/coa-gameplay-test/scenarios/ranger-lethal-cunning-advantage-on-elude-entry.json`: two level-60
  Rangers enter Elude with a real cast; with the talent 1 at entry, 1 at 4 s, 2 at 5.5 s, 3 at 10.5 s; without it 0
  at each point. Run `20261127-211959` read exactly that.
