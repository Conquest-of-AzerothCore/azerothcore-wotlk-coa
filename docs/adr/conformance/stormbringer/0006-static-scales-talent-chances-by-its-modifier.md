# 0006. Static raises Electrocutioner and Lightning Rod chances through its DBC modifier

- Status: accepted
- Date: 2026-12-08
- Owner ruling: Q-sb-7 A (2026-12-07)

## Context

Electrocutioner (92096, rank 500068) and Lightning Rod (300609) roll a chance that rises with Static. Static 803102
Effect[1] is aura 108 misc 18 (SPELLMOD_CHANCE_OF_SUCCESS), BasePoints 4 (+5% per stack), class mask word 2 =
524288, and 92096, 500068 and 300609 carry that family flag. The server instead added Static / 5 points to the
talent's ProcChance, so 5% and 15% rose to 25% and 35% at 100 Static; no DBC field, log or ruling stood behind that
reading.

## Options

- Keep the added points: the DBC modifier stays unused.
- Owner choice A: the chance is the talent's ProcChance with Static's modifier applied, 5% x (1 + 5% x Static) and
  15% x (1 + 5% x Static): 30% and 90% at 100 Static.

## Decision

Option A. `StaticScaledChance` (`AscensionStormbringerTalents.cpp`) takes the talent's ProcChance and passes it through
`Player::ApplySpellMod(talent, SPELLMOD_CHANCE_OF_SUCCESS)`, then rolls it with `roll_chance_f`. Both talents use
the same function.

## Consequences

- Any other DBC chance-of-success modifier masked on these talents applies as well; none was read.
- The base chance stays 92096's ProcChance 5 for a holder of 500068 (an observation, unchanged).
- `stormbringer-lightning-rod-static-chance` separates the formula (60 Forked Lightning casts per arm, 99.9% binomial
  windows at Static 0 and 100). `stormbringer-electrocutioner-static-chance` proves the modifier reaches 92096 (600
  casts per arm) but cannot tell 30% from 25%; its contract says so.
- The exact 30% is read by the class file's proc entry `92096 proc_rate held 100` (a percent-of-base rate sized by the
  tool's interval rule, 38200 trials): 0.2996 and 0.3017 in the class-end pair, Wilson intervals inside the 0.28 to
  0.32 band, which excludes 25%.
