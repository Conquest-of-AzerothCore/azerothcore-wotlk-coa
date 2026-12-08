# 0003. Paradox Cannon generates an Echo Fragment every 2.5 seconds

- Status: accepted
- Date: 2026-12-08

## Context

Paradox Cannon `806203` reads "Generate 1 Echo Fragment every `$t1` sec for `$d`, plus an additional
`$/1000;804455s2` sec per Echo Fragment consumed." Its effect 0 is a periodic trigger aura (aura 23) of Echo Fragment
`804455`. `ApplyAscensionClassMechanics19To25` in `src/server/coa/AscensionClassMechanics19To25.cpp` replaced the
DBC amplitude 2500 of that effect by `PARADOX_CANNON_PERIOD_MS = 3000` (line 32 and the `806203` block at lines 78-88
at the fix base `09d0f11efb`). The block is guarded by the spell id and returns, so no other spell is reached; it is
the one change outside the class's own `AscensionChronomancer*` files, accepted for this fix (mentor approval M-1-2c).

History of those lines:

- `3000` was introduced by `d077a19a6f` (2026-09-07) with the comment "The native trigger already grants one
  fragment. Only its copied 2.5-second interval disagrees with the live 3-second text." The commit cites no issue
  and no owner ruling.
- The comment was removed by `dbbced9b62` (#4650, a comment purge). No later commit gives a reason for 3 seconds.

Origin of the "3-second text": the fan snapshots `bindmysoul/talents.normalized.json` (fetched 2026-07-22) and
`sidekick/data.js` read "every 3 sec for 5 seconds". The other snapshot, `coabuildhub/spells_master_index.json`,
reads "every 2.5 sec".

Later live data all says 2.5 seconds:

- The last live `Spell.dbc` (patch-T, build stamp 2026-09-03, sha256 `6477d618f7b9...`) and the server set
  (`/srv/coa/server-data/dbc/Spell.dbc`, sha256 `4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`)
  give `EffectAmplitude[0]` 2500 and the Description token "every `$t1` sec".
- Live combat logs dated 2026-08-02, 2026-08-17 and 2026-08-23, all after the snapshot, hold 4 applications of
  Paradox Cannon; their Echo Fragment gains fall at 2.5, 5.0, 7.5 ... 22.5 s and none in a 3-second series.

## Options

- Keep 3000: follows a fan tooltip that the later live DBC and live logs contradict.
- Use the DBC amplitude 2500: matches the tooltip `$t1`, the last live DBC and the live logs.

## Decision

The `806203` block keeps its record check (family 28, effect 0 a periodic trigger aura of `804455`, amplitude 2500)
and no longer changes the amplitude; `PARADOX_CANNON_PERIOD_MS` is removed. A record that fails the check is still
logged and left untouched.

The rule is G-44 (live, then DBC, then tooltip) and the owner rule that the latest live wins in a reversal; this
reverses the September choice. Approvals: M-1-2c (fix under G-37) and M-1b-4 (history gate passed).

## Consequences

- With one Echo Fragment consumed, Paradox Cannon lasts 10 s and gives four Echo Fragments (ticks at 2.5, 5.0, 7.5
  and 10.0 s) instead of three. The regression `scenarios/chronomancer-paradox-cannon-period.json` times each gain
  by Paradox Cannon's remaining duration.
- The four existing scenarios that cast `806203` do not depend on its period.
