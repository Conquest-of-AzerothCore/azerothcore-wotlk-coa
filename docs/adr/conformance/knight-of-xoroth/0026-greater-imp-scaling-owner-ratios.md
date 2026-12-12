# 0026. Greater Imp Scaling uses provisional owner stat ratios

- Status: accepted, provisional values (owner ruling, 2026-12-08)
- Date: 2026-12-08

## Context

In `Spell.dbc` (`/srv/coa/server-data/dbc`), `Greater Imp Scaling` (`520662`, `DurationIndex = 21` permanent, `SpellFamilyName = 23`) has:
- `Effect[0]`: `SPELL_AURA_MOD_ATTACK_POWER` (`99`), `BasePoints = -1` (`CalcValue = 0`)
- `Effect[1]`: `SPELL_AURA_MOD_STAT` (`29`, `MiscValue = STAT_STAMINA`), `BasePoints = -1` (`CalcValue = 0`)
- `Effect[2]`: `SPELL_AURA_OBS_MOD_HEALTH` (`20`), `BasePoints = -1` (`CalcValue = 0`)

No authoritative Ascension source or snapshot in the repository publishes the percentage scaling ratios for `520662`. Without dynamic scaling, the `Greater Imp` (`510100`) keeps only its static `pet_levelstats` values and never inherits owner Stamina, Armor, or Attack Power.

Additionally, Greater Imp spells in `SkillLineAbility.dbc` (`SkillLine = 666`) specify direct Spell Power / Attack Power scaling on `Burning Slap` (`630930`: `0.3 * AP + 0.6 * SP`), `Imp Rush` (`630931`: `0.25 * SP + 0.1 * AP`), and `Burst` (`520666`: `1.5 * SP`), while `rev_1789367099733683000.sql` registers `(630930, 0.6, 0, 0.3, 0)` in `spell_bonus_data`.

## Options

1. Leave `520662` unscaled until a primary source is obtained.
2. Assign provisional owner scaling ratios calibrated from live Ascension combat logs (`Xokgib`) and Warlock pet scaling conventions, and document them as provisional.

## Decision

The owner selected provisional hybrid ratios (2026-12-08):

- **Attack Power (`520662` Effect[0])**: `100%` of the Knight's melee attack power (`GetTotalAttackPowerValue(BASE_ATTACK)`), consistent with observed ~312 non-crit swings on General Drakkisath in `Xokgib`'s live log.
- **Stamina (`520662` Effect[1])**: `75%` of the Knight's Stamina (`floor(GetStat(STAT_STAMINA) * 0.75)`), giving `+10` Max Health per point of Stamina via `Guardian::UpdateMaxHealth()`.
- **Armor**: `35%` of the Knight's total Armor (`floor(GetArmor() * 0.35)`) added to `UNIT_MOD_ARMOR` `BASE_VALUE` over the creature's `pet_levelstats` base armor (preserving additive `TOTAL_VALUE` and multiplicative `TOTAL_PCT` aura buffs).
- **Parry**: `0%` (and `520662` Effect[2] remains `0`).
- **Greater Imp spell scaling**: `Burning Slap` (`630930`) receives only its `0.60 * owner Fire SP` term in `XorothCoefficients[]` because `spell_bonus_data` already reads `0.30 * pet AP` from the `100%` owner AP inheritance; `Burst` (`520666`) zeros its DBC `EffectBonusMultiplier[0]` (`0.15`) in `ApplyContracts` and uses `{520666, 0, 1.50f, ...}` in `XorothCoefficients[]`.

## Consequences

- All values (`100%` AP, `75%` Stamina, `35%` Armor, `0%` Parry) are provisional and must be revisited if authoritative primary server percentages are obtained.
- Regression coverage: `apps/coa-gameplay-test/scenarios/knight-of-xoroth-greater-imp-scaling-and-spells.json`.
