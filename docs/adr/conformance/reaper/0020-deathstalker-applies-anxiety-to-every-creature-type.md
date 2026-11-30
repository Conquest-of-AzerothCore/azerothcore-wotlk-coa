# 0020. Deathstalker applies Anxiety to every creature type

- Status: accepted (owner ruling Q-r7-2 revert_gate, 2026-11-30)
- Date: 2026-11-30
- Supersedes: [0010](0010-deathstalker-applies-anxiety-only-to-humanoids.md)

## Context

Deathstalker `804054` (claim 311): "Stalking a Humanoid will apply Anxiety to them." `Effect[1]` 64 TRIGGER_SPELL
Anxiety `807776` at the target. Neither spell has a creature-type condition (`TargetCreatureType` 0). ADR 0010
followed the tooltip and added `spell_ascension_reaper_deathstalker`, which prevented `Effect[1]` on a creature whose
type is not Humanoid. Live logs hold no Anxiety or Deathstalker event (186 logs), so they cannot decide.

The owner rule of 2026-11-30 sets the trust order for this class: live logs, then DBC values, then tooltip text; when
the text diverges from the DBC, the server follows the DBC and the client text is aligned later. Owner ruling Q-r7-2
(revert_gate) applies that rule retroactively to Reaper decisions and asks for the Humanoid gate to be reverted.

## Options

- Keep the gate of ADR 0010 (tooltip text).
- Remove the gate and let the DBC trigger apply Anxiety to every target (DBC).

## Decision

Remove the gate. `spell_ascension_reaper_deathstalker` is deleted from `AscensionReaperSecondary.cpp`, and
`rev_20261130_97_reaper_deathstalker_anxiety_ungated.sql` deletes its `spell_script_names` row for `804054`
(`rev_20261130_91_reaper_deathstalker_anxiety.sql` stays as it was merged). The Deathstalker break on damage
(`reaper_deathstalker_break`, ADR 0015) is a separate `UnitScript` and is unchanged.

## Consequences

- Anxiety lands on Humanoids, Beasts, Mechanicals and every other creature type, and on players, as Spell.dbc states.
- Text-align: the tooltip's "Stalking a Humanoid will apply Anxiety to them" no longer matches the server; the client
  text is to be aligned later (no text change here).
- Regressions: `scenarios/reaper-deathstalker-anxiety-{humanoid,mechanical,beast}.json` expect Anxiety on the Kobold
  Vermin `6`, the dummy `36` and the Timber Wolf `69` alike, with the beeg spellpen `823764` fixture kept; the class
  file entries `804054 behaviour_metric_delta anxiety_<humanoid|mechanical|beast>_<1-5>` expect 1 on every target and
  set the same fixture in both phases.
