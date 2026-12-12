# Threat above control (`behaviour_metric_delta`, `kind: "threat_above_control"`, ADR 1280, provisional)

A threat claim without a figure ("Generates a large amount of threat.") read as a direction. `hit_spell` and the
control `control_spell` are each cast `samples` times (3 to 5, default 5), alternated, each at its own fresh dummy:
the dummies stand 10 yd apart on one line from 3 yd ahead of the caster, and the caster steps 10 yd along it before
each cast after the first, so each cast reaches only the dummy 3 yd ahead (an area of 3 yd around the caster or a cone
of 8 yd leaves the next dummy 13 yd ahead and the previous one 7 yd behind). Each cast reads the dummy's health and its
threat on the caster before and after, and the caster's `cast_failure`; `settle_ms` lengthens the wait for a delayed
hit.

A sample is the threat gained over the health lost, with no flat amount removed. Judge (label
`<spell> behaviour_metric_delta <label_suffix>`, metric `threat`, contrast `own_cast`, so a state read that counts as
behaviour when the clause promises "threat"): `ok` when the lowest `hit_spell` sample lies strictly above the highest
control sample, `alert` otherwise (an equal or overlapping sample alerts); `unmeasured` on a failed cast or a sample
without health lost; a missing read is not judged. No amount is asserted.

Refused: `samples` outside 3 to 5 (two dummies per sample under the harness creature cap and its 100 yd placement), a
control equal to `hit_spell`, a negative `settle_ms`.

Felsworn: Fel Torpedo 500610 `threat_above_control` (hit 500761 against Carve's strike 803715, mentor D-106).

`learned_contrast` (ADR 1546, provisional; a non-empty list of distinct spell ids) casts `hit_spell` in both arms
instead of a control spell (`control_spell` may be omitted and must otherwise equal `hit_spell`): the treatment arm
learns the listed spells before each of its casts and the control arm unlearns them, so the arms differ only by the
passive. `contrast_aura` reads that aura on the caster before each cast (present in every treatment sample, absent in
every control sample, otherwise the verdict alerts) and `opening_auras` (`[[spell, stacks], ...]`) sets auras on the
caster after the base steps; both need `learned_contrast`. The contrast is `learned`. Without the key every scenario is
byte-identical.

Guardian: Footman's Calling 92105 claim "threat generated from Physical Damage dealt is increased significantly while
Tower Formation or Line Formation is active": Pulverize 573292 in both arms under Tower Formation 800317, 92105
learned or unlearned, `contrast_aura` 807728, `settle_ms` 1100 for the 1500 ms global cooldown.
