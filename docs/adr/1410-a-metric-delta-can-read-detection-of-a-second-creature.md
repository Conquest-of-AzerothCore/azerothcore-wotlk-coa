# 1410. A metric delta can read detection of a second creature

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, batch 3 item 3 (lot B gap G-7, claims 310 and 186); shared tool change under O-12
- Extends: ADR 0582 (`metric_delta` option modules)

## Context

Deathstalker 804054: "While stalking an enemy, you are able to see all nearby stealthed enemies." 807775 Effect[1] aura
228 `SPELL_AURA_DETECT_STEALTH` (misc 0) has no immediate effect (SpellAuraEffects.cpp:298); it acts in
`WorldObject::CanDetectStealthOf` (Object.cpp:2097), so lot B's `stealth_detection` read was an incorrect test (5 and
5). The right read is the harness `can_detect` (Unit::CanSeeOrDetect) of a stealthed creature that is not the
Deathstalker target: `SpellInfo::CheckTarget` refuses an undetected target, and inside combat reach anything is seen
(Object.cpp:2085). `metric_delta` had one dummy. Apparition 705389's "reduces the chance for enemies to see you while
stealthed" (claim 186) needs the reverse read: a creature's detection of the stealthed caster. No C++ change is needed.

## Options

- The `detection` kind: it hides and reveals its dummy with aura fixtures, with no real cast and no caster-side state.
- Opt-in `lurker` on `metric_delta`: a second creature, its own auras, and the reading's observer stated.

## Decision

`metric_delta` takes `lurker` (`{"distance", "observer", "auras"?, "entry"?}`). A second stationary creature `lurker`
stands `distance` yards along x (above 0, at most 100), sets its auras on itself at the start of each phase, and the
reading is `can_detect`: of the lurker by the caster (`observer: "caster"`), or of the caster by the lurker, spawned
facing it (`observer: "lurker"`). Refused when the reading does not match the observer or with `attack_swings`. The
judge is unchanged.

## Consequences

- Tests (`metric_delta_options/test_lurker.py`, `LurkerTests`): both observer shapes, the lurker auras before each
  reading, no lurker without the field, refusals.
- Finished-class entries do not set the field; their generation and snapshot digests do not move.
- Claim 186: Underwalk 800797's stealth amount is 5 + 8 per level above 2, so a lurker of equal level without a
  detection aura misses the Underwalk caster beyond combat reach in both arms; the entry needs a stated detection aura
  on the lurker and a distance between the two arms' ranges.
- Not runtime-confirmed: no exploratory run (no build).
- Documented in `apps/coa-gameplay-test/conformance/docs/metric_delta_options/lurker.md`.
