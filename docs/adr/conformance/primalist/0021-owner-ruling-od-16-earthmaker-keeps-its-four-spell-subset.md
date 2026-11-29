# 0021. Owner ruling OD-16: Earthmaker keeps its four-spell subset

- Status: accepted (owner ruling OD-16 B, 2026-11-29; provisional number, numbered at merge)
- Date: 2026-11-29

## Context

Earthmaker 560150: "Damage dealt by Seismic abilities and Quake now reduces the cooldown of Earthen Avatar by
$/1000;560151s1 sec. Additionally, the cooldown of Seismic abilities is reduced by $/1000;s2 sec." The fix-wave triage
(note T1) asked whether "Seismic abilities" should cover every Seismic family (six spells) or keep the subset the
data names. The owner chose B, "Keep the 4-spell subset on Earthmaker", with the note "Follow the tooltip: -3 s for the
Seismic spells, -1 s for Earthen Avatar".

## Options

- Widen both masks to every Seismic family. Rejected by the owner.
- Keep the data's subset and follow the tooltip's figures. Chosen by the owner.

## Decision

No server change. The server already does what the ruling says:

- the -3 s: 560150 Effect[1] aura 107 (`SPELL_AURA_ADD_FLAT_MODIFIER`) MiscValue 11 (`SPELLMOD_COOLDOWN`), BasePoints
  -3001 + DieSides 1 = -3000 ms, class mask (0x10, 0x400000, 0x40400) [DBC];
- the -1 s for Earthen Avatar: 560151 `$s1` through `spell_proc` 560150, mask (16, 4194304, 263424)
  (`rev_1789891616143328000.sql`) [SQL].

The ruling is recorded here and as the reason of the two Earthmaker candidates in the class-end `decisions.json`
(claims 170.0 and 171.0 of the claim-only index). The class file's entries `560150 cost_gate 680421
earthen_avatar_seismic` / `earthen_avatar_quake` and `560150 cost_gate 582532 seismic_cooldown_spike` / `503264
seismic_cooldown_crash` prove both figures.

## Consequences

- No scenario or class-file entry changes.
- Triage items #4 (Quakeformer 680419) and #24 (Spiritbound 681365) still cover all six Seismic spells (fix wave P2);
  the owner saw that on the card.
- The -1 s is 560151 Effect[0] `SPELL_EFFECT_ASCENSION_MODIFY_COOLDOWN` BasePoints -1001 on 680421 [DBC].
