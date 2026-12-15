# ADR 1708 — A specialization switch dismisses every controlled summon

- **Status:** accepted
- **Number:** provisional; the owner assigns the final shared number at merge (class-conformance 14.3, 14.4)
- **Date:** 2026-12-15
- **Decided by:** owner ruling 2026-12-15 on #14471 (answer C): a specialization switch dismisses every controlled
  summon, for all classes, as stock `Player::ActivateSpec` and the CoA free-pick slot switch do
- **Related:** #14471

## Context

- The reporter's Pyromancer Phoenix (Phoenix Egg 800796, creature 50258) stayed after a specialization change.
- A Conquest of Azeroth specialization switch runs `AscensionClassService::SwitchSpecialization`
  (`src/server/coa/AscensionCompat.cpp`). Its real-switch path removed only the pet in the pet slot
  (`Player::RemovePet`). Totems and the other summons in the owner's controlled set stayed.
- Stock `Player::ActivateSpec` (`src/server/game/Entities/Player/Player.cpp`) and the free-pick slot switch
  (`src/server/coa/AscensionFreepick.cpp`) call `ClearAllReactives`, `UnsummonAllTotems` and `RemoveAllControlled`.
- Phoenix Egg summons 50258 through SummonProperties 1561 (Control 2, `SUMMON_CATEGORY_PET`) with DurationIndex 21
  (no expiry). It is a Guardian; `Minion::InitStats` adds it to the owner's controlled set (`Unit::SetMinion`), so
  `RemoveAllControlled` unsummons it.

## Options

- Remove only the Phoenix: a Pyromancer special case; other classes' summons would keep the same gap.
- Mirror the summon part of the precedents (chosen): `UnsummonAllTotems` and `RemoveAllControlled` after the pet
  removal, for every Conquest of Azeroth class.
- Mirror the precedents entirely, with `ClearAllReactives`: the ruling names summons only, and reactive states are
  not summons.

## Decision

- On a real switch (a previous specialization exists and differs), `SwitchSpecialization` calls
  `Player::UnsummonAllTotems` and `Player::RemoveAllControlled` right after `Player::RemovePet`.
- The first activation and a switch to the active specialization keep their early return and dismiss nothing.

## Consequences

- Every summon in the controlled set goes on a switch: guardians such as the Phoenix, totems, and minions such as
  the Book of Descension (spell 97930, creature 75115, SummonProperties 41). Three scenarios that switched with the
  Book up and used it afterwards now summon it again after the switch.
- Every caller of `SwitchSpecialization` that takes the real-switch path gets the same removal, including the talent
  upload switch and `SwitchAscensionSpecialization`.
- `RemoveAllControlled` does more than unsummon, as in stock `Player::ActivateSpec`. It first calls
  `Player::StopCastingCharm`: the player exits a vehicle it drives (a switch made on a flying quest vehicle ejects it
  where it is), a puppet is unsummoned, and the charm and possess auras on the charmed unit go. It then releases
  every other unit the player charms (`RemoveCharmAuras`). Companion pets (SummonProperties Type 5, minions that
  `Minion::InitStats` adds through `Unit::SetMinion`) and utility minions such as the Book of Descension are
  dismissed with the combat summons.
- Reactive states are not cleared on a switch, unlike the two precedents.
- Regression: gameplay scenario `pyromancer-specialization-switch-dismisses-phoenix-14471`.
