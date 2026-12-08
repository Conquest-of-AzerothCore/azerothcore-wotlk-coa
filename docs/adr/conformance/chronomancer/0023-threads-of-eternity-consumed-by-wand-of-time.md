# 0023. Threads of Eternity: a Wand of Time consumes the Thread for the active Continuum spell's effect

- Status: accepted
- Date: 2026-12-08
- Mentor rulings: M-2-4 (lane F27, diagnosis first), lot A2 fix note fn-a2-4
- Claims: 324-327 (lot A2 numbering; audit rows 327-330)
- Number: provisional (cycle 2 lane LB); the integrator renumbers on a collision

## Context

Threads of Eternity `806209` makes Discordance apply Thread of Eternity `572127` (6000 ms, DurationIndex 32). The
Thread's text reads: "You may consume this debuff with Wand of Time to gain an additional effect based on your active
Continuum Spell. Singularity Core: Triggers 3 instances of Singularity Core damage. Flux Emitter: Explodes on the
enemy, dealing 50% of the damage dealt to all enemies within 8 yds. Paradox Cannon: Increases the damage of your next
Shatter Echo within 6 sec by 25%." Live has no event of any of these ids.

The server `Spell.dbc` (sha256 `4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`) holds one chain
per Continuum spell, each started by a passive "SLS" aura that nothing applies (`807579`, `807628`, `807760`):

- Singularity Core: `572169` triggers `572170` (Singularity Core damage `804437` twice + `572172`); `572172`
  triggers `804437` once and removes `572127` (effect 164): 3 hits of `804437`.
- Flux Emitter: `807628` (aura 354, value 50) -> `572167` (trigger with value) -> `572168` "Flux Emitter Explosion"
  (school damage at the target, area radius index 14 = 8 yd, ignores caster and taken modifiers, cannot crit, and
  removes `572127`).
- Paradox Cannon: `572165` triggers `572166` (caster: aura 108 SPELLMOD_DAMAGE +25 on family 28 word 2 `0x10`,
  which a raw read of the family 28 rows gives for exactly the six Shatter Echo ranks; DurationIndex 32; target:
  removes `572127`).

Nothing in `src/server/coa`, the world SQL or the DBC procs consumed the Thread. The cycle 1 entries that read it
consumed (1 -> 0 with a Continuum spell) were false passes: the fixture `set_aura` only sets the stack count of an
aura that already exists (`CoAGameplayTest.cpp` `set_aura`, `Aura::SetStackAmount` does not refresh the duration),
so the second phase reused the first phase's Thread, which expired 6000 ms after it was set, before the phase-2
Wand of Time (lot A2 run `20261208-172525`, `th-consume-core` step clock: set at 0, read 1 at 4200 ms, phase-2 cast
at 6400 ms). The control without a Continuum spell has no 1700 ms setup wait and read the Thread at 5500 ms.

## Options

- A: cast the three DBC chains from a class hook. Chosen for Flux Emitter and Paradox Cannon. For Singularity Core
  the chain's own `804437` casts proc the wildcard Singularity Core aura (spell_proc row of
  `rev_20261031_95_chronomancer_singularity_core_proc.sql`, done ranged-class spell damage) because they are not
  triggered by an aura and `804437` carries SPELL_ATTR3_NOT_A_PROC (`SpellAuras.cpp`, triggered-spell rule): a run
  measured 7 hits of `804437` (1 proc + 3 instances + 3 procs of the instances) against 4.
- B: for Singularity Core, cast `804437` as many times as `572170` and `572172` name it (3), each as a proc of the
  caster's Singularity Core aura effect, so the aura's self-trigger rule keeps them from proccing it again, then remove
  the Thread as `572172` does. Chosen.
- C: apply the SLS auras with the talent: rejected, they need proc rows (SQL) and the Flux Emitter value is a share
  of the triggering hit that aura 354 does not carry to `572167` here.

## Decision

`chronomancer_threads_of_eternity` (`AscensionChronomancerTime.cpp`), an `AllSpellScript` on `OnSpellHitResult`,
runs on every hit of a Wand of Time rank (chain of `520175`) that did not miss, by a Chronomancer who has Threads of
Eternity `806209`, at a target carrying that caster's `572127`, and acts on the caster's active Continuum spell:

- Singularity Core `804438`: option B.
- Flux Emitter `804435`: `572167` with base points = Wand of Time damage dealt to that target x `807628` Effect[0]
  (50) / 100; the DBC chain deals the explosion.
- Paradox Cannon `806203`: `572165`; the DBC chain applies `572166`.

After any of the three the hook removes the consuming caster's Thread from the struck target only
(`RemoveAurasDueToSpell(572127, caster)`). Effect 164 (`Spell::EffectRemoveAura`) removes the aura of every caster,
and `572168` applies it to every enemy within 8 yd: the class contract turns that effect off on `572168` and `572166`
so the explosion does not strip Threads from other enemies and no caster's Thread but the consumer's is touched
(review of the first commit of this lane). With no Continuum spell the Thread stays. `chronomancer_thread_contracts` gives `572166` one charge, so the next
Shatter Echo spends it ("your next Shatter Echo"), as Fabric of Time `706774` does in the Time contract.

## Consequences

- Regressions (each passed twice): `chronomancer-threads-of-eternity-singularity-core` (without the talent 1 hit of
  `804437` and the Thread stays; with it 4 and the Thread is gone; no Continuum spell: 0 and it stays),
  `chronomancer-threads-of-eternity-flux-emitter` (one `572168` hit on the marked dummy and on dummies 5 yd from it,
  none at 12 yd; amount 0.5 of the Wand of Time damage), `chronomancer-threads-of-eternity-paradox-cannon` (buff with
  one charge, Shatter Echo damage-done factor x1.25, spent by the next Shatter Echo while over 3000 ms remain, x1.00
  after; an unused buff ends 6 s after it was applied).
- Class file: the five `572127` entries remove the caster's Thread before setting a fresh one in each phase;
  `th_core_hits` reads 5 (1 + 4) and the consume entries now measure a consumption.
- Scoping regressions: in the Flux Emitter scenario a second Chronomancer's Thread on one enemy 5 yd away and the
  caster's own Thread on another stay after the explosion. Observed: a second Chronomancer's Thread set on the same
  target replaces the first caster's (one Thread per target in this engine), so a same-target arm cannot exist.
- Reversible by removing the two scripts.
