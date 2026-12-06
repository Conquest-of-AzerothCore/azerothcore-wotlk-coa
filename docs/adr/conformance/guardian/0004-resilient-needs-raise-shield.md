# 0004. Resilient needs Raise Shield

- Status: accepted (mentor M-5-1 F2-a, 2026-12-04)
- Date: 2026-12-04

## Context

Resilient `707137` (claim 270): "Blocking an attack while Raise Shield is active now increases your maximum health by
${$707140m1+$707140ppl1+$STA*.1+$AP*.11} for $707140d." The client DBC text and the bindmysoul and coabuildhub snapshots
read the same. In Spell.dbc (`/srv/coa/server-data/dbc`, sha256 `4e4ed9ba...`) `707137` Effect[0] is aura 42
SPELL_AURA_PROC_TRIGGER_SPELL triggering Resilient Constitution `707140`; no DBC field encodes the Raise Shield
condition. Raise Shield `500168` requires Tower Formation `800317` (CasterAuraSpell) and has ProcFlags 0,
ProcCharges 0 and AuraInterruptFlags 0, so a block does not consume it.

`AscensionGuardianEvents.cpp` case `707137` accepted a block while the owner had Tower Formation `800317`, the
prerequisite of Raise Shield, not Raise Shield itself (introduced in 4ced460235 with no source cited). Lot V3 counted
pair p01 (both runs, level 60): Tower Formation cast for real, Raise Shield not cast, one blocked Speed Slash
`2118233`, and `707140` reached 1 stack where the tooltip gives 0. Live logs (186, `coa-history`) hold no `707140`
event, so they neither confirm nor contradict the code.

## Options

- Keep Tower Formation as the condition and align the tooltip text to it.
- Require the Raise Shield aura `500168` on the blocking Guardian, as the tooltip says and as the Raise Shield energy
  refund on block already does (`HandleAscensionClassMechanicsBlock`).

## Decision

Case `707137` requires a block while the owner has the Raise Shield aura `500168`.

## Consequences

- A block grants Resilient Constitution only while Raise Shield is active; Tower Formation alone no longer does.
- Regression: the class-file behaviours `707137 metric_delta block_raised` (Tower Formation then Raise Shield cast,
  one blocked strike, 1 stack), `707137 metric_delta block_tower_only` (Tower Formation only, 0) and
  `707137 metric_delta block_no_raise` (neither, 0), proven in counted pair f01 (both runs, level 60).
