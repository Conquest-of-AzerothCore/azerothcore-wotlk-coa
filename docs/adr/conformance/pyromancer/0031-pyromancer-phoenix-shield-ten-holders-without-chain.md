# 0031. Pyromancer Phoenix Shield reaches at most 10 holders and does not chain

- Status: accepted
- Date: 2026-12-07
- Mentor record: M-2g-7 (lot W2 fix note 706855, claim 212)

## Context

Phoenix Dive 706854 reads "swoop to the target ally, shielding up to `$706855x1` allies in its path". In Spell.dbc
(`/srv/coa/server-data/dbc`, sha 4e4ed9ba) Phoenix Shield 706855 is a single-ally aura 69 (TargetA 21) with
`EffectChainTarget` 10, so `$706855x1` is 10.

The Phoenix AI (`Shields()`) casts 706855 on each party or raid member within 3 yd of its dive segment, lowest health
first, and stopped after `ChainTarget` casts. Each of those casts then chained natively to up to 10 more allies. Lot W2
measured 13 holders of 13 allies in the path and a shield on an ally 10 yd beyond the target, twice. Live (45 logs,
10,527 application instants): 10 holders is the most frequent multi-target count, 97% of the instants are at or under
10, and the Phoenix itself holds the shield in 9,684 of them.

## Options

- Move the DBC's chain count to `MaxAffectedTargets` in the class contract, clear the chain, and let `Shields()` read
  its cap there.
- Keep the chain and cast 706855 with a custom one-target value from the AI. The tooltip's cap would still live in a
  field the engine also uses to chain, and every other caster of 706855 would still chain.

## Decision

The class contract copies 706855's `EffectChainTarget` (10) into `MaxAffectedTargets` and sets the chain to 0.
`Shields()` reads its cap from `MaxAffectedTargets`. The dive's casts no longer chain, so holders equal casts.

Regression: `scenarios/pyromancer-phoenix-shield-ten-holders.json`. Arm 1: target 20 yd away, a path ally at 10 yd, an
ally 10 yd beyond the target: the target and the path ally hold the shield, the ally beyond does not, and the amount
stays 392-396 (lot W2 `absorb_sp0`). Arm 2: 12 grouped allies and the caster on one spot: 10 casts, the most wounded
ally holds it, and the two healthy allies and the caster (sorted after ten wounded allies) hold none.

## Consequences

- Claim 212 is judged against 10 holders; lot G1 re-proves `706854 cap_ten_holders` and `path_and_target`.
- The Phoenix may still take one of the 10 shields, as on live; the regression does not assert it.
- No engine file and no other class.
