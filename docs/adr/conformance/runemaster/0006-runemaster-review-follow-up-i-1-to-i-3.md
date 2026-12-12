# 0006. Runemaster review follow-up I-1 to I-3

- Status: accepted
- Date: 2026-12-07
- Source: independent review RV-1 of PR #15180 (0 critical, 3 important, 7 minor findings), lane F round 13

## Context

[ADR 0005](0005-runemaster-server-fixes-f-22-to-f-26.md) records fixes F-22 to F-26 and stays as written, except for
two pointers to this record. The review of the class branch found that three of those fixes did less, or did it less
safely, than ADR 0005 states:

- I-1: the Ice leg of Expansive Engraver `807496` (F-23) could never reach Icebound Momentum `712491`. The copy
  carries `SPELL_ATTR2_CANT_CRIT`, set at load in `AscensionRunemasterTalentProcs.cpp` since #6503 ("copies ... without
  a second crit", `runemaster-ice-engraving-native-momentum-6354`), so `Unit::SpellTakenCritChance` returned 0 after
  the hook had added its 30 points. The only regression observed Ice Engraving `653217`.
- I-2: Forbidden Engraving `705543` (F-25, Q-rm-14 A, "whole damage") did not raise the attack power term of Firebrand
  `653210`. A periodic attack power term takes `SPELLMOD_AP_DOT_COEFFICIENT`, not `SPELLMOD_AP_COEFFICIENT`
  (`Unit::ApplyAscensionCoefficientMods`), and Firebrand is the one periodic Weapon Engraving
  (`spell_bonus_data` 0.075 x attack power per stack). The spell power term was already covered:
  `SPELLMOD_SP_COEFFICIENT` applies to direct and periodic damage. The three effects of `705543` are in use.
- I-3: with the talent and Air Engraving held, the Fire Engraving proc check applied Firebrand inside `DoCheckProc`,
  which runs while the proc engine walks the actor's applied auras (`Unit::GetProcAurasTriggeredOnEvent`).

## Options

- I-1, remove `SPELL_ATTR2_CANT_CRIT` from `712491`. Not chosen here: it changes the copy for every Runemaster, with
  or without the talent, and reverses the #6354 contract. Evidence for it is recorded below as an owner question.
- I-1, drop the Icebound Momentum half and record it as not delivered. Rejected: the tooltip names both spells and
  nothing contradicts it.
- I-1, keep the attribute and let the talent alone make the copy crit. Chosen.
- I-2, a fourth aura effect on `705543`. Not possible: no free effect.
- I-2, an `AuraScript` on `705543`. Rejected: it needs a `spell_script_names` row for a modifier that the existing
  aura hooks of the same file can own.
- I-2, scale the whole Firebrand tick in a damage hook. Rejected: the tick's other terms already carry the 20%, and a
  hook cannot isolate the attack power term.
- I-2, a fourth spell modifier owned by the `705543` aura. Chosen.
- I-3, defer the application to the player's event queue, as `spell_mage.cpp` (Combustion) and
  `instance_the_botanica.cpp` do. Chosen.

## Decision

| Finding | Claim | Change | Regression |
|---|---|---|---|
| I-1 | 402 | `runemaster_expansive_engraver_ice` (`AscensionRunemasterTalentMechanics.cpp`) keeps `ALLSPELLHOOK_ON_CRIT_CHANCE` for Ice Engraving `653217` and adds `ALLSPELLHOOK_ON_CALCULATED_TARGET` for the copy `712491`: against a target holding the caster's Firebrand `653210` it rolls Effect[2] (30) as the copy's critical chance. `SPELL_ATTR2_CANT_CRIT` stays, so the copy never crits without the talent or without the Firebrand, and the 30 points are its whole chance with them. | `runemaster-expansive-engraver-momentum-crit` (100 copies per arm: 40 and 31 critical in two runs with the talent and the Firebrand, band 14 to 47; 0 without the talent, 0 without the Firebrand); entry `807496 momentum_firebrand_crit` (crit_rate, 130 parts: 0 of 23270 against 7033 of 23270, +30.22 points, 99% interval +29.45 to +31.00; second run +29.88); `runemaster-ice-engraving-native-momentum-6354` unchanged in its asserts |
| I-2 | 171 | `runemaster_talent_events` (`AscensionRunemasterTalents.cpp`, `OnAuraApply` and `OnAuraRemove`) gives the `705543` aura a fourth percent modifier, `SPELLMOD_AP_DOT_COEFFICIENT`, with the amount of Effect[0] and the Weapon Engraving mask (word 0 `0x20000`); it is removed and freed with the aura. No SQL. | `runemaster-audit-2722-forbidden-engraving`, second Runemaster with 5000 attack power: Firebrand periodic power terms 1.2014, a landed detonation 1.2007 (band 1.195 to 1.205; about 1.04 without the modifier) |
| I-3 | 403 | `aura_ascension_runemaster_fire_engraving::Check` (`AscensionRunemasterSecondary.cpp`) queues the Firebrand application on the player's event queue (1 ms, target looked up again and alive) instead of applying it inside the proc walk. The roll and its chance are unchanged. | `runemaster-expansive-engraver-fire-chance` (at least 48 of 50 with the talent and Air Engraving) and the other Fire Engraving and Firebrand scenarios, unchanged |

