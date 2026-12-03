# 0014. Legion's Presence imp Fire bonus gates on the imp's effect 1

- Status: accepted (mentor M-10-A2, 2026-12-03)
- Date: 2026-12-03

## Context

Legion's Presence `804879`, claim 351: "Fire damage dealt by Hellfire Imps is increased by $s2%". In Spell.dbc
(`/srv/coa/server-data/dbc`, sha256 `4e4ed9ba`) Effect[0] is SPELL_EFFECT_APPLY_AREA_AURA_RAID (the class contract
makes it +10% damage done, all schools), Effect[1] and Effect[2] are effect 190
SPELL_EFFECT_ASCENSION_APPLY_AURA_TO_SUMMONS; Effect[1] BasePoints 149 + 1 = +150%.

The Hellfire Imp `50301` is a map summon, not in the player's `m_Controlled`, so `UnitAura::FillTargetMap` never gives
it Effect[1]. The Xoroth `Factor` (`AscensionXorothContracts.cpp`) stands in for it with x2.5, but gated that on
`!caster->HasAura(804879, player)`. The imp always holds an application of 804879 through Effect[0], as a raid member of
its owner, so the gate was off and the imp kept only the +10%: lot E6b measured +7 to +9% (prove e6b-08, e6b-09).
`HasAura` with a required effect mask cannot tell them apart, because it tests the base aura's mask, not the
application's.

Mentor M-10-A2 asked for an `aura_amount` read of Effect[1] on the imp before the change. No harness metric reads an
aura effect on a map summon (`pet_aura_amount` reads a guardian or companion pet, and the aura's base effect, not the
application). The damage answers it instead: with Effect[1] on the imp, the engine alone would have given x2.5 before
the change; E6b read 109 against 117 to 125 per hit.

## Options

- Give map summons the effect 190 auras in the engine (`SpellAuras.cpp`, shared by every class).
- Gate the x2.5 on the imp's application lacking Effect[1] (`GetAuraApplication(...)->HasEffect(EFFECT_1)`).

## Decision

`Factor` applies x2.5 to the Hellfire Imp's damage when the player holds 804879 and the imp's 804879 application from
that player is missing or lacks Effect[1]. Only the class code changes.

## Consequences

- Expected decomposition: x2.5 from Effect[1] times x1.10 from Effect[0] on the imp = x2.75. Firebolt `800444` reads
  109 without Presence and 297 with it: trunc(trunc(109 x 1.10) x 2.5) = trunc(119 x 2.5) = 297, ratio 2.72; a hit
  landed before the area aura's next update reaches the new imp reads trunc(109 x 2.5) = 272, which also shows the
  Effect[0] part is present on the imp afterwards.
- Regression: the class-file behaviour `804879 hit_ratio imp_fire`: control Call: Hellfire Imp `804883`; treatment
  Legion's Presence first, then the imp; Sever `501505` engages the dummy; 32 trials per arm in 2 parts. Counted pair
  f7-04 on this build: ratio 2.6777 and 2.6883 (+167.8% and +168.8% against 175 +- 8.75), ok on both runs. Casting
  Presence after the summon (f7-02) caught imp hits of 109 landed before the cast.
