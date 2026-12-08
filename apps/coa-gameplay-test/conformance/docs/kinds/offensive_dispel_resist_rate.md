# Offensive dispel resist rate (`behaviour_metric_delta`, `kind: "offensive_dispel_resist_rate"`, ADR 1294, provisional)

ADR 1294 has a provisional number and is renumbered at merge (guide 14.4).

Measures the rate at which a positive Magic buff on the caster (or a grouped ally) survives a hostile creature's instant
Magic dispel through `Aura::CalcDispelChance` (`src/server/game/Spells/Auras/SpellAuras.cpp:1153-1178`) and
`Spell::EffectDispel` (`src/server/game/Spells/SpellEffects.cpp:3656-3695`).

## Engine formula and bounds

`Aura::CalcDispelChance(Unit* auraTarget, bool offensive)` starts with `resistChance = 0`, adds
`SPELLMOD_RESIST_DISPEL_CHANCE` from the aura caster's spell mod owner (and the Pyromancer 706650 special case), adds
`auraTarget->GetTotalAuraModifier(SPELL_AURA_MOD_DISPEL_RESIST)` when `offensive` is true, clamps `resistChance` to
`[0, 100]`, and returns `100 - resistChance`. `Spell::EffectDispel` skips dispelling when the returned chance is `0`
and rolls `roll_chance_i(chance)` otherwise.

The expected survival rate is therefore `clamp(resist_pct, 0, 100) / 100`. Raw values below `0` clamp to `0.0` and raw
values above `100` clamp to `1.0`.

## Scenario and arms

A stationary passive hostile striker (creature `36`, `reaction: 0`, `spell_hit_bonus: 100` so `MagicSpellHitResult`
cannot add a 4% miss rate) casts `dispel_spell` (default `527` Dispel Magic, validated in `Spell.dbc` as an instant
Magic dispel) at `target` (`"caster"` by default, or `"ally"` for a grouped ally player). Before every trial,
`buff_spell` (validated in `Spell.dbc` as `Dispel == 1`) is applied to `target` with `caster: "caster"` (so
`GetCaster()` owns `SPELLMOD_RESIST_DISPEL_CHANCE`); immediately after the dispel, `aura` of `buff_spell` is read on
`target`.

- `control`: runs before `spell` is learned, expecting `clamp(control_resist_pct, 0, 100) / 100` (default `0.0`).
- `treatment`: runs after a real `learn` of `spell`, expecting `clamp(treatment_resist_pct, 0, 100) / 100`.
- `gate_off` (when `gate_cast` is set): `gate_cast` is cast before `control` and `treatment` (read present before and
  after each arm; missing or absent voids the arm as `unmeasured`), then removed before `gate_off` (read absent before
  and after) while `spell` stays learned, expecting the control rate. Produces two labels: `<suffix>` (`control` +
  `treatment`) and `<suffix>_gate_off` (`control` + `gate_off`).
- `gate_auras` (optional, requires `gate_cast`; ADR 1314, provisional): list of `[spell, stacks]` pairs emitted as
  `set_aura` on `caster` in every arm — immediately before `required_aura_steps` and `gate_cast` in `control` and
  `treatment`, and immediately after removing `gate_cast` (`stacks: 0`, before `gate_settle_ms`) in `gate_off`. Holds a
  backing resource aura (such as Insanity `500706`) with margin above a derived marker threshold so periodic refresh
  ticks cannot strip the `CasterAuraSpell` marker between `set_aura` and `cast`, while keeping `gate_off` equal in
  backing state even when removing `gate_cast` drains the resource so `treatment` and `gate_off` differ strictly by
  `gate_cast`. Omitting `gate_auras` leaves the generated scenario byte-identical.

- `gate_renew_every` (optional, requires `gate_cast`; a positive whole number; ADR 1672, provisional): before every
  trial that follows `gate_renew_every` trials of a `control` or `treatment` arm, the gate is cast again (the same
  steps as the first cast: `reset_cooldown`, `gate_auras`, required auras, the cast, `gate_settle_ms`) and read
  present (`<prefix> <arm> gate renewed before trial <n>`; an absent or missing read voids the arm as `unmeasured`).
  `gate_off` is never renewed. It serves a gate shorter than the arm: Stormcloak 804833 lasts 15 s while the sizing
  asks thousands of trials. Omitting it leaves the generated scenario and model byte-identical. A gate that is also
  the entry's own `spell` is not supported (the control arm would cast an unlearned spell).

## Sizing, judgement and refusals

