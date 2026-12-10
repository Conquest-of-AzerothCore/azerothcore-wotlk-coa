# 1536. Templar Oath Breaker additive modifiers and independent Oath stacking

- Status: accepted
- Date: 2026-12-05

## Context

Two Templar defects were reported from live gameplay and verified against archived Ascension combat logs (`~/Projects/coa-log-history`, 2026-08-08 through 2026-08-31):

1. **Multiplicative Oath Breaker and Righteous Upheaval scaling**: Stock `Player::ApplySpellMod` multiplies distinct `SPELL_AURA_ADD_PCT_MODIFIER` (`SPELLMOD_DAMAGE`) entries. On `Righteous Upheaval` (`572027`) and direct Oath Breakers (`Chastise` `503141`, `Benediction` `578276`, `Reckoning` `805421`), `807764` (`+10%/+20%` per stack), `804904` Effect[0] (`+5%`), `804904` Effect[2] (`+30%`), `804922` Effect[2] (`+30%`), `804924` Effect[2] (`+30%`), and `805332` Effect[2] (`+30%`) multiplied against each other (up to >100x instead of ~10.92x additive). Live logs (`2026-08-31` Maelgun, `2026-08-30` Johnnydedd) show pure additive scaling across `807764` and every Oath bonus.
2. **Global 10-grant Oath cap and missing Chain refresh**: `AscensionTemplar::GrantOath` stopped granting Oaths once `Oath Chain` (`704576`) reached 10 stacks, skipping `SyncOaths` and `Oath Chain` duration refresh, while `AscensionTemplarContracts::ApplyContracts` overrode `StackAmount = 10` on `805332` (`Spell.dbc` `StackAmount = 11`). Live logs from 2026-08-08 through 2026-08-31 show `704576` capped at 10 stacks and refreshing on every subsequent generator cast, while each Oath type stacks independently up to its own `Spell.dbc` `StackAmount` (including `805332` reaching 11).

Changing `Player::ApplySpellMod` in shared core (`src/server/game/`) was rejected because other classes depend on stock `SPELLMOD_DAMAGE` multiplication (and shared engine edits require a full cross-class conformance rerun).

## Decision

- Keep both fixes inside Templar code (`src/server/coa/AscensionTemplar*.{h,cpp}`):
  - Mark damage-bearing Oath Breaker effects (`804904`/`804922`/`804924`/`805332` Effect[2], `807764` Effect[0]) as `SPELL_AURA_DUMMY` in `ApplyContracts` while preserving their DBC amounts, `CalcValue()`, `SPELLMOD_ALL_EFFECTS`/`SPELLMOD_EFFECT1` scaling (`Combat Training`, `Radiant Blade`, `Holy Upheaval`), and `GetAmount()` reads (`Righteous Tempest`, `Blade of Faith`), and clear Breaker bit `128` from `804904` Effect[0] so non-Breaker abilities retain `+5%/stack` natively.
  - Assign unused Templar family bit `TEMPLAR_NON_UPHEAVAL_BREAKER_MASK_WORD2` (`1u << 12`) to non-Upheaval Breakers (`Family(info, 2, 128) && !(info->SpellFamilyFlags[1] & 128)`), leaving `Righteous Upheaval` on `(0, 128, 0)` and leaving `Norgannon's Wrath` (`524740`) unaffected.
  - Maintain two aggregated `SPELLMOD_DAMAGE` (`SPELLMOD_PCT`) modifiers in `TemplarState` (`breakerDamageMod` for non-Upheaval Breakers with `oathSum`, and `upheavalDamageMod` for `Righteous Upheaval` with `oathSum + upheavalSum`), parented to a live non-null Oath/Upheaval `Aura*` and synced on apply, remove, recalculation/stack change, and logout/destruction.
  - Remove `if (chain && chain->GetStackAmount() >= 10) return;` in `GrantOath` and stop forcing `info->StackAmount = 10` in `ApplyContracts`, letting `704576` cap at DBC `10` and refresh every grant while each Oath type stacks independently to its own `Spell.dbc` `StackAmount`.
- Extend conformance tooling (`behaviours.py` and `compare.py`) with backwards-compatible opt-in `stated.additive` and `oath_consumption.combine = "additive"`, omitting those keys when false/default so existing class snapshots are unchanged.

## Consequences

- `Righteous Upheaval` updates its client action-bar damage modifier packet via `(0, 128, 0)`. Non-Upheaval Breakers use server-only mask bit `1u << 12` so `Righteous Upheaval` never matches twice; client tooltips for non-Upheaval Breakers remain unaugmented while server damage/healing is exact additive.
- Thirteen Templar behaviour expectations (plus one prose note on `803872` `oaths`) and two `Blade Sermon` proc preconditions (`templar.json` / `templar_clauses.json` / `snapshots/templar.json`) update from multiplicative/10-cap values to additive/independent-stacking values.
