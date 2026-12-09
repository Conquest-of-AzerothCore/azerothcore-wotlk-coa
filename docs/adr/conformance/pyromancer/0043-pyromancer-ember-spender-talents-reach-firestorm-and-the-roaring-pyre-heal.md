# 0043. Pyromancer Ember spender talents reach Firestorm and the Roaring Pyre heal

- Status: accepted
- Date: 2026-12-08
- Owner ruling: Q-py-5 answer B (O-j); mentor decision M-2i-4 (lane F43, external review finding I2 part 1)
- Extends: ADR 0016

## Context

The owner ruled that Alexstrasza's Gift 300956 and Fire and Brimstone 707480 apply to every Ember spell (O-j); the
card names Roaring Pyre and lists Firestorm among the spells that need an Ember. ADR 0016 rebuilt both talents' masks
from the flags of the spender roots. In Spell.dbc (`/srv/coa/server-data/dbc`, sha 4e4ed9ba) Firestorm 802791 and its
damage 803704 carry no family flag; Roaring Pyre's summoning cast 704278 carries word 2 bit 524288 but its heal 704279
carries word 2 bit 1048576. With a non-empty mask `SpellInfo::IsAffectedBySpellMod` needs a shared bit, so neither
the damage nor the heal received the talents. The tornado casts 803704 with its owner as original caster, and the pyre
casts 704279 with its owner as spell-modifier owner, so the owner's modifiers are the ones read.

Family 30 has no free bit (the three bits no spell carries are named by other talents' masks), and bit 1048576 of
word 2 is also Kindle's (7 ranks).

## Options

- A class `GlobalScript` with `OnIsAffectedBySpellModCheck`, which `SpellInfo::IsAffectedBySpellMod` calls before
  the mask test (precedent: `AscensionRangerDeadeye.cpp`): 803704 and 704279 are affected by the modifiers of
  300956 and 707480 only.
- Add bit 1048576 of word 2 to the talents' masks: Kindle would gain both talents.
- Give 803704 and 704279 a flag: no free bit; any bit pulls other talents onto them.

## Decision

The first option, in `AscensionPyromancerContracts.cpp`: the hook returns "affected" for 803704 and 704279 against a
`SPELLMOD_DAMAGE` or `SPELLMOD_DOT` modifier whose spell is 300956 or 707480, and leaves every other pair to the
normal checks. No family flag is added or moved.

Regression: `scenarios/pyromancer-ember-spender-talents-firestorm-roaring-pyre.json`, level 60, 0 spell power, crits
off. From base 1000 Firestorm 803704 reads 800 (the class aura's x0.8 applies) and gains 15% under 300956 and 10%
under 707480 at 5 stacks; the periodic path of 704279 gains the same; Kindle 803825 and Lava Shard 503237 stay at
1.0. Real hits on creature 36: Firestorm lands 250 plain, 287 with 300956, 275 with 707480 x5. Roaring Pyre ticks on
a grouped damaged ally: 74 plain (29 + 3 x 2.1 + 0.3 x Spirit 130), 85 with 300956, 81 with 707480 x5.

## Consequences

- O-j holds for Firestorm and the Roaring Pyre heal; ADR 0016's spender list and the stored F10 regression stay.
- The pyre heal reads the talents when its aura is created (a periodic heal snapshots its bonus), like the owner's
  Spirit.
- Observation, no change: Phoenix Dive's shield 706855 is an absorb, neither damage nor healing.
- No engine file, no SQL and no other class.
