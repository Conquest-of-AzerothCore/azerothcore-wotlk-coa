# 0013. Reliquary of the Lost launches one Soul Bolt per stored soul

- Status: accepted (controller decision under the owner rule of 2026-11-30); launch timing superseded by the owner
  design of 2026-12-28 (a landed on-use melee ability launches the next bolt, at most one per 0.5 sec; auto attacks
  launch none; unused bolts leave by 6 sec)
- Date: 2026-11-30

## Context

Reliquary of the Lost `500631` (claim 56): "Store Reaped Souls in your weapon and transform their energy into Soul
Bolts. Soul Bolts launch forward over 5 seconds, each dealing ${$500627m1*$<scalingbp>+$AP*.4} Shadowfrost Damage
to enemies in a line. Consumes Reaped Souls and Soul Infusion." `CasterAuraSpell` is Reaped Soul `500363`, so a
cast needs at least one soul. `spell_reaper_reliquary_of_the_lost` (`AscensionReaperReliquary.cpp`) remembers the
Reaped Soul stacks before the cast, limits the visual bolts `500621`-`500623` to them, and always started the
attack bolts `500618`, `500619`, `500620` (each a `TRIGGER_MISSILE` of Soul Bolt `500627`) 2500 ms apart. Lot C
measured 3 Soul Bolt hits for 1 soul and for 3 souls (prove-08 and prove-11, both runs) and raised owner question
Q-C-1 / Q-r3-1: one bolt per stored soul, or always three.

Live check (mentor M-r3-18, lot C, raw lines of the 40 longest fights of the Reapers in the Ascension combat log
history, parsed by `flow/lot-c/live/reliq.py` and recounted by the fix lane): at each Reliquary
`SPELL_CAST_SUCCESS` the Reaped Souls are removed and the stored-soul aura `500629` takes one dose per soul; each
Soul Bolt launch logs one `500631` energize and one `500629` dose removal.

| Reaped Souls before the cast | Souls stored | Bolts launched | Casts |
|---|---|---|---|
| 1 | 1 | 1 | 13 |
| 2 | 2 | 2 | 16 |
| 3 | 3 | 3 | 203 |

No cast with fewer than three souls launched three bolts; the ten rows read with 0 or 1 soul and 3 stored are casts
whose soul gains predate the fight's first log line.

## Options

- Keep three bolts for any stack count; the souls gate the cast and the visuals only.
- Launch one attack bolt per remembered Reaped Soul stack, at most three.

## Decision

The owner rule of 2026-11-30 orders the evidence as live logs first, then DBC values, then tooltip text, and the
tooltip ("transform their energy into Soul Bolts") does not state a count. The live logs show one bolt per stored
soul, so `ReliquaryBolts` now takes the number of bolts to launch: the remembered Reaped Soul stacks, capped at the
three attack bolts. The bolt order, the 2500 ms interval, the visual bolts and the Beyond Death `301193` extra bolt
path are unchanged.

## Consequences

- A cast with 1 or 2 souls deals 1 or 2 Soul Bolt hits instead of 3; a 3-soul cast is unchanged. Damage per bolt is
  unchanged.
- Catalog scenario `reaper-reliquary-bolts-per-soul.json` casts Reliquary with 1, 2 and 3 souls and expects the
  cumulative Soul Bolt count 1, 3, 6 (before the fix 3, 6, 9). The 3-soul catalog scenarios
  (`reaper-reliquary-of-the-lost.json`, `reaper-beyond-death-reliquary.json`) are unaffected.
- Class-file entries `500631 bolts_one_soul`, `bolts_two_souls` and `bolts_three_souls` prove 1, 2 and 3 hits;
  `803998 reliquary` (Ghostly Magic, 3 souls) and `706785 crit_damage` (Unbound, 1 soul) keep their per-bolt ratios.
- After the change, counted pair `20261130-142018` / `20261130-142057` (worldserver sha256 `2b5ac16367217586`, no
  flip) read 1, 2 and 3 Soul Bolt hits for 1, 2 and 3 souls in both runs, Ghostly Magic 1.0999 / 1.0999 (expected
  1.1) and Unbound 1.2498 / 1.2493 (1.25). Catalog runs `20261130-142232` and `20261130-142318` read 1, 3, 6.
