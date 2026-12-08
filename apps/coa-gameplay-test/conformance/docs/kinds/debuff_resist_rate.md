# Debuff resist rate (`behaviour_metric_delta`, `kind: "debuff_resist_rate"`, ADR 1268, provisional)

ADR 1268 has a provisional number and is renumbered at merge (guide 14.4).

A raised chance to resist harmful effects ("your chance to resist the next Curse or Magic effect on you is increased
by 100%") read from real strikes. A stationary striker (creature 36, no spell hit bonus, `striker_level` or the
class level) casts `strike_spell` at the caster; each trial reads whether it took hold (`aura`) 300 ms later and
removes it, and removes `clear_auras` before every strike (precondition fixtures, named in the contract).
`base_chance_pct` is the stock chance p, derived in the entry from the engine formula, never from a run.

- `mode: "rate"` (default): control trials, then a real learn of `spell`, then treatment trials at full health and
  low-health trials at `low_health_pct`. Expected shares: p, 1 - (1 - p)^2 and p. Each arm, pooled over `parts`, is
  judged by its Wilson 99% interval inside the G-20 band; `residual` (default 1e-3) is the probability per counted
  pair of 2 runs that a conformant server fails the claim, so each arm is sized to leave its band with probability
  at most `residual` / 6 per run: the smallest trials per part whose exact binomial false-fail through the judge
  (every resisted count the judge does not pass) meets it, stated per arm in the contract. Labels `<suffix>`
  (control and treatment) and `<suffix>_low_health` (control and low health).
- `mode: "added"` (ADR 1382, provisional): a resist chance the engine adds to the same roll as the stock miss
  (`SPELL_AURA_MOD_MECHANIC_RESISTANCE`, `Unit::MagicSpellHitResult`: `tmp += GetMechanicResistChance * 100`).
  `added_chance_pct` a is required, `low_health_pct` refused. Control trials, then a real learn of `spell`, then
  treatment trials. Expected shares: p and p + a. Both arms pooled and sized as in the rate mode (the residual split
  over the two arms); one label `<suffix>` (control and treatment). The strike must have no diminishing returns
  group on a player: every root, stun or other mechanic aura of a family other than 1 diminishes
  (`GetDiminishingReturnsGroupForSpell`, `DRTYPE_PLAYER`), so a player is immune after three landings in 15 s and the
  trials read immunity, not the roll. Ranger: Dirty Fighter 705044 (Grasping Void 993738, SpellFamilyName 1,
  p 0.0399, a 0.25).
- `mode: "lockout"`: a real learn first; per trial a priming strike, primed when `lockout_aura` is on the caster
  300 ms later. `locked_trials` per part strike again `locked_gap_ms` after the primed read: primed trials resist at
  p, the others at 1 - (1 - p)^2: each group's Wilson interval at the z of `residual` / 12 holds its chance and its
  Wilson 99% interval excludes the other (minimum trials per group sized for `residual`), and the primed share of
  the locked trials holds (1 - p) p in the same wide interval (a lockout started by anything but the second roll's
  resist alerts). The contract states the computed false-fail probability per pair (holds, a group below its
  minimum, an interval keeping the other chance); an entry above `residual` is refused. `expiry_trials` per part
  read `lockout_aura` at `lockout_ms - expiry_margin_ms` and `lockout_ms + expiry_margin_ms` after the priming
  strike: on every primed trial it is held, then gone. Labels `<suffix>` and `<suffix>_expiry`.

Fixtures for a strike with diminishing returns on a player (ADR 1647, provisional), both optional booleans, absent by
default:

- `clear_diminishing`: after the aura removals of every trial (and at the end of each arm) the harness
  `clear_diminishing` step clears the caster's diminishing returns (`Unit::ClearDiminishings`), so every strike lands
  at full duration instead of a diminished one or immunity. It lifts the added mode's need for a strike without a
  diminishing returns group.
- `return_to_striker`: after those removals the caster is moved back onto the striker (`relocate_to_creature` of the
  striker's entry 36), so a fear or horror that made it flee does not carry it out of the strike's range over the
  trials.

The contract states both. Barbarian: 706352 (fear Fear 6215, horror Death Coil 47860, p 0.0399, a 0.25, 20 parts each).

`treatment_auras` (ADR 1628, any mode): a list of `[spell, stacks]` pairs set on the caster before every strike
after the learn (treatment and low-health trials, every lockout trial), after the cleared auras; the control strikes
without them. It holds the auras a real cast leaves on the caster when the resist comes from a cast aura rather than
a passive (Runic Tattoos: Air 802630, whose aura exists only after the tattoo is cast). A held aura cannot be the
strike spell or a cleared aura. Without the key the scenario is unchanged.
