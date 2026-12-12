# 0019. Suffuse reduces damage taken by an owner value of 10%

- Status: accepted, provisional value (owner ruling Q-kx-8 c, 2026-12-03; mentor M-12-A7)
- Date: 2026-12-03

## Context

Claim 262: Suffuse `801063`, "While active, damage taken is reduced by $706566s1%." The tooltip token names
`706566` effect 0, the +2000 ms duration of Suffusion of Essence, not a percent. In Spell.dbc
(`/srv/coa/server-data/dbc`, sha256 `4e4ed9ba`) the Suffuse aura `801064` Effect[1] is aura 87
SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, MiscValue 127, BasePoints -1 with DieSides 1, so `CalcValue` gives 0 and nothing is
reduced. No source for the intended percent was found.

## Options

- Leave the sentence out of the checks as unreadable.
- Give the effect an owner value.

## Decision

The owner set the reduction to 10% for now (Q-kx-8 c: "no source found, damage taken reduced by 10%, to be adjusted
later"). The class contract sets 801064 Effect[1] BasePoints to -11, so `CalcValue` gives -10 and the aura reduces all
damage taken by 10% while Suffuse is active.

## Consequences

- The value is provisional and has no source; it must be revisited when a source is found. The client text still renders
  `$706566s1`; aligning it is a separate client-text step after the owner's go.
- `801063 effect_value #3` is dropped (unreadable: the token is another spell's duration).
- Regressions: `801063 behaviour_metric_delta reduction_amount` (801064 effect 1 reads -10 after a real cast) and
  `801063 behaviour_hit_ratio damage_taken` (a 1100 Holy strike reads 990 with 801064 against 1100 without, 0.90).
