# 0012. Darkrend Scythe stacks without refreshing

- Status: accepted (mentor batch M-r5-7, 2026-11-30)
- Date: 2026-11-30

## Context

Darkrend Scythe `805205` (claim 346): "Damage dealt by Doomrend and Crow's Harvest now applies a bleed ... stacking
$704256u times. Additional applications do not refresh the duration." The bleed `704256` (StackAmount 5,
DurationIndex 1 = 10000 ms, periodic damage every 2000 ms) is triggered by the `805205` proc
(`rev_20260917_70_reaper_darkrend_scythe_proc.sql`). The stock proc cast reaches `Aura::ModStackAmount`, whose
`RefreshTimers` resets the duration: lot A prove-12 read 3 stacks still up 10.6 s after the first of three
applications 2 s apart. Live (`coa-history` raw lines, logs 2026-08-16 and 2026-08-30): 527 bleeds with two or more
applications end about 10 s after the first application, 0-9 s after the last.

## Options

- Change the stock stacking path (a core file shared by every class).
- A Reaper proc handler that adds the stack itself through `Aura::SetStackAmount`, which keeps duration and timers
  (ADR 0006, Painmail).

## Decision

`aura_ascension_reaper_darkrend_scythe` (`AscensionReaperSecondary.cpp`), bound to `805205` by
`rev_20261130_95_reaper_darkrend_scythe_no_refresh.sql`, replaces the proc's default cast: when the victim already
carries the caster's `704256`, it gains one stack (up to its maximum) through `SetStackAmount`; otherwise the bleed is
cast as before, with the proc aura as its triggering effect.

## Consequences

- The bleed ends 10 s after its first application; later Doomrend or Crow's Harvest hits only add stacks, and the
  periodic amount follows the stack count.
- The owner trust order of 2026-11-30 puts live first: the live logs show no refresh, as the tooltip says.
- Regressions: class file entries `805205 behaviour_metric_delta first_expiry` and `no_refresh`, and
  `scenarios/reaper-darkrend-scythe-no-refresh.json` (single application control; applications at 0, +2, +4 s; a
  Doomrend arm; 3-stack amount against 1-stack amount).
- Counted pair (fix lane 4 `prove-01`, server `433de454bc62+`, runs `20261130-140644` / `20261130-140717`): first_expiry
  and no_refresh ok in both runs. Catalog pair `20261130-140520` / `20261130-140601` PASSED: 1 stack and 9491 ms left at
  +0.5 s, gone by +10.6 s; 3 stacks with 5464 ms left at +4.5 s (a refresh leaves 9500), 3 at +9.4 s, 0 at +10.6 s;
  amount ratio 3.0545 (168 / 55, band 2.946-3.055 from the 55..56 per-stack amount); Doomrend: 2 stacks, 7476 ms left at
  +2.5 s.
- A first catalog run used the band 2.947-3.054 (the unscaled 56..57 roll) and failed on that label at 3.0545; the
  band was corrected from the scaled roll and the pair rerun.
