# 0009. Dirge dagger factor with a dagger in either hand

- Status: accepted (mentor batch M-r4-1, 2026-11-30; dagger in either hand: M-r1-12, Ranger owner ruling Q-r1-3)
- Date: 2026-11-30

## Context

Dirge `803839` (claim 272): "Strike the enemy with both weapons, dealing $s1% (${$m2*1.85}% if a dagger is
equipped) Weapon Damage as Shadowfrost Damage with each". `Effect[0]` and `Effect[1]` 142 trigger the strike `801311`
with the main hand and the off hand. `spell_ascension_reaper_dirge_dagger::ApplyDaggerMultiplier` set 1.85 only when
the strike's own hand held a dagger. Lot B prove-06 (counted pair, Rondel main hand, Scimitar off hand) read the mean
per hit over the two-sword control at 1.3728 and 1.3690 against 1.7895 for both strikes x1.85; the per-hand model
gives 1.3645 (fix note `flow/lot-b/fix-note-dirge-mixed.md`).

## Options

- Keep the per-hand check: contradicts the either-hand ruling.
- Test both hands, as Ranger ADR 0004 did for Assault and Flank.

## Decision

`ApplyDaggerMultiplier` sets 1.85 on each strike when the main hand or the off hand holds a usable dagger
(`GetWeaponForAttack(..., true)`, subclass dagger), else 1.0.

## Consequences

- With one dagger and one other one-hander, both Dirge strikes deal 185% weapon damage, whichever hand holds the
  dagger.
- Regressions: class file `hit_ratio` entries `dirge_swords` (the $s1% control on two Scimitars `2027`),
  `dirge_rondel` (positive control, two Rondels `2534`), `dirge_mixed` (dagger main hand) and `dirge_mixed_reversed`
  (dagger off hand), each mixed and Rondel arm judged by `mean_ratio` over the Swords control arm. Weapon sets in
  Reaper ADR 0002.
- Counted pair (fix lane 3 `prove-01`, build `1be3bb29`, runs `20261130-133544` / `20261130-133634`, all ok): mean
  per hit over the Swords control, Mixed 1.784 / 1.788 and MixedReversed 1.779 / 1.791 against 1.7895 (pre-fix
  1.373 / 1.369), Rondel 1.718 / 1.731 against 1.729; +1000 attack power ratios inside the band (Swords 2.887 /
  2.891 against 2.8727).
