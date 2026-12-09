# Peaceful resurrect (`behaviour_cast_combat`, `kind: "peaceful_resurrect"`, ADR 1022, provisional)

A resurrection that carries `SPELL_ATTR0_NOT_IN_COMBAT_ONLY_PEACEFUL`, read out of combat and in combat in one
scenario. `cast_combat` (ADR 0537) attacks the dummy before its cast and expects the cast to go through, so it cannot
read such a spell. The dead ally first answers with no offer (`CMSG_RESURRECT_RESPONSE` 348) and stays dead. Out of
combat (`combat` 0) the spell is cast at the dead ally and waits its cast time plus 500 ms (`cast_failure` 0); the ally
accepts and is read alive, with the effect's BasePoints + DieSides as health and MiscValue as mana (regeneration
off). The ally dies again, the caster attacks the dummy (`combat` 1), and the same cast is refused with
`SPELL_FAILED_AFFECTING_COMBAT` (1); the ally's answer finds no offer (alive 0). The out-of-combat arm runs first,
because the harness keeps a spell's last refusal reason.

`claims` lists `{claim, quote}` with `claim` one of `health`, `mana` and `refusal`; each is one label
`<spell> behaviour_cast_combat <label_suffix> <claim>` judged exactly on its readings: `health` and `mana` on the
control, the accepted cast and the amount; `refusal` on both arms (combat 0 and 1, cast 0 and 1, alive 1 and 0). A
spell without the attribute or without a resurrect effect is refused at generation.

Witch Doctor: Reclaim Soul 803624 (clauses 459, 460, 461).

`SPELL_EFFECT_RESURRECT` (effect 18, ADR 1323): alongside `SPELL_EFFECT_RESURRECT_NEW` (113, flat amounts), `peaceful_resurrect`
accepts effect 18 (`RESURRECT_EFFECTS = frozenset({18, 113})` in `behaviours.py`). For effect 18 the scenario also reads
`max_health` and `max_power` (power 0, mana) on `ALLY` after resurrection and compares `health_peaceful` /
`mana_peaceful` against `CalculatePct(max, BasePoints + DieSides)` without silently clamping percentages above 100%, so
oversized DBC percentage values (such as Vampyr Bite 803585's 820%) alert honestly instead of false-passing at full
health/mana. A zero maximum pool (for example mana on a non-mana ally) returns `unmeasured`; optional `ally_class`
(12..32) selects a CoA class for `ALLY`. Effect 113 scenarios remain byte-identical.

`aura` claim (ADR 1446, provisional): a resurrection that also applies an aura to the revived ally (Starcaller
Celestial Awakening 803617, effect 1 `SPELL_AURA_MOD_POWER_REGEN_PERCENT` at the friendly target) lists
`{"claim": "aura"}` and names the effect in `aura_effect` (0 to 2; the field and the claim go together). After the
accepted out-of-combat resurrection the scenario reads `aura` and `aura_amount` (that effect) of the spell on `ALLY`
from the caster; the claim is judged exactly on the control, the cast, alive 1, aura 1 and the amount, the effect's
`Spell.dbc` points at the class level. Generation refuses an effect that is not `SPELL_EFFECT_APPLY_AURA` on a
friendly target (21, 57) or whose points roll. An entry without the claim reads no aura and generates unchanged.

Remaining duration (ADR 1468, provisional): with the `aura` claim the scenario also reads `aura_duration_ms` of the
spell on `ALLY` from the caster (`aura_duration_peaceful`) right after the amount. The claim passes only when that
read lies between the spell's SpellDuration.dbc duration and the same less the time elapsed since the cast ended
(`compare.elapsed_bound` from the cast step, less the spell's cast time), so an absent, permanent, halved or longer
aura alerts. A spell without a fixed duration is refused at generation.

`count` claim (ADR 1569, provisional): an area resurrection capped by `MaxAffectedTargets` ("up to $i dead allies
within $a1 yds") lists `{"claim": "count"}` and names `dead_allies` (2 to 6, more than the cap; the field and the
claim go together), and optionally `outside_yd` (at least the resurrect effect's radius plus 3 yd, at most 20). After
the out-of-combat arm, `ALLY` and `dead_allies - 1` more ally players (`ally_2`...) die at the caster, plus one ally
relocated `outside_yd` along x at the start (`ally_outside`); one more out-of-combat cast at `ALLY`, then each answers
the resurrection and its `alive` is read. The claim passes only when exactly the cap of the allies at the caster are
alive and the outside one is not. Tinker: Defibrillate 803631 (claim 360).

`dead` claim (ADR 1697, provisional): "Can be cast while dead" lists `{"claim": "dead"}`. After the in-combat arm,
the ally still dead (the claim reads `alive_fighting` 0 itself, ADR 1703, provisional, so an ally the in-combat cast
raised alerts), the caster dies too (harness `die`, body unreleased) and its `alive` and `combat` are read (0 and 0,
else the claim is unmeasured); the same cast is made while dead, its `cast_failure` must be 0, the ally
answers the resurrection and must be alive. A spell without `SPELL_ATTR0_ALLOW_CAST_WHILE_DEAD` (0x00800000, which
`Spell::CheckCast` needs before it lets a dead caster cast) is refused at generation, so Do Over 803578 cannot list
it. Without the claim the scenario is unchanged. Chronomancer: Resynchronize 807949 (row 301).
