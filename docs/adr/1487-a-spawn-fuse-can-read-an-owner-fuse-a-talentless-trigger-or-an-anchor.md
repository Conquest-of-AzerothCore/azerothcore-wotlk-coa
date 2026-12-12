# 1487. A spawn fuse can read an owner fuse, a talent-less trigger or an anchor

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-01
- Rulings: ADR 0602 (spawn fuse), ADR 1477 (an uncast control), radius_edge (a refused cast as the control)

## Context

Venomancer Mushroom claims "explodes after 2 sec" (Sporelord 804989 through the 504543 text, Decay 800910, Spore
572869) and Spore's "After $807153t1 sec, drop a Mushroom" had no shape (waves c5-B1, c5-B2, c5-B3). `spawn_fuse`
reads the first fuse cast by the creature itself and needs a talent for its control arm. The Mushroom 506018 does not
cast: on its 2000 ms Detonate event the owner (the player) casts 504543 at every enemy in range
(AscensionVenomancerSummons.cpp:161-162, 197-205). Decay and Spore summon the Mushroom themselves, with no talent.
Spore's delay is the Spore aura's own Effect[2], a periodic dummy of 10000 ms (AscensionVenomancerContracts.cpp:101-106,
AscensionVenomancerAuras.cpp:281-288); 807153 is never applied.

## Decision

Opt-in `spawn_fuse` fields:

- `fuse_caster: "owner"`: the fuse read drops `source_entry`.
- no `talent`: the trigger is learned between the arms, so the control casts are refused (no spawn), and no forcing
  fixture is set.
- `anchor` (`{"event": "aura_applied"|"cast", "spell"}`, in place of `fuse_spell`): the judged value is the first spawn
  minus the first anchor event; the control must hold no anchor event.

## Consequences

- The default entry regenerates byte-identically (same steps, contract and model); finished classes do not move.
- Exploratory runs 20261201-083645 and -084635: Sporelord 2006 ms, Decay 1975 ms, Spore 2000 ms, Spore delay 9978 ms.
- Tests: `kinds/test_spawn_fuse.py`.
