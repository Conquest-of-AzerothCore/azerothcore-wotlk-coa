# 1472. A class can opt into client token reads

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Extends: [ADR 1330](1330-conformance-tooltip-ppl-case-and-chain-targets.md) (opt-in standalone `$xN` and
  `CasterStats.bonus_healing`, never wired to a caller) and
  [ADR 0726](0726-a-tooltip-expression-can-read-a-chain-target-count.md)

## Context

The Venomancer (class 29) batch 0 left 30 tooltip claims `unreadable` because the reader does not resolve tokens the
3.3.5a client prints (wowdecomp `WoW/Source/Ui/QuestTextParser.cpp`, `Ui/MathState.cpp`; evidence, not authority):

- `$qN`/`$<id>qN`: `EffectMiscValue[N-1]`, printed with `%d` (Prayer Beads 520848 and Spawn 807675 "and $q1 mana",
  Beetle Form 803183 "$803216q2% of your Intellect and Agility").
- A letter with no effect digit: the client reads effect 1 (`index` is set only when a digit follows). Claw Strike
  503172 "up to $x enemies", Contagion 503851 "within $503857a yds".
- Standalone `$xN`: `EffectChainTarget[N-1]` (ADR 1330 added a switch no caller sets).
- `$n`: `ProcCharges`.
- `$bh`/`$BH`: `PLAYER_FIELD_MOD_HEALING_DONE_POS`, which the server sets to
  `SpellBaseHealingBonusDone(SPELL_SCHOOL_MASK_ALL)` (`StatSystem.cpp:288`). `CasterStats.bonus_healing` exists
  (ADR 1330) but nothing measured it.
- `$?a<id>[|cffffffff][|cffff3232]`: a conditional whose branches print no number (colour codes), refused as an
  unhandled operator.

Reading them unconditionally would change finished classes whose tooltips carry the same tokens (ADR 1330 counted
nine standalone `$x1` spells in Witch Doctor and Cultist), so their committed scenarios would move.

## Decision

- A class file may list `token_reads`, any of `misc_value`, `first_effect`, `chain_targets`, `proc_charges`,
  `numberless_conditionals`, `bonus_healing`; an unknown name is an error. `profile.character_of` copies the set
  into `CasterStats.token_reads`, so every caster built from the class file reads the same tokens.
- `misc_value`: `$qN`, `$<id>qN` (text and inside `${...}`) read `EffectMiscValue[N-1]`, kind `misc_value`, no
  `effect_index`. A value scenario never compares that kind with `CalcValue`: it is "unmeasurable" (`unmodelled`)
  and closes through a behaviour label (a resurrection reads the mana with `peaceful_resurrect` or `cast_combat`).
- `first_effect`: `$a`, `$x`, `$q` (with or without a spell id) without a digit read effect 1.
- `chain_targets`: standalone `$xN` read `EffectChainTarget[N-1]`, kind `count` (the ADR 1330 switch).
- `proc_charges`: `$n`, `$<id>n` read `ProcCharges`, kind `count`.
- `numberless_conditionals`: a `$?` conditional whose two branches read neither a value nor an unreadable entry is
  skipped: it prints no number.
- `bonus_healing`: value scenarios read `healing_power` for schools 1 to 6. `caster_stats_from` sets
  `bonus_healing` when all six reads are present and equal (each then equals the all-school field the client shows);
  otherwise it stays `None` and `$bh` stays unreadable. `structure_stats` gives the 1.0 placeholder, so the generated
  and the compared token lists agree. Other scenarios carry no `healing_power` read and keep `None`.
- Values stay before player modifiers, as for every other token.

## Consequences

- No finished class lists `token_reads`: classes 13, 14, 15, 19 (and 19 with `--stack`), 20, 21, 23, 25, 27 and 31
  regenerate byte-identically against the base 76c522d1ee.
- Venomancer lists all six reads. Its value scenarios add six `healing_power` reads; labels of the newly read tokens
  change (a `$bh` expression is now an `effect_value e<N>` read, `$503857a` an `effect_radius 503857e0` read,
  `$q1`, `$x` and `$n` are `unmodelled`), and the ledger rows take the new labels.
- Still unreadable, with their reason: `$oN` of a rolled effect (the client prints a spread), a hasted `$tN`
  (cast speed), `$b`, and `$<name>` without a variable record.
- Tests: `test_tooltip.py` reads each token with the switch on and keeps it unreadable with the switch off;
  `test_profile.py` covers the switch list and the `bonus_healing` read.
