/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "Log.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include <algorithm>
#include <vector>

namespace
{
enum RunemasterTalentMechanicSpells : uint32
{
    SPELL_RUNIC_BRAND = 712299,
    SPELL_CINDERSTORM_RUNES = 706458,
    SPELL_ELEMENTS_HEED_MY_CALL = 706670,
    SPELL_TURBULENT_SPIRAL = 707153,
    SPELL_GLYPHIC_DESTRUCTION = 800758,
    SPELL_MELTING_RUNES = 803013,
    SPELL_PRIMORDIAL_FURY = 806543,
    SPELL_RUNIC_OMEN = 520285,
    SPELL_RUNIC_OMEN_EMPOWER = 705596,
    SPELL_EXPANSIVE_ENGRAVER = 807496,
    SPELL_AIR_ENGRAVING = 653223,
    SPELL_WEAPON_ENGRAVING_EARTH = 653272,
    SPELL_WEAPON_ENGRAVING_ICE = 653217,
    SPELL_ICEBOUND_MOMENTUM_DAMAGE = 712491,
    SPELL_FIREBRAND = 653210
};

constexpr uint32 EXPANSIVE_EARTH_PCT_PER_TARGET = 10;
constexpr uint64 EXPANSIVE_EARTH_TARGET_CAP = 5;

constexpr uint32 RUNEMASTER_SPELL_FAMILY = uint32(CLASS_SPIRIT_MAGE) + 6;

bool IsRunemaster(Unit const* unit)
{
    return unit && unit->IsPlayer() && unit->getClass() == CLASS_SPIRIT_MAGE;
}

void ReduceRankCooldowns(Player* player, uint32 firstRank, int32 delta)
{
    if (!player || delta >= 0)
        return;
    std::vector<uint32> cooling;
    for (auto const& [spellId, cooldown] : player->GetSpellCooldownMap())
        if (sSpellMgr->GetFirstSpellInChain(spellId) == firstRank)
            cooling.push_back(spellId);
    for (uint32 spellId : cooling)
    {
        uint32 const remaining = player->GetSpellCooldownDelay(spellId);
        if (uint64(-int64(delta)) >= remaining)
            player->RemoveSpellCooldown(spellId, true);
        else
            player->ModifySpellCooldown(spellId, delta);
    }
}

class spell_ascension_runemaster_power_overwhelming_reset : public SpellScript
{
    PrepareSpellScript(spell_ascension_runemaster_power_overwhelming_reset);

    bool Validate(SpellInfo const* info) override
    {
        SpellEffectInfo const& effect = info->Effects[EFFECT_0];
        return effect.Effect == SPELL_EFFECT_ASCENSION_MODIFY_COOLDOWN &&
            effect.MiscValue == int32(SPELL_RUNIC_BRAND) && !effect.MiscValueB &&
            ValidateSpellInfo({SPELL_RUNIC_BRAND});
    }

    bool Load() override
    {
        return IsRunemaster(GetCaster());
    }

    void ResetEveryRank(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        ReduceRankCooldowns(GetHitPlayer(), uint32(GetSpellInfo()->Effects[effIndex].MiscValue), GetEffectValue());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ascension_runemaster_power_overwhelming_reset::ResetEveryRank,
            EFFECT_0, SPELL_EFFECT_ASCENSION_MODIFY_COOLDOWN);
    }
};

class spell_ascension_runemaster_runic_omen_empower : public SpellScript
{
    PrepareSpellScript(spell_ascension_runemaster_runic_omen_empower);

    bool Validate(SpellInfo const* info) override
    {
        SpellEffectInfo const& effect = info->Effects[EFFECT_1];
        return effect.Effect == SPELL_EFFECT_DUMMY && effect.TriggerSpell == SPELL_RUNIC_OMEN_EMPOWER &&
            ValidateSpellInfo({SPELL_RUNIC_OMEN_EMPOWER});
    }

    bool Load() override
    {
        return IsRunemaster(GetCaster());
    }

