# 0046. Time Loop lets Chromatic Shard through

- Status: accepted
- Date: 2026-12-09
- Owner ruling: card Q-ch-20 = A (C-165); mentor decision M-5-2 (lane F44)
- Claim: row 378, behaviour entries `807569 loop_shard_allowed` and `807569 loop_blocks_unmake`; amended by lane FX
  (`807569 loop_holds_hand_shard`, `807569 loop_hand_shard_lands`)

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
- Client (lab client, level 60, `.aura 807571` without a channel, 2026-12-09): no action button is drawn greyed under
  the loop, a hand Chromatic Shard starts and completes, and a hand Unmake is refused with "Another action is in
  progress". The real channel is checked in the amendment below.

## Amendment: the hand shard keeps the real channel (lane FX, 2026-12-09)

The entries above set 807571 with `set_aura`, without a channel. On the real path a Pure Chaos proc casts Time Loop
as a triggered spell, and `SPELL_ATTR1_IS_SELF_CHANNELED` makes the caster channel it (`Spell::prepare` sets it as
the current channeled spell). A lane FX diagnostic (Incarnation of Chaos, then Unmake with the roll forced, a hand
Chromatic Shard 4000 ms later) showed the hand cast ending the loop: the channel timer and 807571 on the caster and
the dummy went to 0 at the hand cast, and the loop's shards stopped (7 casts, against 10 without the hand cast). The
hand shard itself landed.

Root cause: `Unit::SetCurrentCastedSpell` (`Unit.cpp:4950-4957`) interrupts the current channel when a generic spell
starts, unless the channel is `IsActionAllowedChannel` (`SPELL_ATTR5_ALLOW_ACTION_DURING_CHANNEL`) or
`CanCastDuringChannel` names the spell; 807571 has neither, and `Spell::cancel` removes its auras
(`Spell.cpp:3849-3855`). The same function makes a starting channel interrupt a generic cast in progress
(`Unit.cpp:4983-4988`), so a proc during a hand Chromatic Shard cast broke that cast.

Decision: the class contract (`chronomancer_secondary_metadata::OnLoadSpellCustomAttr`) adds
`SPELL_ATTR5_ALLOW_ACTION_DURING_CHANNEL` to the channeled 807571, so neither interrupt happens. To keep the lock for
everything else, the new AllSpellScript `chronomancer_time_loop_channel` (`ALLSPELLHOOK_ON_CAST`) interrupts, when
807571 is cast by a player, a generic cast in progress that is not a Chromatic Shard rank, as the stock line did
(`InterruptSpell(CURRENT_GENERIC_SPELL, false)`). `Unit.cpp` and `Spell.cpp` are untouched. 807571 has no
ChannelInterruptFlags, so the attribute does not change what movement does to the channel; the other readers of the
attribute are creature AI paths.

Consequences: a hand Chromatic Shard cast during the loop leaves the channel running, the loop's remaining shards
land (diagnostic: three more after the hand cast, 807571 held until its end) and the hand shard lands.
`loop_holds_hand_shard` reads 807571 on the caster 1500 ms after the hand cast (1; 0 before the fix) and
`loop_hand_shard_lands` counts the hand shard; pair `fx-loop` ok in both runs for all twelve 807569 entries, and the
four scenarios that touch 807571 pass.

Client check on the real path (lab client on a slot running this change, level 60 Chronomancer, Incarnation of Chaos
then Unmake until Pure Chaos procs, twice): the client shows the Time Loop channel bar, every action button stays in
full colour, and a hand Chromatic Shard pressed 0.5 to 0.6 s into the channel starts and succeeds 3.4 s later while
the loop's shards keep landing at 1, 2 and 3 s after the channel start. Neither run logged a channel interruption.

## Amendment: the lock starts with the channel (lane D3F, 2026-12-09)

A review of the amendment above (D3, counter-check CC-D3 finding A-I2) found a window of one world update. Time Loop
is channelled with a duration, so `Spell::prepare` makes it the current channeled spell and leaves its `cast()` to the
spell event of the next update (`Spell.cpp:3780`, `:3606`). Its auras, Effect[2] included, are applied only by that
`cast()`. With `SPELL_ATTR5_ALLOW_ACTION_DURING_CHANNEL`, the starting channel no longer interrupts a generic cast
(`Unit.cpp:4983-4988`), and `chronomancer_time_loop_channel` interrupts it only at Time Loop's `ALLSPELLHOOK_ON_CAST`.
A generic cast whose cast bar ends in that update, or an instant spell the client sends before it, reached
`chronomancer_time_loop_lock` while no 807571 Effect[2] aura effect existed, and was let through.

Decision: the lock treats Time Loop as active when the player has the 807571 Effect[2] aura effect, as before, or when
807571 is the player's current channeled spell (not yet finished, and not the spell being checked, so Time Loop's own
`CheckCast` in its `cast()` is not refused). In both cases the exemptions are unchanged, and the mask test uses the
Effect[2] class mask of the 807571 SpellInfo (`SpellInfo::IsAffected`, what `AuraEffect::IsAffectedOnSpell` does for
the dummy aura). `Unit.cpp` and `Spell.cpp` are untouched.

Consequences: a non-Chromatic-Shard cast is refused with 105 from the moment the channel starts, not from the first
aura update. No scenario can place a cast end inside that single update, so the window itself has no entry; the
change is proved by the entries it must not break: prove `d3f-loop` (`--behaviour 807569 --behaviour 583248`) ok in
both runs for the twelve 807569 entries (`loop_shard_allowed` 0, `loop_blocks_unmake` 105, `loop_holds_hand_shard`
1, `loop_hand_shard_lands` 2 included) and the three 583248 entries (`aeon_loop_restrike` 8).
