# 1388. A periodic damage amount is judged with the known aura modifiers

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-29
- Extends: [ADR 1240](1240-an-aura-227-carrier-amount-is-judged-without-its-power-term.md) (token judgement of an
  aura amount)

## Context

Ranger Serrated Shot 575836 (claim 21): "Fire a serrated arrow at an enemy, causing them to bleed for
${$m1+0+$RAP*.25} Physical damage". Its Effect[0] is aura 3 `SPELL_AURA_PERIODIC_DAMAGE`. The value scenario reads
`aura_amount e0` 159. The judge expected the token read with the measured stats, 196 (136 + 0.25 x RAP 240), and
alerted (Ranger s6b).

The server computes the amount of a periodic damage or leech aura through `SpellDamageBonusDone` when the aura is
applied (`SpellAuraEffects.cpp:613-616`). That function multiplies the amount by `SpellPctDamageModsDone`, which
includes the class tuning aura (`Unit.cpp:9385`, aura 341 of 887000 to 887090 against a creature), then truncates it
to an integer (`Unit.cpp:9975`). The Ranger's known aura 887009 Effect[0] is -20% on all schools at the class level:
(139 + 60) x 0.8 = 159.2, read 159.

The reference character's documented rule folds the known auras' modifiers into every damage value that passes
through `SpellDamageBonusDone` or `SpellHealingBonusDone`. `hit-scenarios.md` gives the hit means this fold ("a
known aura's modifier, `floor(hit x (100 + percent) / 100)`"), and `behaviour-scenarios.md` gives it to the leech
ratio. The `aura_amount` token judge did not apply it, although it reads a value from the same pipeline. That is an
inconsistency in the tool, not an intended rule.

## Decision

- An `aura_amount` of a fixed-roll effect whose aura is 3 (`SPELL_AURA_PERIODIC_DAMAGE`) or 53
  (`SPELL_AURA_PERIODIC_LEECH`) is expected at the token times `(100 + percent) / 100`, applied for every manifest
  `known_modifiers` damage row that meets two conditions. Its school mask meets the spell's `SchoolMask`, and its
  `known_aura` read is 1, the same presence rule the hit means use.
- The verdict's `detail.done_damage_fold` keeps the factor and the modifiers, and the explanation cites the server
  path. The integer truncation stays within the deterministic margin (max(1, 0.5%)).
- Other auras (rolled effects, aura 227 carriers, heals), an absent known aura and another school keep the plain
  token. Heals are left out: the healing path at apply was not traced.

## Consequences

- Generation does not change (the judge only). No finished class's ledger cites a periodic damage `aura_amount`
  label (tool17 count over every `*_clauses.json`: one label in all, Ranger 575836), so no count of record moves.
  Unlabelled verdicts of such amounts in other classes' compare reports can change.
- Claim 21: two runs of the value scenario (20261129-094352 / -094426, build 601362f216+, worldserver 74035d08)
  now read `tolerated`: 159 against 156.8 ((136 + 60) x 0.8), +1.4%. The remaining 3 points before the fold are the
  per-level term of $m1 (136 shown, 139 on the server), which stays the owner's question Q-r1-2. The verdict is not
  filed as proven here.
- Tests (`test_compare.py`): a periodic damage amount folded (ok at 156, alert at the plain 196, detail and
  explanation), a leech folded, and an absent tuning aura, another aura or another school kept on the plain token.
