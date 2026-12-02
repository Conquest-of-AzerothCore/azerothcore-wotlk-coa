# 0004. Invasion reads its highest learned rank

- Status: accepted (mentor M-3-A2, 2026-12-02)
- Date: 2026-12-02

## Context

Invasion `300374` (rank 1) and `301357` (rank 2), CharacterAdvancement `30691` (claims 7 and 39): "All Fire damage
dealt is increased by $s1% to enemies above 80% health." In Spell.dbc (`/srv/coa/server-data/dbc`) Effect[0] is aura
303 SPELL_AURA_MOD_DAMAGE_DONE_VERSUS_AURASTATE, MiscValue 28, BasePoints 9 + 1 = 10% and 19 + 1 = 20%.

`AscensionXorothContracts.cpp` turns both effects into dummies and applies the bonus in the Xoroth damage `Factor`,
which read `player->GetAuraOfRankedSpell(300374)`. That lookup walks the SpellMgr rank chain of `300374`, and `301357`
is not on it: lot H counted pairs p05 and p06 read +0% with rank 2 alone and +9.8% with both ranks, where 20% is
expected; rank 1 alone read +10%. The combat logs carry no read of a passive damage factor.

## Options

- Put `301357` on the rank chain of `300374` (SpellMgr data shared with the engine).
- Read the ranks by id in the class's own `Factor`, highest first.

## Decision

`Factor` applies `301357` when the player holds it, else `300374`. Only the class code changes.

## Consequences

- With rank 2, alone or with rank 1, Fire damage above 80% target health rises by 20% instead of 0% or 10%; rank 1
  alone keeps 10%.
- Out of scope: Demonic Grit used the same `GetAuraOfRankedSpell(<rank 1>)` lookup (its own fix, M-3-A4);
  Hellsmelted keeps it behind a rank 2 check (both ranks proven by lot D).
- Regression: lot H's class-file behaviours `300374 hit_ratio above80` (+10%) and `301357 hit_ratio above80` (+20%),
  with two lane F arms: `above80_both` (both ranks learned, +20%) and the scope control `below80` (dummy at 70%
  health, +0%). Counted pair f2 on this build read +9.96/+9.75, +19.98/+20.05, +19.91/+19.97 and +0.14/+0.02 (Seeking
  Flame `560668` non-critical hits, spell penetration `823764` in both arms). The entries land with lot H.
