# ADR 1677 — A scripted hit factor can come from a consumed caster aura modifier

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-09
- **Decided by:** Chronomancer mentor ruling M-6-2 (row 303, lot V1g); documentation only, under O-12
- **Extends:** ADR 1513 (`scripted_hit_factors`), ADR 0010 (`weapon_percent_before_flat`)

## Context

- Shatter Echo 572417 states "Damage increased by $804455s3% for each Echo Fragment consumed". Its `CasterAuraSpell`
  804455 (Echo Fragment) carries the increase as Effect[2], aura 108 `SPELLMOD_DAMAGE`, +40 % per stack, on Shatter
  Echo. The hit scenario sets one fragment before every cast, so every measured hit is 1.4 times the unmodified one.
- ADR 1513 introduced `scripted_hit_factors` for a factor a class script applies after the engine computed the hit
  (Knight of Xoroth Spenders). The arithmetic it performs (the hit model times `1 + step x consumed`, `consumed` equal to
  the stacks the scenario sets) is the same here; only the source of the factor differs.
- `aura_modifiers` models only the aura types 79, 118, 136 and 341 and cannot carry a spell modifier of the
  precondition aura. Without the factor, the `572417 hit_mean` model reads 230.82 against a server mean of about 351.5.

## Considered options

1. Teach `aura_modifiers` aura 107 / 108: tool code on a path every class generates through, an identity risk for 18
   finished classes, for one label.
2. Leave the label unmodelled (`no_behaviour_route`): gives up a read that exists.
3. Use `scripted_hit_factors` for a DBC spell modifier of the consumed `CasterAuraSpell`, with a stated condition and
   no tool code. Chosen.

## Decision

- `docs/hit-scenarios.md`, section "Scripted hit factors": the key also carries the factor a consumed precondition stack
  applies through a DBC spell modifier of the `CasterAuraSpell` itself when `aura_modifiers` does not model it;
  `source` names the DBC effect and the tooltip sentence instead of a code line.
- Condition, written in the doc: a behaviour label of the class proves the per-stack factor on the whole hit (here
  `572417 behaviour_hit_ratio frag_3` and `frag_5`).
- `classes/chronomancer.json`: `scripted_hit_factors` root 804503, 0.4 per consumed, consumed 1; Shatter Echo 572417
  joins `weapon_percent_before_flat` (the class contract `chronomancer_weapon_term_contracts` gives the server the order
  "percent of the roll, then the flat", F28).
- `hits.py` and its refusal message are not touched.

## Consequences

- `572417 hit_mean` is judged against the tooltip order and the fragment factor (model 351.49) and `572417
  behaviour_hit_ratio rap_slope` reads the ranged attack power slope under the same fixture.
- A class file without the key, or a root it does not list, regenerates byte-identical: no tool file changes, so the
  finished classes are unaffected.
- A future user of the extension needs its own behaviour label proving the per-stack factor; without one the entry is
  refused in review.
