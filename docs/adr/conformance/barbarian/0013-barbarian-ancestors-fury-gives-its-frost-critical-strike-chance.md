# 0013. Ancestor's Fury gives Unbridled Rage its Frost critical strike chance

- Status: accepted
- Date: 2026-12-07
- Owner ruling: Q-bb-8, answer A (2026-12-07); mentor decision M-7-1, fix note F-bb-13

## Context

Ancestor's Fury `705168`: "Unbridled Rage now also increases your Frost damage and critical strike chance by
`$s1`%." Both effects are aura 107 (flat modifier) with MiscValue 23 (`SPELLMOD_EFFECT3`), BasePoints 9 + 1 = 10.
Effect[0] selects Unbridled Rage `801761`, whose third effect is the Frost damage done aura: the Frost half works.
Effect[1] selects the hidden companion `801762` "Unbridled Rage" (DurationIndex 31 = 8000 ms), whose only effect is
aura 350 `SPELL_AURA_ASCENSION_MOD_CRIT_CHANCE` with MiscValue 16 (Frost) and an amount of 0.

Nothing on this server applied `801762`, and even applied it would stay at 0: a modifier of operation 23 reaches effect
index 2 only (`Unit::ApplyEffectModifiers`), and `801762` has no third effect. Lot A2b read the Frost critical chance of
Breath of The North `802391` unchanged with the talent and the rage.

Live (combat logs indexed in `coa-log-history`): from 2026-08-22 every Unbridled Rage of every Barbarian came with
`801762`, lasting 7.9 to 8.5 s and never extended with the rage; the Frost critical strike rates of the one player
who shows the Frost half read no gain (34.0% with `801762` on, 34.9% outside the rage). Live followed the data, not the
text. The owner chose the text (answer A).

## Options

- A: deliver the text with the shipped aura: Frost school, 8 s from the cast, not extended with the rage.
- B: as A, but the bonus lasts as long as Unbridled Rage.
- C: follow live: no critical strike chance, the words leave the client text.

## Decision

A, class code only. In the Barbarian lifecycle AuraScript, where the application of `801761` already casts Raging
Spirit `521240` (it runs on application and re-application), a player with `705168` also gets `801762`, cast with the
amount of `705168` Effect[1] as the base of its effect 0 (`CastCustomSpell`, `SPELLVALUE_BASE_POINT0`). The number 10
comes from the talent's aura, not from the code. The triggered cast ignores the category cooldown it shares with
`801761`. No SQL, no DBC override, no engine file; the two `Extend` calls of `801761` are unchanged.

## Consequences

- A Barbarian who knows Ancestor's Fury and gains Unbridled Rage has +10 points of critical strike chance on spells
  whose school includes Frost for 8 s; a new cast of Unbridled Rage renews it. The melee critical chance field does not
  move (aura 350 reaches it only with the Physical mask). Without the talent nothing changes. The server departs from
  live, which never gave the gain, by the owner's ruling.
- `801762` is not removed with `801761` and not extended with it (answer A). Whether `801762` alone keeps the enrage
  aura state after `801761` is dispelled was not read (both carry Dispel 9 and Mechanic 31, as on live).
- Scenario `barbarian-ancestors-fury-critical-strike-chance`: no talent (no companion, chances at the baseline), the
  talent (companion with amount 10, Frost +10, melee +0), a second rage 4 s later renewing the companion, and 8.5 s
  after that cast the companion gone and the Frost chance back at the baseline.
- `classes/barbarian.json`: `705168` entries `frost_damage` (unchanged, pooled over 3 parts of 166 trials),
  `frost_spell_crit` (+10 points, counted) and `melee_crit` (control, gain 0). Row 134 holds two stated claims.
