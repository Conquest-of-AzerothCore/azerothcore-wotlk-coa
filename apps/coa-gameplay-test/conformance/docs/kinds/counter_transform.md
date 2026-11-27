# Counter transform (`behaviour_metric_delta`, `kind: "counter_transform"`, ADR 1341, provisional)

"Every Nth X transforms into Y" and "Every Nth critical strike with X transforms your next Z into Y" claims: a talent
counts casts or critical strikes and then replaces a spell on the action bar. The count N is read from the quote's one
"Every Nth" token, never stated in the entry. `transforms: "itself"` (the Nth counted cast is the replacement, so the
replacement shows after N - 1 casts) requires a quote without "transforms your next"; `transforms: "next"` (the
replacement shows after N counted casts) requires one with it.

Control: without `spell`, `counted_spell` is cast at the dummy N times (cooldown reset, its power cost set, its
`CasterAuraSpell` set, one global cooldown apart) and `temporary_spell_replacement` of `replaced_spell` must read
`replaced_spell` itself after each (`Player::GetTemporarySpellReplacement` returns the original when nothing replaces
it). Treatment: `spell` is learned and `counted_spell` is cast N - 1 (`itself`) or N (`next`) times; the read must show
no replacement after each cast but the last and `replacement` after the last. `replacement` is then cast at the dummy
and, 500 ms later, the read must show no replacement again (consumed). `replacement` is never learned by the
scenario: the script must grant it. `force_crit` (`melee`, `spell` or `ranged`) sets
that crit rating and the matching hit rating to 100000 on the caster, so a counter of critical strikes counts every
cast, and reads the counted spell's critical damage events on the dummy after each cast: a count that does not rise
by one per cast is unmeasured. A counted or replacement spell whose DBC row has a `CasterAuraSpell` gets that aura
from a `set_aura` step before each of its casts (Skullpiercer 802036 needs Advantage 804329), and the contract names
it as a precondition fixture, not a subject of any check (G-21 point 6). A `counted_spell` whose DBC row has a
health `TargetAuraState` (Assault 803108: below 20%) brings the dummy to the fixture health (15%) once, before the
first counted cast, and the contract names it as a precondition (ADR 1348). `dummy_distance` places the dummy (default
3 yd).

Any other reading alerts. The evidence metric is `counter_transform_casts` (`METRIC_EVIDENCE` event).

Ranger Falconstrike 573060 (Quick Shot 572732, replacement Falconstrike 806443, dummy at 10 yd beyond Quick Shot's
5 yd minimum range) and Dirty Fighter 806978 (Skullpiercer 802036 with forced ranged crits, Assault 803108 replaced by
Sucker Punch 681235; its Assault arm counts Assault 803108 itself with forced melee crits).

Fields: `spell`, `name`, `quote`, `counted_spell`, `replaced_spell`, `replacement`, `transforms`, optional
`force_crit`, `dummy_distance`, `label_suffix` (`counter_transform`).
