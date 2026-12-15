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

Inferno Explosion 806742 is a direct heal (SPELL_EFFECT_HEAL, AttributesEx2 0, so it can crit) that the Pyromancer
casts on allies from the Inferno 807944 aura (`AscensionPyromancerAuras.cpp`, `HealArea`). With Scepter of Fire 706860
the 10 s Inferno explodes at 4.9 s and 9.8 s, so the second explosion lands after the 5 s gate. Read as a whole heal,
a critical explosion on a full-health group would create or refresh Inferno with no heal cast. Archived live logs
contradict it: 806742 has 25,206 critical heals in 26 logs, and only 13 of 4,458 Inferno 807944 applications or
refreshes follow (<= 0.2 s, same caster and target) a critical 806742 that was entirely overheal.

## Decision

The third option, limited to heals other than Inferno Explosion 806742. `HealAmount` returns the whole heal for 704275
and for 806736 on every heal except 806742, and the effective heal for 806742 and every other event. An explosion
therefore passes the Inferno gate exactly as it did before #15772. The Inferno proc uses no heal amount, so only its
gate changes; the 50% roll and the 5 s gate stay.

Regressions:

- `scenarios/pyromancer-inferno-overhealed-critical-heal-15772.json`: with the roll forced, a critical heal on a
  full-health ally (all overheal) creates one Inferno 807944 on the ally; a non-critical heal on the same ally creates
  none.
- `scenarios/pyromancer-inferno-explosion-effective-heal-15772.json`: with Scepter of Fire, the roll and the crit
  forced, one critical heal on a full-health grouped ally creates one Inferno; its two critical, all-overheal
  explosions (4.9 s and 9.8 s) create or refresh none, and no Inferno remains on the ally 13 s after the cast.

## Consequences

- The class entries of 806736 and 807944 keep their assertions: they heal damaged allies or a damaged caster.
- Other heal events of the class keep the effective heal (ADR 0013).
- Observation, not changed: a critical explosion that heals a damaged ally still passes the gate, so it can create
  or refresh Inferno, as before #15772. The archived live logs show 2 of 4,458 Inferno applications or refreshes
  after an effective critical 806742, so live did not appear to chain Inferno from its explosions. Not reported, not
  changed.
- No engine file, no SQL and no other class.
