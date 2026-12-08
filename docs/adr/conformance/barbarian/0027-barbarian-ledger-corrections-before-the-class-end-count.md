# 0027. Barbarian ledger corrections and splits before the class-end count

- Status: accepted
- Date: 2026-12-08
- Mentor rulings: M-12 (D-m12-2, D-m12-3), M-13 (D-m13-1, D-m13-2), M-14; owner rulings Q-bb-6 B, Q-bb-7 A,
  Q-bb-9 A, Q-bb-11 A (2026-12-07); controller decisions C-95, C-98, C-114, C-115, C-117 to C-120, C-124

## Context

The first Barbarian pass (C0) read many labels statically, before a behaviour entry existed. Some of those reads
measured nothing the displayed claim states, some read a value the harness cannot reach, and some named a value an
owner ruling later changed. Later, a few behaviour entries were themselves wrong tests. Left as they were, they held
rows at `data`, `unproven` or `alert` although the behaviour labels of the same rows were `ok` in two runs. Each
correction below was ruled by the mentor, the owner or the controller and applied to `barbarian_clauses.json` or
`barbarian.json` by spell and clause quote. The count of record (379 clauses, 384 claims after the split of row 180,
384 final at status 1) rests on them; this ADR lists them so a reader can tell a corrected label from a missing proof.

## Options

- Keep every C0 label and every first entry: the count would measure the reads' errors, not the server.
- Drop labels without a record: no trace of what was removed or why.
- Correct each label or entry by a written ruling, keep the evidence of the stated value as a behaviour label, and
  list the corrections here.

## Decision

The third option. In the order they were ruled:

- **Readback labels that measure nothing stated (C-95, commit 50077f5101).** The unmodelled C0 readback labels of rows
  57 (Whirling Assault 560563), 81 (Frozen Warlord 560939), 143 and 148 (Gurubashi Technique 705198) and of the
  rows that only had data evidence are dropped; each row keeps the behaviour labels that measure its claim. Labels
  that were not `ok` in both runs of their batch were not attached to the ledger before the class-end pair
  (58101ae82b).
- **Row 358, Gutspiller 806887 (commit 2eac6ae770).** The unreadable `806887 aura_amount` readback is dropped;
  `spilled_rap` (11.99 against 11.986 per RAP, ok in 2 runs) carries the claim.
- **Row 339, Ramhorn Rage 805804, owner ruling Q-bb-7 A (C-98).** The flat -500 ms is the expectation. The
  `gcd_text_order` entry (a 25 ms contrast between the flat and the 30% readings, below the harness jitter of about
  400 ms) is dropped; the bracket (980 ms refused, 1100 ms allowed) and the 804337 SPELLMOD 21 -500 readback prove
  the row.
- **Claim 43, Ancestral Trauma 560446, owner ruling Q-bb-6 B.** The row's `text_source` is the owner ruling: the
  server keeps 0.3 x Strength and the client text of 560446 states 30% (SQL `rev_20261207_02`).
- **Incorrect tests, mentor M-12 (C-102).** Row 162 (Rage of the North 705221): `spell_damage_count` of 805785
  replaces the owned-creature damage count, which also counted melee swings (D-m12-2). Row 336 (Ramhorn Rage
  805804): the extension read is retimed (D-m12-3); the extension itself works, as row 337 shows.
- **Incorrect tests, mentor M-13 (C-107).** Row 347 (Blind Stupor 805811): the slow is a missile, read at 1500 ms on
  the enemy (`aura_enemy`) (D-m13-1). Row 289 (Berserker Axe 503413): the model adds 561020's -8% armor at launch;
  `axes_rap` 15,974.69 and `axes_base` 389.06 with `stacks_at_launch`, `no_hit_in_flight` and `dummy_armor` reads
  (D-m13-2).
