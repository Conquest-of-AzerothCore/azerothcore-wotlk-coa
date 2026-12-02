# 0017. Hunter's Sight keeps its +3% hit chance under Aspect of the Huntress

- Status: accepted (owner ruling Starcaller Q-sc-2, 2026-12-02)
- Date: 2026-12-02

## Context

Hunter's Sight `561022` reads "Aspect of the Huntress now increases your chance to hit by $s2%", with `$s2` = 3. The
server implements the text: while the player has `561022` and Aspect of the Huntress `805356`, the hidden aura
`561096` is held at +3 melee/ranged hit and +3 spell hit (`AscensionStarcaller.cpp`, `scale(561096, ...)`;
`AscensionStarcallerContracts.cpp` rewrites `561096` to `SPELL_AURA_MOD_HIT_CHANCE` and
`SPELL_AURA_MOD_SPELL_HIT_CHANCE`).

The DBC carries the value differently. `561022` Effect[1] is aura 107 ADD_FLAT_MODIFIER on SPELLMOD_EFFECT3
(MiscValue 23), BasePoints 2, so +3, with a class mask that matches the SpellFamilyFlags[2] of `805356`. The third
effect of `805356` is aura 79 MOD_DAMAGE_PERCENT_DONE, -25, the "damage reduced by 25%" of its tooltip. Read
literally, the DBC would turn that penalty into 22% and give no hit chance. No live combat log has the talent or the
Aspect's drain proc, and hit and damage modifiers are not logged (mentor M8-2).

## Options

- Keep the text: +3% hit chance under the Aspect, server unchanged (owner card Q-sc-2, option A).
- Follow the DBC: the talent cuts the Aspect's damage penalty from 25% to 22% and gives no hit chance (option B).

## Decision

The owner chose A on 2026-12-02. No server change: the +3% hit chance under Aspect of the Huntress stays, and the
Aspect's damage penalty stays at 25%.

## Consequences

- The text and the server agree, so row 91 is not a text-align item. The DBC SPELLMOD_EFFECT3 reading is recorded
  here and not followed.
- Regression: class-file behaviours `561022 behaviour_metric_delta hit_chance` (`melee_hit_chance` 0 without the
  talent, +3 with it, melee hit rating 0 for this entry only) and `miss_rate` (main-hand auto attack misses over
  768 swings per phase).
