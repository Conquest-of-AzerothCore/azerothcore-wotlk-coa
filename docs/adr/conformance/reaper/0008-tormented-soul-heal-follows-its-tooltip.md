# 0008. Tormented Soul heal follows its tooltip

- Status: accepted (mentor batch M-r4-3, 2026-11-30)
- Date: 2026-11-30

## Context

Tormented Souls `500481` (claim 40): "and heals you for ${$500482m1+$500482ppl1+$AP*.058+$STA*.24}". The heal
`500482` (server DBC set, Spell.dbc sha256 `4e4ed9ba`): `Effect[0]` HEAL BasePoints 9 + DieSides 1 = 10
(`$500482m1`), RealPointsPerLevel 0.5 over SpellLevel 10 (`$500482ppl1`, 25 at level 60). At the reference character
(AP 394, Stamina 80) the tooltip reads 10 + 25 + 22.852 + 19.2 = 77.05.

`aura_ascension_reaper_tormented_souls::Consume` cast `500482` with base points `50 + 0.5 x level + 0.24 x Stamina`
(99 at level 60). Custom base points still receive the effect's per-level term (`SpellEffectInfo::CalcValue`,
`SpellInfo.cpp:481-497`) and the `spell_bonus_data` AP row 0.058 (`rev_20260928_24`, `Unit.cpp:11001`), so the
per-level part was counted twice and the base was 50 instead of 10. Lot D prove-10 read 146 in both runs (fix note
`flow/lot-d/fix-note-500481-tormented-souls-heal.md`).

The tooltip carries its own `$500482ppl1` token, so the per-level points are part of the displayed value (not the
borrowed-token case of owner ruling O-37).

## Options

- Keep the script formula (50 + 0.5 per level, "Ascension DB" in the SQL comment): 146 against 77.05.
- The script supplies only the parts the engine does not add: `$500482m1` + 0.24 x Stamina; the engine keeps the
  per-level term and the AP row.

## Decision

`Consume` passes `500482` `Effect[0]`'s own base value (`CalcValue()` without a caster: 10) plus 0.24 x Stamina,
rounded, as `SPELLVALUE_BASE_POINT0`. The per-level term and the AP 0.058 row stay with the engine; no SQL changes.

## Consequences

- At the reference character the heal is 29 + 25 + int32(22.852) = 76 against the tooltip's 77.05: the gap is the
  script's rounding of 29.2 and the engine's truncation of the AP term, shared engine arithmetic.
- Live logs (information only, never an expected value): `coa-history spell "Tormented Soul"` gives 53 `500482`
  heals in 3 logs, 85 to 376 (mean 236, 6 crits), from players of unknown level, AP and Stamina.
- Regressions: class file entries `500481 behaviour_metric_delta heal_per_hit` (no-stack control 0, then 77.05) and
  `heal_per_hit_ap` (+1000 attack power, 135.05), and `scenarios/reaper-tormented-souls-heal-tooltip.json`.
- Counted pair (fix lane 3 `prove-01`, build `1be3bb29`, runs `20261130-133544` / `20261130-133634`): `heal_per_hit`
  76 / 76, `heal_per_hit_ap` 134 / 134, no-stack control 0; catalog pair `20261130-133741` / `20261130-133817`
  PASSED (with `reaper-tormented-souls` and `reaper-harnessed-life`).
