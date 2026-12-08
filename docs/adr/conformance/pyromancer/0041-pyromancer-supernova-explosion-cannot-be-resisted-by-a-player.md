# 0041. Pyromancer Supernova's explosion cannot be resisted by a player

- Status: accepted
- Date: 2026-12-08
- Mentor decision: M-2i-1 (lane F42, external review finding C1)
- Extends: ADR 0028

## Context

Supernova 803546 reads "After `$t3` sec, you deal `${$803547m1+$803547ppl1+$spfi*3}` Fire damage to nearby enemies,
ignoring absorption effects, resistances, and immunities." ADR 0028 gave the explosion 803547 the class contract's
`AscensionIgnoreAbsorbAndResistance` flag, which `Unit::CalcAbsorbResist` reads for the partial resist and absorbs.

Spell.dbc (`/srv/coa/server-data/dbc`, sha 4e4ed9ba) 803547 holds a school damage effect and two aura 232 effects, so
`SpellMgr::LoadSpellInfoCustomAttributes` marks it `SPELL_ATTR0_CU_BINARY_SPELL`. `Unit::MagicSpellHitResult` adds the
victim's whole resist chance (`Unit::GetEffectiveResistChance`) to a binary spell's miss roll, unless the victim is a
creature not controlled by a player or the spell has `SPELL_ATTR4_NO_CAST_LOG`. A player or a player's pet with Fire
resistance could therefore resist the whole explosion. The two stored regressions used creature 36 only. Live: 38
hits of 803547, all on creatures, no miss line (silent on players, not contrary).

## Options

- Add 803547 to the class contract's `SPELL_ATTR4_NO_CAST_LOG` line (Destroyer's Maw's rank chain and Pyroclasm
  520019 already use it to skip the binary roll), keeping its `AscensionIgnoreAbsorbAndResistance` line.
- Clear the binary attribute for 803547: an engine-side custom attribute, outside the class files.

## Decision

The first option: one id on an existing contract line. 803547's effects 1 and 2 and Pyroclasm's damage 520826 are
not touched.

Regression: `scenarios/pyromancer-supernova-explosion-on-resistant-player.json`. A level 60 Pyromancer without spell
penetration, crits off, and a hostile level 60 player, both PvP flagged. Control: one explosion on the player without
resistance gives the reference amount. With Dragon Skin 681314 effect 1 at 20000 the player's Fire resist chance is
the 75% cap; 10 Supernova casts with the cooldown reset each land one explosion with the control's amount and
nothing resisted. An unfixed server passes with probability 0.25^10, about 1e-6.

## Consequences

- Claim 325 holds against players and player pets as well as creatures.
- `SPELL_ATTR4_NO_CAST_LOG` also skips the debuff-resistance part of the hit roll for 803547, consistent with
  "ignoring resistances".
- Observation, no change: 520826 is not binary; only a Magic debuff-resistance aura on the victim could refuse it.
- No engine file, no SQL and no other class.
