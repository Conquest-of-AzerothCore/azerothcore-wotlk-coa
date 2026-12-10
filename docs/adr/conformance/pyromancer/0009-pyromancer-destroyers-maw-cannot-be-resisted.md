# 0009. Pyromancer Destroyer's Maw cannot be resisted

- Status: accepted
- Date: 2026-12-07
- Mentor approval: M-2b-1 (lot D2 fix note 01, claim 299)

## Context

Every rank of Destroyer's Maw (802107, 502107-502113) reads "dealing ... Fire damage that cannot be resisted." None
of them carries a resistance attribute in Spell.dbc (`/srv/coa/server-data/dbc`, sha 4e4ed9ba; `AttributesEx4` 0,
SchoolMask 4, effect 0 SPELL_EFFECT_SCHOOL_DAMAGE), and the class contract exempted only 802173, 520826, 680370 and
680371 from resistance, so `Unit::CalcAbsorbResist` rolled the partial resist for the Maw. Lot D2 measured 268 and 175
damage against an unresisted 851..912 on a dummy with 5000 Fire resistance.

Live (mentor's parse of the raw logs, 9 logs, 53 targets): 0 of 100 Destroyer's Maw hits carry a resisted amount,
while the same casters' Flare Bolt, Flames of Neltharion, Dragon Leap, Firefall and Meteor are partly resisted on the
same targets. Two Maw outcomes are plain misses: the spell can still miss. The text does not name absorption (Dragon's
Wrath's does: "piercing all resistances and absorption effects"), and live has too few absorbs to decide.

## Options

- `AscensionIgnoreAbsorbAndResistance`: returns before the absorbs too, which the text does not say.
- `SPELL_ATTR3_ALWAYS_HIT`: removes misses, which live still shows.
- The stock attribute `SPELL_ATTR4_NO_CAST_LOG` ("Cannot be resisted", `SharedDefines.h`): it skips the partial resist
  of `Unit::CalcAbsorbResist` and the debuff resist roll of `Unit::MagicSpellHitResult`, and keeps absorbs and the
  hit roll. Necromancer and Venomancer contracts already use it for the same wording.

## Decision

The third option. `ApplyContracts` (`AscensionPyromancerContracts.cpp`) adds `SPELL_ATTR4_NO_CAST_LOG` to every spell
of the 802107 chain (`Named(info, 802107)`; `spell_ranks` lists 802107 and 502107-502113).

Regression: `scenarios/pyromancer-destroyers-maw-ignores-resistance.json`, level 60, no spell penetration, crits off.
Rank 7 502112 on a dummy with 5000 Fire resistance (Dragon Skin 681314 effect 1) lands in 851..912 with no resisted
amount. Controls: Flare Bolt rank 9 502018 on the same fixture lands under its unresisted minimum with a resisted
amount (entry 36 uses the linear monster resistance: at the 75% cap the discrete roll resists 60 to 90% of every
hit), and the Maw on a dummy with a 300 point Staffguard 706583 loses the 300 to the absorb.

## Consequences

- Claim 299 is judged against the unresisted range; absorbs and misses still apply to the Maw.
- No text change; no engine file and no other class.
