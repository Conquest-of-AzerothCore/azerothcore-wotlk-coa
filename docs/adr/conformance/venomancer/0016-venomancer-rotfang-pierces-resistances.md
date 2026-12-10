# 0016. Rotfang pierces resistances

- Status: accepted (mentor decision D-18, 2026-12-01)
- Date: 2026-12-01

## Context

Rotfang (rank chain from 804977; the installed 807605 text): "...dealing Plague damage over $d. ... Damage dealt
pierces resistances." The c5-B6 attempt measured the per-tick damage against the dummy's own resistance at 0.8923 and
0.8962 of the damage against a dummy without resistance (99% interval -13.8% to -7.8%).

Cause: no Venomancer contract marks Rotfang. `Unit::CalcAbsorbResist` rolls a partial resist unless the spell has
`AscensionIgnoreAbsorbAndResistance` or SPELL_ATTR4_NO_CAST_LOG ("Cannot be resisted" in `SharedDefines.h`).

## Options

- SPELL_ATTR4_NO_CAST_LOG on every rank of the chain (`Named(info, 804977)`). Chosen: resistances only, as the
  installed text states; precedents in the Witch Hunter and Necromancer contracts.
- `AscensionIgnoreAbsorbAndResistance`. Rejected: it also skips absorbs, which the installed text no longer states
  (an older bindmysoul text did).

## Decision

`AscensionVenomancer::ApplyContracts` sets SPELL_ATTR4_NO_CAST_LOG on the Rotfang chain.

## Consequences

- Regression: `807605 behaviour_hit_ratio pierce` (per-tick mean against the dummy's own resistance over the mean
  without it, expected 1.00).
- Side effect: the attribute also skips the debuff resist roll (`Unit::MagicSpellHitResult`), so a Rotfang is never
  resisted whole either.
