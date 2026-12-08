# 0011. End of Time's Mind Melt bonus applies once

- Status: accepted
- Date: 2026-12-08
- Renumbered: 0005 -> 0011 at integration (lane FB wrote it as 0005; commit bc1f7d932a cites it as ADR 0005)
- Mentor rulings: M-1d-2 (confirmed defect, lane F10, no owner card)
- Issues: #2292 (the original script)

## Context

End of Time `704490` says: "Mind Melt now also increases the target's periodic damage taken from you by `$s1`% per
stack." Server `Spell.dbc` (sha256 `4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`): `704490`
effect 0 is aura 107 (MiscValue 3, BasePoints 5 + 1 = 6) on class mask word 2 `262144`, the Mind Melt debuff
`572851`, whose effect 0 is aura 214 (MiscValue 127, MiscValueB 1, BasePoints -1 + 1 = 0) with StackAmount 5. Five
stacks carry 30 with the talent and 0 without. The text gives one factor of 6 % per stack.

Two code paths applied that amount to the same tick:

- the engine reader `Unit::SpellDamageBonusTaken` (`Unit.cpp`, DOT branch): every aura 214 effect with MiscValueB 1
  owned by the tick's caster and matching the school multiplies the periodic damage. It came with 8392cdb775
  (#9812, 2026-10-29);
- the class script `chronomancer_mind_melt_taken` (`AscensionChronomancerSecondary.cpp`,
  `UNITHOOK_MODIFY_PERIODIC_DAMAGE_AURAS_TICK`), added by a4d52e2842 (2026-09-20) when, as the contract of
  `chronomancer-end-of-time.json` said, "nothing in src/ or modules/ reads" aura 214. The engine reader came later
  and the script stayed.

Lot N2 (p12, two runs) read the largest Timerend `572578` tick at 131 without the talent and 220 with it at five
stacks: 131 x 1.30 x 1.30 = 221, against 131 x 1.30 = 170 for the text. Every periodic damage aura of the class in
`Spell.dbc` is aura 3 (42 effects, no aura 53 or 89), so the engine reader, which sits on the periodic damage path,
covers every tick the script covered.

Live cannot decide: talents are not logged, so a talent's 30 % is not separable in a combat log. The basis is the
text.

## Options

- Keep both paths. Rejected: the bonus counts twice.
- Remove the engine reader. Rejected: it is shared engine code; aura 214 is also the subject of ADR sun-cleric/0013
  and ADR witch-hunter/0023.
- Remove the class script and keep the engine reader. Chosen.

## Decision

- `chronomancer_mind_melt_taken` and its registration are removed from `AscensionChronomancerSecondary.cpp`.
  `Unit.cpp` is not touched.
- The aura 214 line of `.agents/docs/systems/ascension-spell-parity.md` no longer says the aura is unread.

## Consequences

- Regression `chronomancer-end-of-time` is rewritten on real ticks (it read the removed hook through
  `script_periodic_damage_taken`): five stacks 30, Timerend 131 -> 170, one stack 6 and 138, another caster's stacks
  131, Melt Reality's first tick 779 -> 1012 on the same five-stack target, and the smallest of three Anomaly Spike
  direct hits at most its DBC 161 before and after the talent.
- The class conformance entries `704490 eot_amount` (30), `eot_taken` (170) and `eot_other_caster` (131) are ok in
  both prove runs; the Melt Reality copy `572835 repl_tick` (155), `repl_timerend` (26) and `repl_direct`
  (0) stay ok.
- Claim 166.
