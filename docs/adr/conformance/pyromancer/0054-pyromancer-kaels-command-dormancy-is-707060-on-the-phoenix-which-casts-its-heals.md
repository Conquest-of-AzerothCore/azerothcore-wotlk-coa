# 0054. Pyromancer Kael's Command dormancy is 707060 on the Phoenix, which casts its heals

- Status: accepted
- Date: 2026-12-15
- Issue: #10224
- Source: owner ruling of 2026-12-15 (answer C)
- Revises: ADR 0036 (the caster of 706856) and the egg display of #6336 (`9953b77019`)

## Context

Kael's Command 800816 reads "Command your Phoenix to go dormant for `$707060d`. While dormant, it radiates healing to
nearby allies for `${$706856m1*$<scalingbp>+($BH*0.728)}` every `$707060t2` sec." In Spell.dbc
(`/srv/coa/server-data/dbc`, archive patch-M.MPQ):

- 800816: effect 0 `SPELL_EFFECT_ASCENSION_APPLY_AURA_TO_SUMMONS` with a 500 ms periodic trigger of 707060,
  `SPELL_ATTR5_EXTRA_INITIAL_PERIOD`, DurationIndex 583 (600 ms).
- 707060: DurationIndex 1 (10 s); effect 0 `SPELL_AURA_MOD_STUN`, effect 1 a periodic trigger of 706856 every 2000 ms,
  effect 2 `SPELL_AURA_MOD_SCALE` BasePoints 39 + DieSides 1 (40), target `TARGET_DEST_CASTER_SUMMON`; no transform
  effect; `SPELL_ATTR0_DO_NOT_LOG`.
- 706856: a heal, BasePoints 1000 + 1..22, radius 15 yd, 10 targets.

The class prevented 800816's effect and ran the dormancy in the Phoenix AI (`AscensionPyromancerSummons.cpp`
`DoAction(2)`): it held the Phoenix with `MoveIdle`, gave it display 20245 (the Sunwell "Phoenix Egg" prop, creatures
21364 and 24675; the Phoenix 50258 is display 18987 at DisplayScale 0.5) and had the player cast the five 706856 heals
(ADR 0032). 707060 never reached the Phoenix. The display swap came with `e36bc50aad` without a source; #6336 kept it
and added `ShowNativeModel` to undo it after a dive and after the dormancy.

Live logs (`coa-history`): 800816 has 179 `SPELL_AURA_APPLIED` events from players (31 logs; the raw lines put the aura
on the minion for 0.4 to 0.6 s, as its 600 ms duration); 707060 has no event (`DO_NOT_LOG`); all 3,362 heals of 706856
(25 logs, 7 owners) have the Phoenix as their source.

The ruling: the Phoenix keeps its bird model, stays immobile, takes 707060's +40% scale, and casts the dormant heals as
on live.

## Options

- Drop only the display swap: no scale, no stun, the heals stay the player's.
- Run the native chain: 800816's summon aura triggers 707060 every 500 ms. 707060 needs an explicit unit target, so the
  aura's caster, the player, casts it on the Phoenix (`SpellInfo::NeedsToBeTriggeredByCaster`), and 707060's trigger of
  706856 then carries the player as original caster (`Unit::CastSpell` takes the triggering aura's caster). The heal
  log names the original caster (`Spell::DoAllEffectOnTarget`), so the heals would still be the player's. The aura
  also reaches every controlled summon, and the native 706856 targeting would replace the class's ally choice.
- Keep the scripted command; the Phoenix applies 707060's effects 0 and 2 on itself and casts the 706856 heals itself
  on 707060's duration and amplitude.

## Decision

The third option. `DoAction(2)` adds 707060 to the Phoenix with effects 0 (stun) and 2 (scale) and the Phoenix as
caster; the DBC gives the 10 s duration, the stun and the 40 points of scale. Effect 1 is left out: the AI keeps the
five heals on 707060's amplitude (ADR 0032, 0044) and its ally choice, and casts each 706856 from the Phoenix. The
display swap and `ShowNativeModel` go: the Phoenix's display never changes, and `Unit::SetDisplayId` would reset the
scale that 707060 sets. The Phoenix Egg heal 707110 stays the player's.

`Unit::RecalculateObjectScale` adds 40% of 1.0 to the native scale: 0.5 becomes 0.9 while dormant and 0.5 after.

The heal amount does not move at the conformance fixtures: the base points scale with the owner's level
(`AscensionScalingBase` reads the owner), the `$BH*0.728` term reads the owner's healing power
(`pyromancer_scaling::ModifySpellEffectBaseValue` resolves the owner of the caster; ADR 0036 assumed the Phoenix would
lose it), spell modifiers come from the owner (`GetSpellModOwner`) and the heal cannot crit (ADR 0036). What moves:
the healing done percentage is now the Phoenix's (`Unit::SpellPctHealingModsDone`:
`SPELL_AURA_MOD_HEALING_DONE_PERCENT`, `SPELL_AURA_ASCENSION_MOD_HEALING_DONE_VERSUS_AURASTATE`, 570759). The player's
Eruption 800103 (+20%), Fire Safety 300970 / 301350 (+2% / +4%) and the effect 2 of the class tuning auras 887012,
887059 to 887061 and 887159 to 887161 no longer raise the dormant heal. The tooltip's formula has no such term.

