# 0011. Ancestral Roar grants a Fill Level stack to a Barbarian with Fill Level

- Status: accepted
- Date: 2026-12-07
- Mentor decision: M-6-1 (confirmed defect, fix F-bb-11, 2026-12-07)

## Context

Ancestral Roar, the same text on its ten ranks (`500918`, `501057` to `501065`): "Roar with ancestral fervor, healing
you for `${$m1+0+$AP*0.5}$?s92083[ and 1 Fill Level stack][]`." The stack is promised to a Barbarian who knows Fill
Level `92083`.

In the server Spell.dbc every rank has Effect[0] `SPELL_EFFECT_HEAL` and Effect[1] `SPELL_EFFECT_DUMMY` (BasePoints 29,
MiscValue 3, target caster) with no trigger spell. No server code handled that dummy or cast the stack on a roar, so the
roar healed and added nothing to the Tankard. The stack aura is Fill Level `805813` (StackAmount 10, "Your Tankard is
`${$w1}`% full"); the talent `92083` puts its helper `500061` on the player (`HandleAscensionBarbarianAura`), and
`500061` feeds one `805813` stack every 2000 ms. The class's other stack grants already cast `805813` on a player that
has `500061` (`AscensionBarbarianEvents.cpp`).

Live (combat logs of three players who have both spells, ten dated logs): 77 roars cast below 10 stacks, 75 of them
followed by a Fill Level gain within 60 ms of the cast; the same casts shifted by 5.1 and 7.3 s give 34 of 335. The two
misses are a gain logged 146 ms after the cast and one cast with no Fill Level event for 4.5 s.

## Options

- A: keep the roar without the stack (against the tooltip and the live logs).
- B: one line in `barbarian_casts::OnSpellCast`, beside the line that already handles the roar by its family flag
  (family 18, word 1, `0x20000000`; the DBC gives the ten Ancestral Roar ranks and nothing else for it): cast `805813`
  on the player when it has `500061`.
- C: a spell script on the ten ranks for the dummy effect. It needs `spell_script_names` rows, that is a SQL change.

## Decision

B. The hook returns for triggered casts, so only a roar the player casts grants the stack. The roar's family flag does
not match the Tankard's spending mask (`805813` Effect[0] SpellClassMask word 1 is `0x1`), so the roar never empties
the Tankard it fills. The heal, the DUMMY effect and the 10-stack cap are unchanged. No SQL.

## Consequences

- With `92083` known, every roar the player casts adds one Fill Level stack, up to the cap of 10; without it, the roar
  only heals.
- Scenario `barbarian-ancestral-roar-grants-fill-level-stack` reads four arms inside the first 2000 ms of the feed: no
  `92083` (0, then 0), `92083` with no roar (control, 0 then 0), `92083` with a roar (0, then 1), and a roar at 5 stacks
  (6). The `501062` behaviour entries `fill_level` and `fill_level_control` of `classes/barbarian.json` read the same
  contrast for the Fill Level half of claim 19.
- Lot E2's pre-fix read (prove run `b6`, 0 after the roar) cast the treatment roar 600 ms after the first one, inside
  the roar's 1500 ms global cooldown, and that cast was refused (`SPELL_FAILED_NOT_READY`, 67) in both runs. The
  generated entries now wait past it (`expire_ms` 1300). The defect rests on the missing handler and the live logs,
  not on that read.
