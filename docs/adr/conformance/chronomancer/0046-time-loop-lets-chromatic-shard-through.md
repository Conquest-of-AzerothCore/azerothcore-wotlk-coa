# 0046. Time Loop lets Chromatic Shard through

- Status: accepted
- Date: 2026-12-09
- Owner ruling: card Q-ch-20 = A (C-165); mentor decision M-5-2 (lane F44)
- Claim: row 378, behaviour entries `807569 loop_shard_allowed` and `807569 loop_blocks_unmake`

## Context

Pure Chaos `807569`: "While Incarnation of Chaos is active, all damage dealt now has a $h% chance to lock yourself in
a time loop for 3 sec, making you unable to cast any spells other than Chromatic Shard." Time Loop `807571` (server
`Spell.dbc` sha256 `4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`), family 28: Effect[0] aura 23
every 1000 ms -> `807989` (the loop's own shards), Effect[2] aura 263 `SPELL_AURA_ALLOW_ONLY_ABILITY` with
EffectSpellClassMask (0, 4096, 0). In family 28 that bit is carried by the nine Chromatic Shard ranks (`801292`,
`501836`-`501840`, `574346`, `567543`, `567544`) and by Shifting Chaos's blast `801269`, which is only cast triggered.

The stock engine does not read that mask. `AuraEffect::HandleAuraAllowOnlyAbility` sets `PLAYER_ALLOW_ONLY_ABILITY`
for any aura 263 on a player, and `Spell::CheckCast` refuses every player cast without
`TRIGGERED_IGNORE_CASTER_AURASTATE` that is not a next-melee-swing spell while the flag is set:

```cpp
if (!HasTriggeredCastFlag(TRIGGERED_IGNORE_CASTER_AURASTATE) && m_caster->ToPlayer()->HasPlayerFlag(PLAYER_ALLOW_ONLY_ABILITY) && !IsNextMeleeSwingSpell())
    return SPELL_FAILED_SPELL_IN_PROGRESS;
```

So a hand-cast Chromatic Shard was refused during the loop like every other spell (`loop_shard_allowed` read 105 in
lot V1). The script hook `OnSpellCheckCast` runs before that line and cannot lift it. Live (log of 2026-08-15, one
caster, 40 loops) shows no cast start inside a loop, which cannot tell a refusal from a choice.

## Options

- (i) Class contract turns 807571 Effect[2] into a dummy aura, so the flag is never set for it, and a class
  `OnSpellCheckCast` hook refuses what the engine line refused unless the effect's mask names the spell. Chosen.
- (ii) Clear the flag when 807571 applies, same hook. Not chosen: the engine handler sets the flag again on every
  re-send of the aura, so the clear would race with it.
- Honour the mask in `Spell.cpp` for every class (card option C). Not chosen: 47 aura-263 spells carry a mask
  (Bladestorm kinds, Press the Attack, Righteous Tempest, Blade Tempest, Sunstorm, Time Loop), a shared engine change
  that needs its own PR and the finished-class rerun.

## Decision

`chronomancer_secondary_metadata::OnLoadSpellCustomAttr` (`AscensionChronomancerSecondary.cpp`) sets 807571
Effect[2] to `SPELL_AURA_DUMMY` when it is still aura 263; the effect keeps its class mask. The new AllSpellScript
`chronomancer_time_loop_lock` returns at once when the result is already a refusal, the caster is not a player or has
no 807571 Effect[2] aura effect. Otherwise it keeps the stock exemptions (passive spells, casts with
`TRIGGERED_IGNORE_CASTER_AURASTATE`, next-melee-swing spells), lets through a spell that
`AuraEffect::IsAffectedOnSpell` matches against that effect (family 28, mask (0, 4096, 0)), and refuses everything
else with `SPELL_FAILED_SPELL_IN_PROGRESS`, the stock code. `Spell.cpp` and `SpellAuraEffects.cpp` are untouched.

## Consequences

- During Time Loop a hand-cast Chromatic Shard runs its usual checks (cooldown, cost, cast time, movement
  interrupt); every other hand cast is refused with 105 as before. The loop's own shards and procs cast with
  `TRIGGERED_IGNORE_CASTER_AURASTATE` are unchanged.
- Prove `k2-loop` runs 1 and 2 (`--behaviour 807569`): `loop_shard_allowed` cast_failure 0 (was 105),
  `loop_blocks_unmake` 105; `loop_casts`, `loop_rate`, `loop_lasts`, `loop_interval_min`, `loop_interval_max`,
  `loop_free`, `loop_active_hits`, `loop_inactive` ok in both runs.
- Other aura-263 spells and a second aura 263 on the same player keep the stock flag and lock.
- Unverified: what the client shows without the player flag (action buttons greyed or not, the refusal error text)
  and whether the client blocks a hand cast on its own. A `coa-client-check` on the lab client is required before
  the PR.
