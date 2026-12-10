# 0018. Demonic Grit reduces summon damage taken (owner Q-kx-3 b against the data)

- Status: accepted (owner ruling Q-kx-3 b, 2026-12-03; mentor M-12-A3)
- Date: 2026-12-03

## Context

Claims 376 and 410: Demonic Grit `805678` / `807898`, "Grant your summons demonic grit, increasing their total health by
$s1% and reducing their damage taken by by $s2%" (10% / 20%). In Spell.dbc (`/srv/coa/server-data/dbc`, sha256
`4e4ed9ba`) Effect[1] is SPELL_EFFECT_ASCENSION_APPLY_AURA_TO_SUMMONS with aura 79 (damage done) +10 / +20. The class
contract rewrites it to MOD_DAMAGE_PERCENT_TAKEN -10 / -20, but the aura never reaches the Xoroth imps: the effect
targets `m_Controlled` summons, which the imps are not (lot D measured the aura absent on the imp). The `Factor`
fallback read `GetAuraOfRankedSpell(805678)` on the owner, which has no application of the passive and does not find
rank 2, and its term `1 - Amount / 100` with Amount -10 would have raised the damage taken (x1.10). Summons took full
damage.

## Options

- Follow the data: summons deal 10% / 20% more damage.
- Follow the tooltip: summons take 10% / 20% less damage.

## Decision

The owner chose the tooltip (Q-kx-3 b): "the server does something unrelated". `Factor` finds Grit on the owner with
`GetOwnedAura(807898, then 805678)` as the health `Scale` does (class ADR 0005) and multiplies the damage taken by a
Hellfire Imp 50301 or Greater Imp 50375 by `1 - |Amount(grit, 1)| / 100`. The guard `!target->HasAura(grit, owner)`
stays, so a future native application of the aura cannot apply the reduction twice. The contract rewrite stays.

## Consequences

- A 1100 Holy strike reads 1100 on an imp without Grit, 990 with rank 1 and 880 with rank 2.
- `805678 effect_value e1 #1` and `807898 effect_value e1 #1` are dropped: the DBC holds damage done +10 / +20, and the
  owner ruling follows the tooltip (damage taken).
- Regressions: `805678 behaviour_metric_delta grit_taken_control`, `805678 behaviour_metric_delta grit_taken` and
  `807898 behaviour_metric_delta grit_taken`, a striker's Light of the Naaru 41394 at the owned Hellfire Imp 50301. The
  Greater Imp 50375 is covered by the same code test but has no regression: the owned-creature strike was set up only on
  the Hellfire Imp.
