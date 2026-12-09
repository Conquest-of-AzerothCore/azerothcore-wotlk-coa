# 0019. Pyromancer Aspect's Blessing has a base use, so Flames of Fate gives three casts

- Status: accepted
- Date: 2026-12-07
- Mentor record: M-2e-3 (lot D1 fix note 707325, claim 239); issue #11857; reverses the #945 reading

## Context

Flames of Fate 707325 reads "Your Aspect's Blessing now affects `$s1` additional casts of Echo of Nozdormu, but its
cooldown is doubled, and its mana cost is increased by `$s3`%." (`$s1` = 2). Aspect's Blessing 802168: "Your next
Echo of Nozdormu or Flames of Neltharion is guaranteed to critically strike and triggers Aspect of Time". In
Spell.dbc (`/srv/coa/server-data/dbc`, sha 4e4ed9ba) 707325 effect 0 is `SPELLMOD_CHARGES` +2 on 802168, and 802168
has ProcCharges 0. `Aura::CalcMaxCharges` gives 0 + 2 = 2 charges and the class uses one per consuming cast; without
the talent the buff has no charges and goes after one cast. The talent therefore gave 2 casts in all, 1 additional.
Lot D1 measured 2 critical hits from 4 Echo casts after the blessing.

The #945 regression had kept that reading ("the DBC-derived 2"). Live now settles it: 47 Aspect's Blessing casts by
5 players in 9 logs. For three players (2026-07-12, 2026-08-10, 2026-08-23), every window that holds Echo hits and
ends before the 15 s expiry ends at the third consuming hit, 18 of 18; none ends at the second and none reaches a
fourth. The text and live agree on 1 + 2 = 3.

## Options

- In the class contract (`AscensionPyromancerContracts.cpp`), set 802168's `ProcCharges` to 1, as it already sets 3
  for 524707. The engine then counts 1 + 2 = 3 with the talent and 1 without, on application and on refresh.
- In the class aura script, add one charge when 802168 is applied with charges. The talent-less buff stays
  charge-less, but the refresh path and the shown charge count need their own handling.

## Decision

The contract option: two lines, the engine's own arithmetic, and the precedent of 524707. The count is not a
literal 3: it is the base use plus the talent's DBC `SPELLMOD_CHARGES`. Echo of Nozdormu and Flames of Neltharion are
delayed spells, so the engine drops the charged spell-mod aura at launch: without the talent the single charge goes
at launch, after the critical chance was rolled from the snapshot the class takes before the launch, so that cast
still crits and triggers Aspect of Time (both read the spell's snapshot, not the aura). 802168 carries no
`SPELLMOD_GLOBAL_COOLDOWN` modifier, so the global cooldown recalculation after the cast cannot register it again (no
guard like 524707's is needed); the regression reads each charge.

Regression: `scenarios/pyromancer-fix-945-flames-of-fate-charges.json`, rewritten in place, level 60, crits off,
Echo of Nozdormu learned through 800792 + 520937 and cast by 567590. With Flames of Fate: 3 charges after the cast,
2 after the first Echo, 1 after the second, no blessing after the third; four Echoes give three critical hits; the
cooldown is doubled. Without it: one Echo ends the blessing and one of two Echoes is critical.

## Consequences

- Claim 239 is judged against three casts; lot D1b re-proves `three_echo_crits` and `fourth_unaffected` and replays
  the entries that share the blessing.
- Without the talent the buff now carries one charge: the client sees a charged aura where it saw none.
- Flames of Neltharion consumes the same charges, as on live (observation of M-2e-3).
- No engine file and no other class.
