# 1346. The required-aura step of a metric_delta cast keeps the stack count the entry sets

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Rulings: Ranger fix lane sixth pass (claims 369, 226 and 22); extends ADR 1138 (`required_aura_stacks`)

## Context

A spell with a CasterAuraSpell gets the automatic `set_aura` of that aura at one stack right before its cast
(`values.required_aura_steps`). A `metric_delta` entry sets its own auras (`phase_auras`, `after_auras`) earlier, so a
stack count they state was overwritten by the automatic step. Three Ranger entries read the wrong cause because of it:
Emerald Arrow's flare 806924 (flare duration per Advantage stack), Phoenix Plumes 705074 (a War Falcon only at 5 stacks
of Advantage 804329) and Serrated Shot 575836 (bleed duration plus 4 s per stack). Each cast ran with one stack of
Advantage whatever the entry set, and the server behaved as the tooltip says (fix lane report, N19, N21, N22).

## Decision

- `required_aura_steps(facts, preceding=None)` takes the steps already built for the cast. When they set the
  CasterAuraSpell on the caster to a positive stack count since the last `cast` step, the automatic step sets that
  count instead of one. A removal (0 stacks), another spell, another unit or a count set before an earlier cast does not
  count.
- Only the `metric_delta` cast (`cast_steps` of `metric_delta_scenario`) passes its steps. Every other caller keeps one
  stack. `required_aura_stacks` (ADR 1138) still overrides the count afterwards.
- No new field and no contract text: an entry that states a stack count gets it, as it already read.

## Consequences

- A `metric_delta` entry whose `phase_auras` or `after_auras` set the CasterAuraSpell of its trigger to a count other than
  one now casts with that count; at one stack, and without such an aura, the steps are byte-identical.
- The generated scenarios of the finished classes (13, 14, 15, 19, 23, 25, 27) are byte-identical (generated before and
  after, every file compared; Bloodmage 20 too), so their snapshot digests are unchanged.
- One existing entry changes: Ranger Skirmish 802039 `melee_crit` sets Advantage 804329 to 3 stacks in `phase_auras` and
  its scenario now casts with 3 stacks instead of 1 (one differing line). It is the count the entry states; its next
  prove re-reads it.
- Tests: `test_required_aura_kept_stacks.py` (the window rules, the phase and after counts reaching the cast, the
  unchanged one-stack shape, and a mutant that restores the one-stack reset and fails the stack check).
