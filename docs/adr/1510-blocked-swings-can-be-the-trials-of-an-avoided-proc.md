# ADR 1510 — Blocked swings can be the trials of an avoided proc

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-03
- **Decided by:** Knight of Xoroth mentor ruling M-6-C item 2 (tool item T5); shared tool change under O-12
- **Extends:** ADR 0900 (avoided-swing trials), ADR 1212 (`avoided_icd`)

## Context

- Several Knight of Xoroth passives roll on a block: Defiance 92104 ("Successful blocks now have a $h% chance to
  summon 1 Hellfire Imp", once every 3 sec), 704971 (5% on a block, once every 5 sec) and 801065 ("Successful
  blocks, parries and dodges", 30%). `AscensionXorothEvents.cpp` tests `block` for each of them.
- The `avoided` trigger made dodged and parried swings the trials and guarded every blocked swing to 0; `avoided_icd`
  did the same. No entry could count a block.
- The harness already sets a block chance (`set_combat_avoidance` `block`, used by `critical_block_rate`) and counts
  incoming blocks (`melee_blocks_taken_count`, `block_kind` `all` for full and partial blocks). A partial block is a
  landed swing (victim state 1) with a blocked amount, so a landed-swing guard cannot stay.

## Considered options

1. A new rolling kind for blocks: a second copy of the avoided engage, guards, baseline and judge.
2. A harness change that reports blocks as their own victim state: a shared CoA C++ file, which triggers the rerun of
   every finished class.
3. A `block` option on the existing `avoided` trigger and on `avoided_icd`, built from existing harness reads.
   Chosen: Python only, the existing rate and timer judges.

## Decision

- `proc_avoided.py`: trigger key `block: true` (dodge and parry 0; `count_misses` and `miss_exclusion` refused).
  `set_combat_avoidance` also sets block 100 before every engage and swing interval. The trials are
  `melee_blocks_taken_count` `block_kind` `all`; the guards hold dodged (state 2) and parried (state 3) swings and the
  caster's own auto attacks at 0; the missed swings are read for an attack balance only (attacks taken = blocked +
  missed, otherwise the part is void). The label gains `blocked` (`<aura> proc_rate avoided blocked`).
- `kinds/avoided_icd.py`: entry key `block: true`, the same fixture and reads; the density rule counts blocked swings
  per hit, the balance adds the misses.
- An internal cooldown stays refused on an avoided rate entry: the strikers' swings cannot be spaced beyond it.

## Consequences

- Without the key nothing changes: finished classes regenerate byte-identical (snapshot suites).
- Seeded tests: block reads and guards, label beside a dodge and parry entry, refused shapes; the judge passes a 10%
  rate on blocks, alerts on a mutant that procs on full blocks only (half the blocks partial), and voids a swing that
  was neither blocked nor missed. `avoided_icd` with blocks: ok at the timer, a 900 ms mutant alerts, sparse blocks or
  an unblocked swing void.
- Rate claims with an internal cooldown (92104, 704971) still need spacing that the avoided trigger does not offer;
  their timers can be read with `avoided_icd` when the proc lands a damage event.