    void Empower(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        Player* player = GetHitPlayer();
        if (!player)
            return;
        if (Aura* counter = player->GetAura(SPELL_RUNIC_OMEN, player->GetGUID()); counter && counter->GetStackAmount() >= 3)
        {
            player->RemoveAurasDueToSpell(SPELL_RUNIC_OMEN, player->GetGUID());
            player->CastSpell(player, SPELL_RUNIC_OMEN_EMPOWER, true);
        }
        else if (player->HasAura(SPELL_RUNIC_OMEN_EMPOWER, player->GetGUID()))
            player->RemoveAurasDueToSpell(SPELL_RUNIC_OMEN_EMPOWER, player->GetGUID());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ascension_runemaster_runic_omen_empower::Empower,
            EFFECT_1, SPELL_EFFECT_DUMMY);
    }
};

class aura_ascension_runemaster_turbulence : public AuraScript
{
    PrepareAuraScript(aura_ascension_runemaster_turbulence);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({SPELL_TURBULENT_SPIRAL});
    }

    bool Load() override
    {
        return IsRunemaster(GetCaster()) && GetCaster() == GetUnitOwner();
    }

    void LeaveSpiral(AuraEffect const* aurEff)
    {
        Unit* runemaster = GetTarget();
        if (runemaster->IsAlive() && runemaster->IsInWorld())
            runemaster->CastSpell(runemaster, SPELL_TURBULENT_SPIRAL, TRIGGERED_FULL_MASK, nullptr, aurEff);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(aura_ascension_runemaster_turbulence::LeaveSpiral,
            EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

class runemaster_cinderstorm_runes_metadata : public GlobalScript
{
public:
    runemaster_cinderstorm_runes_metadata() : GlobalScript("runemaster_cinderstorm_runes_metadata",
        {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR}) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (info->Id != SPELL_CINDERSTORM_RUNES || info->SpellFamilyName != RUNEMASTER_SPELL_FAMILY)
            return;
        SpellEffectInfo& effect = info->Effects[EFFECT_0];
        int32 const state = AURA_STATE_HEALTHLESS_20_PERCENT;
        bool const copied = effect.ApplyAuraName == SPELL_AURA_OVERRIDE_CLASS_SCRIPTS &&
            effect.MiscValue == ASCENSION_CLASSMASK_AURASTATE_DAMAGE && effect.MiscValueB == state;
        bool const converted = effect.ApplyAuraName == SPELL_AURA_MOD_DAMAGE_DONE_VERSUS_AURASTATE &&
            effect.MiscValue == state && effect.MiscValueB == ASCENSION_CLASSMASK_AURASTATE_DAMAGE;
        if (effect.Effect != SPELL_EFFECT_APPLY_AURA || (!copied && !converted) || effect.BasePoints != 49 ||
            effect.DieSides != 1 || effect.SpellClassMask != flag96(512, 0, 4) ||
            effect.TargetA.GetTarget() != TARGET_UNIT_CASTER || effect.TargetB.GetTarget())
        {
            LOG_ERROR("coa", "Skipped unexpected Cinderstorm Runes record {}", info->Id);
            return;
        }
        effect.ApplyAuraName = SPELL_AURA_MOD_DAMAGE_DONE_VERSUS_AURASTATE;
        effect.MiscValue = state;
        effect.MiscValueB = ASCENSION_CLASSMASK_AURASTATE_DAMAGE;
    }
};

class runemaster_elements_heed_my_call_metadata : public GlobalScript
{
public:
    runemaster_elements_heed_my_call_metadata() : GlobalScript("runemaster_elements_heed_my_call_metadata",
        {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR}) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (info->Id != SPELL_ELEMENTS_HEED_MY_CALL || info->SpellFamilyName != RUNEMASTER_SPELL_FAMILY)
            return;
        SpellEffectInfo& effect = info->Effects[EFFECT_0];
        flag96 const hurricaneStrike(0, 0, 4);
        flag96 const recorded(8389376, 0, 0);
        bool const covered = effect.SpellClassMask == (recorded | hurricaneStrike);
        if (effect.Effect != SPELL_EFFECT_APPLY_AURA || effect.ApplyAuraName != SPELL_AURA_ADD_PCT_MODIFIER ||
            effect.MiscValue != SPELLMOD_CRIT_DAMAGE_BONUS || effect.BasePoints != 14 ||
            (effect.SpellClassMask != recorded && !covered))
        {
            LOG_ERROR("coa", "Skipped unexpected Elements, Heed My Call! record {}", info->Id);
            return;
        }
        effect.SpellClassMask = recorded | hurricaneStrike;
    }
};

