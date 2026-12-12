# 0003. Arm of Thorim scales with the Static held at cast start

- Status: accepted
- Date: 2026-12-07
- Owner ruling: Q-sb-4 B (2026-12-07)

## Context

Arm of Thorim (801847, ranks 501433-501437 and 567518-567520) ends its tooltip with "Damage and cast time increased
based on Static level." No DBC field carries either amount: Static 803102's three spell modifiers (aura 107 op 3, aura
108 op 18, aura 108 op 0) do not match Arm of Thorim's family flags, `CastingTimeIndex` 4 is a fixed cast time, and no
server code scaled the hit or the cast time, so the server cast in a flat 1.0 s with a flat hit at Static 1, 50 and 100.
Live combat logs (SPELL_CAST_START to SPELL_DAMAGE) show the direction: cast delays from about 1.25 s up to a ceiling
of about 3.0 s, and a non-critical median about 12% higher at 3.0 s than at 1.5 s. Static is not logged and haste is
unknown, so no log gives a cast time or a damage per Static. Superconductor's text ("an additional 1% per Static
depleted") confirms that a base scaling exists.

## Options

- Leave both constant until a source states the amounts: the tooltip clause stays unmet.
- Owner choice B: cast time 1.0 s + 0.02 s per Static (3.0 s at 100) and damage x (1 + 0.12 x Static / 100), with the
  Static read once at cast start.

## Decision

Option B, chosen by the owner. These amounts are a log-read hypothesis the owner selected, not values read from a DBC
field, a tooltip number or an official source; a later source that states the amounts replaces them.

`AscensionStormbringerLightning.cpp` (`stormbringer_arm_of_thorim_static`) reads the Static stacks when a Stormbringer
player prepares a non-triggered Arm of Thorim cast, adds 20 ms of flat casting time per Static to that cast only (a
spell modifier owned by the Static aura and removed once the cast time is computed, when the cast fails its checks,
when Static is removed, or by an event 1 ms after the prepare if that prepare still owns it, which covers a prepare
refused before the cast time is computed, such as a cast while moving), and multiplies the landed damage by 1 + 0.12 x Static / 100 for that cast.

## Consequences

- Cast time at Static 1 / 50 / 100 is 1020 / 2000 / 3000 ms before haste; damage gains 0.12 % / 6 % / 12 %.
- Scenario `stormbringer-arm-of-thorim-static-scaling` reads the cast time and the landed-hit ratio at Static 1, 50
  and 100. Class file entries `567520 static_1_100` and `567520 static_1_50` measure the hit ratio (1.11866 and
  1.05873).
- Scenarios that cast Arm of Thorim with a large Static pool and then cast again after a short fixed wait must allow
  for the longer cast: `stormbringer-fix-on-cast-proc-cooldowns-evergale` now casts it with 1 Static.
- A refused prepare leaves no modifier behind: `stormbringer-arm-of-thorim-static-scaling` casts while moving at
  Static 100, is refused (51) and then reads a 1000 ms cast time.
- Superconductor (705646) still multiplies the same hit by its own per-Static term; both apply.
