# 1367. crit_rate and stat_gain entries have a P5 link label

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Rulings: follows ADR 0142 (a P5 pointer names the linked entry's own label)

## Context

A passive effect of family P5 (a proc or trigger aura) whose spell has a class file entry points at that entry's
label (`passives.trigger_link`, `check_label`). `passives.behaviour_label` raises "behaviour kind ... has no known
label format for a P5 link" for a kind missing from `BEHAVIOUR_LABELS`. `crit_rate` and `stat_gain` were missing, so
Ranger generation stopped twice: the Instinct and Instinctual Combatant `stat_gain` entries (24e8cd8042) and the
Instinctual Combatant 707319 `crit_rate` entries (56994056e0, claim 243), all on spells with a linked P5 effect.

## Decision

- `BEHAVIOUR_LABELS` gains `crit_rate` → `<spell> behaviour_crit_rate[ <label_suffix>]` and `stat_gain` →
  `<spell> behaviour_metric_delta[ <label_suffix>]`, the labels their scenarios write (`crit_rate_scenario`,
  `stat_gain_label`).
- Other kinds without a format still stop generation when they link a P5 effect.

## Consequences

- No finished class has such an entry (its generation would have failed), so the finished classes regenerate
  byte-identical (`snapshots.py check`).
- The dropped Ranger entries can return to the class file.
- Tests: `test_p5_link_labels.py` (registered in `test_behaviours.py`): each format equals the label the generated
  scenario writes, with and without `label_suffix`; an unknown kind is still refused.
