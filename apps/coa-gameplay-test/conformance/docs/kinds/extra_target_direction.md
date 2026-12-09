# Extra target direction (`behaviour_metric_delta`, `kind: "extra_target_direction"`, ADR 1689, provisional)

A claim that a spell striking more than one enemy deals the extra enemies less damage, with no figure ("Affected
attacks deal less damage per additional enemy hit."). The judge proves the direction only: the extra enemy's
non-critical hits of the same casts lie strictly below the primary's.

`hit_spell` is cast `casts` times (10 to 40) at the primary dummy 3 yd ahead; an extra dummy (`extra`) stands
`extra_distance` yd (above 0, at most 7) behind it on the same line. When `empower_spell` is set (the aura that adds the
extra targets, Flux Emitter 804435), it is cast before every hit cast (its CasterAuraSpell is set first) and
`empower_wait_ms` (default 1600) pass; `empower_aura` (default `empower_spell`) is read on the caster right before every
hit cast. `caster_auras` (`[[spell, stacks], ...]`) are set on the caster before every hit cast; `cast_wait_ms`
(default 1500) follows it. The mana is set to the class file's `base_mana` before each cast of a spell that costs a
percentage of it. After every hit cast the non-critical damage total and count of `hit_spell` are read on both dummies
(`spell_damage_total`, `spell_damage_count`, `critical: false`): each cast that raised a dummy's count by one is one
sample of that dummy.

The verdict (label `<spell> behaviour_metric_delta <label_suffix>`, default suffix `extra_target_direction`, metric
`spell_damage_total`):

- a missing read is `unmeasured`; an `empower_aura` read absent before any hit cast is `unmeasured` (the cause of the
  extra target was not held);
- fewer than 10 samples on either dummy is `insufficient_trials`;
- the difference primary mean minus extra mean with z (Welch standard error) below the one-sided 99.9% Student t
  quantile at its Welch-Satterthwaite degrees of freedom (and below the normal quantile 3.09) alerts, so an extra
  target as strong as the primary or stronger alerts;
- otherwise `ok`, worded "direction only: no figure judged", with both means, the sample counts, the observed ratio
  (not judged), the difference, its standard error, z and the quantile with its degrees of freedom.

A server that deals the extra target as much as the primary passes with at most 0.1% per run (statistics of
[`power_term_direction`](power_term_direction.md)).

Refused: a figure field (`expected`, `expected_ratio`, `ratio`, `tolerance`, `band_points`), a quote holding a digit,
`$` or `%`, `casts` outside 10 to 40, `extra_distance` outside (0, 7], an `empower_spell` equal to `hit_spell`, a
negative wait.

Chronomancer: Flux Emitter 804435 `extra_target_less` (claim 266): Wand of Time 520707 with the extra dummy 3 yd behind
the primary, inside the 7.5 yd ranged jump radius (`Spell::SearchChainTargets`), beeg spellpen 823764 before each hit
cast, 14 casts.
