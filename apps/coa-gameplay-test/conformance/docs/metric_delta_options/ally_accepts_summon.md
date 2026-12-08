# Ally accepts summon (`metric_delta` `ally_accepts_summon`, ADR 1661)

`ally_accepts_summon` is `{"ally": <ally id>, "after_ms": <ms>}`, the ally a grouped `ally_arm` fixture and a delay
of 1 to 30000 ms. The ally answers a summon with `CMSG_SUMMON_RESPONSE` (684, accept, the caster's guid), as the
merged scenario `guardian-call-to-arms-summons-9794.json` does:

- in the control phase, at its start, with no summon pending;
- in the treatment phase `after_ms` after the trigger cast (past its cast time), right after a `summon_pending` read
  of the ally. A read other than 1, or no read, makes the verdict unmeasured, never ok or alert.

The entry's own metric judges the effect after its `wait_ms`, for example the ally's `distance_2d` to the caster:
`SPELL_EFFECT_SUMMON_PLAYER` sets the summon point at the caster's position (`Spell::EffectSummonPlayer`). Pair it
with `ally_offsets` so that the control reads the ally away from the caster. Refused for an ally outside the ally
arm, for attack swings or an item trigger, and without a wait after the answer. Absent, the scenario is unchanged.

Stormbringer: Windride 804724 `summon_arrival` (claim 357, lot U gap G-U-4).
