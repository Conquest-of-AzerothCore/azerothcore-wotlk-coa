# 0006. Continuum extensions stop at the aura's maximum duration

- Status: accepted
- Date: 2026-12-08
- Mentor rulings: M-1c-2 (confirmed defect, lane F6, no owner card)

## Context

Time Is A Circle `806206` says "Continuum spells cannot be extended beyond their maximum duration." and Cheating
Time `524945` "Cannot be extended beyond maximum duration." (server `Spell.dbc`, sha256
`4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`).

- Time Is A Circle triggers Wand Master `524962` on each Wand of Time cast (cast-phase `spell_proc` row): three effects
  177 `SPELL_EFFECT_ASCENSION_MODIFY_AURA_DURATION`, +3000 ms on Paradox Cannon `806203`, Flux Emitter `804435` and
  Aether Compression `804436`. The class script `spell_ascension_time_is_a_circle` adds Singularity Core `804438`
  with the same value. The engine handler (`Spell::EffectAscensionModifyAuraDuration`) and the class script added to
  the remaining time without a cap.
- Cheating Time triggers `524944` on each Shatter Echo cast: one effect 173 `SPELL_EFFECT_ASCENSION_REFRESH_AURA`
  with MiscValue `804435` and MiscValueB 1 (+4000 ms). The engine handler (`Spell::EffectAscensionRefreshAura`)
  raised the aura's maximum when the sum exceeded it. `524944` has no script binding.

Lot E read 10988 ms after one Wand of Time and 10632 ms after one Shatter Echo on a Flux Emitter cast with one Echo
Fragment (maximum 10000 ms).

Live, Time Is A Circle (mentor M-1c-2; Flux Emitter: 133 applications, logs 60 83 111 112 115 183 225 226 227 260
269; Singularity Core: 98 applications, logs 20 60 83 111 115 183 225 226 227 260 269): every player with data fits
base 5 s + 6 s per fragment, Wand of Time +3 s, remaining = min(started duration, remaining + 3 s).

| Segments | Fit the clamped model (0.4 s) | Fit the uncapped model | Other |
|---|---|---|---|
| Cap never binds | 45 (26 Flux, 19 Singularity) | same | 15 end early, 3 outlive by 0.4 s |
| Cap would bind | 24 (14 Flux, 10 Singularity) | 0 | 13 end early, 1 between |

The cap is the duration the aura started with (1 fragment: 18.53 s seen, 18.49 clamped, 20.0 uncapped; 4 fragments:
48.50 s seen twice, 48.37 / 48.46 clamped, 50.0 uncapped). A refused extension fits neither (17.0 s). Cheating Time:
no logged player shows the talent; its explicit text is the basis
([G-44](../../../coa/class-conformance-rulings.md)).

## Options

- Clamp in the engine handlers of effects 173 and 177. Rejected: effect 177 is used by six other classes' files and
  the change belongs to this class.
- A script binding for `524944`. Rejected for this change: it needs a new `pending_db_world` file, not authorised.
- Clamp in the class files. Chosen.

## Decision

- `ExtendContinuum` (`AscensionChronomancerTime.cpp`) sets remaining = min(remaining + extension, the running aura's
  maximum duration) and never changes the maximum; it finds the aura as the engine handlers did (own aura first).
- `spell_ascension_time_is_a_circle`, already bound to `524962`, handles its three effect 177 slots: it prevents the
  engine handler and extends the slot's aura through `ExtendContinuum`; slot 0 also extends Singularity Core for a
  Chronomancer, as before.
- The class contract turns `524944` effect 0 into `SPELL_EFFECT_DUMMY`; `chronomancer_time_casts::OnSpellCast`
  extends that effect's MiscValue aura by the spell's effect value (`Spell::CalculateSpellDamage`) through
  `ExtendContinuum`. The cast hook runs at the end of `Spell::_cast`, after the triggered cast's effects.

## Consequences

- Regression `chronomancer-continuum-extension-maximum-duration` (Flux Emitter with one fragment): Wand of Time at
  about 8000 ms stops at the starting duration (uncapped 10700 300 ms later), at about 5000 ms adds the full 3000 ms;
  Shatter Echo at about 6500 ms stops at the starting duration and a second one 3000 ms later still does (the
  maximum was not raised), at about 4000 ms it adds the full 4000 ms; one capped Wand of Time arm on Singularity Core
  and on Aether Compression, read against their own starting duration.
- Lot E's `806206 extension_cap` and `524945 extension_cap` read 9694 ms (ok, [9000, 10000]) in both prove runs.
- The existing extension scenarios (#1979, #11228 and the Time Is A Circle one) still see a positive extension below
  the cap.
- Paradox Cannon is periodic: the number of its fragment gains after a capped extension is not judged here.
- Claims 68 and 320.
