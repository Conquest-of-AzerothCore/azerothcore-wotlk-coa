# 0029. Trust order: live logs, then DBC values, then tooltip text

- Status: accepted for the Reaper (owner rule of 2026-11-30, owner ruling Q-r7-2 `revert_gate`); the common
  ruling that carries it to later classes is proposed in the same PR as G-44 (`docs/coa/class-conformance-rulings.md`)
- Date: 2026-11-30
- Decided by: the owner, during the Reaper (class 30) conformance pass

## Context

Common ruling G-11 orders the references as "server data and owner rulings, then live captures, then official pages,
then fan-written notes". It does not say what wins when the server DBC and the tooltip text of the same spell
disagree. Earlier classes settled such cases one by one. The last general answer was owner ruling O-37 (Sun Cleric,
2026-11-23, [Sun Cleric ADR 0044](../sun-cleric/0044-solar-eclipse-and-sunlight-follow-the-displayed-points.md)):
when a tooltip borrows a `$m` token without `ppl`, the server follows the displayed value, so the server was changed
to match the text.

The Reaper pass met the same disagreement repeatedly: Soul Harvest `573050` (+49 per-level points in the DBC, absent
from the text; owner question Q-c1-3), Spirit Chaser `560434` (critical damage 15% in `Effect[1]`, 10% in the text;
Q-r2-1), Spirit Render `570338` (spell penetration 40 at level 60, 20 in the text), Soul Protector `300553` (22 against
the displayed 21) and others. The owner first answered Q-c1-3 `tooltip_wins`, then revised it to `server_wins` and
stated a general rule in the chat on 2026-11-30 (P/decisions.md, entry "OWNER (chat)"):

- trust order: live logs when they exist, then DBC values, then tooltip text;
- when the text diverges from the DBC, the server follows the DBC and the client text is aligned;
- it supersedes O-37 for future cases.

The owner then answered Q-r7-2 `revert_gate`: the rule applies retroactively to Reaper decisions, and the Deathstalker
Humanoid gate built from the text ([ADR 0010](0010-deathstalker-applies-anxiety-only-to-humanoids.md)) is reverted.

## Options

1. Keep G-11 and O-37 as they are and settle each DBC/text disagreement by an owner question.
2. Apply the owner rule to the Reaper only.
3. Apply the owner rule to the Reaper retroactively and to every later class, leave the finished classes as they are,
   and propose the matching common ruling and guide paragraph for the owner's review.

## Decision

Option 3.

- **Order.** Expected server values come from the live combat logs when they hold the spell, then from the server DBC
  set, then from the tooltip text. A tooltip value is still the expected value when neither the logs nor the DBC give
  one.
- **Divergent text.** When the tooltip text diverges from the DBC, the expected server value is the DBC one; the claim
  is judged against it and recorded at status 2 with a "text-align" note. The client text is aligned in a separate
  client-text change (lab render first, D-217), not in the conformance batch.
- **Exceptions.**
  - Coefficients and CoA server-side rules have no DBC field: attack power and spell power coefficients
    ([ADR 0003](0003-reaper-power-coefficients.md)), the CoA resource rules of `AscensionCustomResourceData.h`
    (mentor M-r7-1, [ADR 0011](0011-soulslam-generates-its-runic-power.md)). They take the tooltip unless the live
    logs contradict it ([ADR 0022](0022-jailers-call-scales-with-attack-power.md),
    [ADR 0027](0027-gravesite-scales-with-attack-power.md): live searched first).
  - DBC silence is not a contrary value. A condition the DBC cannot express (a damage-dealt break, mentor M-r7-3,
    [ADR 0015](0015-deathstalker-breaks-when-the-reaper-deals-damage.md)) is built from the text; the rule applies
    only where the DBC states a value or a condition that the text contradicts.
- **Scope.**
  - Reaper: retroactive (Q-r7-2). [ADR 0020](0020-deathstalker-applies-anxiety-to-every-creature-type.md)
    supersedes [ADR 0010](0010-deathstalker-applies-anxiety-only-to-humanoids.md); every Reaper status 2 ruling of
    the count of record cites the rule ([report](report.md), section 2.3).
  - Later classes: forward, from 2026-11-30.
  - Finished classes (Witch Doctor, Felsworn, Witch Hunter, Templar, Ranger, Necromancer, Cultist, Sun Cleric,
    Primalist): untouched. Their recorded decisions, O-37 applications included, stay as merged.
  - O-37 (Sun Cleric ADR 0044) is superseded going forward: a later class does not follow a borrowed `$m` token's
    displayed value against the DBC; Sun Cleric ADR 0044 and the classes that applied O-37 before 2026-11-30 keep it.

## Consequences

- Reaper: 15 parts at status 2: 13 by this rule or an owner ruling that applies it (4, 45.1, 63, 100, 110, 140, 209,
  240, 242, 297, 311, 362, 370), 61 by owner ruling Q-r5-2 `follow_live`, 40 by known engine rounding (G-26). The
  client texts to align are listed in the [report](report.md), section 4.3; the server keeps the DBC values.
- G-44 (proposed) amends G-11 with this order, and section 4 of `docs/coa/class-conformance.md` gets the matching
  paragraph, both marked "Proposed" for the owner's review in the Reaper PR.
- A later class's author records each DBC/text divergence as status 2 "text-align" instead of asking the owner,
  unless an exception above applies or the live logs disagree with the DBC.
