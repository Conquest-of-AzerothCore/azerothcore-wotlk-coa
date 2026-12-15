# 0023. Owner rulings: pet, Lithic Lance, Primal Rush and Mend Animal Spirit scaling

- Status: accepted (owner rulings 2026-12-12, 2026-12-13 and 2026-12-15; provisional number, numbered at merge)
- Date: 2026-12-15

## Context

The Primalist builds Strength and melee attack power, and several of its spells did not scale with it:

- The tamed pet wears Hunter Pet Scaling 01 (34902). Its attack power and spell power amounts read 22% and 12.87% of
  the owner's ranged attack power, which a Primalist barely has (Agility - 10), so the pet hardly scaled.
- Lithic Lance 681251, Primal Rush 500696-502724 and Mend Animal Spirit 570335 had no attack power term, and Mend
  Animal Spirit had no spell power term either (`EffectBonusMultiplier` 0, no `spell_bonus_data` row).

## Decision

These values are the owner's balance rulings, not values from DBC or tooltips:

- Pet (`spell_hun_generic_scaling`, Primalist owner only): 57% of the owner's melee attack power as attack power and
  14.7% of it as spell power. Hunters keep the stock formulas. Pet abilities keep using the pet's own attack power.
  The first ruling (2026-12-12) was 26.4%, the hunter's 22% plus the 20% more ranged attack power a hunter has than
  an equivalent melee class; see "Original CoA comparison" below for the 2026-12-15 refit.
- Pet basic attacks (every rank of Claw 16827, Bite 17253 and Smack 49966; Primalist owner only): 23.3% of the pet's
  attack power instead of the stock 7%. `spell_bonus_data` keeps 0.07 for hunter pets and
  `AscensionPrimalistTalents.cpp` adds the other 0.163 to the effect base value.
- Pet family abilities (Primalist owner only, every rank): each keeps the strength it has relative to Bite for hunter
  pets. No original-server data exists for them, so this is the owner's rule, not a fit.
  - On 7% pet attack power (Gore, Swipe, Savage Rend, Ravage, Snatch, Monstrous Bite, Demoralizing Screech,
    Thunderstomp): 23.3%, like Bite. Rake's 1.75% per hit and per tick becomes 5.83%.
  - On pet spell power (Lightning, Fire, Froststorm and Lava Breath, Acid Spit, Sonic Blast, Sting, Stampede, Nether
    Shock, Tendon Rip, Spirit Strike, Venom Web Spray, Spore Cloud, Poison Spit, Scorpid Poison): stock hunter pets
    pair 33.3% of pet spell power with Bite's 7% of pet attack power, so they gain 0.7 x their stock spell power
    coefficient as pet attack power (direct 33.3% -> 23.3%, Poison Spit ticks 6.7% -> 4.69%). Their stock spell
    power term stays.
  - Savage Rend's bleed has no stock scaling. Its three ticks have the same base total as the hit (rank 4: 6-8 per
    tick against an 18-24 hit), and in game it ticked for about 10, so the owner gave it the hit's 23.3% split over
    the ticks: 7.77% pet attack power per tick.
  - Pin's tick has no stock scaling and stays unscaled. Abilities that deal no damage are untouched.
- Torn to Shreds 560313: every tick deals the tooltip amount (`$560313m1*$<scalingbp>+$AP*0.045`), so
  `ap_dot_bonus` 0.045 per tick. Before, the tooltip's "over 12 sec" was read as the total and split over the four
  ticks (`AscensionPrimalistTorn.cpp`, `ap_dot_bonus` 0.01125), which dealt a quarter of the original server's damage.
- Lithic Lance 681251: 1.8 Nature SP plus 0.178 AP.
- Primal Rush 500696 (served to its rank chain through `spell_ranks`): 0.128 SP and 0.089 AP.
- Mend Animal Spirit 570335: 109% SP and 81% AP over the whole five-tick heal, so 0.218 SP and 0.162 AP per tick.
  The owner kept it this low so that a pet still needs about two casts to heal to full as gear improves.