Regression: `scenarios/pyromancer-kaels-command-phoenix-dormancy-10224.json`. Outside the dormancy the Phoenix shows
18987 at scale 0.5 without 707060 and follows its owner; 0.5 s after the command it carries 707060 (effect 2 at 40),
shows 18987 at scale 0.9, does not follow its owner 15 yards away, casts the first dormant heal by 2.5 s and five by
11 s, each in [988, 1010], while the player casts none; afterwards 707060 is gone, the scale is 0.5 and it follows
again.

## Consequences

- Updated scenarios: `pyromancer-fix-6312-phoenix-pet.json` (display 18987 at scale 0.9 during the dormancy in place of
  display 20245), `pyromancer-kaels-command-dormant-heals.json`,
  `pyromancer-kaels-command-dormant-heal-never-critical.json` (the Phoenix's roll forced by Crit 100% test buff 82888,
  which the Phoenix is shown to carry when it is set and when the heals are read) and
  `pyromancer-kaels-command-egg-heal-during-dormancy.json` (the 706856 spacing read from the Phoenix's casts on an
  encounter timeline): their 706856 reads take `caster_entry` 50258.
- Class entries: the twelve 800816 entries that read 706856 take `caster_entry` 50258; `crit_roll_none` binds the
  Phoenix and forces its roll with 82888 instead of Cruelty 705109 on the player; a second ally arm reads 82888 on the
  Phoenix (`pet_aura_stacks`, 1 before and after the trigger), so a buff that missed the Phoenix fails the entry.
  Labels and expected values are unchanged.
- The alert `800796 attribution_phoenix` reads the Phoenix Egg heal 707110, which the player still casts: not resolved.
- Lucifron's Rage 300932 and Invigoration 704863 put their proc aura on the summons
  (`SPELL_EFFECT_ASCENSION_APPLY_AURA_TO_SUMMONS`): the dormant heals now reach them through the Phoenix's application,
  not the player's. A dormant heal on the damaged owner also reached the owner's own application, as a heal taken
  from its summon (`aura_ascension_pyromancer_event::Check`, the `outgoing` clause): 10 Heat and two casts of 524624
  for one heal. Their `case` now requires the healer's own application (`e.GetActor() == GetTarget()`), so each
  Phoenix heal procs once, whoever it lands on. The two heals these procs read keep their single proc: the Phoenix
  Egg heal 707110, cast by the player, procs the player's application; the dormant heal 706856, cast by the Phoenix,
  procs the Phoenix's. No other Pyromancer event aura is applied to summons. Regression:
  `scenarios/pyromancer-kaels-command-dormant-heal-on-owner-procs-once-10224.json` (5 Heat and one 524624 cast for a
  dormant heal on another damaged ally and for one on the damaged owner).
- A Phoenix Dive 706854 ordered during the dormancy behaves as it did before this change. The stun alone would hold
  the charge until the dormancy's end (`PointMovementGenerator` under `UNIT_STATE_NOT_MOVE`), and the dive's 4 s
  shield window would run out before the Phoenix moves. Live logs (`coa-history` raw lines, every Kael's Command with
  its 800816 aura on a Phoenix: 111 windows, overlapping recordings included) hold 30 distinct dives cast within 10 s
  after a command of the same player. 29 of them put Phoenix Shields 706855 on allies within 2 s. In each of the 25
  of those dormancies that had heals, the Phoenix's 706856 heals kept arriving after the dive, about five per
  dormancy in all. The other 5 dormancies show no 706856 at all, before or after the dive. So `DoAction(1)` removes
  707060 from the Phoenix before the charge, which ends the stun and the scale as `ShowNativeModel` did. The
  dormancy and its five heals go on from where the Phoenix lands, and the dormancy still blocks the follow.
  Regression: `scenarios/pyromancer-kaels-command-dive-during-dormancy-10224.json`.
- No engine file, no SQL and no other class.
