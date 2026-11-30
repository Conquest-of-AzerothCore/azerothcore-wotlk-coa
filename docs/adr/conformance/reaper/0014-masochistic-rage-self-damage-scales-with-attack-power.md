# 0014. Masochistic Rage self damage scales with attack power

- Status: accepted (mentor M-r7-4, 2026-11-30); the landed amount waits for owner question Q-r7-1
- Landed amount: settled by the owner answer to Q-r7-1 in
  [ADR 1424](../../1424-resilience-does-not-reduce-self-inflicted-damage.md) (the self hit skips resilience; the
  checker reads the landed hit again)
- Date: 2026-11-30

## Context

Masochistic Rage `803030` (claim 280): "After a 1 sec delay, you suffer ${$570097m1+$570097ppl1+$AP*0.36} damage,
enraging you and increasing your damage dealt by 20% for 15 sec." Effect[0] (183, delayed trigger) casts `570097`
on the caster: Effect[0] SCHOOL_DAMAGE 420 + 8 per level above 30 (660 at level 60), physical school, magic
damage class; Effect[1] aura 79 +20%. `570097` had no `spell_bonus_data` row and its EffectBonusMultiplier is 0, so
`Unit::SpellDamageBonusDone` added no attack power: lot D prove-08 read 283 per hit at attack power 394 and at
+10000.

Fix lane 4 measured the landed hit after the row: 343 at attack power 394 and 1114 at +5000, half of what the
done side gives after armor. The fix lane 6 diagnostic (exploratory `reaper-masochistic-rage-rc-diag`, runs
`20261130-145151` and `-145428`, identical) unlearned Resilient Constitution `552011` in two arms:

| Arm | Attack power | Done probe (base 1000) | Taken probe (base 1000) | Hit with 552011 | Hit without |
|---|---|---|---|---|---|
| base | 394 | 1026 | 1000 | 343 | 686 |
| mid | 2894 | 1836 | 1000 | 729 | |
| ap | 5394 | 2646 | 1000 | 1114 | 2229 |

Every hit equals (660 + 0.36 x attack power) x m x 5500 / (5500 + 274) x 0.5 with 552011, without the 0.5
when it is unlearned (m = 0.8986, the class tuning aura `887118` aura 322 -10% damage to players; armor 274).
Absorbed, resisted, blocked and critical counts are 0, and no aura 87 or 14 changes the taken probe. The half comes
from `Unit::ApplyResilience`: a victim holding Resilient Constitution loses
`CoA.ResilientConstitution.DamageReductionPct` (50) of any damage whose attacker can apply resilience, and the
self hit's attacker is the victim. Resilient Constitution's tooltip reads "Damage taken from other players is
reduced."

## Options

- Leave `570097` without an attack power bonus.
- Add `spell_bonus_data` `ap_bonus 0.36` (the tooltip coefficient) and judge it on the done side; leave the shared
  player-victim rule to the owner.
- Also exempt the self hit from Resilient Constitution, in Reaper code or in the shared rule.

## Decision

`rev_20261130_96_reaper_masochistic_rage_coefficient.sql` adds `ap_bonus 0.36` on `570097`. The halving is a
shared player-victim rule, not Reaper code, so it stays unchanged here and goes to the owner as Q-r7-1 (keep the
self hit in the chain, or skip it for the Reaper contract). Live estimate for that question
(Ascension combat log history, raw lines): in the logs that hold the live self
hits (player Fatalitykush, pre-absorb non-critical means), Bloodshatter `505326` (`$m1 + $AP*.2`, mean 1383-1994)
and Ghastly Screech `806147` (`81 + AP x 0.25`, 947-1626) put the live attack power between about 2,400 and 8,100
depending on the log and on the caster's damage multiplier (1.0-1.4). In every log the self hit (1685-2302) over
(660 + 0.36 x that attack power) x 0.9 lies between 0.63 and 1.04, almost independent of the multiplier, while the
halving chain allows at most 0.5 (times the armor factor). The live self hit was not halved, assuming the live
coefficients equal the tooltips.

## Consequences

- The done-side slope is 0.324 per attack power (0.36 x m = 0.3235); the landed hit stays half of the done-side
  amount after armor until Q-r7-1 is answered.
- Catalog scenario `reaper-masochistic-rage-power-arms.json` with `check_reaper_power_coefficients.py 570097`
  (new `read: probe` mode: the slope of the done probes over the attack power change, inside +-5% of 0.36 x m).
  Pair `20261130-145151` / `20261130-145428`: probe slope 0.32400 against 0.32348 (band 0.30730-0.33965), landed
  means 343 / 1114, absorbed 0, both runs.
