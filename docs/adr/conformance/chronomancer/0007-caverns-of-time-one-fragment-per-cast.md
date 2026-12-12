# 0007. Caverns of Time gives one Echo Fragment per Discordance cast

- Status: accepted
- Date: 2026-12-08
- Mentor rulings: M-1c-1 (confirmed defect, lane F5, no owner card)

## Context

Caverns of Time `520166` says "Your Discordance now generates 1 Echo Fragment." and Discordance `582760` adds
"Generates 1 Echo Fragment." when the talent is known (server `Spell.dbc`, sha256
`4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`). `520166` effect 1 is aura 42 triggering Echo
Fragment `804455` (DBC ProcFlags 0); its effect 0 makes Discordance instant (aura 108, -100 % cast time).
Discordance chains to 4 targets (EffectChainTarget 4).

The proc came from `data/sql/updates/pending_db_world/rev_20260918_36_chronomancer_caverns_of_time_proc.sql` (PR
#4130, a reconstruction without a live reading): ProcFlags 65536, SpellTypeMask 1, SpellPhaseMask 2 (hit), no
cooldown, so it fired once per target struck. Lot E read 3 fragments after one Discordance at three dummies and 1 at
one dummy (prove p15, two runs).

Live (mentor M-1c-1; the only two logs with Discordance): every `SPELL_CAST_START` of `582760` is matched with the
caster's Echo Fragment gains within 0.06 s and with the targets damaged before the next cast.

| Log | Caster | Casts | Gains per cast | Targets damaged |
|---|---|---|---|---|
| 227 | holds fragments | 13 | exactly 1, at the cast instant | 1 (4 casts), 2 (2), 3 (3), 4 (4) |
| 168 | never holds a fragment | 31 | 0 | not counted |

The log 227 gains are 0->1 x7, 1->2, 2->3 x2 and 3->4 x3; none at the damage instants. Tooltip and live agree on
one per cast whatever the number of targets ([G-44](../../../coa/class-conformance-rulings.md)).

## Options

- Keep the hit-phase proc. Rejected: it gives one fragment per target.
- Move the `spell_proc` row to the cast phase (a new `pending_db_world` file). Not chosen: SQL is not authorised for
  this change.
- Neutralise the talent's proc effect in the class contract and grant the fragment from the class cast hook.
  Chosen.

## Decision

- `chronomancer_secondary_metadata` turns `520166` effect 1 into `SPELL_AURA_DUMMY` with no trigger spell (the
  pattern already used for Infinite Keeper, Shifting Chaos and Fatebreaker), so the existing row procs nothing.
- `chronomancer_secondary_casts::OnSpellCast`, in its non-triggered branch, casts one `804455` on the caster when the
  spell is a Discordance rank (family 28, word 0 `0x02000000`, the mask of the old row; only the nine Discordance
  ranks carry it) and the caster has `520166`. The hook runs at the end of `Spell::_cast`: a completed cast gains,
  a cancelled one does not, and the gain does not depend on what the cast hits.
- Echo Fragment's own stack limit (5) still caps the gain.

## Consequences

- Regression `chronomancer-caverns-of-time-one-fragment-per-cast` (three dummies, three hits each arm): without
  `520166` 0; with it 1 (3 before); 5 held stay 5. `chronomancer-caverns-of-time-echo-fragment` keeps the one-target
  cast at 1.
- Lot E's `520166 caverns_gain` (1) and `caverns_gain_three` (1) are ok in both prove runs.
- Recorded, not judged: with Clocked In `706076` learned the same cast left 1 fragment and Clocked In `520168` on the
  caster (its own hit-phase row is unchanged). A cast that damages nobody would still gain; no live cast shows that
  case (all 13 damaged at least one target).
- Claims 20 and 36.
