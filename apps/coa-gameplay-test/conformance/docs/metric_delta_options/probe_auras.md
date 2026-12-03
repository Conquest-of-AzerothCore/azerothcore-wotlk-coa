# Probe auras (`metric_delta` `probe_auras`, ADR 1493, provisional)

`probe_auras` is `{"auras": [[spell, stacks, on, by], ...], "wait_ms": ms}` (`stacks` from 1, `on` and `by` each
`caster` or `dummy`, a spell names one unit once, `wait_ms` 1 to 30000). At the trigger point of every phase (right
after the trigger cast, or, in a before phase that does not cast the trigger, where the cast would be) the harness sets
each aura (the `phase_auras` step, refusable: an aura the unit is immune to is not applied, and the run goes on) and
waits `wait_ms`; right after each judged reading (before and after) it removes them (stacks 0), so no probe acts in the
next phase. An aura on or by the dummy adds the dummy fixture when the scenario has none. Refused with attack swings, a
gate timing other than `between`, an expiry read, or `after_trigger_auras`. Absent, the scenario is unchanged.

Use it for an immunity or a reduction of damage taken that a strike cannot reach: a periodic damage aura set on the
caster needs no target selection (a Skulking caster cannot be targeted). The aura must come from a hostile unit (the
dummy): the engine ignores a school immunity against a friendly caster, the caster itself included
(`Unit::IgnoresSchoolImmunityFromFriendlyCaster`). The judged reading is the probe's damage on the unit: present in the
control, absent with the effect.

Named points: `phase_steps`, `after_trigger_steps`, `fixtures` (the removals, the dummy fixture and the contract
sentence), `model`.

Venomancer: Parasite 800921 `immune_probe` (Shadow Word: Pain 589 on the caster by the dummy, 6500 ms: damage in the
control, none while embedded; claim 365.2 "becoming immune to all damage").
