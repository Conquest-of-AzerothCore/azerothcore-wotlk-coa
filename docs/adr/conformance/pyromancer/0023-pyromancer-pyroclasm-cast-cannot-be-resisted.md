# 0023. Pyromancer Pyroclasm's cast cannot be resisted

- Status: accepted
- Date: 2026-12-07
- Mentor approval: M-2g-1 (lot N1 fix note 520019, claim 68)

## Context

Pyroclasm 520019 reads "... deal the two times total periodic damage plus an additional `${$PL*35}` to
`${$PL*35+$PL*2}` over `$520826d`, piercing absorption effects and resistances." In Spell.dbc
(`/srv/coa/server-data/dbc`, sha 4e4ed9ba) 520019 is Fire, magic, with one dummy effect on the enemy (BasePoints 0,
DieSides 1) and no resistance attribute. The damage over time 520826 already ignores absorbs and resistances through
the class contract (`AscensionIgnoreAbsorbAndResistance`).

A dummy effect whose value is not 0 makes 520019 a binary spell (`SpellMgr.cpp`). 520019 deals no damage itself, so
the linear monster resistance of entry 36 does not exempt it, and `Unit::MagicSpellHitResult` rolls the whole cast
against the target's resist chance. A resisted cast returns `SPELL_MISS_RESIST`, and the class script never builds
520826. Lot N1 measured 8 casts without spell penetration four times: 12,780 to 15,360 instead of 16,800 to 17,760
(1 or 2 casts of 8 lost to level resistance). Live logs are silent (no event of 520019 or 520826 in 279 logs).

## Options

- `SPELL_ATTR4_NO_CAST_LOG` on 520019 in the class contract: the engine skips the debuff and binary resist rolls for
  it and keeps the hit roll. The class already uses it for Destroyer's Maw (ADR 0009).
- `SPELL_ATTR7_NO_ATTACK_MISS`: removes misses, which the text does not name.

## Decision

The first option: `ApplyContracts` adds `SPELL_ATTR4_NO_CAST_LOG` to 520019, on the line that already gives it to the
802107 chain. No engine file changes.

Regression: `scenarios/pyromancer-pyroclasm-cannot-be-resisted.json`, level 60. Two Pyromancers, each with a dummy
carrying 5000 Fire resistance (Dragon Skin 681314 effect 1, 75% resist chance). Without spell penetration 823764,
eight casts 10.5 s apart each apply 520826 and the eight totals sum to 16,800 to 17,760; an unfixed server passes 8 of
8 with probability 0.25^8 = 1.5e-5. The control with 823764 sums the same.

## Consequences

- Claim 68 is judged against a Pyroclasm whose cast lands whatever the target's resistance; lot G1 re-proves
  `through_resist` and `through_resist_bare`.
- No text change; no engine file and no other class.
