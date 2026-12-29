# 0058. Pyromancer Aspect of Time uses Ascension Live's three-secondary-aura pool

- Status: accepted
- Date: 2026-12-19
- Revises: [0050](0050-pyromancer-aspect-of-time-copies-flames-of-neltharion-with-504751.md)

## Context

`Spell.dbc` (`/srv/coa/server-data/dbc`) defines four `Aspect of Time` proc auras for Echo of Nozdormu (`504750`
plus `504752`, `505192`, `505337`, each `33%` chance for `45%` damage with `503864`) and four for Flames of
Neltharion (`504753` at `40%` plus `505193`, `505338`, `506633` at `45%` with `504751`).

The previous implementation (retained in ADR 0050) modeled the cap of 3 additional triggers as a single serial
geometric chain (`0.45 + 0.45^2 + 0.45^3 + 0.45^4 = 0.7846` when every roll passes, expected `0.487` copies per
unblessed Echo).

Server logs averaged `0.74` `503864` copies per Echo (`33.0%` of Echo damage). Archived Ascension Live logs averaged
`2.23` copies per Echo (`53.4%` of Echo damage) and show simultaneous parallel secondary procs on the same
millisecond (`7228 -> 3252 -> [1463, 1463, 1463]` = `0.45 + 3 * 0.45^2 = 1.0575` under Aspect's Blessing, and
`7029 -> 3163 -> [1707, 1565] -> 774` when one secondary proc fails at copy 1 and fires on copy 2).

## Options

- Keep the serial geometric chain from ADR 0050: matches a literal serial reading of "up to 3 additional times"
  but under-delivers Draconic Aspect of Time damage compared to Ascension Live and the four-aura DBC structure.
- Model the three secondary auras as a per-chain shared pool (`AspectPool{remaining = 3, inFlight = 1}`): the first
  copy (`503864` or `504751`) creates a pool identified by `chainId` (bounded at 64 active entries in
  `PyromancerState::aspectPools`). When any copy belonging to `chainId` hits, it decrements `inFlight`, rolls
  `Chance(player, 504750)` independently once per `remaining` entry, spawns that many `45%` copies of itself, and
  moves them from `remaining` to `inFlight`. The pool is erased when `!remaining || !inFlight`.

## Decision

The second option. Keep ADR 0050's per-spell copy selection (`504751` for Flames of Neltharion, `503864` for Echo
of Nozdormu), and replace the serial depth counter with the shared 3-secondary-aura pool. Direct `503864` casts
with `chainId == 0` still trigger `707479` (Lifebringer's Blessing) and `520770` (Aspect of Eternity).

Regressions: `scenarios/pyromancer-aspect-of-time-chain-13732.json` and
`scenarios/pyromancer-aspect-of-time-flames-copy-15198.json` update their forced-100% total damage ratio from
`0.785` to `1.0575` (`1.03..1.08`) while keeping the 4-copy cap and cross-spell separation assertions.

## Consequences

- Each Aspect of Time chain still produces at most 4 total copies (1 initial + 3 secondary) and now reproduces live's
  parallel secondary procs (`1.0575x` at 100% roll, `0.8147` expected copies per unblessed Flames/Echo cast).
- `pyromancer.json` `504750 rate_neltharion` updates its pooled `events / (572622 + 504751 hits)` expectation from
  `33%` to `44.89%` (`0.814701 / 1.814701`) and its class snapshot digest is updated.
- No engine file and no SQL change.
