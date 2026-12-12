# 0045. Thread of Eternity raises Wand of Time damage taken

- Status: accepted
- Date: 2026-12-09
- Owner ruling: card Q-ch-16 = A, follow the text (decisions C-165); mentor M-3-6, M-4-5 (F41)
- Claim: row 326, behaviour entries `572127 th_wot_taken` and `th_disc_taken` (regressions)

## Context

Thread of Eternity `572127` and Threads of Eternity `806209`: "Damage taken from Wand of Time is increased by $s2%."
(30). Server `Spell.dbc` (sha256 `4e4ed9ba...`): `572127` effect 1 is aura 271 (`SPELL_AURA_MOD_DAMAGE_FROM_CASTER`),
BasePoints 29 + 1, MiscValue 0, class mask `[0x2000000, 0, 0]`: the bit of Discordance (`503875`-`503880`,
`582758`-`582760`). A scan of every family 28 record: word 0 `0x1000000` is carried by the Wand of Time ranks only
(`520175` with `0x1001000`, `520702`-`520707`, `524960`). The aura is read through `AuraEffect::IsAffectedOnSpell`
in `Unit::SpellDamageBonusTaken` and `Unit::MeleeDamageBonusTaken`, so both parts of a Wand of Time hit take it.
Lot R1a (fn-r1a-1, x2): Wand of Time on a marked target 0.992 / 0.999, Discordance 1.309 / 1.295. No live event of
`572127`.

## Decision

- `ApplyThreadOfEternityWandOfTimeContract` (called from `ApplyAscensionChronomancerTalentContracts`) checks effect 1
  (aura 271, mask `[0x2000000, 0, 0]`) and sets its mask to Wand of Time `[0x1000000, 0, 0]`, no longer Discordance.
  An unexpected record is logged and left.

## Consequences

- Prove `k1-b` runs 1 and 2 (lane K1): `th_wot_taken` 1.2974 / 1.2890 (996 hits per arm, 6 parts), `th_disc_taken`
  1.0046 / 1.0016; the other Thread entries (consumption by each Continuum spell, kept without one, duration) ok.
- `th_wot_taken` now sets the player's own Thread on the dummy before every Wand of Time, as `th_disc_taken` does;
  its earlier design (a real Discordance with `806209` before each hit, 6.5 s per trial, 23 trials) read
  1.3098 / 1.3135 in prove `k1-a` but needs about 950 trials per arm to be judged.
- Lane D3F (review finding B-I2): `th_wot_taken` and `th_disc_taken` set the Thread with `target_auras` (one stack,
  the player as caster) instead of forcing Effect[1] to 30, so the server computes the amount the hit reads. Prove
  `d3f-thread` runs 1 and 2: `th_wot_taken` 1.2923 / 1.2916 (996 hits per arm), `th_disc_taken` 1.0015 / 0.9948;
  the other Thread entries ok in both runs.
