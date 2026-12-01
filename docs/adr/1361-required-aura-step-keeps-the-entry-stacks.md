# 1361. The required-aura step of a metric_delta, hit_ratio and crit_rate cast keeps the stack count the entry sets

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Rulings: Ranger fix lane sixth pass (claims 369, 226 and 22); Ranger fix lane seventh pass (claim 395);
  extends ADR 1138 (`required_aura_stacks`)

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
- The `metric_delta` cast (`cast_steps` of `metric_delta_scenario`) passes its steps. So does the observed cast of each
  `hit_ratio` trial and each `crit_rate` trial (`hit_ratio_cast(..., preceding=steps)`, for a caster other than the
  reference caster the window is not read): the arm auras of the trial are set just before it, so a treatment arm that
  sets Advantage 804329 to two stacks casts Woodland Arrow 806448 with two (claim 395; the control arm still gets one).
  Every other caller (warmups, arm casts, swing entries, the other kinds) keeps one stack.
  `required_aura_stacks` (ADR 1138) still overrides the count afterwards.
- No new field and no contract text: an entry that states a stack count gets it, as it already read.

## Consequences

- A `metric_delta` entry whose `phase_auras` or `after_auras` set the CasterAuraSpell of its trigger to a count other
  than one now casts with that count; at one stack, and without such an aura, the steps are byte-identical.
- The generated scenarios of the finished classes (13, 14, 15, 19, 23, 25, 27) are byte-identical (generated before and
  after, every file compared; Bloodmage 20 too), so their snapshot digests are unchanged.
- One existing entry changes: Ranger Skirmish 802039 `melee_crit` sets Advantage 804329 to 3 stacks in `phase_auras` and
  its scenario now casts with 3 stacks instead of 1 (one differing line). It is the count the entry states; its next
  prove re-reads it.
- Tests: `test_required_aura_kept_stacks.py` (the window rules, the phase and after counts reaching the cast, the
  unchanged one-stack shape, and a mutant that restores the one-stack reset and fails the stack check).
- Held entry 221 (Woodland Arrow `advantage_damage`, two stacks against none): the treatment arm's cast now carries two
  stacks, the stated x1.6 (+30% per stack). Tests: `HitRatioKeepsArmStacksTests` (two and three stacks reach the cast,
  an arm without the caster aura keeps one, a one-stack reset mutant fails).
- Ranger generation (class 21, every spell, 789 scenarios) is byte-identical before and after: no committed entry
  changes. The held Woodland Arrow entry, put into the class file for one prove (806448, two runs, restored after),
  read the treatment arm at two stacks against the control's one: per-hit ratio 1.2284 and 1.2229 over 148 trials per
  arm, against (1 + 2 x 0.3) / (1 + 0.3) = 1.2308 for +30% per stack, so +29.7% and +29.0% per stack. The entry's
  stated x1.6 compares two stacks with none, which the required-aura step cannot give (the control casts with one
  stack): the entry's expectation is for its author to restate (two stacks against one: x1.2308).
- After the merge of origin/main fd0fe7e57a, Felsworn Inner Demon 804216 `consumes_felfury` (#14102) casts with the 3
  Felfury stacks its `phase_auras` set. Replayed twice on build 20261130-055955 (runs 20261130-060233 and
  20261130-060338), label ok 3 -> 0; digest 14 rewritten with owner approval 2026-11-30 (M-r50).
