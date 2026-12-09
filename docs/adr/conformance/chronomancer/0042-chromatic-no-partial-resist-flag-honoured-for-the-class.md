# 0042. Every Chronomancer spell with the no-partial-resist flag cannot be partly resisted

- Status: accepted
- Date: 2026-12-09
- Owner ruling: Q-ch-24 = A, answered 2026-12-09 (decisions C-165): fix it in the class for all of its spells that
  carry the flag. The owner also asked for a research note on chromatic resistance, which does not block this fix.
- Mentor ruling: M-7-1 (flag, live counts)
- Builds on: class ADR 0040 (Chromatic Shard)
- Claim: none closed (plan, card table). Entries `574345 unmake_unresisted` (regression) and `574345
  unmake_resist_control`

## Context

`SPELL_ATTR5_NO_PARTIAL_RESISTS` (AttributesEx5 `0x00800000`) is read nowhere in `src/server`. `Unit::CalcAbsorbResist`
skips the partial resist roll only for `AscensionIgnoreAbsorbAndResistance` or `SPELL_ATTR4_NO_CAST_LOG`. Class ADR
0040 set `SPELL_ATTR4_NO_CAST_LOG` on the nine Chromatic Shard ranks. Every other flagged Chronomancer spell was still
partly resisted: about 12 % on average against a level-60 creature (CoA.MonsterResistance).

Live (M-7-1, 279 logs, player damage on creatures): chromatic damage is partly resisted on 0.53 % of 52,525 events.
Every other school or school mask is partly resisted on 12 % to 35 % of events. By spell: Timerend 5 of 1,753, Unmake
13 of 9,738, Melt Reality 43 of 19,827, Anomaly Spike 4 of 2,044, Discordance 20 of 2,933. Shatter Echo (Arcane, no
flag) is resisted 269 times of 1,327.

How the list was built: every `Spell.dbc` record (server set, sha256
`4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`) with `SpellFamilyName` 28 (Chronomancer) and
AttributesEx5 bit 23.

- That gives 66 records of the 201 that carry the flag. All 66 have SchoolMask 124.
- The class's skill lines 79, 80, 81 and 136 (`SkillLineAbility`) hold 53 of the 66 and no flagged spell of another
  family.

| Spell | Ids | Effects |
|---|---|---|
| Timerend | `801291`, `501831`-`501835`, `572578` | periodic damage aura |
| Chromatic Shard | `801292`, `501836`-`501840`, `574346`, `567543`, `567544`, `702387` | damage (`702387`: dummy) |
| Unmake | `804418`, `503784`-`503790`, `504574`, `574344`, `574345`, `807310` | periodic damage aura (`807310`: remove aura) |
| Anomaly Spike | `503826` | damage |
| Discordance | `503875`-`503880`, `582758`-`582760` | damage |
| Melt Reality | `806335`, `503895`-`503899`, `572835`, `807570` | periodic damage aura (`807570`: damage) |
| End of Time | `525050` | trigger, damage done aura |
| Artificer's Wand | `561064` | wand attack |
| Pure Chaos Trigger | `583426` | damage |
| Destabilize Time | `680971` | proc aura |
| Deconstruction | `704227` | trigger, remove aura |
| Decomposition | `800856`, `801028`-`801033`, `802597` | periodic damage aura |
| Gravity Bomb | `801282` | damage |
| Chronobeam | `801305` | damage, trigger |
| Wand of Extinction | `804423` | periodic damage aura |
| Erase | `804450` | damage |
| Infinite Keeper | `806313` | persistent area periodic damage |
| Rippling Resilience | `806733` | absorb aura on the caster |

## Options

- `SPELL_ATTR4_NO_CAST_LOG` on every flagged Chronomancer spell, selected from the data in the class contract. Chosen:
  the card's answer A, the same mechanism as class ADR 0040. Selecting from the data covers the whole list without an
  id table.
