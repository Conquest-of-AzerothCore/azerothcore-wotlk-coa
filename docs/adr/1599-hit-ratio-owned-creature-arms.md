# ADR 1599 — Per-arm owned-creature aura, gate and retire in hit_ratio

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker designs-m9, lane T6 item T6-b (claims 65, 289, 303); shared tool change under O-12
- **Extends:** `hit_ratio` `owned_auras` and `caster_entry`

## Context

- Three Tinker claims read the damage of the Sentry Turret 50046 (Sentry Shot 706689) with and without an aura on
  that turret: Machine Synergy 707278 "Increases damage dealt by $s1%" through Machine Synergy 707277 (claim 303) and
  Rocket Turrets 707259 (claim 289), and the X-13 aura of Build: Battle Turret X-13 504680 (claim 65).
- `owned_auras` applied to both arms only, so the treatment arm could not start each trial without the stack its own
  Scrap Shot adds.
- Lot L-END1 read +7.6% for the X-13 against +10%: shots landed before the aura, and nothing asserted that the
  turret held it before the counted hits. Its second design read no treatment hit, because the treatment warmup
  cast Build: Sentry Turret 500239 again, which despawns the standing turret and builds none
  (AscensionTinkerSummons.cpp:167-172).
- The server never lands 504680 Effect[1] on the caster or the turret. The X-13 vehicle 457772 makes the player cast
  Battle Turret x-13 524935 (aura 79, 10%) on every device within 40 yd and holds it 2000 ms
  (AscensionTinkerSummons.cpp:594-601). A diagnostic run read the turret holding 524935 and no 504680.
- The pilot sized the X-13 entry to 32 trials, past the 30 s X-13, so most treatment hits fell after it.

## Options

1. Set 707278 or 524935 on the turret with `set_aura`: refused, it fixtures the subject aura (G-21 point 6).
2. Per-arm owned-creature fields: an arm-only `owned_auras` (0 stacks removes), a `gate` that asserts the creature
   holds the aura, once or every trial, with a `lasts_ms` cap on the trials, and a `retire` that removes the earlier
   arm's toggled summon before the warmup. Python only.
3. A harness hook for the toggle or the aura lifetime: needs a C++ change (G-39), not needed.

## Decision

Option 2, in `hit_ratio_owned.py`, wired into `behaviours.py` and the hit_ratio judge (`gate_pairs` in `compare.py`).
Only removals and real casts touch the subject aura; the gate is an assertion, never a fixture.

## Consequences

- Each-trial gates count only the hits between the gate read and the trial's end read, in both arms.
- A once gate with `lasts_ms` caps the trial limit, so the pilot cannot size past the gated aura.
- Proven 2026-12-06: 707277 +4.63%/+4.48% and 707259 +4.50%/+4.33% against +5% (prove b2, 20 trials per arm),
  504680 +9.26% in both runs against +10% (prove b4, 3 trials per arm; 108 to 118, integer damage).
- Finished classes do not use these fields; their generated scenarios are unchanged.
