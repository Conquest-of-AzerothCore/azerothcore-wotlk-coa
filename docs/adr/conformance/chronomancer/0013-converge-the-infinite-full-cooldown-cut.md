# 0013. Converge the Infinite cuts Fortify Timeline's cooldown by a share of its full cooldown

- Status: accepted
- Date: 2026-12-08
- Renumbered: 0007 -> 0013 at integration (lane FB wrote it as 0007; commit 401cb1a406 cites it as ADR 0007)
- Mentor rulings: M-1e-3 H2-4 (confirmed defect, lane F16), M-1b-3 (card Q-ch-2)
- Owner ruling: Q-ch-2 = B (2026-12-08): Converge the Infinite and The Bieko Effect cut a share of the full
  cooldown; Infinite Power keeps "remaining"

## Context

Converge the Infinite `520840` (granted by the passive `520045` when Fortify Timeline is cast) says: "Your next
Correct the Mistake has a 1 sec increased cast time, but heals for 30% more and is guaranteed to critically strike.
Successfully healing an ally in this way reduces the cooldown of Fortify Timeline by `$520931s1`%." Server
`Spell.dbc` (sha256 `4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`): `520931` effect 0 is effect
192, BasePoints 7 + 1 = 8, MiscValue `804491` (Fortify Timeline rank 1; RecoveryTime and CategoryRecoveryTime 60000,
the same on ranks 2 to 5, `807455` to `807458`).

In the DBC `520931` is triggered only by `520930` (rank label "SLS", a 10 s aura 42 on the caster); no code or SQL
names `520930` or `520931`, so the server cut nothing: lot H2 read the uncut cooldown in every arm (54385 ms at the
start, 26385 ms at half time, 1 and 3 allies; b8, b9). Live applies `520930` with `520840` every time (148 / 148
applications, 88 in the six distinct logs 98, 99, 183, 192, 193, 260) and removes them together; `520931` is an
unlogged instant, so the size of the cut is not readable on live.

The text does not say of what the 8 % is. The owner answered card Q-ch-2 with B: a share of the full cooldown. The
engine's effect 192 (`Spell::EffectAscensionModifyCooldownPct`) takes the percentage of the remaining time, so it
cannot carry this answer.

## Options

- Apply `520930` and add a `spell_proc` row for it. Not chosen: SQL, and effect 192 would cut the remaining time.
- Cast `520931` from the class hook (the mentor's M-1e shape before the owner's answer). Not chosen: effect 192 gives
  "remaining".
- Cut the full-cooldown share in class code, reading the percentage and the target spell from `520931` and the full
  cooldown from the target spell's DBC record. Chosen.

## Decision

- `chronomancer_converge_the_infinite` marks, in `ALLSPELLHOOK_ON_BEFORE_EFFECTS`, a non-triggered Correct the
  Mistake cast whose spell modifiers include the `520840` aura (`Spell::m_appliedMods`: the cast that spends the
  buff, its charge dropped by `Player::RemoveSpellMods` when the cast finishes).
- For each unit such a cast lands on (`ALLSPELLHOOK_ON_HIT_RESULT`, no miss), it cuts
  `520931` effect 0 % (8) of `SpellInfo::GetRecoveryTime()` of `520931`'s MiscValue spell (60000 ms, so 4800 ms)
  from the remaining cooldown of that spell's rank chain (`ModifyAscensionCooldown`). Nothing happens when no rank is
  on cooldown; a cut larger than the remaining time ends the cooldown.
- The caster's own heal counts: the mentor's reading (live's carrier is a proc aura on the caster, and a self-heal is
  a heal done); not measurable on live. A unit counts when the heal lands, overheal included, as a heal-done proc on
  that carrier would.

## Consequences

- Regression `chronomancer-converge-the-infinite-full-cooldown-cut` (cooldown read 4.5 s after the cast against a
  snapshot just before it): no passive -4512 ms and an unbuffed cast -4512 ms (no cut); caster + 1 ally -14112
  (-4512 - 9600); caster + 3 allies -23718 at the start and at half time (-4518 - 19200); the buff is spent.
- Lot H2's `520840 cut_{start,half}_{1,3}` entries expected `remaining x 0.92^k`; under Q-ch-2 = B the expectation is
  `remaining - k x 4800` (k = units healed, caster included). Their half-time arms cast after the 10 s buff expired.
- Claim 33.
