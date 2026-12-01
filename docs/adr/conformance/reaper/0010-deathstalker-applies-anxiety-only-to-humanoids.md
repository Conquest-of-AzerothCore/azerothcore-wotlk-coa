# 0010. Deathstalker applies Anxiety only to Humanoids

- Status: superseded by [ADR 0020](0020-deathstalker-applies-anxiety-to-every-creature-type.md) (was proposed: mentor batch M-r4-2, conditional GO, 2026-11-30)
- Date: 2026-11-30
- Superseded by: [0020](0020-deathstalker-applies-anxiety-to-every-creature-type.md) (owner ruling Q-r7-2)

## Context

Deathstalker `804054` (claim 311): "Stalking a Humanoid will apply Anxiety to them." `Effect[1]` 64 TRIGGER_SPELL
Anxiety `807776` (`Effect[0]` aura 54 -25% hit, `Effect[1]` aura 226 with radius index 9, 15 s) at the target. Neither
spell has a creature-type condition (`TargetCreatureType` 0), and no server code named either spell. Lot B prove-09
read Anxiety, attributed to the player, on the Mechanical dummy `36` and the Beast Timber Wolf `69` in 9 of 10 trials
each (fix note `flow/lot-b/fix-note-deathstalker-anxiety.md`).

Live pre-check (condition of M-r4-2): `coa-history` over 186 logs has 0 events for Anxiety / `807776` and for
Deathstalker / `804054`, against 20 Underwalk `800797` casts in 9 logs and 64 Dirge casts: Anxiety never landed in
the logs, so no non-Humanoid target appears and owner question Q-r4-1 is not raised. The logs are silent; the
tooltip is the evidence.

## Options

- Leave the trigger ungated: Anxiety on every creature type.
- A `SpellScript` on `804054` that prevents `Effect[1]` on a creature whose type is not Humanoid, players never
  gated.

## Decision

`spell_ascension_reaper_deathstalker` (`AscensionReaperSecondary.cpp`) prevents `Effect[1]` at launch on a target
that is not a player and whose creature type is not `CREATURE_TYPE_HUMANOID`. It is bound to `804054` by
`rev_20261130_91_reaper_deathstalker_anxiety.sql`.

## Consequences

- Beasts, Mechanicals and every other non-Humanoid creature, player pets included, no longer receive Anxiety;
  players always do, whatever their shapeshift form.
- Anxiety's `Effect[1]` (aura 226, the radius the tooltip's "within $807776a2 yds" reads) has no server handler, so
  the gate removes nothing the server implements on those targets. A later implementation of the stalking range
  through that aura would have to move off Anxiety for non-Humanoid targets.
- Hostile-player arm: untested (no hostile-player fixture in these regressions).
- Regressions: class file entries `804054 behaviour_metric_delta anxiety_<humanoid|mechanical|beast>_<1-5>`, and
  `scenarios/reaper-deathstalker-anxiety-{humanoid,mechanical,beast}.json` (beeg spellpen `823764` removes the binary
  resist so each read is deterministic).
- Counted pair (fix lane 3 `prove-01`, build `1be3bb29`, runs `20261130-133544` / `20261130-133634`): Mechanical
  0 in 5/5 and Beast 0 in 5/5 in both runs; Humanoid 5/5 and 4/5 (one binary resist without the spellpen fixture,
  the flip of that label). Catalog pair `20261130-133741` / `20261130-133817` PASSED.
