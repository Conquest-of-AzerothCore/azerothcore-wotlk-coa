# 0005. Vanguard loses a stack on a spell hit

- Status: accepted (mentor M-5-1 F2-b; owner Q-gd-7 A, SQL authorized, 2026-12-04)
- Date: 2026-12-04

## Context

Vanguard's Shield `804383` (claim 407) shows Vanguard `804384` through `@s:804384:0@`: "Magic Damage taken reduced by
$s1%. Whenever you are hit by a spell, you lose 1 stack of this effect." The client DBC text and the bindmysoul and
coabuildhub snapshots read the same. In Spell.dbc (`/srv/coa/server-data/dbc`, sha256 `4e4ed9ba...`) `804384` is aura
87 SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN (Magic, -2% per stack, StackAmount 10) with no proc fields, so nothing in the
DBC removes a stack.

The `804383` spell_proc row (`rev_20260908_05_guardian_completion.sql:17`) had ProcFlags 44 (done and taken auto
attack, taken melee-class spell), and `AscensionGuardianEvents.cpp` case `804383` only added a stack. Lot V3 measured
no loss: five stacks stayed five after an ordinary Light of the Naaru `41394` hit (p06, both runs), and nine stacks
read -18% on each of five Holy hits (p08, both runs). Live logs (`coa-history`) hold three `804384`
SPELL_AURA_REMOVED lines and no applications or doses, so they neither confirm nor contradict the code.

## Options

- Keep the server as it is and align the tooltip text.
- Remove one stack when an incoming spell hits, as the tooltip says.

## Decision

A new `pending_db_world` file adds TAKEN_SPELL_MAGIC_DMG_CLASS_NEG (0x20000) and TAKEN_SPELL_NONE_DMG_CLASS_NEG
(0x2000) to the `804383` row (ProcFlags 139308) with an UPDATE of that column only, so the SpellPhaseMask
normalization of `rev_20260908_08_class_completion_runtime.sql` stays. Case `804383` treats a non-periodic magic or
none-class harmful spell that hits the Guardian with damage or absorb as a spell hit and removes one stack of `804384`
(nothing when no stack is up). The block and landed auto attack branch is unchanged; a melee-class ability is not a
spell here.

## Consequences

- Each incoming spell hit removes one Vanguard stack after its own damage is reduced by the stacks it met.
- A fully absorbed direct spell hit (`damage == 0`, `absorb > 0`) keeps `DamageInfo::GetAbsorb() > 0` and
  `PROC_HIT_ABSORB`, so `Unit.cpp:7814` types it `PROC_SPELL_TYPE_DAMAGE` (1) and the `spell_proc` row
  (`SpellTypeMask = 1`, `HitMask = 9283`) handles full absorbs without widening `SpellTypeMask` to `NO_DMG_HEAL`.
- Observations, not changes: periodic ticks and non-damaging harmful spells do not remove a stack (the wording is
  ambiguous there). The row keeps AttributesMask 0, so a triggered spell does not proc it, as for the block branch.
- Regression: class-file behaviours `804383 metric_delta spell_hit_loses_stack` (5 stacks, one ordinary Holy hit, 5
  before the learn and 4 after), `804383 hit_ratio spell_hit_stack` (804383 learned, nine stacks, five untriggered Holy
  strikes, mean 0.86 against 0.82 without a loss) and the control `804383 metric_delta white_swing_keeps_stacks` (10
  stacks held through 10 s of white swings), proven in lane F3 pair f02 (both runs, level 60), plus standalone scenario
  `apps/coa-gameplay-test/scenarios/guardian-vanguard-absorbed-spell-hit-stack-loss.json` (Power Word: Shield `48066`
  absorbing Light of the Naaru `41394`).
