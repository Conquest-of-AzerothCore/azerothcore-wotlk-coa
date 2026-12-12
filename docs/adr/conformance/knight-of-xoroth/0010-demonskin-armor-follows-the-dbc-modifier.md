# 0010. Demonskin armor follows the DBC spell modifier

- Status: accepted (mentor M-6-A3, 2026-12-03)
- Date: 2026-12-03

## Context

Demonskin `302581`, claim 45: "Each stack of Demon's Blood also increases your Armor by $s1%." Spell.dbc
(`/srv/coa/server-data/dbc`, sha256 `4e4ed9ba`) Effect[0] aura 107 `SPELL_AURA_ADD_FLAT_MODIFIER`, MiscValue 12
(`SPELLMOD_EFFECT2`), BasePoints 0 + DieSides 1 = 1, class mask word 2 = 16. Demon's Blood `800999` carries
SpellFamilyFlags[2] 16 and Effect[1] aura 142 `SPELL_AURA_MOD_BASE_RESISTANCE_PCT` (armor), BasePoints -1 + 1 = 0.
The DBC alone therefore gives 1% armor per stack with Demonskin known and 0% without; Demon's Blood's own text
"and Armor by $302581s1%" agrees. No live read (Demonskin: 0 events in 186 logs).

The class code also rewrote Demon's Blood Effect[1] in `xoroth_scaling::ModifySpellEffectBaseValue` to
`Amount(302581)` = 1 when Demonskin was known, before the DBC modifier added its own 1. Lot K3's prove q04 read
+19.95% of the 1313 shield armor at 10 stacks and +9.98% at 5 stacks, both runs: 2% per stack.

## Options

- Keep the class-code rewrite and drop the DBC modifier.
- Remove the class-code rewrite and let the DBC base and modifier give the amount.

## Decision

Remove the `800999` Effect[1] rewrite from `xoroth_scaling::ModifySpellEffectBaseValue`. The DBC base (0) and the
Demonskin flat modifier (+1) set the armor percent per stack. Only the class code changes.

## Consequences

- Demon's Blood grants 1% armor per stack with Demonskin known, none without.
- Regression: the class-file behaviours `302581 armor_10` (+131 of 1313, expected 131.3) and `302581 armor_5` (+65,
  expected 65.65) read in both runs of lane F4 prove f4a; the passive label `302581 e0 spell_effect_value 800999`
  reads 0 before and 1 after the learn, two runs.
