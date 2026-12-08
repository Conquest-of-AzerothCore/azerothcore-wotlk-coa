# 0025. Pyromancer Sulfuron Blast extends Blaze once per detonation

- Status: accepted
- Date: 2026-12-07
- Mentor approval: M-2g-3 (lot N1 fix note 807224, claim 383)

## Context

Sulfur Fumes 807224 reads "... extending the duration of Blaze on them by 1 sec." In Spell.dbc
(`/srv/coa/server-data/dbc`, sha 4e4ed9ba) the blast 801687 has effect 0 Fire damage (BasePoints 262) and effect 1
SPELL_EFFECT_ASCENSION_MODIFY_AURA_DURATION (177), BasePoints 999 + DieSides 1 = 1000 ms, MiscValue 805500 (Blaze).

On a detonation the class code (`AscensionPyromancerAbilities.cpp`) cast 801687, whose effect 1 extended the
caster's Blaze, and then called `ExtendOwned(player, target, 805500, 1000, INT32_MAX)` with a literal 1000. Lot N1
measured +2000 ms twice. This is the shape that ADR 0010 corrected for Draconic Tempest. Live logs are silent (no
event of 801687 or 807224).

## Options

- Drop the `ExtendOwned` call and keep the DBC effect: the engine handler only sets the remaining duration, so
  Blaze's maximum duration and the Blaze healing reduction 806958 would not follow (ADR 0010).
- Keep `ExtendOwned` with its amount read from 801687 effect 1, and drop that effect in the class contract.

## Decision

The second option, as in ADR 0010. The detonation passes `Amount(801687, EFFECT_1)` (1000, no literal) to
`ExtendOwned`; `ApplyContracts` sets effect 1 of 801687 to no effect when it is still
SPELL_EFFECT_ASCENSION_MODIFY_AURA_DURATION, on the line that does it for 301212. Effect 0 (the blast) is unchanged.

Regression: `scenarios/pyromancer-sulfuron-blast-blaze-extension.json`, level 60, crits off. With Sulfuron
Harbinger 807146 and one stack of Fumes before each Flare Bolt, one detonation leaves Blaze 1000 ms above a
Pyromancer without Fumes and two detonations 2000 ms (bands 200 ms; the doubled extension gives 2000 and 4000). The
Blaze healing reduction follows, the blast deals 210 to 263 per detonation and the Fumes are consumed.

## Consequences

- Claim 383 is judged against 1000 ms per detonation; lot G1 re-proves `extend_duration` and `extend_ticks`.
- No text change; no engine file and no other class.
