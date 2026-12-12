# 0010. Reverse Wound extends Accelerated Recovery only with Saviour

- Status: accepted
- Date: 2026-12-08
- Mentor rulings: M-1e-3 H2-3 (confirmed defect, lane F15, no owner card)

## Context

Reverse Wound (nine ranks `801303`, `501805`-`501811`, `572628`; server `Spell.dbc`, sha256
`4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`) reads `$?s706109[Extends the duration of
Accelerated Recovery by $/1000;804679s1 sec.][]`, and Saviour `706109` (a passive dummy aura) reads "Reverse Wound now
extends the duration of Accelerated Recovery by 2 sec". Every rank's Effect[1] is an unconditional
`SPELL_EFFECT_TRIGGER_SPELL` `804679` (effect 177 `ASCENSION_MODIFY_AURA_DURATION`, BasePoints 1999 + 1 = 2000 ms on
the Accelerated Recovery chain `800857`), so the server extended without the talent: lot H2 read 12385 ms remaining
with and without `706109` (10400 ms expected without).

Live (mentor's read): Accelerated Recovery `501777` windows per caster and target with no refresh and no Fortify
Timeline inside: 980 windows without a Reverse Wound heal last 21.0 s to the half second; of the 16 windows with one
or two Reverse Wound heals of the same caster on the same target, 14 last 21.0 s, one 20.5 s, one 17.5 s, none
longer (logs 98, 99, 183, 192, 193, 260; two casters). Live does not extend unconditionally; no window shows the
+2 s with the talent.

## Options

- A spell script on the nine ranks preventing Effect[1] without the talent. Rejected: binding it needs a
  `spell_script_names` row (SQL, not authorised).
- Drop Effect[1] in the class contract and cast `804679` from the class hit hook when the caster has Saviour, the
  shape Fortify Timeline already uses (`IsRank(..., Fortify)` effect 1 dropped, `ExtendRecovery` from
  `OnSpellHitResult`). Chosen.

## Decision

`ApplyTimeContracts` sets Effect[1] to 0 on every Reverse Wound rank whose Effect[1] is the `804679` trigger.
`chronomancer_time_casts::OnSpellHitResult` casts `804679` (triggered, by the caster) on each unit a Reverse Wound
rank hits when the caster has the `706109` aura. The heal (Effect[0]) and every proc on it are unchanged.

## Consequences

- Regression `chronomancer-reverse-wound-extension-needs-saviour`: Accelerated Recovery remaining 3000 ms after a
  Reverse Wound cast is 10382 ms without Saviour and 12382 ms with it (bands [9900, 10900] and [11900, 12900]);
  Constant Recovery `555729` still grants Recovering `680843` on the heal, with the extension.
- Lot H2's `706109 rw_extend` turns ok. Claim 250.
