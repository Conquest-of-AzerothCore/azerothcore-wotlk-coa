# 0020. Timerend and Melt Reality tick faster under haste, with their lifespan kept

- Status: accepted
- Date: 2026-12-08
- Owner ruling: Q-ch-8 = A (standard haste), answered 2026-12-08
- Mentor rulings: M-1g-4 (the card), M-1g-5 (shape of the fix: class `UnitScript`, no SQL, no engine line)
- Engine impact: none. Class code only (`AscensionChronomancerSecondary.cpp`).
- Number: renumbered from 0019 at integration (0019 is taken by the Chronological ADR); the commit message and the class file texts cite "class ADR 0019".

## Context

Timerend (`801291`, `501831`-`501835`, `572578`) and Melt Reality (`806335`, `503895`-`503899`, `572835`) carry the
same clause in their tooltips: "Haste does not decrease the duration but increases the total instances of damage."
Server `Spell.dbc` (sha256 `4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`): Timerend effect 0 is
a periodic damage aura (aura 3) with EffectAmplitude 1000 and DurationIndex 32 (6000 ms); Melt Reality effect 0 is
aura 3 with EffectAmplitude 4000, effect 1 is aura 23 triggering Mind Melt `572851` every 4000 ms, DurationIndex 325
(36000 ms). AttributesEx5 is 8388608 on every rank: no `SPELL_ATTR5_SPELL_HASTE_AFFECTS_PERIODIC` (0x2000).

Root cause: `AuraEffect::CalculatePeriodic` (`SpellAuraEffects.cpp:729`) shortens the amplitude by
`UNIT_MOD_CAST_SPEED` only when the caster has a `SPELL_AURA_PERIODIC_HASTE` aura on the spell's mask or the spell
has that attribute. Neither holds for these spells (Gift of the Timeways `503903` is the only periodic haste aura
on Timerend's mask, and none exists for Melt Reality), so lot N2 read 6 and 9 ticks with and without haste. Setting
the attribute is not wanted: it also shortens the lifespan (`SpellAuras.cpp:857`, `:901`, `Spell.cpp:3303`, `:4246`),
which the tooltip excludes.

Live (mentor M-1g-1, M-1g-2): the haste clause is real after the change announced on 2026-08-23 (kami-labs
snapshot, lines 53-56), but only one caster of one log (264, 2026-08-29) shows it: Timerend 8 / 15 / 16 instances in
6 s and Melt Reality 10 / 13 / 14 in 36 s for three haste states, with a tick at 0 s. No rule gives these three
states (M-1g-3), so the owner chose the standard rule.

## Options

- A: standard haste: period = the aura amplitude x the caster cast speed read at the application, lifespan and
  amount per tick kept, no tick at 0 s, Melt Reality's damage effect only. Chosen.
- B: A plus a tick at 0 s. Not chosen.
- C: no change. Not chosen.

## Decision

- `chronomancer_hasted_periods` (`UnitScript`, hooks `OnAuraApply` and `ModifyPeriodicDamageAurasTick`):
  - On application (`Unit.cpp:5718`) and on a refresh (`Unit.cpp:5577`) of a Timerend or Melt Reality rank (chain
    of `801291` or `806335`), the period of effect 0 is the aura amplitude (it already carries SPELLMOD_ACTIVATION_TIME,
    for example Crown of Power `805854`) times the caster's `UNIT_MOD_CAST_SPEED`, stored on the aura. If the engine
    already hasted the amplitude (Gift of the Timeways on Timerend), the amplitude is kept: no double haste. The first
    tick comes one period after the application; a refresh keeps the pending tick unless it is later than one new
    period.
  - On each damage tick of effect 0 (`SpellAuraEffects.cpp:6645`) the hook replaces the period the engine just added
    (`SpellAuraEffects.cpp:1050`) by the stored one and calls `ResetTicks()`, because `GetTotalTicks`
    (`SpellAuraEffects.cpp:7453`) caps the tick count at lifespan / DBC amplitude. A tick that would fall after the
    end of the aura is not scheduled.
- `chronomancer_timerend_lifespan` (`AllSpellScript`, `OnSpellHitResult`): when the engine shortened a Timerend
  aura by the cast speed (Gift of the Timeways, `Unit::HasDurationShorteningPeriodicHaste`), the lifespan is set
  back to `Aura::CalcMaxDuration`, so Timerend keeps 6 s with or without the Gift.
- Melt Reality effect 1 (Mind Melt trigger) is not touched: it stays at 4000 ms.

## Consequences

- Zero haste is unchanged: 6 Timerend and 9 Melt Reality instances (the tooltip totals). With cast speed 0.666667
  (QA haste rating fixture `10033` x 5): Timerend 666 ms, 9 instances in 6 s; Melt Reality 2666 ms, 13 instances in
  36 s; Crown of Power plus that haste 2000 ms.
- Regression entries (class file, proved twice, `.cache/prove/f9-tm-1`): `timerend_haste_count` 6 -> 15,
  `timerend_haste_snapshot` (haste cancelled 1 s after the cast: 15), `timerend_haste_rank4`, `timerend_gift_duration`
  (5500 ms left with the Gift), `timerend_haste_amplitude` and `melt_haste_amplitude` re-pointed from
  `aura_amplitude_ms` to `event_interval_min_ms` (1000 -> 666, 4000 -> 2666), `melt_haste_count` 9 -> 22,
  `melt_haste_mind_melt` (one Mind Melt stack at 8 s, not two), `crown_haste_interval` (3000 -> 2000, recorded),
  `haste_cast_speed` (fixture read 0.666667); `704487 gift_timerend_interval` first phase 1000 -> 666, second phase
  still at most 950 (643-650 read: hasted once).
- Not reproduced, by the owner's choice: log 264's counts and its tick at 0 s.
- Known limits: the aura's amplitude field keeps the DBC value (`m_amplitude` has no setter), so readers of the
  amplitude see 1000 / 4000; a tick the target is immune to skips the hook (`SpellAuraEffects.cpp:6591-6595`) and
  falls back to the engine amplitude once; a tick whose caster is no longer reachable keeps the engine amplitude.
- Gift of the Timeways `704487` adds nothing for Timerend beyond what Timerend always has, as on live after the
  change; its Unmake half is unchanged (M-1g-6). Class-end text note.
- Reversible by removing the two scripts.
