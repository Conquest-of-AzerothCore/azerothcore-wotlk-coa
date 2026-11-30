# 0036. Falconstrike redirects the active summons to its target

- Status: accepted (mentor decision 25, M-r34-1 to M-r34-3)
- Date: 2026-11-29

## Context

Falconstrike (`806345`, ranks `806437` to `806443`, granted by the talent `573060`) ends with the client extension
line "Redirects all active summons to attack your target." The line is player-visible text: it is in the server
Spell.dbc (4e4ed9ba) on the Falconstrike ranks, in the client text override
`rev_20261015_01_ranger_falconstrike_description.sql`, and in two live references (the sidekick snapshot and the
coabuildhub `spells_master_index.json`). The clause ledger classifies an `@ext:` note as a claim unless it starts with
a continent name (`ledger.py` `no_claim_reason`), as in Necromancer ADR 0012, Felsworn ADR 0022 and Bloodmage ADR 0010.

Measured before the change (s7b prove-03, two runs): Falcon's Call `804715` at a dummy 10 yd away summons one War Falcon
`50264`, which settles on a second dummy 25 yd away on the same line (2.05 and 1.96 yd from it, 12.95 and 13.04 yd from
the first dummy). Falconstrike `806443` cast at the first dummy left the falcon 12.96 and 14.25 yd from it (expected at
most 5 yd): alert, 2 of 2 runs. The control, Quick Shot `572732` at the same dummy, left the falcon on the second dummy:
ok, 2 of 2 runs.

Cause. `AscensionRangerFalconstrike.cpp` held the counter and ready transform, the ready check and the react state of the
`520588` falcon, and nothing acted on the caster's other summons. The only path that moves a summon on a cast is stock:
`Spell.cpp:3937-3942` calls `AI()->OwnerAttacked(target)` on every living creature in `m_Controlled` for a harmful
unit-targeted spell, and `PetAI::OwnerAttacked` (`PetAI.cpp:473-492`) returns at 486-488 when the summon already has a
live victim. A summon already fighting keeps its target, for Falconstrike as for any other shot. The War Falcon `50264`
is a SummonProperties 61 guardian (`rev_20260916_05_ranger_war_falcon.sql`), so `Unit::SetMinion` puts it in
`m_Controlled` and `PetAI::Permissible` gives it PetAI.

Live evidence. Mentor study on the raw combat logs (186 deduplicated logs, 2026-05-16 to 08-31): for each cast, every
War Falcon of the caster whose last swing, at most 2.5 s earlier, hit a unit other than the cast target, then the next
swing of that falcon within 4 s.

| Cast | Next swing on the cast target | Stayed on its old target | Rate |
|---|---|---|---|
| Falconstrike | 731 | 403 | 64.5% |
| Quick Shot (control) | 357 | 4190 | 7.9% |

The Quick Shot rate is the stock background (the old target died, the owner assist on an idle falcon). The study
indicates live behaviour that agrees with the tooltip. The tooltip ("all active summons") governs the scope.

## Options

- (A) An `AfterCast` handler on the `SpellScript` already bound to all eight ranks: for every living summon in the
  caster's `m_Controlled`, call `AI()->AttackStart(target)`.
- (B) Remove the "keep current victim" guard in `PetAI::OwnerAttacked`. Shared engine, changes every pet of every
  class on every harmful cast. Rejected.
- (C) Extend `ranger_falconstrike_casts::OnSpellCast` (`AllSpellScript`, ON_CAST). It runs before the effects, so the
  falcon summoned by this cast is missed, and it runs for every Ranger spell. Rejected.
- (D) `AttackStop()` then `OwnerAttacked`. A non-PetAI AI whose `OwnerAttacked` is the base hook would be stopped and
  never restarted. Rejected.

## Decision

Option (A): `spell_ascension_ranger_falconstrike::RedirectSummons` in `src/server/coa/AscensionRangerFalconstrike.cpp`,
registered as `AfterCast` beside the existing `OnCheckCast`. `AfterCast` runs from `Spell.cpp` after the stock assist
and after the immediate effects, so the falcon `520588` just summoned is included. The target is
`GetExplTargetUnit()`; the hook returns when it is null or dead. Each unit of a copy of `m_Controlled` is skipped unless
it is a living creature that is a summon, not a totem, not possessed, not `REACT_PASSIVE`, has an AI and is not already
attacking the target; the others get `AI()->AttackStart(target)`. For PetAI this runs `PetAI::CanAttack` (lost control,
stunned, passive, breakable crowd control on the target, returning, stay) and then `Unit::Attack`, which switches the
victim. No `AttackStop` comes first, so a scripted AI with its own `AttackStart` keeps its rule.

The scope "all active summons" is the caster's summons in `m_Controlled`: the War Falcons `50264` and `50393`, the
Dragonhawk `52393` and pets if any. `IsSummon()` excludes a charmed creature (Befriend Beast), which the player steers
himself. A passive summon stays passive, as with the stock assist. No SQL: the script binding of `806345` and
`806437` to `806443` exists (`rev_20260914_12_falconstrike.sql`). No engine file changes.

## Consequences

- A successful Falconstrike turns every eligible active summon of the Ranger to the target, including a falcon already
  fighting another enemy.
- Accepted residuals: summons outside `m_Controlled` (plain owned temporary summons without summon properties) are not
  redirected, none is known for the Ranger. A target under breakable crowd control is refused by PetAI, as for the
  stock assist. Live logs show about 35% of falcons not switching on their next swing; the server redirects every
  eligible summon, as the tooltip says "all".
- Regression `ranger-falconstrike-redirects-summons`: two level 60 Rangers cast Falcon's Call at a dummy 10 yd away with
  a second dummy 25 yd away. Each falcon is asserted on the far dummy before the shot (at most 3 yd). The treatment
  Ranger casts Falconstrike at the near dummy and the falcon ends at most 5 yd from it; the control Ranger casts Quick
  Shot and its falcon stays within 3 yd of the far dummy.
- Class file entries `573060 summon_redirect` and `summon_redirect_control` prove the claim; the ledger label
  `573060 effect_value #4`, the generic placeholder of a client extension note that is never a number, is dropped from
  the claim, because the two behaviour labels measure the whole sentence.
- The Falcon's Call falcon settling on the far dummy rather than the near one is an observation, not looked into here.

## References searched

- Combat logs (`coa-history spell`): Falconstrike `806345` has 1691 `SPELL_CAST_SUCCESS` in 15 logs and `520588` has
  3854 `SPELL_SUMMON` in 15 logs; the swing-target study above comes from the raw logs.
- Snapshots: sidekick `snapshots/sidekick/data.js` and coabuildhub `spells_master_index.json` both end the Falconstrike
  tooltip with the redirect sentence.
