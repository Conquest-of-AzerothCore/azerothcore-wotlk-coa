# 0019. Brood Trap roots players for six seconds

- Status: accepted (mentor decision D-21, 2026-12-01; cause in the cycle-5 root-cause study c7, item 2a)
- Date: 2026-12-01

## Context

Brood Trap 803525: "enemies who walk over the eggs ... are rooted for $803724d (6 sec vs players)". The root 803724
has DurationIndex 9 (30000 ms), Effect[0] aura 26 MOD_ROOT and Speed 40: it is a missile.

The Brood Egg's AI (`AscensionVenomancerSummons.cpp`) cast 803724 at the enemy and, right after, looked for the aura
to clamp it to 6000 ms on a player. A spell with Speed above 0 hits later (`Spell.cpp`, delayed hit), so the lookup
found nothing and the clamp never ran; the player root got only the stock 10 s PvP limit of
`GetDiminishingReturnsLimitDuration` (`SpellMgr.cpp`). The c5-B14 pair read the root still present 6718 ms after the
cast, and a remaining duration of 8906 and 8876 ms 1500 ms after it.

## Options

- Clamp when the aura lands: bind 803724 to `aura_ascension_venomancer_lifecycle` and shorten it in `Apply`. Chosen:
  the clamp runs on the applied aura, after the stock limit and diminishing returns.
- Make the root instant (Speed 0 in the class contract). Rejected: the root would then land before the egg damage
  807611 and change the break-on-damage behaviour.
- A per-spell limit in `SpellMgr::GetDiminishingReturnsLimitDuration`, before diminishing returns. Rejected here: a
  shared core file; it stays a mentor call.

## Decision

- `rev_20261201_30_venomancer_brood_trap_player_root.sql` (pending, unpublished) binds 803724 to
  `aura_ascension_venomancer_lifecycle` (standing SQL authorization O-3 for binding rows).
- `Apply` (`AscensionVenomancerAuras.cpp`) sets `std::min(6000, duration)` when the target is a player. The dead
  clamp after the cast in the egg's AI is removed.

## Consequences

- Regression: `803525 behaviour_metric_delta root_player` (an enemy Orc player rooted by the egg: present 5750 to
  6100 ms after the cast, gone 6650 to 6900 ms after it) turns from alert to ok.
- The clamp follows diminishing returns: a second root in the window lasts min(6000, 5000) ms, not half of 6000.
- Reruns: the 803525 Brood Trap entries (`root_creature` keeps 30 s on a creature, `root_broken`).