Left unchanged until a whole-team review: Geode, Seismic Wave, Earth's Embrace (SP only) and the rank-to-rank jumps.

## Original CoA comparison (2026-12-15)

The owner compared a Details! breakdown of a Primalist on the original CoA server (1197 attack power unbuffed,
about 46 s on a training dummy) with their own character on this server (1271 attack power buffed, pet attack power
681; 1031 and 610 unbuffed):

| | Original CoA | This server before |
|---|---|---|
| Torn to Shreds 560313 per tick | 756 (623-842, 24 ticks) | 171 (51 ticks); 205 over 85 ticks in an earlier log |
| Primal Shred bleed, normal hit | 199 | about the same (owner's observation) |
| Pet melee, normal hit | about 211 (230 average, 9.1% critical) | 157 (170 average, 8.1% critical) |
| Bite, normal hit | about 237 (271 average, 14.3% critical) | 80 (70-93) |

- Torn to Shreds and Primal Shred are both bleeds, so armor and the dummy's damage-taken debuffs cancel in their
  ratio: 3.8 on the original server against about 1 here, the four ticks the old split divided by.
- Pet melee is the pet's weapon (level 60: 45-75, average 60) plus attack power / 14 x 2.0 s, times 1.3125 for the
  happy pet (+25%, white melee only) and the Bear/Boar Tamed Pet Passive 17208 (+5%, all damage). The owner's
  unbuffed boar (pet attack power 610, sheet 173-213) hit this server's Dynamic Training Dummy for 151 on average
  across 123 normal hits: (60 + 610 / 7) x 1.3125 = 193, so the dummy keeps 0.782.
- The same model gives Bite rank 8 (17261, 43-59, 7% attack power, no happiness bonus) (51.5 + 0.07 x 681) x 1.05 x
  0.782 = 81 against the 80 measured, so it explains both of this server's observations.
- Assuming the original server's dummy kept the same 0.782 and its pet was also happy, its 211 melee needs
  211 / (1.3125 x 0.782) = 205.6 = 60 + attack power / 7, so about 1019 pet attack power. The pet's own part is
  610 - 26.4% x 1031 = 338, so the owner share is (1019 - 338) / 1197 = 57%.
- At 1019 pet attack power, its Bite 237 needs (51.5 + c x 1019) x 1.05 x 0.782 = 237, so c = 0.233. Bite / melee is
  1.12 on the original server and 219 / 197 = 1.11 here after the change at the owner's 1031 attack power; that
  ratio does not depend on the dummy.
- A first fit (59% and 0.175, same day) assumed the dummy reduced nothing; the unbuffed measurements replaced it.
- The numbers come from one log per server, so they are the owner's ruling, not measured parameters.

## Consequences

- SQL: `rev_1797107633881583400.sql` (`spell_bonus_data` 681251, 500696, 570335) and `rev_1797328900789902700.sql`
  (560313). C++: `spell_hunter.cpp` (pet), `AscensionPrimalistTalents.cpp` (pet abilities table);
  `AscensionPrimalistTorn.cpp` removed.
- Scenarios: `primalist-pet-ability-coefficients` (new 2026-12-15), `primalist-torn-shreds` and the class file's
  500294 entries (536 at base, 3596 at +20000 attack power) updated; `primalist-pet-melee-attack-power-scaling`,
  `primalist-primal-rush-coefficients` and `primalist-mend-animal-spirit-coefficients` (new);
  `primalist-physical-coefficients` now asserts Lithic Lance's attack power term.
- Class file: at reference AP 126 the attack power terms move three expectations: 706159 `damage_base` 837 -> 854
  and `damage_sp` 28757 -> 28774, 570335 `heal_total` 880 -> 980. At AP 126 Primal Rush's 11-point attack power
  term hides inside its 17-point roll, so 502724 `nature_damage` gains a +2000 attack power fixture and moves
  546 -> 706 ([698, 715], apart from the 538..552 without the term). `primalist-primal-rush-coefficients` also casts
  502724 for real at base, +2000 attack power and +2000 spell power.
