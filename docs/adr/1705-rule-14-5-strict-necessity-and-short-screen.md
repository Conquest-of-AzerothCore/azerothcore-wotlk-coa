# 1705. Rule 14.5 applies only on strict necessity and uses the short screen per PR

- Status: accepted; refines ADR 0591, ADR 1437, ADR 1439 and ADR 1632; answers ADR 1438 owner question O-1
- Date: 2026-12-10
- Decided by: owner (2026-12-10)

## Context

Under ADR 0591, ADR 1437 and ADR 1439, any edit to any file in `ENGINE_FILES` (`Unit.cpp`, `Spell.cpp`, `SpellMgr.cpp`,
etc.) requires a full long `conformance.py rerun --records ...` over every finished class generation before a PR. With
21 classes (22 generations including `templar/stack`), a full long rerun takes hours and covers thousands of
unbounded scenarios regardless of what the diff actually changed.

An empirical audit of 23 recent changes touching `ENGINE_FILES` (`1b138d528e`..`e2142ac045` on `main`, plus PR `#15417`)
shows why the unconditional rule became disproportionately costly:

- **8 / 23 (~35%) had zero conformance surface:**
  - Opt-in telemetry behind `map->IsCombatLoggingEnabled()` (`#15338`, `#15417`, disabled by default).
  - Battleground-only logic gated by `InBattleground()` or BG maps (`#15026`, `#13884`, `#13989`).
  - PvP-only trinket immunity (`#14865`, spell `1142292`).
  - Challenge-only hooks with a null default observer (`#14213`).
  - Client cast-failure packet reply with no combat-math change (`#15358`).
- **7 / 23 (~30%) were guarded to a single finished class:** `#15364` (Chronomancer `560355`), `#15293` (Stormbringer
  `560032` and `654545`), `#15268` (Starcaller mount `707752`), `#15278` (Runemaster `CLASS_SPIRIT_MAGE` and `712464`),
  `#15261` (Barbarian `560532`), `#14742` (Knight of Xoroth `CLASS_FLESHWARDEN`), and `#14309` (Necromancer `707194`).
- **5 / 23 (~22%) were bounded to a small identifiable subset or scoped hook:** `#15366`
  (`SPELL_ATTR5_NO_PARTIAL_RESISTS`, reaching 3 finished classes), `#15312` (corpse-target area resurrection only),
  `#14972` (explicit healing-modifier attribute guard), `#14940` (`ResilientConstitution` + ranged-slot cast-time
  corrections), and `#15170` (`804154` + `OnAuraStackAmountChange`).
- **3 / 23 (~13%) modified unguarded global combat or resource pipelines:** `#14653` (critical damage bonus formula
  and `Aura 163` `DmgClass`), `#13996` (`UpdateEnergyRegen` and base mana restoration), and `#15034`
  (`GetSpellMaxRangeForTarget` refactor).

Only ~13% of engine-file PRs required cross-class verification, while ~65% could either skip conformance reruns
altogether or target a few classes/scenarios. Every false-positive full rerun had to wait for multi-hour runs or ask the
owner for an explicit ad hoc waiver.

## Considered options

1. Keep requiring the full long rerun for every edit to `ENGINE_FILES`. Rejected: ~87% of engine PRs do not affect
   finished classes globally, causing repeated owner waivers or wasted compute.
2. Build a full static diff analyzer (`rerun_selection` prototype) before relaxing the rule. Rejected: static parsing
   cannot easily prove runtime gates such as `map->IsCombatLoggingEnabled()`, `InBattleground()`, or DBC attributes
   without maintaining brittle C++/DBC rules, and can wait as an optional enhancement.
3. Replace the blanket requirement with a 4-tier strict-necessity triage rule, switch per-PR cross-class reruns to
   `conformance.py rerun --short` (answering ADR 1438 question O-1), and require the PR to state its tier and
   justification. Chosen.

## Decision

Rule 14.5 (`docs/coa/class-conformance.md`) now classifies every change flagged by `conformance_reruns` (or touching
other engine files) into four strict-necessity tiers:

