# 0007. The Adaptations need no form; Guise and Toxic Dart keep Elude

- Status: accepted (owner ruling Q-rg-1 `adapt_free`, 2026-11-27; no server change)
- Date: 2026-11-27

## Context

Woodsman's Adaptation (`800266`, ranks `803320`-`803324`, `803666`) and Greater Woodsman's Adaptation `680294` carry
`Stances` 134217728 (form 28) in the server Spell.dbc; no Ranger spell gives form 28. Toxic Dart `807237` and Guise
`520753` carry `Stances` 536870912 (form 30, the form Elude `801345` sets with aura 36). Footpad's Adaptation
(`523489`-`523494`) and Greater Footpad's Adaptation `523513` have no `Stances`. None of the tooltips names a form.
The conformance pass held claims 171, 172, 304, 305 and 236 as a form question. Live logs (owner card Q-rg-1): Toxic
Dart 251 of 253 casts in Elude, the Adaptations 131 of 143 outside Elude, no Guise event.

The owner ruled: lift the form condition of the Adaptations, keep Elude for Toxic Dart and Guise.

## Findings

`SpellInfo::CheckShapeshift` (`SpellInfo.cpp:1783-1840`) refuses a spell with `Stances` only when the caster is in a
shifted form, or out of every form without `SPELL_ATTR2_ALLOW_WHILE_NOT_SHAPESHIFTED`. All Woodsman's records carry
that attribute (`AttributesEx2` 524288), and form 30 is a stance (`SpellShapeshiftForm.dbc` flags1 0x9, with
`SHAPESHIFT_FLAG_STANCE`), so the Adaptations pass outside any form and in Elude. Guise and Toxic Dart lack the
attribute and are refused with `SPELL_FAILED_ONLY_SHAPESHIFT` (94) outside Elude.

Run `20261127-211959` (scenario below): Woodsman's and Greater Woodsman's cast 0 and land outside any form (+232
attack power) and in Elude; Footpad's and Greater Footpad's cast 0 in Elude; Guise reads 94 outside Elude and casts
in Elude (+5 Advantage).

## Options

- No server change: the server already behaves as ruled; add a regression.
- Clear `Stances` of the Woodsman's records in Ranger code: no behaviour change on the server, so not a fix.

## Decision

No server change. The ruling is held by
`apps/coa-gameplay-test/scenarios/ranger-woodsmans-adaptation-without-form.json`, with Guise as the control that
keeps its Elude form.

## Consequences

- Claims 171, 172, 304, 305 and 236 can be proved without a form fixture; the conformance tool should read
  `SPELL_ATTR2_ALLOW_WHILE_NOT_SHAPESHIFTED` before treating `Stances` as a requirement (tool lane).
- Not checked: whether the client shows a form requirement on the Woodsman's tooltips or buttons (no client lab
  run).
