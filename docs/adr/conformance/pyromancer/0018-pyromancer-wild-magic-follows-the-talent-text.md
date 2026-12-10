# 0018. Pyromancer Wild Magic follows the talent text: 50% + 16.5% of Intellect

- Status: accepted
- Date: 2026-12-07
- Mentor record: M-2e-2 (lot D1 fix note 705559, claim 204)

## Context

Wild Magic 705559, the talent node the player reads, says Dragon's Wrath damage "has a `$707651h`% chance to become
unstable, dealing `${$707651m1+$707651ppl1+$INT*0.165}`% additional damage as Magic damage, but burning
`${$707651m2+$707651ppl2+$INT*.4}` mana." In Spell.dbc (`/srv/coa/server-data/dbc`, sha 4e4ed9ba) the helper 707651
that the talent installs has ProcChance 50, effect 0 = 50 (BasePoints 49) and effect 1 = 85 (BasePoints 84), no
points per level. 707651's own description repeats the sentence with `$INT*0.125`, but its attributes hold
`SPELL_ATTR0_DO_NOT_DISPLAY`: the player never reads it. The bindmysoul talent snapshot shows "16.5% Intellect".

The class used the hidden value: `player->GetStat(STAT_INTELLECT) * .125f` in the Dragon's Wrath hook of
`AscensionPyromancerAbilities.cpp`. Lot D1 measured 57 at Intellect 131 on an 87 Dragon's Wrath hit (62 by the
text) and 166 at Intellect 1131 (205 by the text). Live logs are silent: no event of 804103, 705559, 707651 or 800957
in 186 logs; Dragon's Wrath 802173 has 3,312 hits there, none followed by a Wild Magic hit.

## Options

- Keep 0.125, the hidden helper's text.
- Use 0.165, the talent text the player is shown.

## Decision

0.165. The server follows the value the player is shown (the principle of owner ruling O-37, and the standing fact
that coefficients take the tooltip unless live logs contradict); a code constant is not an expectation, and live has
no reading. Only the Intellect share of the damage percent changes. The mana burn (85 + Intellect x 0.4) and the
50 / 85 read from 707651 are unchanged.

Regression: `scenarios/pyromancer-wild-magic-intellect-coefficient.json`, level 60, crits off, spell penetration.
Fourteen Dragon's Wrath hits of 87 per arm; every 804103 hit is 62 at Intellect 131 and 205 at Intellect 1131
(within 1); no proc in 14 hits has probability 1 in 16,384 per arm. A caster without the talent deals no 804103
damage.

## Consequences

- Claim 204 is judged against 0.165; lot D1b re-proves `damage_int131` and `damage_int1131`.
- `scenarios/pyromancer-wild-magic.json` still describes the hook with 0.125 in its contract text; its assertions do
  not read the coefficient.
- No engine file and no other class.
