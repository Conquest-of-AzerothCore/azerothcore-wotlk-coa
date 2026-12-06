# Caster aura gate (`behaviour_cast_gate`, `kind: "caster_aura_gate"`, ADR 0694)

A spell whose DBC `CasterAuraSpell` must be on the caster. The entry's spell is attempted at the dummy with that aura
removed, which must be refused with SPELL_FAILED_CASTER_AURASTATE (22), then with the aura set by harness `set_aura`
(the gate fixture), which must succeed. Unlike `cast_gate`, the blocked attempt sets no required aura.

The dummy stands at the midpoint of the spell's `SpellRange` when it is ranged or has a minimum range
(`cast_distance` with `min_range`), otherwise 3 yd. A spell that targets a friend (`TARGET_UNIT_TARGET_ALLY`) and no
enemy is attempted at a second, friendly player relocated to the same distance (ADR 1535, provisional).

With `crit_ability` and `force_crit` (an earned arm), the spells of `earned_learn` are learned, the aura is removed,
`crit_ability` is cast at the dummy with every hit forced to crit, the aura must be on the caster (1) and an attempt
with no fixture must succeed (0). The same crit is made once before, with only the spell and the crit ability
learned, and its aura read is recorded with the `knows_spell` reads of `known_probes` at both stages
(`<spell> behaviour_cast_gate probe ...`), so a run shows whether the learned rank alone earns the aura.

Quickdraw 806851: CasterAuraSpell 680244, earned by a forced Darkslayer 804179 crit, with the first rank 804193
learned for the earned arm and probed.

`gate_auras` (ADR 1571, provisional): a list of distinct `[spell, stacks]` pairs (stacks at least 1, never the
CasterAuraSpell itself, refused with an earned arm). The blocked arm clears them with the CasterAuraSpell; the allowed
arm sets them right before it. Tinker: the Mechsuit 801384 ejects its wearer at 0 Scrap, so Mechsuit: Laser Beam
807291 and Mechsuit: Combustion 803444 (`suit_gate`, `blocked_reason` 91, SPELL_FAILED_ONLY_MOUNTED) set Scrap 801816
at 100 stacks before the suit.

Spear Throw 572145 (range 95, 8-25 yd, flags 0) is attempted at 16.5 yd; Guard 803895 (range 95, an ally charge) is
attempted at the friendly player 16.5 yd away.
