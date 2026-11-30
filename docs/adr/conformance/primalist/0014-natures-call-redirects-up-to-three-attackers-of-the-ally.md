# 0014. Nature's Call redirects up to three attackers of the ally

- Status: accepted (provisional number, numbered at merge; G-37 auto-settled alert #33; controller ruling OQ-4,
  2026-11-29)
- Date: 2026-11-29

## Context

Nature's Call 800146: "Call upon the aggressive nature within, leading up to 3 enemies attacking the ally target to
attack the Primalist instead for `$680430d`." `Spell.dbc` 800146 has one effect, `SPELL_EFFECT_DUMMY`
(`TARGET_UNIT_TARGET_ALLY`, `EffectRadiusIndex` 8 = 5 yd, `MaxAffectedTargets` 0), and no script was bound, so the
cast did nothing. 680430 carries `SPELL_EFFECT_ATTACK_ME` and `SPELL_AURA_MOD_TAUNT` on `TARGET_UNIT_TARGET_ENEMY`
for `DurationIndex` 27 (3000 ms). Live logs 8 and 15 show 7 casts of 800146 followed by 11 applications of 680430 on
1-3 enemies.

The tooltip and the live 1-3 enemies do not say which attackers are chosen when more than 3 attack the ally (OQ-4).

## Options

- Every hostile unit within the DBC 5 yd radius of the ally. Rejected by the controller (OQ-4): the radius is not a
  target filter in the text, and units near the ally need not attack it.
- The ally's current attackers. Chosen (OQ-4).

## Decision

New `spell_ascension_natures_call` (`AscensionPrimalistGrove.cpp`), bound to 800146 by
`rev_20261129_32_primalist_natures_call.sql`. On the `EFFECT_0` hit, it takes the ally's attackers
(`Unit::getAttackers`) that are alive, in the world and hostile to the Primalist, orders them by distance to the ally
(nearest first, ties by GUID), keeps at most 3 (the tooltip's "up to 3") and makes the Primalist cast 680430 on each
(`TRIGGERED_FULL_MASK`). The ordering is an implementation choice of this ADR (OQ-4); the tooltip does not set it.

## Consequences

- With 4 or more attackers, the 3 nearest to the ally attack the Primalist for 3 s; the rest stay on the ally.
- Regression: a dev `aggro_redirect` entry (`target: ally`, `max_redirected` 3, `taunt_aura` 680430, 4 rooted
  attackers) proved in `fix-wave/P3/prove-final`; its class-file entry and ledger parts land with the ledger packet.