- **Row 329, Ale of The God-King 573064, mentor M-14 and C-115.** The first `ale_ap` re-read the attack power without
  recasting, so its "after" equalled its "before" by construction. With ADR 1652 (`attack_power_arms` recast) the
  claim is a direction only (the server reads the Barbarian's melee AP per proc: rank base plus 0.2 AP, a local
  choice). `ale_ap` counts as measured: its per-hit reads are 92 and 101 at AP 379 against 302 and 302 at AP 1379,
  about +200 per +1000 AP. Partial resists can only lower hits, so they cannot turn the read into a false `ok`.
- **Rows 289 and 330, readback drops (C-114).** `503413 effect_value e0 #0` (row 289: the CalcValue read lacks the RAP
  term; `axes_base` and `axes_rap` carry both terms) and `573064 aura_duration_ms #0` (row 330: unmeasured) are
  dropped, as the I-9a and I-9b drops were.
- **Row 90, Maximum Carnage 561359 (C-117, C-118).** `promise_of` cannot carry the duration (one clause). The damage
  label `561359 effect_value 560932e0 #0` is a promise, so it gets a test, not a drop: `whirl_base` (284 and 281
  against 283.2 +- 2.6) and `whirl_ap` (+580.1 against +580.3 for the 0.3 AP term) replace it, ok in 2 runs.
- **Row 226, To The Bone 712673, owner ruling Q-bb-9 A (C-120).** After F-bb-14 (ADR 0014) the readback of 803513
  Effect[1] is re-expected to +2 by `effect_overrides` (base points 1); `magic_taken_ratio` measures the same 2%.
- **Row 292, Maiming Spear 806892, owner ruling Q-bb-11 A (C-120, C-124).** Ranks 2 to 7 take the rank 1 sentence
  (SQL `rev_20261207_02`); the row carries `effect_value e1 #0` and `e2 #1` plus `rap_slope` (+404.4 and +405.4 per
  hit at 2000 RAP, 0.2 per RAP under the corrected text). Its `text_source` basis is `owner_ruling`, not
  `text_correction`: the audit counted a corrected clause as project text and left it unproven (049bb348af).
- **Rows 296 and 298, Decapitate 573228 (C-120).** A health state is refreshed only by `Unit::Update`, so the entries
  wait for that update after setting the dummy's health (`aura_state_before_trigger`), and `below_35_refused` proves
  the refusal above 35%. Both rows are ok 5 of 5. The same stale state was the root of the Mak'Gora defect
  (F-bb-23, ADR 0026).
- **Row 375, Crusher 807875 (C-120).** `swing_reset_rate` reads the reset of the Crush chain head 500915, as the
  precedent 803817 does, because the kind cannot recast Crush 501009. It reads 20.77% and 19.89%, inside the 18% to
  22% band.
- **Row 180, Brutal Spirit 706653, split into six declared claims (C-124).** "Increases the effectiveness of your
  Spirit spells by $s1%" reaches six Spirit spells through the SpellClassMask (707763, 707764, 707775, 712467,
  712468 with 712681). `effectiveness_of` does not fit six spells with several values, so the row declares one claim
  per spell, each naming its state (movement speed, attack power, resource costs, critical strike chance, pushback,
  damage taken); seven learned-contrast labels are ok in 2 runs. 705387 and 782801 also fall in the mask; they are
  not ledger spells and stay unmeasured (class report).
- **Sizing at the class end.** `707760 behaviour_hit_ratio brutal_swing_crit` and `712468 behaviour_hit_ratio
  bloodshed_low` read `insufficient_trials` in 1 of 5 runs. They take the largest `sized_trials` of those runs: 211
  parts of 50 swings and 4 parts of 88 casts. Both are ok 5 of 5 at those sizes.

## Consequences

- Every correction above is a ledger or class-file change. Its evidence is a behaviour label, an `effect_overrides` row
  or a re-timed entry. No server code changed for any of them; the server fixes are ADRs 0003 to 0021, 0025 and 0026.
- The final audit of both pair stamps with every layer reads 379 clauses, 379 behaviour, 0 data, 0 unproven, and no
  label disagreeing; the tally gives 384 of 384 at status 1 (README, Count of record).
- Every correction was applied by spell and clause quote, so a later change to a clause text shows up as an unresolved
  label in the closure check, not as a silent shift.
