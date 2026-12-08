# Setup count max (`metric_delta` `setup_count_max`, ADR 1648, provisional)

`setup_count_max` is `{"entry": id, "max": N, "at_cap": M}`, positive whole numbers with `M` at most the number of
`setup_casts`. In the after (treatment) phase the scenario reads `owned_creature_count` of the
creature `entry` on the caster after every setup cast and its `setup_wait_ms`, labelled `<spell> setup_count_max <i>`
(`i` from 0). The option replaces the verdict and the entry states no `expected`, `before_expected` or gain
(`FORBIDS_EXPECTED`):

- `ok`: the largest read is `N` and at least `M` reads reach it;
- `alert`: a read is above `N`;
- `unmeasured`: a read is missing, or fewer than `M` reads reach `N` (the cap was never pressed).

Use it for a clause that caps how many creatures of one kind may be up at a time ("Can only have 1 Power Sphere up at
a time"): the summons are driven by real casts, so a rule that fails shows as a read above the cap. The author sizes
the number of setup casts so that the cap, if absent, would be exceeded with a negligible residual. Needs `setup_casts`
and no `attack_swings`. Absent, the scenario is unchanged.

Named points: `setup_cast_steps` (every index, after phase), `fixtures` (contract sentence), `model`, `verdict`.

`"pressed": true` (optional, ADR 1652, provisional): only a read at the cap whose previous read was at the cap too
counts
toward `at_cap` (a cast made with one of the creatures already up, the only cast that could have raised the count);
`at_cap`
is then at most the number of setup casts less one, and the verdict names the pressed reads. Spheres of Power 706434
`one_sphere_pressed`: 300 Shocks, `at_cap` 25 (0.75^25 = 0.075%).
