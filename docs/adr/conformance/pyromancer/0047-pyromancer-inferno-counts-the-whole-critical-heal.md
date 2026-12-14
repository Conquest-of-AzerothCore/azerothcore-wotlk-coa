# 0047. Pyromancer Inferno counts the whole critical heal

- Status: accepted
- Date: 2026-12-14
- Issue: #15772
- Extends: ADR 0013

## Context

Inferno 806736 reads "Direct healing critical strikes have a `$h%` chance to create an Inferno around the target. Can
only occur once every 5 sec." (ProcChance 50). The class event handler (`AscensionPyromancerEvents.cpp`, `HealAmount`)
reads `HealInfo::GetEffectiveHeal()` for every event except Shielded by Flames 704275 (ADR 0013), and the proc test
returns early when both damage and healing are zero. A critical heal on a full-health ally has an effective heal of 0,
so it never created an Inferno.

The text sets no effective-heal condition. Archived live logs (investigation of #15772, all logs with 807944): of
3,792 Inferno applications, 2,954 followed only critical heals that were entirely overheal, and 838 an effective
critical heal.

## Options

- Keep the effective heal: contradicts the live logs.
- Read `HealInfo::GetHeal()` for every heal event of the class: changes other talents whose text or logs were not
  checked for this question.
- Read `HealInfo::GetHeal()` for 806736 as for 704275.

## Decision

The third option. `HealAmount` returns the whole heal for 704275 and 806736 and the effective heal for every other
event. The Inferno proc uses no heal amount, so only its gate changes; the 50% roll and the 5 s gate stay.

Regression: `scenarios/pyromancer-inferno-overhealed-critical-heal-15772.json`: with the roll forced, a critical heal
on a full-health ally (all overheal) creates one Inferno 807944 on the ally; a non-critical heal on the same ally
creates none.

## Consequences

- The class entries of 806736 and 807944 keep their assertions: they heal damaged allies or a damaged caster.
- Other heal events of the class keep the effective heal (ADR 0013).
- No engine file, no SQL and no other class.
