# 0023. Discovery gives one stack per Artificer's Wand or Wand of Time cast

- Status: accepted
- Date: 2026-12-08
- Mentor rulings: M-2-1 (confirmed defect, lane F24, no owner card), lot A2 fix note fn-a2-1
- Claim: 11
- Number: provisional (cycle 2 lane LA); the integration may renumber it.

## Context

Discovery `500116` says "Casting Artificers's Wand and Wand of Time now grants Discovery for $704197d, stacking
$704197u times." (server `Spell.dbc`, sha256 `4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`).
Effect 0 is aura 42 triggering the stack `704197` (StackAmount 4); effect 1 is aura 42 triggering the bonus hit
`806201`, which `spell_ascension_discovery` allows only at 3 stacks and follows with Discovery Trigger `524963`
(removes `704197`). The DBC gives ProcFlags 0.

The proc comes from `data/sql/updates/pending_db_world/rev_20260918_31_chronomancer_discovery_proc.sql`: ProcFlags
256, SpellPhaseMask 2 (hit), family mask word 1 `0x00100000` (Wand of Time) and word 2 `0x200` (`561064`, the wand
attack of Artificer's Wand). Artificer's Wand `561357` is a cast that applies aura 227 (amplitude 1000 ms) triggering
`561064` twice, so one cast proced effect 0 twice: lot A2 read 2 stacks after one cast (`500116
disc_gain_artificer`, two runs) and 1 after one Wand of Time.

Live, log 83 (2026-08-02), one caster (mentor M-2-1): 382 `SPELL_AURA_APPLIED` and 748 `SPELL_AURA_APPLIED_DOSE` of
`704197`, every dose step +1, the gain logged at the cast instant. At 3 stacks the next wand cast removes the buff
and the `806201` hit follows. Read for this lane in the same log: 367 of the 384 removals of `704197` come within
50 ms after a `SPELL_ENERGIZE` of `704197`, so the consuming cast still casts Discovery (its restores) before the
stacks go; a dose to 4 appears once.

Engine order: `Aura::GetProcEffectMask` (`SpellAuras.cpp:2244-2343`) evaluates every effect's check before
`Aura::TriggerProcOnEvent` handles any effect. With the hit-phase row, the effect-1 check of a hit saw the stacks
before that hit's own gain. A gain moved to the cast without more would let the same cast's hit see its own third
stack and consume it: two stacks plus one Wand of Time would give the bonus hit at once, and three Artificer's Wand
casts would end at 0 stacks.

## Options

- Keep the hit-phase proc. Rejected: two stacks per Artificer's Wand cast.
- Move the `spell_proc` row to the cast phase (a new `pending_db_world` file). Not chosen: SQL is not authorised for
  this change, and the effect-1 check would still read the stacks after the cast's gain.
- Neutralise effect 0 in the class contract, grant the stack from the class cast hook, and let the bonus-hit check
  read the stack count taken at the cast. Chosen.

## Decision

- `ApplyAscensionChronomancerTalentContracts` turns `500116` effect 0 into `SPELL_AURA_DUMMY` with no trigger spell;
  effect 1 and its row stay.
- `chronomancer_talent_casts::OnSpellCast`, for a non-triggered cast of a Wand of Time (family 28 word 1
  `0x00100000`: only the nine Wand of Time ids carry it) or of an Artificer's Wand rank (word 2 `0x400`: the five ranks
  `561284`, `561354`-`561357`) by a caster with `500116`: stores in the talent aura whether the caster held 3 stacks
  or more, then casts one `704197` on the caster. The hook runs at the end of `Spell::_cast`, before the delayed
  Wand of Time hit (Speed 35) and before the first `561064` tick.
- `spell_ascension_discovery` fires the bonus hit only when that stored state is set and 3 stacks are held; the
  consumption clears it.

## Consequences

- One stack per cast; the cast that makes the third stack keeps it; the next cast restores once and its first wand
  hit deals `806201` and removes the stacks (live removes them at the cast instant; the end state is the same).
- Regression `500116 disc_three_artificer` (new): three Artificer's Wand casts, 0 without the talent, 3 with it.
  Prove runs 1 and 2 (`.cache/prove/la-a2`): `disc_gain` 1, `disc_gain_artificer` 1 (was 2, alert), the new entry 3,
  `disc_two_hit` 0, `disc_two_stacks` 3, `disc_three_hit` 1, `disc_three_consumed` 0, `disc_four_hit` 1, Archaeology
  `arch_mana`, `arch_health`, `arch_mana_three`, `arch_health_three` 849 / 10042: all ok.
- `704197 slope_discovery` stays an alert (power term of `806201`, lane F28, M-2-5); not changed here.
- The `500116` row still procs on every wand hit; effect 0 does nothing there.