- **Tier 0 — Skip conformance rerun (no owner waiver needed).** Allowed when every changed hunk is provably outside
  the conformance surface:
  - Non-behavioral edits (comments, formatting, log messages, includes, unused declarations or non-combat accessors).
  - Opt-in telemetry, diagnostics, observers, or GM/debug paths disabled by default (`map->IsCombatLoggingEnabled()`,
    null default observers, `.cheat god` / GM commands).
  - Contexts not exercised by conformance scenarios: Battlegrounds/Arenas (`InBattleground()`), Challenge modes,
    Dungeon/Raid/Mythic+ instance mechanics, PvP-only items/trinkets, or client/UI packet formatting that does not alter
    measured combat outcomes.
- **Tier 1 — Targeted rerun only (`--class N --short` or `verify_all.py --scenario/--spell`, no waiver needed).**
  Allowed when every changed hunk is provably bounded to at most 4 finished classes:
  - Guarded by class constant (`CLASS_*`), `SpellFamilyName`, or explicit spell/aura ID(s).
  - Bounded to a specific DBC attribute, aura effect, or mechanic whose finished-class users are enumerated from DBC /
    class definitions (for example `#15366` targeting 3 classes).
  - Finished-class own CoA scripts (`src/server/coa/Ascension<Class>*`, still advisory: focused scenarios for a
    single-spell fix, `--class N --short` for cross-cutting class changes).
  - Shared spells/fixtures (`shared_with` / `shared_class_file_spells`): rerun only the finished classes listing the
    modified spell.
- **Tier 2 — Cross-class short screen (`conformance.py rerun --short --records <clone>/records.json`).** Required
  when a change (unguarded, or guarded across more than 4 finished classes) modifies a combat, stat, or spell pipeline
  affecting more than 4 finished classes, or whose blast radius cannot be bounded cleanly:
  - Damage/healing/crit/mitigation/resist/absorb/block/glancing/armor formulas (`Unit::CalcAbsorbResist`,
    `CalculateSpellDamageTaken`, `SpellHealingBonus*`, `RollMeleeOutcomeAgainst`, etc.).
  - Core stat, rating, haste, attack-power, spell-power, or resource regeneration scaling (`StatSystem.cpp`).
  - Core cast, target selection, range/AoE, cost, cooldown, GCD, proc, aura stacking, or periodic tick pipelines
    (`Spell.cpp`, `SpellEffects.cpp`, `SpellAuras.cpp`, `SpellAuraEffects.cpp`, `SpellMgr.*`, `SpellInfo*`).
  - Shared CoA combat helpers (`src/server/coa/` `shared` list) affecting combat math or procs across more than 4
    finished classes.
  This officially answers owner question O-1 from ADR 1438: per-PR cross-class verification uses `rerun --short` (with
  its automatic long re-confirmation of flagged rate families), never the full long rerun.
- **Tier 3 — Full long rerun (`conformance.py rerun --records <clone>/records.json`, without `--short`).** Never
  required per PR. Reserved for refreshing `coa-conformance-records` and manual or planned periodic full sweeps
  (automated periodic scheduling is not yet installed; ADR 1438 question O-5; a single-class end run still uses the
  long form for that class alone when recording its count of record).

**PR traceability:** whenever `source` prints `conformance_reruns` (or an unflagged engine change touches combat paths),
the PR's `Tests Performed` section must state the chosen tier (`Tier 0`, `Tier 1`, or `Tier 2`) and the factual
evidence establishing its scope (gates, spell IDs, DBC/class query, or short-rerun result).

**Tooling:** `tools/check_source.py` switches `rerun_invocation` to emit `--short`, updates `ENGINE_FILE_RULE`,
`SHARED_CLASS_FILE_RULE`, and `CLASS_FILE_RULE` to reference strict-necessity triage in
`docs/coa/class-conformance.md` 14.5, and sets `advisory: False` for shared CoA files as well as shared engine files
(leaving `advisory: True` for finished-class own files only) while keeping `enforced: False` and the existing JSON shape
intact.

## Consequences

- Routine engine telemetry, BG/PvP/instance fixes, and single-class engine guards no longer block on multi-hour reruns
  or owner waivers.
- Cross-class verification moves from multi-hour full reruns to `--short` and only runs when global combat, stat, or
  spell pipelines actually change across classes.
- Reviewers check the stated Tier 0/1/2 rationale against the diff. The planned periodic full long sweep safety net for
  under-scoped triage or short-screen false negatives is not yet installed (operator, schedule, and archive remain open
  under ADR 1438 question O-5 and ADR 1439); until it is automated, full long sweeps are manual owner refreshes of
  `coa-conformance-records`.
