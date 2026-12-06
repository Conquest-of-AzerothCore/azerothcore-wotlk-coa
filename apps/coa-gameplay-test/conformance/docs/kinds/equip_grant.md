# Equip grant (`behaviour_metric_delta`, `kind: "equip_grant"`, ADR 1198)

A passive that allows a weapon in the off hand ("Allows you to dual wield and to wield a Two-Handed Mace, Sword, or
Polearm in each hand"), read on the equip result itself. After the base steps the skill line of every pair is set,
`spell` is unlearned, and for each of `pairs` (`{main_hand, off_hand, skill_line, source}`) the main-hand item is
equipped and the off-hand equip is sent with `rejected: true` (the harness fails the step when it is accepted). `spell`
is then learned and every pair is equipped again from the bags (no second add), the off hand now without `rejected`. Each arm reads `equipped_item`
on slots 15 and 16.

The verdict is `ok` when every pair holds its main hand in both arms, does not hold its off-hand item without the
grant and holds it with the grant; any other reading alerts and a missing read is not judged. The derived metric
`equip_grant_accepted` is an event: the server's equip handler acting on the request, not a stored value read back.

Sun Cleric: Valkyr's Grip 707072, pairs 2524 / 30754 (dual wield), 2529 (two-hand sword), 1197 (two-hand mace) and
11864 (polearm), each two-hander in both hands.

Optional fields for specialization-taught grants (ADR 1320): `specialization` (1..65535) gives 1000000 copper and
switches the caster to that specialization before the unlearned arm; `unlearn_after_specialization` (non-empty list of
distinct positive spell ids, requiring `specialization`) replaces the single `unlearn spec.spell` with unlearning each
listed spell so auto-learned passive and taught spells (such as Dual Wield 674) are cleared before the refused off-hand
equip. Omitting both produces a byte-identical scenario.

Bloodmage: Eternal Curse 92114 (`specialization: 99`, `unlearn_after_specialization: [92114, 800157, 674]`, pair
2534 / 2534 Rondel, skill line 173 Daggers).

`refused_hand: "main_hand"` (ADR 1545, provisional; default `"off_hand"`, omitting it produces a byte-identical
scenario) is for a grant whose main-hand item is itself refused without it: the unlearned arm only adds both items and
sends the main-hand equip with `rejected: true`; the learned arm equips the main hand, then the off hand, both
accepted. The verdict is `ok` when the main hand does not hold its item without the grant and both hands hold their
items with it.

Guardian: Polearm Training 802299 / 803832 / 807892, pair polearm 420 / shield 17190 (skill line 229). The unlearned
polearm is refused with equip error 8 (`EQUIP_ERR_NO_REQUIRED_PROFICIENCY`) beside the reference shield.
