# 0084. Runic Harvest drains each Raised minion through its own aura within 20 yd

- Status: accepted
- Date: 2026-12-14

## Context

Issue #11819: the blue link between the Necromancer and the minions during Runic Harvest (562210-562213) is missing.
The tooltip of rank 4 reads "Harvest the essence from your Raised minions, draining 80 mana every 1 sec in exchange
for 4 Runic Power. Lasts 10 sec." It gives no reach.

Before this change the load contract removed Effect[0] and put the periodic Effect[1] on the caster alone. The
caster's tick drained every Raised minion within 40 yd and gave one summed Runic Power gain per tick. With two Ghouls,
the class file entry "Runic Harvest (ticks)" (`behaviours[341]`) counted 10 energize events per channel.

Spell data (server DBC set, patch-M; the last-live patch-T record is the same): 562213 has two APPLY_AURA effects,
TargetA 22 SRC_CASTER and TargetB 30 SRC_AREA_ALLY, RadiusIndex 9 (SpellRadius 9 = 20 yd) on both, Effect[1] aura 64
PERIODIC_MANA_LEECH with BasePoints 79 (80 mana) and Amplitude 1000 ms.

Live evidence (archived combat logs, coa-history, May-August 2026):
- 562213 SPELL_AURA_APPLIED from the player to a minion 826 times in 13 logs, never on a player.
- SPELL_ENERGIZE player to player 5761 times, at most 4 and on average 4.0. Ranks 562210-562212 give at most 1, 2
  and 3.
- `2026-08-16-18.59.34 WoWCombatLog.txt` lines 120101-120295: cast at 19:13:09.308; six Greater Skeletal Warriors
  get the aura, then two SPELL_ENERGIZE of 4 arrive per tick.
- Over four logs, the energize events per tick never exceed the minions holding the aura, but they are sometimes
  fewer (6 auras, 2 events). The cause is unknown.

## Considered options

The owner's decision page (2026-12-14) offered three options:

1. A: follow live with the spell data's 20 yd radius. The aura goes on each Raised minion, and each minion's tick
   gives its own gain. The total Runic Power stays the same, `[341]` goes from 10 to 20, and the reach drops from
   40 to 20 yd. Recommended.
2. B: like A, but keep 40 yd. Neither the text nor the live data gives 40 yd. `[341]` changes as well.
3. C: a visual aura on the minions only. The drain stays the same and every conformance entry keeps its value, but
   the visual reaches 20 yd while the drain reaches 40 yd. It keeps the summed gain that live does not show.

## Owner ruling (2026-12-14)

Option A: follow live. The aura goes on each Raised minion, each minion gives one Runic Power gain per tick, and the
reach is the spell data's 20 yd. The change of `[341]` from 10 to 20 is accepted.

## Decision

- `AscensionNecromancerContracts.cpp`, ranks 562210-562213: Effect[0] becomes a dummy aura on the caster that holds
  the channel. Effect[1] becomes a 1000 ms periodic dummy with SPELL_EFFECT_ASCENSION_APPLY_AURA_TO_SUMMONS. Both
  effects target TARGET_UNIT_CASTER and keep the DBC RadiusIndex 9 (20 yd). This is the Transfer Life 801530
  pattern.
- `AscensionNecromancerAuras.cpp`:
  - `RunicHarvestTarget`, registered as the area-target check of the 562210 chain, keeps the summon applications to
    the Raised minions (`Minions(player, true)`). That is the set the old drain used.
  - `Tick` drains `min($m2, minion mana)` from the minion that holds the application. It then energizes the
    Necromancer for half of it, once per minion and tick. The 40 yd loop is gone.

## Consequences

- With two Ghouls, a channel gives 20 energize events instead of 10. `[341]` "Runic Harvest (ticks)" expects 20, and
  its `observe_source` and those of `[339]`, `[340]`, `[342]` and `[343]` describe the new path. Their values (800,
  400, 2385 -> 2305, the caster aura) are unchanged.
- The drain reaches 20 yd instead of 40 yd.
- The Runic Power total is unchanged when every minion has at least $m2 mana. $m2 is even for every rank (20, 40, 60
  and 80), so a full drain halves exactly. A minion with an odd remainder below $m2 rounds its own half down. Example:
  two minions at 15 mana gave 30 / 2 = 15 before, and give 7 + 7 = 14 now. The loss is at most 1 internal unit
  (0.1 Runic Power) per such minion and tick. A minion with no mana logs a 0 gain.
- The four `removed_own_effects` entries (effect 0 of 562210-562213) are gone, because Effect[0] exists again. The
  value scenarios 562210-562213 now read their `$t2` token (`effect_value #3`) on the dummy Effect[0]
  (SPELL_AURA_DUMMY, Amplitude 0) instead of the periodic Effect[1]. The read stays unjudged
  (`unreadable: $t2`), so no verdict changes.
  - `test_behaviours.py` `test_the_runic_harvest_period_is_read_on_its_live_effect` reads the frozen fixture
    (ADR 0580), which still holds the removed entries, so it stays green while live generation reads effect 0.
  - Reading an unreadable period token on its own effect index, or retargeting that test, would be a tool note for
    the owner. No change is made here.
- Regression: `necromancer-runic-harvest-per-minion-11819`. Two Ghouls carry 562213 from the caster. The scenario
  reads 2 energize events at the first tick and 20 at the end, and an unchanged 800 total. A party member carries no
  562213.
  - That party-member control cannot fail: `UnitAura::FillTargetMap` walks only the owner's controlled units.
  - The Raised-only filter against an owned non-Raised summon and the 20 yd edge are not exercised.
- The blue link is an inference from where live puts the aura. No client check has observed it yet, so #11819 stays
  open until one does.
- After merge, the necromancer record of coa-conformance-records changes: `562213 behaviour_metric_delta ticks` goes
  from 10 to 20, and the four `effect_value #3` reads move to effect 0.