### Owner question left open by I-1

The live logs show the copy critting on its own roll. In an Ascension combat log of 2026-08-29, `712491` crit 31
times in 272 hits: 5 of 68 on targets without the player's Firebrand and 26 of 204 on targets with it, while the same
player's Ice Engraving `653217` crit 17 of 109 and 30 of 224 (no visible talent gain, so the player most likely did not
hold Expansive Engraver). Paired with the hit that triggered each copy, 19 critical copies followed a non-critical hit
and 18 non-critical copies followed a critical one. The DBC record of `712491` has no `SPELL_ATTR2_CANT_CRIT`. Under
the owner rule "live, then DBC, then tooltip" the copy would crit at the caster's own chance and the talent would add
30 points to it; the server keeps the #6503 rule (no second crit) until the owner rules, because that is a change for
every Runemaster and not what the review reported.

## Consequences

- C++ touches three Runemaster files only; no engine file, no SQL.
- The copy `712491` now has a critical hit in one case only (talent held, caster's Firebrand on the target). The
  hook fills a critical result the engine roll left empty. If a ruling removes `SPELL_ATTR2_CANT_CRIT`, it must move
  back to `ALLSPELLHOOK_ON_CRIT_CHANCE` to add exactly 30 points; as written it would then give own chance +
  (1 - own chance) x 30%.
- The fourth modifier of `705543` is not an aura effect: `spell_modifier` reads of operation 39 are outside the
  harness range (operations up to 31), so its regression is the done-damage read and the landed detonation.
- The Firebrand detonation is copied by Icebound Momentum like any other hit; the momentum scenario removes the
  Firebrand after each cast to count one copy per cast.
- With the talent and Air Engraving held, a Firebrand from the proc check now lands on the next world update instead
  of inside the triggering hit. The harness metric `aura_proc_rate` still reads 0 for Fire Engraving `653211` in that
  state, because the check keeps its own roll and returns false.
- `runemaster-burned-etching` and `runemaster-ice-engraving-native-momentum-6354` read a copy ratio on a non-physical
  hit without a penetration fixture and followed main's monster resistance roll (0.080 against 0.10, and a copy of 5
  against 6 on an 82 hit, in one run of round 13); both now hold spell penetration `823764`, as the sixteen
  scenarios of ADR 0005 do.

## Owner ruling O-p (2026-12-07, lane F round 14)

The owner answered the question above: Icebound Momentum `712491` crits on its own roll, as live does. This ruling
supersedes, for `712491` only, the rule #6503 introduced (a copy takes no second crit) and the I-1 choice above
("keep the attribute and let the talent alone make the copy crit"). The text above stays as the record of round 13.

- Evidence: the live log of 2026-08-29 quoted above (31 critical copies of 272, 5 of 68 without the player's
  Firebrand, crit and non-crit copies after both kinds of triggering hit) and the DBC record (`AttributesEx2` 0).
- Change: `runemaster_ley_power_metadata` (`AscensionRunemasterTalentProcs.cpp`) no longer sets
  `SPELL_ATTR2_CANT_CRIT` on `712491`; Water Engraving's Frost hit and the Arcane Engraving detonation, which the
  ruling does not name, keep it. The copy is a Frost spell of the magic class, so it rolls the caster's Frost spell
  critical chance, and a critical copy deals the stock spell critical multiplier (1.5) on the copied amount, whether
  the triggering hit was critical or not.
- Expansive Engraver `807496`: `runemaster_expansive_engraver_ice` is back to `ALLSPELLHOOK_ON_CRIT_CHANCE` alone, for
  both `653217` and `712491`; the `ALLSPELLHOOK_ON_CALCULATED_TARGET` roll of round 13 is removed, as the consequence
  above required, so the 30 points are added once to the own chance. The victim-side terms of
  `Unit::SpellTakenCritChance` now apply to the copy as they do to Ice Engraving (review finding n-1).
- Regressions: `runemaster-ice-engraving-native-momentum-6354` no longer asserts "without a second crit": it reads the
  chance of the copy (3.7175, the Frost sheet chance of the fixture), keeps the eight percent read with spell crits
  off, and adds a third Runemaster whose forced critical copy is one critical hit of 15 on a Blast of 136, and of 16
  on a Blast of 139 (eight percent, rounded down, times 1.5). `runemaster-expansive-engraver-momentum-crit` reads the
  chance of the copy without a roll (own chance, +0 without the talent or without the Firebrand, +29.999999 with both)
  and counts landed copies: 16 to 53 critical of 100 with both (30 and 35 in two runs), at most 13 otherwise (4 and
  3 without the talent, 2 and 4 without the Firebrand).
- The entry `807496 momentum_firebrand_crit` keeps its expectation of 30 points; its counted pair (r13i1s, +30.22
  and +29.88) was measured from an own chance of 0 and is not rerun: the control arm now sits at the own chance.
