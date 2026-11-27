# 0012. Rapid Strikes strikes again on melee and ranged auto attacks

- Status: accepted (mentor decision M-r10-2, fix note N23; owner Q-sql-1 rows 1-2)
- Date: 2026-11-27

## Context

- Rapid Strikes `560341` (server Spell.dbc): "Melee and ranged auto attacks now have a $h% chance to strike an
  additional time for $s1% of the damage dealt. Can only occur once per sec." ProcChance 25 (`$h`), ProcFlags 0,
  RecoveryTime 0. Effect[0] aura 354 `SPELL_AURA_ASCENSION_PROC_PERCENT_EVENT`, BasePoints 49 (`$s1` = 50),
  TriggerSpell Rapid Strike `560342`: SCHOOL_DAMAGE, Physical, `SPELL_ATTR2_CANT_CRIT`,
  `SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS` (so `Unit::CalculateSpellDamageTaken` does not apply armor to it again).
- Fix-lane runs `20261127-195049` / `-195208`: 0 strikes in 75 melee and 27 Auto Shot hits per run, `aura_proc_rate`
  0, while the Dirty Blades control fired on 75 of 75 swings. A spell with no proc flags and no `spell_proc` row has
  no proc entry (`SpellMgr.cpp:2615-2617`), and the core handles aura 354 only for nine other ids.
- Live log 171 (2026-08-23): 47 Rapid Strike hits on 203 eligible auto attacks, each exactly half of its hit, crits
  included; 45 of them on Auto Shot.

## Options

- A. A `spell_proc` row alone: no handler acts on aura 354 for this id, nothing would be cast.
- B. A Ranger AuraScript on aura 354 plus a `spell_proc` row, the shape of the Ranger's own Dirty Blades.

## Decision

Option B. `aura_ascension_ranger_rapid_strikes` in `AscensionRangerTalents.cpp`, loaded for a Ranger player on its own
aura. CheckProc keeps a melee or ranged auto attack by the owner on a valid target that dealt damage (normal,
critical or absorbed hit). The proc casts Rapid Strike with base points = the damage dealt x `$s1` / 100, read from the
effect at run time.

The `spell_proc` row (owner Q-sql-1):

| Column | Value | Source |
|---|---|---|
| `ProcFlags` | 68 (melee 0x4 \| ranged auto attack 0x40) | tooltip "Melee and ranged auto attacks" |
| `SpellPhaseMask` | 2 (hit) | engine: 0x40 needs a phase (`REQ_SPELL_PHASE_PROC_FLAG_MASK`); 0 rejects Auto Shot |
| `Chance` | 0, so the DBC ProcChance 25 applies | DBC |
| `Cooldown` | 1000 | tooltip "Can only occur once per sec" |
| `SpellTypeMask`, `HitMask`, `AttributesMask` | 0 | engine defaults; CheckProc narrows the hit |

## Consequences

- A level-60 Ranger with Rapid Strikes strikes for half of a melee or Auto Shot hit on about 25% of the auto attacks
  that come at least 1 s after the previous strike. Special attacks never proc it.
- Regression `apps/coa-gameplay-test/scenarios/ranger-rapid-strikes-strike-and-cap.json`, direct assertions: the
  proc system's rate over 40000 synthetic trials (25 within 2 points for melee and Auto Shot, 0 for special attacks),
  the loaded chance and cooldown, strikes on both arms and none in either control, no two strikes under 975 ms apart
  with dual-wield swings faster than that, and the mean strike over the mean Auto Shot at 0.50 within the G-19 band.
  The Auto Shot arm forces every shot critical and adds 5000 ranged attack power, so the weapon roll is a small part
  of each hit. The strike share of Auto Shots is stated in a 10-40% window (G-20); the rate itself comes from the proc
  rate read.
