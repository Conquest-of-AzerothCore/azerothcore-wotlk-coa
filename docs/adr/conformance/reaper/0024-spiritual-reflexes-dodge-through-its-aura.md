# 0024. Spiritual Reflexes grants its dodge through its aura

- Status: accepted (mentor M-r10-4, 2026-11-30)
- Date: 2026-11-30

## Context

Spiritual Reflexes `705436` (claims 207 / 208): "While below 35% maximum health, your chance to dodge attacks is
increased by $707454s1% and dodging an attack unleashes Soul Harvest on the target." `707454` Effect[0] aura 49
MOD_DODGE_PERCENT 24 + 1 = +25, Effect[1] aura 42 triggering Soul Harvest `573050`. Nothing applied `707454`:
`Unit::GetUnitDodgeChance` added the +25 at the roll itself (since #113), so the character sheet
(`PLAYER_DODGE_PERCENTAGE`) never showed it; lot B prove-30 read 13.118 at 30% health with and without the talent.
`707454` has ProcFlags 0 and no `spell_proc` row, so `SpellMgr::LoadSpellProcs` generates no proc entry and its aura
42 never fires; the Soul Harvest comes from `705436`'s `spell_proc` row and `aura_ascension_spiritual_reflexes`.
Live logs hold no event of `705436`, `707454` or `573050`.

## Options

- Keep the roll-time addition: the roll is right, the sheet and every aura-based reader are not.
- Apply `707454` below 35% and remove it at or above 35%, and drop the roll-time addition (one dodge path).

## Decision

`reaper_spiritual_reflexes_threshold` (UnitScript `OnHealthChanged`, `AscensionReaperReflexes.cpp`) and the
`705436` aura script's apply/remove handlers keep `707454` on a living Reaper below 35% health (`HealthBelowPct`)
that holds `705436`, and remove it otherwise. `Unit::GetUnitDodgeChance` returns `GetRealDodge()` again, as
upstream. The Soul Harvest path stays on `705436` alone; `707454`'s aura 42 keeps no proc entry.

## Consequences

- The dodge bonus shows on the character sheet and in every `MOD_DODGE_PERCENT` reader; health changes through
  `Unit::SetHealth` (damage, heals, fixtures) apply or remove it at once.
- Catalog scenario `reaper-spiritual-reflexes-dodge.json`: pair `20261130-162436` /
  `20261130-162541` (both runs): dodge gain +25 and `707454` present at 30% and 34%, 0 and absent at 50%, at 35%
  after the raise from 34%, and after unlearning `705436`.
- The `mountain_and_reflexes` harness now exercises the threshold hook instead of the removed roll-time addition.
