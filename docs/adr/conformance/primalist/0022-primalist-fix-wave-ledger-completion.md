# 0022. Primalist fix-wave ledger completion

- Status: accepted (provisional number, numbered at merge; fix wave packet P5, 2026-11-29)
- Date: 2026-11-29

## Context

The fix wave's packets P1 to P4 changed the server and the harness but left the class file and the clause ledger
entries that need the integrated build to packet P5:

- the G-39 tool gaps that P1 opened: Mountain Fury 806185 claim [523.1] "to up to $806186i enemies" (the harness now
  admits sixteen creatures, shared ADR 1337) and Earth's Guidance 706138 claim [334.0] "$h% chance" (the
  `spell_cooldown_modify_count` metric, shared ADR 1338);
- the proofs that waited for a server fix: Nature's Call 800146 [423.0] and [423.1] (Primalist ADR 0014), Volcanic
  Blast rank 2 681480 at 100% (ADR 0010, review pr-re2c-e3-e4 I2), the Seismic Tremor ramp (ADR 0011), Rylak's Bite's
  flat bonus after the weapon percent (ADR 0016), and the Bearskin and Primal Rush bounds of the P3 blind review
  (ADR 0013, ADR 0018);
- a fixture gap found by the P2 blind review (concern A): Blessed Resilience 33143, the generated anti-crit fixture
  on the dummy, lasts 6000 ms (DurationIndex 32), and `set_aura` neither gives it 60 s (it has a duration) nor
  refreshes it when the control phase's copy is still present. Measured hits that land later can crit: 520469
  `damage_done` (Mountain Hammer 11 s after the fixture) and 560510 `crag_damage_sp` (the treatment's Crag after the
  control's fixture ends).
- ledger-only items: the "players)." fragment of Stone Grip 800145 (row 421) and the client-enforced root of
  Earth's Embrace 806143 [521.2].

## Options

For the fixture:

- Give `set_aura` a refresh or a 60 s duration for every fixture: a harness change that regenerates every class's
  scenarios. Rejected here (C++ is final in this wave).
- Move the affected entries to the fixture other Primalist entries already use: Thundering Strikes 16255 (Effect[0]
  aura 290 `SPELL_AURA_MOD_CRIT_PCT`, DurationIndex 0 and `SPELL_ATTR0_PASSIVE`, so the aura is permanent and `set_aura`
  never takes its 60 s branch) on the caster with
  `phase_aura_amounts` -100. Chosen for the entries that cast.
- For the `attack_swings` entries, which the 16255 fixture does not cover: Reg's Test Aura 984954 on the caster.
  Chosen. The tooling's `attack_swings` phase emits only the `phase_auras` steps and the `attack_phase_steps`
  options. It never emits the `phase_aura_amounts` step and does not refuse it, so 16255 keeps its DBC amount of +1%
  (BasePoints 0 + DieSides 1). The 706220 Geode scenarios had no `amount` step, and a Geode crit at 1.5x in 2 of 5
  runs. 984954 Effect[1] is aura 57 `SPELL_AURA_MOD_SPELL_CRIT_CHANCE`, BasePoints -1001 (-1000). Its DurationIndex
  42 lasts 3600000 ms, so `set_aura` without an amount holds it through both phases. The class file already uses it
  for the 503630 `geode_*` entries.
- Make the `attack_swings` phase emit `phase_aura_amounts`: a shared tooling change that also changes Cultist
  92131 `damage_melee` (the only other `attack_swings` entry with `phase_aura_amounts`). Not taken in this packet.

## Decision

In `apps/coa-gameplay-test/conformance/classes/primalist.json` and `primalist_clauses.json`:

- **Fixture by crit type.** Aura 290 (16255) reaches both of the caster's crit rolls:
  - the weapon crit fields (`Player::UpdateAllWeaponDependentCritAuras`, clamped at 0 by
    `Player::UpdateCritPercentage`), read by DmgClass 2 melee spells and auto attacks;
  - every non-Physical spell crit field (`Player::UpdateSpellCritChance`, `HandleAuraModCritPct` calls
    `UpdateAllSpellCritChances`). That field is read by DmgClass 1 spells, and also by the Primalist's
    Physical-school DmgClass 1 spells, which `primalist_physical_spell_crit` rolls against the Nature field.

  So the crit type does not choose the spell. The entry's path does: a cast entry gets the `amount` step and uses
  16255, and an `attack_swings` entry (no `amount` step) uses 984954, whose DBC amount already removes spell crit.
  984954 also has Effect[0], aura 52 `SPELL_AURA_MOD_WEAPON_CRIT_PERCENT` +101, which can make auto attacks crit.
  That is harmless there, because the `attack_swings` entries read only the spell-crit Geode, and a witness arm
  checks the Geode count.
- **Fixture.** Thirteen entries whose measured direct hit lands after the 33143 window, or within 1 s of its end, use
  `[16255, 1, "caster", "caster"]` with `[16255, 0, -100]`: 520469 `damage_done`; 560510 `crag_damage_base`,
  `crag_damage_sp`; 520466 `hammer_damage_base`, `mountain_hammer_mod` (520468, DmgClass 2, weapon crit); 560169
  `terrasurge_damage`; 806185 `damage_base` (806186, DmgClass 2, weapon crit; 12 casts over 55 s); 707560
  `heal_share`; 680451 and 681480 `non_crit_control`; 800185 `geode_base_damage`, `geode_ap_damage`,
  `geode_sp_damage` (all others DmgClass 1, spell crit). Their generated scenarios carry the `amount` -100 step in
  both phases. The four 706220 `attack_swings` entries `geode_base_damage`, `geode_ap_damage`, `geode_sp_damage` and
  `geode_sp_magic_aura` use `[984954, 1, "caster", "caster"]`. Their third off-hand Geode lands at least 6000 ms
  after the attack starts, after 33143's window. The P5 blind review found this. The other entries that still use
  33143 do not read a direct hit after its window (blind review timeline scan of every remaining 33143 scenario):
  - periodic ticks, which crit only under an `SPELL_AURA_ABILITY_PERIODIC_CRIT` aura
    (`AuraEffect::CalcPeriodicCritChance`): 502732 bleed (Primal Shred's bleed snapshots its crit chance when it is
    applied, inside the window), 504732, 520745, 560286, 560510 `earthquake_amp`, 681114 `periodic_total` and 706622
    (681089);
  - 805867 `regen_health`, which reads a heal under 984954;
  - the `taken_hit` kinds, whose strikes are creature spells (`SpellDoneCritChance` returns -100 for a creature
    without a spell mod owner);
  - 300691, which sets a fresh 33143 500 ms before its hit;
  - every other 33143 entry, whose measured hit lands inside the window.
- **806185 `target_cap`** ([523.1]): fifteen dummies on the cone's line inside 9 yd; one cast's first pulse strikes
  exactly 12 (area_sum of the 806186 hit counts), 0 in the uncast control.
- **706138 `cdr_rate`** ([334.0]): `flat_chance_rate`, Seismic Crash 503264 ticks as trials and
  `spell_cooldown_modify_count` of 503264 as events. Crash stays on its own cooldown above 1000 ms for the whole
  cycle, so every proc sends exactly one packet for it; one dummy per stream keeps every other unit out of reach.
  8 parts x 8 streams x 50 cycles x 5 ticks = 16000 trials, at least the flip-proof 15851 for 20% at 8 parts
  (`verification.md`, probabilistic assertions).
- **800146 `ally_attackers` cap** ([423.0], [423.1]): the P3 dev entry (four attackers, three redirected, the 680430
  taunt held 3000 ms).
- **681480** `physical_crit_ratio`, `nature_crit_ratio` and `nearby_splash` at 0.40, copies of rank 1's entries.
- **681114 `dot_ramp`** tightened to the ruled curve (tick 1 = 0.30x, [76, 84]) and **`dot_ramp_first_four`** (ticks
  1-4 = 0.30x + 0.50x + 0.70x + 0.90x, [623, 661]).
- **`weapon_percent_before_flat: [706494]`**: the generated `706494 hit_mean` models the flat bonus after the weapon
  percent, as the server does since ADR 0016 (Templar Argent Blade precedent).
- **P3 entries**: 800094 `root_duration_held`, `incapacitate_duration_held`, `polymorph_duration_gone`,
  `polymorph_duration_held` and 502724 `pet_rush_without_spirit_beast_master` with their claim labels; the
  `root_duration_gone` and `incapacitate_duration_gone` texts now describe the fixed behaviour.
- **Ledger**: row 421 (800145 "players).") becomes `no_claim` (a split artifact of "vs."; claim 420.1 proves the
  PvP duration); row 521 (806143) records why "but making you unable to move" is status 4, the ruling the class-end
  `decisions.json` carries.

## Consequences

- 19 more generated scenarios (2741 to 2760): the eight `cdr_rate` parts, one for each other new entry.
- `ledger_guard.py` reports "kind changed 800145" for row 421: intended.
- The claim-only index shifts by one after row 421, so class-end decision keys after it are counted on the new
  ledger (806143 [521.2] is `new 506.2`).
- OD-16 B (Earthmaker) needs no entry: [0021](0021-owner-ruling-od-16-earthmaker-keeps-its-four-spell-subset.md).
- P2 found no Parry (OD-05) cross-impact on other Primalist entries; none is changed for it.
