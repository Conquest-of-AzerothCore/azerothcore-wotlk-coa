# 0014. The Bieko Effect cuts a share of the full cooldown

- Status: accepted
- Date: 2026-12-08
- Renumbered: 0008 -> 0014 at integration (lane FB wrote it as 0008; commit 6b35770830 cites it as ADR 0008)
- Mentor rulings: M-1b-3 (card Q-ch-2; lane F4 on answer B)
- Owner ruling: Q-ch-2 = B (2026-12-08): Converge the Infinite and The Bieko Effect cut a share of the full
  cooldown; Infinite Power keeps "remaining"

## Context

The Bieko Effect `706099` says: "While Hasten is active the cooldowns of Dimensional Divergence, Temporal Anomaly,
and Temporal Focus are reduced by `$707312s1`% every `$712371t1` sec." Server `Spell.dbc` (sha256
`4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`): `706099` effect 0 is aura 42 triggering `712371`
(aura 23 on the caster, amplitude 2000 ms, DurationIndex 29 = 12000 ms, Hasten `801304`'s duration), which triggers
`707312`: three effects 192, BasePoints 9 + 1 = 10, on `802790`, `806315` and `806165` (RecoveryTime 120000 each).
One tick is 12 s of a full 120 s cooldown and the six ticks of one Hasten 72 s.

`spell_ascension_the_bieko_effect` (`AscensionChronomancerTalents.cpp`, bound by
`rev_20260927_58_chronomancer_bieko_effect.sql`) prevented the engine's effect 192 and cut 10 % of the remaining time
of the chain, as `Spell::EffectAscensionModifyCooldownPct` does. The text does not say of what. No usable live gap
(R-1). The owner answered card Q-ch-2 with B.

## Options

- Keep 10 % of the remaining time. Rejected by the owner's answer.
- Route the cut through the engine's effect 192. Rejected: it takes the remaining time and is shared engine code.
- Change the class script to cut the share of the target spell's full DBC cooldown. Chosen.

## Decision

- `spell_ascension_the_bieko_effect` cuts `707312`'s effect value % of `SpellInfo::GetRecoveryTime()` of the
  effect's MiscValue spell from that spell's rank chain (`ModifyAscensionCooldown`), only when a rank is on
  cooldown; a cut larger than the remaining time ends the cooldown. The binding row and the proc path stay.
- Infinite Power `92118` (claim 0, "of their remaining cooldown") keeps the engine's effect 192.

## Consequences

- Regression `chronomancer-bieko-effect-cooldowns` rewritten against the control caster: one tick -12000 ms on a
  fresh Temporal Focus cooldown, six ticks -72000 ms; Temporal Anomaly started 60 s earlier ends ready (0) after the
  six ticks (the control keeps 46.4 s); Timeguard, not in `707312`'s list, keeps the control's cooldown.
- Claims 186 and 253.

## Shared script (lane FB2, 2026-12-08)

`spell_ascension_the_bieko_effect` is not The Bieko Effect's alone. `spell_script_names` also binds it to Infinite
Power's proc `503946` (`rev_20260928_80_chronomancer_infinite_power_proc.sql`, effects 192 on `801291`, `801292`,
`806335`) and to Runemaster Wind Walker's helpers `807529`, `807746` and `807991`
(`rev_20260930_72_runemaster_wind_walker.sql`; Runemaster is a finished class). The first version of this decision
changed the script for every bound spell, so Infinite Power cut 10 % of the full cooldown (the merged head read
`92118 ip_cut_timerend` 11788 against 12370 for the remaining time) and Wind Walker would have cut 5 % of the full
Rune cooldown. The Decision's Infinite Power line above is therefore inexact: Infinite Power runs this script, not
the engine's effect 192.

- Decision: the script cuts the share of the full DBC cooldown only when the triggering spell is `707312`; every
  other bound spell takes the effect value % of the chain's remaining time, the arithmetic it had before commit
  `6b35770830`. No binding row changes (no SQL).
- Rejected: a separate Bieko-only script, because moving `707312` to it needs a `spell_script_names` change.
- Verification: `chronomancer-bieko-effect-cooldowns` keeps -12000 per tick and -72000 per Hasten; Infinite Power's
  `ip_cut_timerend` / `_half` / `_shard` / `_melt` read the remaining-time values again (ok in two runs); Runemaster
  `runemaster-wind-walker-3670` and the class file's `807376` entries (`rune_cooldown` 108216-108217,
  `no_air_contrast` 113994, `rune_ready_early` -67) match Runemaster's count of record in two runs.