- An explicit id list. Not chosen: it repeats the DBC and drifts when a rank is added.
- `AscensionIgnoreAbsorbAndResistance`. Not chosen: it also skips absorbs.
- Teach the engine `SPELL_ATTR5_NO_PARTIAL_RESISTS` for all classes (card answer B). Not chosen by the owner: shared
  engine file, finished classes.

## Decision

`chronomancer_secondary_metadata::OnLoadSpellCustomAttr` (`AscensionChronomancerSecondary.cpp`) adds
`SPELL_ATTR4_NO_CAST_LOG` to every spell with `SpellFamilyName == ChronomancerSpellFamily` and
`SPELL_ATTR5_NO_PARTIAL_RESISTS`. The nine Chromatic Shard ranks are in that set, so ADR 0040's line in the
`IsChromaticShardRank` block was folded into the new one. That block keeps only the movement interrupt. No other
class's spell changes: `SpellFamilyName` 28 is Chronomancer's.

## Consequences

- `Unit::CalcAbsorbResist` skips the partial resist roll for the 66 spells: direct hits and periodic ticks.
  - Prove `k3-res2` runs 1 and 2 (`--behaviour 574345`): `unmake_unresisted` reads 1 (landed over landed plus resisted
    damage of 21 periodic ticks from three casts, no spell penetration `823764`). The periodic control
    `unmake_resist_control` (Arc Collision, Arcane, not flagged, 12 ticks) reads 0.882 and 0.903. The three older
    `574345` entries stay `ok`.
  - Prove `k3-res` (`--behaviour 574345 --behaviour 567544`): the 15 Chromatic Shard entries stay `ok` twice with the
    folded line, `shard_unresisted` 1 and `shard_resist_control` 0.876 and 0.836.
- Against a level-60 creature, chromatic damage rises by about 14 % against the previous server (the 12 % average
  resist removed). Other classes keep the partial roll on their flagged spells.
- The flag has a second read, in `Unit::MagicSpellHitResult`: for a non-positive spell it skips the "Chance resist
  debuff" block. That block has two parts.
  - The `SPELL_AURA_MOD_DEBUFF_RESISTANCE` chance by dispel type applies only to spells whose effects are all auras:
    Timerend, Unmake (except `807310`), Melt Reality (except `807570`), Decomposition, Destabilize Time, Wand of
    Extinction and Infinite Keeper.
  - The binary resist chance applies only to spells `SpellMgr` marks `SPELL_ATTR0_CU_BINARY_SPELL`, and not to a damage
    spell against a linear-resistance creature. A static reading of the effects names End of Time `525050`,
    Destabilize Time `680971`, Chromatic Shard `702387` and Chronobeam `801305` as possible binary spells. Not checked
    at runtime.
  - These spells can no longer be fully resisted through those two parts. This goes beyond "no partial resists"; it
    is what `SPELL_ATTR4_NO_CAST_LOG` ("Cannot be resisted") means and what card answer A chose.
  - Live shows no full resist either, so this side effect matches live: `SPELL_MISSED` with `RESIST` is 0 on 0x7c
    player hits on creatures in all 279 logs, 0 of 18,116 hits from 2026-05-16 to 2026-08-02 (before the flag) and 0
    of 34,446 hits from 2026-08-05 to 2026-08-31 (after it) (research-chromatic counter-review, claim (1) table).
  - Rippling Resilience is positive (a self absorb), so the hit-result path does not apply to it.
- No class-file damage entry on a flagged spell runs without `823764` except the two resist reads (grep of the class
  file: the 16 other entries without it read stacks, cast times, costs and auras), so no other label moves.
- The 17 F48-flagged damage and periodic rank IDs whose generated hit/periodic-total models compare without `823764`
  are listed in `unresisted_rank_hits` in `classes/chronomancer.json` (`503895`-`503899`, `567544`, `572835`, `582760`,
  `800856`, `801028`-`801033`, `802597`, `806335`) so the tool removes the creature partial-resist factor from their
  reference means.
- An engine change that honours `SPELL_ATTR5_NO_PARTIAL_RESISTS` would make this line redundant.