class runemaster_expansive_engraver_earth : public AllSpellScript
{
public:
    runemaster_expansive_engraver_earth() : AllSpellScript("runemaster_expansive_engraver_earth",
        {ALLSPELLHOOK_ON_CALCULATED_TARGET}) { }

    void OnSpellCalculatedTarget(Spell* spell, Unit* target, TargetInfo& hit) override
    {
        Unit* caster = spell->GetCaster();
        if (spell->GetSpellInfo()->Id != SPELL_WEAPON_ENGRAVING_EARTH || !target || hit.damage <= 0 ||
            !IsRunemaster(caster) || !caster->HasAura(SPELL_EXPANSIVE_ENGRAVER) ||
            !caster->HasAura(SPELL_AIR_ENGRAVING))
            return;
        uint64 const order = spell->GetScriptValue(SPELL_EXPANSIVE_ENGRAVER) + 1;
        spell->SetScriptValue(SPELL_EXPANSIVE_ENGRAVER, order);
        uint32 const bonusPct = uint32(std::min(order, EXPANSIVE_EARTH_TARGET_CAP)) * EXPANSIVE_EARTH_PCT_PER_TARGET;
        AddPct(hit.damage, bonusPct);
        AddPct(hit.damageBeforeTakenMods, bonusPct);
    }
};

class runemaster_expansive_engraver_ice : public AllSpellScript
{
public:
    runemaster_expansive_engraver_ice() : AllSpellScript("runemaster_expansive_engraver_ice",
        {ALLSPELLHOOK_ON_CRIT_CHANCE, ALLSPELLHOOK_ON_CALCULATED_TARGET}) { }

    void OnSpellCritChance(Spell* spell, Unit* target, float& chance) override
    {
        if (spell->GetSpellInfo()->Id == SPELL_WEAPON_ENGRAVING_ICE)
            chance += ChanceAgainstFirebrand(spell, target);
    }

    void OnSpellCalculatedTarget(Spell* spell, Unit* target, TargetInfo& hit) override
    {
        if (spell->GetSpellInfo()->Id != SPELL_ICEBOUND_MOMENTUM_DAMAGE || hit.crit)
            return;
        float const chance = ChanceAgainstFirebrand(spell, target);
        if (chance > 0.0f)
            hit.crit = roll_chance_f(chance);
    }

private:
    static float ChanceAgainstFirebrand(Spell const* spell, Unit const* target)
    {
        Unit const* caster = spell->GetCaster();
        if (!target || spell->GetSpellInfo()->SpellFamilyName != RUNEMASTER_SPELL_FAMILY || !IsRunemaster(caster) ||
            !target->HasAura(SPELL_FIREBRAND, caster->GetGUID()))
            return 0.0f;
        AuraEffect const* ice = caster->GetAuraEffect(SPELL_EXPANSIVE_ENGRAVER, EFFECT_2);
        return ice ? float(ice->GetAmount()) : 0.0f;
    }
};

