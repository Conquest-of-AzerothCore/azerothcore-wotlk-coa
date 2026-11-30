# Lurker (`metric_delta` `lurker`, ADR 1410, provisional)

`lurker` is `{"distance": yards, "observer": "caster" | "lurker", "auras"?: [[spell, stacks], ...], "entry"?: id}`. It
adds a second stationary creature, `lurker` (the dummy's entry unless `entry` is given), `distance` yards along x from
the caster (above 0, at most 100). At the start of each phase the lurker sets each aura on itself (harness `set_aura`
with the lurker as target and no caster). The reading is `can_detect` (`Unit::CanSeeOrDetect`):

- `observer: "caster"`: the caster's detection of the lurker (`measure_actor` caster, `fields` `{"target":
  "lurker"}`), for a detection granted to the caster;
- `observer: "lurker"`: the lurker, spawned facing the caster (`face_caster`), detects the caster (`measure_actor`
  lurker, `fields` `{"target": "caster"}`), for a stealth level of the caster.

`WorldObject::CanDetectStealthOf` (Object.cpp:2085-2097) sees anything inside the observer's combat reach, then needs
the target in the observer's front half, then detects every stealth type for which the observer has
`SPELL_AURA_DETECT_STEALTH` (228) with that misc value, else compares detection and stealth values over distance. The
lurker therefore stands beyond combat reach, on +x where the caster faces its dummy. Refused with `attack_swings` or a
reading that does not match the observer. Absent, the scenario is unchanged.

Named points: `phase_steps` (lurker auras), `fixtures` (lurker creature, contract sentence), `model`.

Reaper: Deathstalker 804054 "While stalking an enemy, you are able to see all nearby stealthed enemies." (claim 310,
lot B gap G-7): 807775 Effect[1] aura 228 misc 0 acts in `CanDetectStealthOf`, not in `m_stealthDetect`, so the read is
the caster's `can_detect` of a stealthed lurker separate from the Deathstalker target (SpellInfo::CheckTarget refuses an
undetected target). Apparition 705389's stealth clause (claim 186) is the `lurker` observer shape; Underwalk 800797's
stealth amount is 5 + 8 per level above 2 (Effect[1] aura 16), so at equal levels a lurker without a detection aura
already misses the Underwalk caster beyond its combat reach in both arms: the entry gives the lurker a stated detection
aura (aura 17) and a distance between the two arms' ranges.
