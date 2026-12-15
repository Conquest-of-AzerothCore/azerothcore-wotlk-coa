# 0056. Pyromancer Explode returns to the bar before the Echo ranks are forgotten

- Status: accepted
- Date: 2026-12-15
- Issue: #7120 (regression found while verifying #14471)

## Context

While Echo of Nozdormu's conversion aura 520937 is active, the class swaps Explode 800792 on the action bar for the
highest known Echo rank; when the aura goes, `Refresh` forgets the Echo ranks and `SyncActionBars` swaps the buttons
back to Explode (#7120, `scenarios/pyromancer-echo-hides-explode-7120.json`).

Since #11283 (2026-11-05) `Player::removeSpell` also deletes every action button that holds the forgotten spell.
`Refresh` forgot the Echo ranks before it called `SyncActionBars`, so the buttons were already gone when the swap
looked for them: leaving the Draconic specialization emptied the Explode button. The scenario of #7120 read button 21
as 0 where it expects 800792 (run of 2026-12-15 on this branch; the failing step and the code it exercises are the
same on `origin/main`).

## Options

- Call `SyncActionBars` before the Echo ranks are forgotten.
- Keep the order and put Explode back after `removeSpell` from a saved copy of the buttons.
- No change: contradicts the behaviour fixed for #7120.

## Decision

The first option: `Refresh` calls `SyncActionBars` before it forgets the Echo ranks. The swap depends only on the
conversion aura, so with the aura present nothing changes, and without it the buttons hold Explode again before
`removeSpell` looks for Echo buttons.

Regression: the existing `scenarios/pyromancer-echo-hides-explode-7120.json` ("The bar returns to ordinary Explode
without the conversion").

## Consequences

- No class entry changes.
- No engine file, no SQL and no other class.