class runemaster_glyphic_destruction_metadata : public GlobalScript
{
public:
    runemaster_glyphic_destruction_metadata() : GlobalScript("runemaster_glyphic_destruction_metadata",
        {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR}) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (info->Id != SPELL_GLYPHIC_DESTRUCTION || info->SpellFamilyName != RUNEMASTER_SPELL_FAMILY)
            return;
        SpellEffectInfo& effect = info->Effects[EFFECT_0];
        int32 const state = AURA_STATE_FROZEN;
        bool const copied = effect.ApplyAuraName == SPELL_AURA_OVERRIDE_CLASS_SCRIPTS &&
            effect.MiscValue == ASCENSION_CLASSMASK_AURASTATE_DAMAGE && effect.MiscValueB == state;
        bool const converted = effect.ApplyAuraName == SPELL_AURA_MOD_DAMAGE_DONE_VERSUS_AURASTATE &&
            effect.MiscValue == state && effect.MiscValueB == ASCENSION_CLASSMASK_AURASTATE_DAMAGE;
        if (effect.Effect != SPELL_EFFECT_APPLY_AURA || (!copied && !converted) || effect.BasePoints != 99 ||
            effect.DieSides != 1 || effect.SpellClassMask != flag96(4096, 0, 0) ||
            effect.TargetA.GetTarget() != TARGET_UNIT_CASTER || effect.TargetB.GetTarget())
        {
            LOG_ERROR("coa", "Skipped unexpected Glyphic Destruction record {}", info->Id);
            return;
        }
        effect.ApplyAuraName = SPELL_AURA_MOD_DAMAGE_DONE_VERSUS_AURASTATE;
        effect.MiscValue = state;
        effect.MiscValueB = ASCENSION_CLASSMASK_AURASTATE_DAMAGE;
    }
};
class runemaster_melting_runes_metadata : public GlobalScript
{
public:
    runemaster_melting_runes_metadata() : GlobalScript("runemaster_melting_runes_metadata",
        {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR}) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (info->Id != SPELL_MELTING_RUNES || info->SpellFamilyName != RUNEMASTER_SPELL_FAMILY)
            return;
        SpellEffectInfo& effect = info->Effects[EFFECT_0];
        int32 const state = AURA_STATE_FROZEN;
        bool const copied = effect.ApplyAuraName == SPELL_AURA_OVERRIDE_CLASS_SCRIPTS &&
            effect.MiscValue == ASCENSION_CLASSMASK_AURASTATE_DAMAGE && effect.MiscValueB == state;
        bool const converted = effect.ApplyAuraName == SPELL_AURA_MOD_DAMAGE_DONE_VERSUS_AURASTATE &&
            effect.MiscValue == state && effect.MiscValueB == ASCENSION_CLASSMASK_AURASTATE_DAMAGE;
        if (effect.Effect != SPELL_EFFECT_APPLY_AURA || (!copied && !converted) || effect.BasePoints != 24 ||
            effect.DieSides != 1 || effect.SpellClassMask != flag96(0, 16, 0) ||
            effect.TargetA.GetTarget() != TARGET_UNIT_CASTER || effect.TargetB.GetTarget())
        {
            LOG_ERROR("coa", "Skipped unexpected Melting Runes record {}", info->Id);
            return;
        }
        effect.ApplyAuraName = SPELL_AURA_MOD_DAMAGE_DONE_VERSUS_AURASTATE;
        effect.MiscValue = state;
        effect.MiscValueB = ASCENSION_CLASSMASK_AURASTATE_DAMAGE;
    }
};
class runemaster_primordial_fury_metadata : public GlobalScript
{
public:
    runemaster_primordial_fury_metadata() : GlobalScript("runemaster_primordial_fury_metadata",
        {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR}) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (info->Id != SPELL_PRIMORDIAL_FURY || info->SpellFamilyName != RUNEMASTER_SPELL_FAMILY)
            return;
        SpellEffectInfo& effect = info->Effects[EFFECT_2];
        int32 const recorded = 4;
        int32 const additionalTargetsAndPrimary = recorded + 1;
        if (effect.Effect != SPELL_EFFECT_APPLY_AURA || effect.ApplyAuraName != SPELL_AURA_ADD_FLAT_MODIFIER ||
            effect.MiscValue != SPELLMOD_JUMP_TARGETS || effect.DieSides != 1 ||
            effect.SpellClassMask != flag96(0, 0, 0x40000) ||
            (effect.BasePoints != recorded && effect.BasePoints != additionalTargetsAndPrimary))
        {
            LOG_ERROR("coa", "Skipped unexpected Primordial Fury record {}", info->Id);
            return;
        }
        effect.BasePoints = additionalTargetsAndPrimary;
    }
};
}

void AddSC_AscensionRunemasterTalentMechanics()
{
    RegisterSpellScript(spell_ascension_runemaster_power_overwhelming_reset);
    RegisterSpellScript(spell_ascension_runemaster_runic_omen_empower);
    RegisterSpellScript(aura_ascension_runemaster_turbulence);
    new runemaster_cinderstorm_runes_metadata();
    new runemaster_elements_heed_my_call_metadata();
    new runemaster_glyphic_destruction_metadata();
    new runemaster_melting_runes_metadata();
    new runemaster_primordial_fury_metadata();
    new runemaster_expansive_engraver_earth();
    new runemaster_expansive_engraver_ice();
}
