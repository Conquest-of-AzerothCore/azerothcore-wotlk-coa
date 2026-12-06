# After target health (`metric_delta` `after_target_health`, ADR 1131)

`after_target_health` is a positive health below the dummy's 50,000,000. At the start of the treatment phase the
dummy's health is set to it (the harness creature `set_health`); the control phase casts at the dummy at full
health. With a value of 1 the treatment cast kills the dummy and the control cast cannot, for a claim about a kill by
the cast. The entry needs the dummy as its target and both phases cast; it refuses `target_health_pct`. Absent, the
scenario is unchanged.

With `phase_target_health_pct` (ADR 1537) the before percentage sets the control dummy and the treatment health wins:
the after phase runs that option's percentage step, then sets the dummy to this health (which must lie at or below
that after percentage of the 50,000,000 dummy health), so a claim about a kill by a cast that needs a low-health target
(an aura state) has a control that is castable but cannot kill.

Named point: `phase_steps` (the treatment health step).

Witch Doctor: Shadowflare 501146 `kill_spirit` (a Spirit 561136 after the cast that kills the dummy, none after the
one that does not).
Guardian: Final Verdict 500258 `kill_reset` (TargetAuraState 13; control at 30%, treatment at 1 health: one
`client_cooldown_clears` of 500258 after the kill, none after the hit that does not kill).
