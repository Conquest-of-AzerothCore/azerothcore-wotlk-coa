# 1390. An unreadable value token can follow its measuring label

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-29
- Extends: [ADR 0610](0610-a-hooked-or-unread-value-token-follows-its-measuring-label.md) and
  [ADR 0645](0645-a-value-link-also-carries-an-ambiguous-sign-read.md) (`compare.apply_value_links`)

## Context

Ranger Barbed Quills 800077 (claim 264): "Damage dealt by Quills now spreads your periodic effects to $560965i enemies
within $560965a yds". Its value labels are `800077 effect_value #2` (`$560965i`, `unmodelled`: a count token with no
no-combat metric) and `800077 effect_value #5` (`$560965a`, `unreadable`: the tooltip reader does not resolve another
spell's radius token). The behaviour entries `spread_cap` (the bleed copied to the 5 nearest of 6 enemies within 10
yd, not to one at 14 yd) and `spread_radius` (copied at 9.5 yd, not at 13.5 yd) measure both values. A class file's
`value_links` closes `unmodelled`, `not_measured` and `ambiguous_tooltip` value labels through their measuring labels,
but not an `unreadable` one, so the claim could not close although its radius is measured. Making the reader resolve
`$<spell>a` would change value scenarios of finished classes.

## Decision

- `compare.VALUE_LINK_STATUSES` also holds `unreadable`: a value label listed in `value_links` whose verdict is
  `unreadable` gets the "checked by value link" explanation and follows its measuring labels (`closed` when all are
  conformant, `alert` when one alerts, its own status otherwise), as ADR 0610 states for the other statuses.
- An unreadable label not listed in `value_links` keeps its status.
- Safeguard for every value link on an `unreadable` label: an unreadable token can hide a formula, so a link from it
  to a label that measures only presence or duration would close a value that nothing measured. A link on such a
  label is accepted only when:
  - (a) its `arithmetic` names the token's resolved server-DBC value;
  - (b) its measuring labels discriminate that value: a count exactly, a radius or edge bracketed within the
    `area_dummies` edge-form margin (10% each side, `metric_delta_options/area_dummies.md` in the conformance docs),
    an amount within its G-19 band;
  - (c) it is not a link on a group B label (a stock per-level term awaiting the lab render) while that ruling stands.
  The class mentor reviews each such link as a class-file row; the tool does not enforce (a) to (c).

## Consequences

- Generated scenarios do not change; only `value_links` labels are affected. The finished classes list five value
  links (Necromancer 4, Witch Hunter 1), none on an unreadable label, so their comparisons do not change; classes 13,
  14, 15, 19 (and 19 with `--stack`), 23, 25 and 27 regenerate byte-identically (tool18 guard).
- Tests (`test_compare.py` `ApplyValueLinksTest`): an unreadable linked label closes with a passing measuring label,
  alerts with a failing one and stays unreadable with an unmeasured one; an unlisted unreadable label keeps its status.
- Ranger tool18: the 800077 `value_links` rows for `effect_value #2` and `#5` are delivered with the entries
  (`flow/tool18/entries-value-links.json`); they close at the class-end pair, where the value scenario and the
  behaviour entries run in one comparison.
