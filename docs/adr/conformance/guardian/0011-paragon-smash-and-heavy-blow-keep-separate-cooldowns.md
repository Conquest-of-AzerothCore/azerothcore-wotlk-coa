# 0011. Paragon Smash and Heavy Blow keep separate cooldowns

- Status: accepted (owner ruling G2 B, Guardian batch 1, 2026-12-13).
- Date: 2026-12-13

## Context

Paragon `706514`: "At $706516u stacks, your Heavy Blow transforms into Paragon Smash for $707138d." The tooltip names
no shared cooldown. Spell.dbc gives the two spells separate cooldown categories: Paragon Smash `802629` Category 737,
RecoveryTime 10000 ms; Heavy Blow (rank 9 `503126`) Category 1087, RecoveryTime and CategoryRecoveryTime 10000 ms.
Both share only the global cooldown (StartRecoveryCategory 133). Live logs hold no Paragon Smash event (186 logs).

`docs/coa/guardian-completion.md` recorded "Paragon Smash shares Heavy Blow's cooldown" as a local reconstruction.
`spell_ascension_guardian_ability::After` applied it: after `802629`, every active Heavy Blow rank received
`Player::AddSpellCooldown` with Paragon Smash's recovery time. That call does not send `SMSG_SPELL_COOLDOWN`, so the
client showed Heavy Blow ready while the server refused it (#8708). The other half of the report, Heavy Blow's
cooldown blocking Paragon Smash, was removed by #13803 (#13728).

## Options

- A: keep the shared cooldown and send it to the client.
- B: drop the shared cooldown; each spell keeps its own DBC cooldown, as the reporter expects.

## Decision

Option B. The Heavy Blow cooldown loop after `802629` is removed from `AscensionGuardianAbilities.cpp`; Paragon Smash
still consumes `707138`.

## Consequences

- Heavy Blow can be cast after Paragon Smash once the global cooldown ends, and keeps its own remaining cooldown.
- Regressions: `guardian-heavy-blow-own-cooldown-after-paragon-smash-8708` (Heavy Blow stays at 0 ms after Paragon
  Smash and casts); `guardian-paragon-smash-after-heavy-blow-13728` now asserts that Paragon Smash leaves Heavy
  Blow's remaining cooldown unchanged.
