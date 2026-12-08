# 0015. Black Hole also raises Chromatic Shard against slowed enemies

- Status: accepted
- Date: 2026-12-08
- Renumbered: 0005 -> 0015 at integration (lane FD wrote it as 0005; commit 213e934223 cites it as ADR 0005)
- Mentor rulings: M-1d-3 (uncertain expectation, owner card Q-ch-5, lane F12 on answer A)
- Owner answer: Q-ch-5 A (2026-12-08, follow the text)
- Claim: 217

## Context

Black Hole `707557` (and `707743`, rank label "UNUSED") says: "Increases the damage of Chromatic Shard, Melt Reality
and Unmake by `$s1`% against slowed enemies." (15 %). In the server `Spell.dbc` (sha256
`4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`) its effect 0 is aura 112, MiscValue 20007,
MiscValueB 26, class mask `(0, 33554944, 0)`: word 1 bit 512 (Melt Reality) and bit 33554432 (Unmake). Chromatic
Shard ranks carry `(2048, 4096, 33554432)` and share no bit with that mask. `SpellAffect.dbc` has no row for either
Black Hole record.

`ApplyBlackHoleSlowedDamageContract` (`AscensionChronomancerTalents.cpp`) turned the effect into aura 303
(`SPELL_AURA_MOD_DAMAGE_DONE_VERSUS_AURASTATE`, state 26 = slowed, class-mask selector) and kept the DBC mask. Lot N2
measured Unmake and Melt Reality 1000 -> 1150 on a target under Slow `31589` and Chromatic Shard 1000 -> 1000.

Live cannot decide: 0 event of `801292` by id, and the logs record neither the talent nor a target's slowed state.
The text and the data disagree; the owner chose the text (Q-ch-5 A), as for Pyromancer Q-py-5 B.

## Family 28 bit audit

Raw read of the 925 family 28 rows of `Spell.dbc`:

| Bit | Spells matched | Other spells |
|---|---|---|
| word 0 2048 | 9 Chromatic Shard ranks | Roll Back `524966` |
| word 1 4096 | 9 Chromatic Shard ranks | Shifting Chaos AoE `801269` |
| word 2 33554432 | 9 Chromatic Shard ranks (`801292`, `501836`-`501840`, `574346`, `567543`, `567544`) | none |

Word 2 bit 33554432: 9 spells matched, 0 false match. No CoA contract writes that bit into another spell's family
flags (`SpellFamilyFlags` writers in `src/server/coa/` set other bits or other families). The Chromatic Shard
"Proc" `503829` (word 0 64) and the deprecated `702387` (no flags) are not damage spells and stay outside.

## Options

- Keep the DBC mask: rejected by the owner's answer.
- Add word 0 2048 or word 1 4096: rejected, each also reaches a spell the text does not name.
- Add word 2 33554432: chosen.

## Decision

The contract writes the mask `(0, 512 | 33554432, 33554432)` on both Black Hole records and accepts either the DBC
mask or that mask on entry, so a second pass over a converted record stays valid.

The modifier reaches a direct hit: Chromatic Shard's effect 0 is `SPELL_EFFECT_SCHOOL_DAMAGE`, whose damage goes through
`Unit::SpellDamageBonusDone` with `SPELL_DIRECT_DAMAGE`, which calls `Unit::SpellPctDamageModsDone`; that function folds
aura 303 for direct and periodic damage alike (the class-mask selector checks `IsAffectedOnSpell`). Chromatic Shard has
AttributesEx6 0, so `ValidateAttribute6SpellDamageMods` accepts the modifier.

## Consequences

- Regression: class-file entries `707557 bh_unmake_slowed`, `bh_melt_slowed`, `bh_shard_slowed` (1000 -> 1150),
  `bh_unmake_unslowed`, `bh_timerend_slowed`, plus `bh_shard_unslowed` (1000 -> 1000) and `bh_shard_top_slowed`
  (rank 9 `567544`, 1000 -> 1150); scenario `chronomancer-black-hole-slowed-damage` asserts Chromatic Shard ranks 1 and
  9 on the direct path. No other spell shares the chosen bit, so no spill control exists.
- The client tooltip already names Chromatic Shard; no text change.
- Reversible by restoring the DBC mask in the contract.
