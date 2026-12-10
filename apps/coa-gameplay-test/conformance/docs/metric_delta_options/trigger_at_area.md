# Trigger at area (`metric_delta` `trigger_at_area`, ADR 1676, provisional)

`trigger_at_area` is an area dummy id (`area1`, `area2`, ...). The trigger cast of the entry (and only that cast)
is made
at that creature instead of the dummy. The entry needs `area_dummies` with a creature of that id and a cast trigger
(no `attack_swings`, no `trigger_item`); a malformed id or an id the entry does not create is refused. The contract
says where the trigger is cast. The setup casts keep their targets (`setup_cast_targets` aims one of them at an area
dummy). Absent, the scenario is unchanged.

Named points: `trigger_cast` (rewrites the target of the trigger cast step), `fixtures` (contract sentence).

Stormbringer, claim 234 "Power Sphere will redirect its movement towards enemies you cast Stormflow on" (lot M gap
G-m-1): Shocks at the dummy and Stormflow at `area1`, then the hits of Power Sphere 706433 read per creature. No
entry yet: lot M pass 6 writes it.