- Interior rates (`0 < p < 1`) are judged by their pooled Wilson 99% interval inside the G-20 band
  `max(5% * p, 2 pt)`. Clamped boundary rates (`0.0` or `1.0`) require exact survival (`0` of `N`, or `N` of `N`).
- Both conformant false-fail probability and cross-arm false-pass probability (exact binomial through the judge) are
  sized to at most `residual` (default `1e-3`, 0.1%) per counted pair of 2 runs and stated in the contract.
- The kind refuses any entry whose clamped control and treatment rates are equal, whose combined G-20 bands overlap, or
  whose sample size leaves either the pair false-fail or pair false-pass probability above `residual`.

## Undispellable buff (ADR 1560, provisional)

`control_buff_spell` (a `Dispel = 1` buff) proves a `Dispel = 0` `buff_spell` survives the same dispel that removes a
Magic buff. `Unit::GetDispellableAuraList` (`Unit.cpp:6834-6873`, called from `Spell::EffectDispel`) keeps only auras
whose `GetDispelMask()` meets the dispel mask. The treatment rate is `1.0` (`treatment_resist_pct` defaults to `100`)
and the control rate `0.0`; other rates, `gate_cast`, a dispellable `buff_spell`, a non-Magic control buff or the same
spell twice are refused.

- `control`: `control_buff_spell` alone before the real learn of `spell`, dispelled in every trial.
- `treatment`: `buff_spell` and `control_buff_spell` applied together before each dispel; `buff_spell` must survive
  every trial and `control_buff_spell` must be dispelled in the same trial (model arm `treatment_control`).

Tinker: Nanobot Cleanser 502537 and Nanobot Swarm 803449 `undispellable` (claims 55 and 333; control buff Power Word:
Fortitude 48161 on a grouped ally): 0 of 50 control survivals, 50 of 50 treatment survivals with 0 of 50 for the
control buff beside it, in both runs.

## A buff the entry's own cast puts on the caster (ADR 1678, provisional)

`cast_buff: true` with `control_buff` (a Magic buff: another spell than `buff_spell` and `spell`) and an optional
`cast_power` serves a clause whose resisting aura comes with the spell itself (Stormcloak 804833 and its companion
805161). `control` applies `control_buff` alone and expects it dispelled (survive rate 0). Each `treatment` trial
removes
`spell` and `buff_spell`, sets the power (`cast_power`, for a percent-cost spell), resets the cooldown, casts `spell`
afresh at the caster, waits `gate_settle_ms` (the global cooldown), reads `buff_spell` (it must be on the caster before
the dispel: otherwise the verdict is `unmeasured`), has the striker dispel once, and reads `buff_spell` (judged against
`treatment_resist_pct`) and `spell` (recorded in the verdict detail as `treatment_cast`, not judged). Refused: with
`gate_cast`, `gate_auras`, `control_buff_spell` or an ally target; a missing or repeated `control_buff`; `control_buff`
and `cast_power` without `cast_buff`. Absent keys: unchanged. Stormcloak probe: companion survived 25 and 32 of 50,
Stormcloak itself was present in 41 and 42 of 50.

## Buff carrying its own dispel resistance (ADR 1655)

With `control_buff_spell` and an interior treatment rate (`0 < treatment_resist_pct < 100`), `buff_spell` is a Magic
buff (`Dispel = 1`) with an `SPELL_AURA_MOD_DISPEL_RESIST` (235) effect, such as Volcanic Shell 807622 (+70%). The
learned-modifier form cannot judge it: the buff holds its resistance in both arms.

- `control`: `control_buff_spell` alone before the real learn of `spell`, dispelled in every trial (rate `0.0`). A
  second dispellable aura on the target would share the random draw of `Spell::EffectDispel` and keep the control buff
  in about half the trials, so this arm also proves that the buff of each arm is the only dispellable aura there.
- `treatment`: `buff_spell` alone (the control buff is cleared), read after each dispel. One removal per cast and one
  dispellable aura make the draw certain, so `Aura::CalcDispelChance` alone decides: survive rate =
  `clamp(treatment_resist_pct, 0, 100) / 100` (`0.7000` for the Shell), judged by the Wilson interval inside the G-20
  band as in the learned form.
- Refused: a `buff_spell` that is not Magic or carries no aura 235, a `control_buff_spell` that carries aura 235, a
  `dispel_spell` whose `EffectBasePoints[0] + EffectDieSides[0]` is not 1, `gate_cast`, a nonzero control rate.
