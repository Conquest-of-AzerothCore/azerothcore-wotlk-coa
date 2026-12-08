# 0008. Aeon of Protection keeps the DBC level term

- Status: accepted
- Date: 2026-12-08
- Supersedes: [0005](0005-aeon-of-protection-absorb-without-level-term.md)
- Mentor rulings: M-1e-1 (already works, F7 withdrawn, no owner card)

## Context

Aeon of Protection `806292` (server `Spell.dbc`, sha256
`4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`) says Epoch "applies a damage absorption shield
equal to 50% of the amount healed". `ApplyEpochAeon` casts Protection `560374` with floor(heal x 50 / 100) as its
base point, and `SpellEffectInfo::CalcValue` adds the record's level term (EffectRealPointsPerLevel[0] 1.0,
SpellLevel 1): the shield is floor(heal / 2) + 59 at level 60. The buff's own tooltip reads "Absorbs $W1 damage",
the computed amount.

ADR 0005 zeroed the term on the premise that live logs could not show the shield amount (M-1c-4). They can: the
hit that breaks a shield carries the whole shield in its absorbed field, logged in the millisecond after the
`SPELL_AURA_REMOVED` line. The mentor's re-read (M-1e-1) of the 13 logs with `560374`, pairing each Protection with
the Epoch `504575` heal of the same caster on the same target and keeping single-hit breaks:

| Live read | Breaks |
|---|---|
| absorbed = floor(H / 2) + 59 | 46 (45 distinct heals 793-2940, 36 non-critical and 10 critical) |
| absorbed = floor(H / 2) | 0 |
| absorbed = floor(H / 2) + 58 or + 60 | 0 |

The 46 exact reads come from log 98 (21) and log 99 (10) of 2026-08-09 and logs 192 (5) and 193 (10) of
2026-08-19; overhealing heals are among them (the Aeon reads the heal with its overheal, as the server does). Nine
breaks of log 98 read + 90 or + 91 and are not explained; log 260 (2026-08-29, lower or scaled heals) has no break
at + 59 nor at 0. The + 59 was read at level 60 only: "level - 1" is the DBC's reading, not a live measurement at a
second level.

The server before ADR 0005, and #14820 (b23482d4b7) which pinned the + 59, match live.

## Options

- Zero `RealPointsPerLevel` of `560374` effect 0 (ADR 0005). Rejected: live reads + 59 on every clean break and
  never the plain half; live wins over the text.
- Keep the DBC level term. Chosen.

## Decision

The `RealPointsPerLevel = 0.0f` line of ADR 0005 is reverted in `ApplyTimeContracts`; Protection keeps the DBC
term. The #14820 bounds of `chronomancer-aeon-of-protection-no-stacking` come back with it.

## Consequences

- Regression `chronomancer-aeon-of-protection-absorb-half-heal` pins the delivered rule: forced critical Epoch heals
  in [1195, 1263] on a damaged ally (two casts) and a full-health ally, Protection ratio_to the gross heal in
  [0.5455, 0.5498] (floor(H / 2) + 58 .. + 60 over that heal range); a plain 50 % reads at most 0.5004.
- Claim 337 is delivered as live: `aura_amount` of `560374` = floor(gross heal / 2) + 59 at level 60. The Aeon's
  text omits the term the buff's tooltip shows; the text is aligned at class end (status 2, text-align).
- ADR 0005 stays in the tree as superseded.
