/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "AscensionStormbringer.h"
#include "AscensionCustomResourceData.h"
#include "CellImpl.h"
#include "GameTime.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "Log.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include <algorithm>
#include <array>
#include <limits>
#include <list>
#include <vector>

namespace
{
enum StormbringerTalentSpells : uint32
{
    SPELL_CLOUDBURST = 801838,
    SPELL_CLOUDBURST_KNOCKBACK = 802385,
    SPELL_RIDE_THE_LIGHTNING = 800099,
    SPELL_RIDE_THE_LIGHTNING_LEAP = 800139,
    SPELL_SHOCK = 804020,
    SPELL_SHOCK_DOT = 560336,
    SPELL_SHOCK_HIDDEN_PASSIVE = 707058,
    SPELL_PERPETUAL_SHOCK = 570054,
    SPELL_INVOKING_STORMS_RANK_1 = 705667,
    SPELL_INVOKING_STORMS_RANK_2 = 707793,
    SPELL_CALL_LIGHTNING = 500040,
    SPELL_THUNDER_WARD = 800098,
    SPELL_STATIC = 803102,
    SPELL_GENERATE_STATIC_20 = 804086,
    SPELL_BAROMETRIC_SLOW = 803566,
    SPELL_CRUSHING_PRESSURE = 803564,
    SPELL_CRUSHING_PRESSURE_FIELD = 803567,
    SPELL_CRUSHING_PRESSURE_HORROR_FIELD = 803569,
    SPELL_KINETIC_ENERGY = 806410,
    SPELL_ELECTRICAL_CHARGE = 800299,
    SPELL_CHARGED_CONDUIT = 803790,
    SPELL_ELECTROCUTIONER_PASSIVE = 500068,
    SPELL_ELECTROCUTIONER_TALENT = 92096,
    SPELL_ELECTROCUTIONER = 804592,
    SPELL_DARK_SKIES_BUFF = 680855,
    SPELL_CRITICAL_CIRCUIT = 807314,
    SPELL_REFUND_STATIC_10 = 804084,
    SPELL_CONJURATION_MASTERY = 300595,
    SPELL_EYE_OF_THE_TORNADO = 706297,
    SPELL_REFUND_STATIC_5 = 804044,
    SPELL_PREDICTABLE_WEATHER_WINDOW = 807481,
    SPELL_LIGHTNING_ROD = 300609,
    SPELL_LIGHTNING_ROD_SPREAD = 300928,
    SPELL_VOLT = 500928,
    SPELL_FORKED_LIGHTNING = 801851,
    SPELL_NEVER_STRIKES_TWICE = 804828,
    SPELL_ELECTROCUTE = 801844,
    SPELL_STORMBREAKER = 705669,
    SPELL_PULSE_CONVERSION = 707619,
    SPELL_PULSE_CONVERSION_HEAL = 504830,
    SPELL_STORM_BARRIER = 707204,
    SPELL_LIGHTNING_CAGE = 560030,
    SPELL_LIGHTNING_CAGE_BARRIER = 560032,
    SPELL_THORIMS_GIFT = 570173,
    SPELL_THORIMS_GIFT_PATCH = 570174,
    SPELL_HURRICANES_BUFF = 570129,
    SPELL_UNBOUND_ELEMENTALIST = 705702,
    SPELL_CONDUCTIVE_PASSIVE = 92098,
    SPELL_CONDUCTIVE = 567559,
    SPELL_CONDUCTION = 567560,
    SPELL_AEROBLAST_ECHO = 802750,
    SPELL_CHARGE = 804826,
    SPELL_OVERLOAD_MECHANICAL = 707365
};

constexpr int32 ASCENSION_SPELLMOD_BONUS_MULTIPLIER = 41;
constexpr int32 OVERLOAD_MECHANICAL_PLAYER_DURATION_MS = 8000;
constexpr uint64 ELECTROCUTIONER_PENDING = 1;
constexpr uint64 ELECTROCUTIONER_CONSUMED = 2;
constexpr uint32 CONJURE_STORM_FAMILY_FLAG_TWO = 16;
constexpr uint32 UPDRAFT_FAMILY_FLAG_ZERO = 8192;
constexpr uint32 UPDRAFT_FAMILY_FLAG_ONE = 256;
constexpr uint32 SHOCK_FAMILY_FLAG_ZERO = 2048;
constexpr uint32 BRINE_FAMILY_FLAG_ONE = 128;
constexpr uint32 TORRENTIAL_WRATH_FAMILY_FLAG_ONE = 1;
constexpr uint32 TORRENTIAL_WRATH_FAMILY_FLAG_TWO = 32;
constexpr uint32 DELUGE_FAMILY_FLAG_ONE = 0x8000;

bool IsConjureStorm(SpellInfo const* info)
{
    return info && info->SpellFamilyName == 22 && (info->SpellFamilyFlags[2] & CONJURE_STORM_FAMILY_FLAG_TWO);
}

bool IsUpdraft(SpellInfo const* info)
{
    return info && info->SpellFamilyName == 22 && (info->SpellFamilyFlags[0] & UPDRAFT_FAMILY_FLAG_ZERO) &&
        (info->SpellFamilyFlags[1] & UPDRAFT_FAMILY_FLAG_ONE);
}

bool SpendsStatic(uint32 spellId)
{
    for (AscensionCompatData::ResourceCostRule const& rule : AscensionCompatData::ResourceCostRules)
        if (rule.ClassId == CLASS_STORMBRINGER && rule.ResourceSpellId == SPELL_STATIC &&
            spellId >= rule.FirstSpellId && spellId <= rule.LastSpellId)
            return rule.Consumption != AscensionCompatData::ResourceConsumption::None;
    return false;
}

uint32 TalentProcChance(uint32 talent)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(talent);
    return info ? info->ProcChance : 0;
}

void ReduceRankCooldowns(Player* player, uint32 firstRank, int32 delta)
{
    if (!player || delta >= 0)
        return;
    std::vector<uint32> cooldowns;
    for (auto const& entry : player->GetSpellCooldownMap())
        if (sSpellMgr->GetFirstSpellInChain(entry.first) == firstRank)
            cooldowns.push_back(entry.first);
    for (uint32 spell : cooldowns)
    {
        uint32 remaining = player->GetSpellCooldownDelay(spell);
        if (uint64(-int64(delta)) >= remaining)
            player->RemoveSpellCooldown(spell, true);
        else
            player->ModifySpellCooldown(spell, delta);
    }
}

void ApplyUnboundElementalistContract(SpellInfo* info)
{
    SpellEffectInfo& owner = info->Effects[EFFECT_0];
    SpellEffectInfo const& elemental = info->Effects[EFFECT_1];
    if (owner.Effect != SPELL_EFFECT_APPLY_AURA || owner.ApplyAuraName != SPELL_AURA_ADD_PCT_MODIFIER ||
        owner.MiscValue != SPELLMOD_ALL_EFFECTS || owner.BasePoints != -1 || owner.DieSides != 1 ||
        owner.SpellClassMask != flag96(16, 0, 0) || elemental.ApplyAuraName != owner.ApplyAuraName ||
        elemental.MiscValue != owner.MiscValue || elemental.SpellClassMask != owner.SpellClassMask ||
        elemental.DieSides != owner.DieSides || elemental.BasePoints <= 0)
    {
        LOG_ERROR("coa", "Skipped unexpected Unbound Elementalist record {}", info->Id);
        return;
    }

    owner.BasePoints = elemental.BasePoints;
}

float StaticScaledChance(Player* player, uint32 talent)
{
    float chance = float(TalentProcChance(talent));
    player->ApplySpellMod(talent, SPELLMOD_CHANCE_OF_SUCCESS, chance);
    return chance;
}

std::list<Unit*> NearbyUnits(Unit* center, float range)
{
    std::list<Unit*> result;
    if (!center || !center->IsInWorld())
        return result;
    Acore::AnyUnitInObjectRangeCheck check(center, range);
    Acore::UnitListSearcher<Acore::AnyUnitInObjectRangeCheck> search(center, result, check);
    Cell::VisitObjects(center, search, range);
    result.remove_if([center](Unit* unit) { return !unit->IsAlive() || !center->InSamePhase(unit); });
    result.sort([](Unit* a, Unit* b) { return a->GetGUID() < b->GetGUID(); });
    return result;
}

void SpreadVolt(Player* player, Unit* source, uint32 count, float radius)
{
    Aura* origin = source ? source->GetAuraOfRankedSpell(SPELL_VOLT, player->GetGUID()) : nullptr;
    if (!origin || !count)
        return;
    for (Unit* target : NearbyUnits(source, radius))
    {
        if (target == source || !player->IsValidAttackTarget(target) || !player->IsWithinLOSInMap(target))
            continue;
        if (Aura* old = target->GetAura(origin->GetId(), player->GetGUID());
            old && old->GetDuration() >= origin->GetDuration())
            continue;
        Aura* copy = player->AddAura(origin->GetId(), target);
        if (!copy)
            continue;
        copy->SetStackAmount(origin->GetStackAmount());
        copy->SetMaxDuration(origin->GetMaxDuration());
        copy->SetDuration(origin->GetDuration());
        for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
            if (AuraEffect* effect = origin->GetEffect(i))
                if (AuraEffect* next = copy->GetEffect(i))
                {
                    next->ChangeAmount(effect->GetAmount());
                    next->SetCritChance(effect->GetCritChance());
                    next->SetPctMods(effect->GetPctMods());
                    next->SetPeriodicTimer(effect->GetPeriodicTimer());
                }
        if (!--count)
            break;
    }
}

class stormbringer_talent_casts : public AllSpellScript
{
public:
    stormbringer_talent_casts() : AllSpellScript("stormbringer_talent_casts",
        {ALLSPELLHOOK_ON_BEFORE_EFFECTS, ALLSPELLHOOK_ON_CAST, ALLSPELLHOOK_ON_HIT_RESULT,
            ALLSPELLHOOK_ON_SPELL_CHECK_CAST}) { }

    void OnSpellCheckCast(Spell* spell, bool, SpellCastResult& result) override
    {
        SpellInfo const* trigger = spell->GetTriggeredByAuraSpellInfo();
        if (result != SPELL_CAST_OK || spell->GetSpellInfo()->Id != SPELL_REFUND_STATIC_5 || !trigger ||
            trigger->Id != SPELL_EYE_OF_THE_TORNADO)
            return;
        Player* player = spell->GetCaster()->ToPlayer();
        Spell* spender = player ? player->GetCurrentSpell(CURRENT_GENERIC_SPELL) : nullptr;
        if (!spender || !SpendsStatic(spender->GetSpellInfo()->Id))
            return;
        result = SPELL_FAILED_DONT_REPORT;
        CastOnSelfAfterSpend(player, SPELL_REFUND_STATIC_5);
    }

    static void CastOnSelfAfterSpend(Player* player, uint32 spellId)
    {
        player->m_Events.AddEventAtOffset([guid = player->GetGUID(), spellId]()
        {
            if (Player* owner = ObjectAccessor::FindPlayer(guid))
                owner->CastSpell(owner, spellId, true);
        }, Milliseconds(1));
    }

    void OnSpellBeforeEffects(Spell* spell, Unit* caster, SpellInfo const* info) override
    {
        Player* player = caster ? caster->ToPlayer() : nullptr;
        if (player && player->getClass() == CLASS_STORMBRINGER && !spell->IsTriggered() &&
            sSpellMgr->GetFirstSpellInChain(info->Id) == SPELL_ELECTROCUTE && player->HasAura(SPELL_ELECTROCUTIONER))
            spell->SetScriptValue(SPELL_ELECTROCUTIONER, ELECTROCUTIONER_PENDING);
    }

    static void ConsumeElectrocutioner(Spell* spell, Player* player)
    {
        if (spell->GetScriptValue(SPELL_ELECTROCUTIONER) != ELECTROCUTIONER_PENDING)
            return;
        spell->SetScriptValue(SPELL_ELECTROCUTIONER, ELECTROCUTIONER_CONSUMED);
        player->RemoveAurasDueToSpell(SPELL_ELECTROCUTIONER);
    }

    void OnSpellCast(Spell* spell, Unit* caster, SpellInfo const* info, bool) override
    {
        Player* player = caster ? caster->ToPlayer() : nullptr;
        if (player)
            ConsumeElectrocutioner(spell, player);

        if (player && player->getClass() == CLASS_STORMBRINGER && info->SpellFamilyName == 22 &&
            info->Id == SPELL_CLOUDBURST && !spell->IsTriggered())
            player->CastSpell(player, SPELL_CLOUDBURST_KNOCKBACK, true);

        if (player && player->getClass() == CLASS_STORMBRINGER && info->Id == SPELL_RIDE_THE_LIGHTNING &&
            !spell->IsTriggered())
            player->CastSpell(player, SPELL_RIDE_THE_LIGHTNING_LEAP, true);

        if (player && player->getClass() == CLASS_STORMBRINGER &&
            (IsConjureStorm(info) || IsUpdraft(info)) &&
            !spell->IsTriggered() && player->HasSpell(SPELL_CONJURATION_MASTERY))
            player->CastSpell(player, SPELL_REFUND_STATIC_10, true);

        if (player && !spell->IsTriggered() && spell->GetCastTime() > 0 &&
            (info->DmgClass == SPELL_DAMAGE_CLASS_MAGIC ||
                info->HasAttribute(SPELL_ATTR5_SPELL_HASTE_AFFECTS_PERIODIC)) &&
            player->HasAura(SPELL_CHARGE))
            player->RemoveAurasDueToSpell(SPELL_CHARGE);
    }

    void OnSpellHitResult(Spell* spell, Unit* target, uint8 miss, uint32 damage, uint32, bool critical) override
    {
        Player* player = spell->GetCaster()->ToPlayer();
        SpellInfo const* info = spell->GetSpellInfo();
        if (player && player->getClass() == CLASS_STORMBRINGER && damage && miss == SPELL_MISS_NONE &&
            !spell->IsTriggered() && target && target != player && !player->IsFriendlyTo(target) &&
            player->HasSpell(SPELL_NEVER_STRIKES_TWICE) &&
            sSpellMgr->GetFirstSpellInChain(info->Id) == SPELL_ELECTROCUTE &&
            roll_chance_i(TalentProcChance(SPELL_NEVER_STRIKES_TWICE)))
            player->CastSpell(target, info->Id, true);
        if (player)
            ConsumeElectrocutioner(spell, player);
        if (!player || player->getClass() != CLASS_STORMBRINGER || info->SpellFamilyName != 22 ||
            !target || target == player || player->IsFriendlyTo(target) || miss != SPELL_MISS_NONE)
            return;

        if (damage && !spell->IsTriggered() &&
            (player->HasSpell(SPELL_ELECTROCUTIONER_PASSIVE) || player->HasSpell(SPELL_ELECTROCUTIONER_TALENT)) &&
            roll_chance_f(StaticScaledChance(player, SPELL_ELECTROCUTIONER_TALENT)))
            player->CastSpell(player, SPELL_ELECTROCUTIONER, true);

        if (damage && !spell->IsTriggered() && !player->HasAura(SPELL_THUNDER_WARD) &&
            !spell->GetScriptValue(SPELL_LIGHTNING_CAGE) && player->HasAura(SPELL_LIGHTNING_CAGE))
            if (SpellInfo const* cage = sSpellMgr->GetSpellInfo(SPELL_LIGHTNING_CAGE))
                if (info->IsAffected(cage->SpellFamilyName, cage->Effects[EFFECT_1].SpellClassMask))
                {
                    spell->SetScriptValue(SPELL_LIGHTNING_CAGE, 1);
                    player->CastSpell(player, SPELL_GENERATE_STATIC_20, true);
                }

        if (critical && damage && !spell->IsTriggered() && player->HasAura(SPELL_CRITICAL_CIRCUIT) &&
            SpendsStatic(info->Id) && !spell->GetScriptValue(SPELL_CRITICAL_CIRCUIT))
        {
            spell->SetScriptValue(SPELL_CRITICAL_CIRCUIT, 1);
            CastOnSelfAfterSpend(player, SPELL_REFUND_STATIC_10);
        }

        if (damage && !spell->IsTriggered() && player->HasSpell(SPELL_LIGHTNING_ROD) &&
            sSpellMgr->GetFirstSpellInChain(info->Id) == SPELL_FORKED_LIGHTNING &&
            roll_chance_f(StaticScaledChance(player, SPELL_LIGHTNING_ROD)))
        {
            if (SpellInfo const* spread = sSpellMgr->GetSpellInfo(SPELL_LIGHTNING_ROD_SPREAD))
                SpreadVolt(player, target, spread->MaxAffectedTargets,
                    spread->Effects[EFFECT_0].CalcRadius(player));
        }

        if (damage && !spell->IsTriggered() && (info->SpellFamilyFlags[1] & TORRENTIAL_WRATH_FAMILY_FLAG_ONE) &&
            (info->SpellFamilyFlags[2] & TORRENTIAL_WRATH_FAMILY_FLAG_TWO) && player->HasAura(SPELL_CONDUCTIVE))
            player->CastSpell(target, SPELL_CONDUCTION, true);

        if (damage && !spell->IsTriggered() && (info->SpellFamilyFlags[1] & DELUGE_FAMILY_FLAG_ONE) &&
            player->HasAura(SPELL_CONDUCTIVE))
            player->CastSpell(target, SPELL_CONDUCTION, true);

        if (damage && !spell->IsTriggered() &&
            ((info->SpellFamilyFlags[0] & SHOCK_FAMILY_FLAG_ZERO) || (info->SpellFamilyFlags[1] & BRINE_FAMILY_FLAG_ONE)) &&
            player->HasAura(SPELL_CONDUCTIVE_PASSIVE))
            {
                player->CastSpell(player, SPELL_CONDUCTIVE, true);
                AscensionStormbringer::AddDrowningStack(player);
            }

        bool repeat =info->Id == SPELL_PERPETUAL_SHOCK;
        if (!repeat && (spell->IsTriggered() || sSpellMgr->GetFirstSpellInChain(info->Id) != SPELL_SHOCK))
            return;

        SpellInfo const* periodicShare = sSpellMgr->GetSpellInfo(SPELL_SHOCK_HIDDEN_PASSIVE);
        if (damage && periodicShare && !spell->GetScriptValue(SPELL_SHOCK_DOT))
        {
            spell->SetScriptValue(SPELL_SHOCK_DOT, 1);
            int32 const share = player->CalculateSpellDamage(target, periodicShare, EFFECT_0);
            player->CastCustomSpell(SPELL_SHOCK_DOT, SPELLVALUE_BASE_POINT0, int32(damage) * share / 100,
                target, true);
        }
        if (player->HasSpell(SPELL_CALL_LIGHTNING) && !player->HasAura(SPELL_THUNDER_WARD) &&
            !spell->GetScriptValue(SPELL_STATIC))
        {
            spell->SetScriptValue(SPELL_STATIC, 1);
            player->CastSpell(player, SPELL_GENERATE_STATIC_20, true);
        }
    }
};

class stormbringer_pulse_conversion : public AllSpellScript
{
public:
    stormbringer_pulse_conversion() : AllSpellScript("stormbringer_pulse_conversion",
        {ALLSPELLHOOK_ON_SUCCESSFUL_DISPEL}) { }

    void OnSpellSuccessfulDispel(Spell* spell, Unit* target, SpellEffIndex effect, uint32 count) override
    {
        Unit* caster = spell->GetCaster();
        SpellInfo const* info = spell->GetSpellInfo();
        if (!count || !target || !caster->IsPlayer() || caster->getClass() != CLASS_STORMBRINGER ||
            info->Id != SPELL_STORMBREAKER || info->SpellFamilyName != 22 ||
            info->Effects[effect].MiscValue != DISPEL_MAGIC ||
            !caster->HasAura(SPELL_PULSE_CONVERSION, caster->GetGUID()))
            return;
        SpellInfo const* heal = sSpellMgr->GetSpellInfo(SPELL_PULSE_CONVERSION_HEAL);
        if (!heal)
            return;
        int32 amount = int32(caster->CountPctFromMaxHealth(heal->Effects[EFFECT_0].CalcValue()));
        caster->CastCustomSpell(SPELL_PULSE_CONVERSION_HEAL, SPELLVALUE_BASE_POINT0, amount, caster,
            TRIGGERED_FULL_MASK);
    }
};

class stormbringer_resource_contracts : public GlobalScript
{
public:
    stormbringer_resource_contracts() : GlobalScript("stormbringer_resource_contracts",
        {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR}) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (!info || info->SpellFamilyName != 22)
            return;
        if (info->Id == SPELL_SHOCK_DOT)
        {
            info->AttributesEx2 |= SPELL_ATTR2_CANT_CRIT;
            info->AttributesEx3 |= SPELL_ATTR3_IGNORE_CASTER_MODIFIERS;
            info->AttributesEx4 |= SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS;
            info->AscensionInheritsResolvedAmount = true;
            info->Effects[EFFECT_0].BonusMultiplier = 0.0f;
        }
        if (info->Id == SPELL_THORIMS_GIFT_PATCH)
            info->AscensionInheritsResolvedAmount = true;
        if (info->Id == SPELL_AEROBLAST_ECHO)
        {
            info->AscensionInheritsResolvedAmount = true;
            info->AscensionInheritsPowerScaling = true;
        }
        if (info->Id == SPELL_PERPETUAL_SHOCK)
            info->Effects[EFFECT_1].Effect = 0;
        if (info->Id == SPELL_CHARGED_CONDUIT)
            info->Effects[EFFECT_2].Effect = 0;
        if (info->Id == SPELL_INVOKING_STORMS_RANK_1 || info->Id == SPELL_INVOKING_STORMS_RANK_2)
        {
            SpellEffectInfo& scaling = info->Effects[EFFECT_0];
            if (scaling.ApplyAuraName == SPELL_AURA_ADD_PCT_MODIFIER &&
                scaling.MiscValue == ASCENSION_SPELLMOD_BONUS_MULTIPLIER)
                scaling.MiscValue = SPELLMOD_BONUS_MULTIPLIER;
            flag96 const armOfThorimFamilyFlags(0, 2, 0);
            scaling.SpellClassMask |= armOfThorimFamilyFlags;
        }
        if (info->Id == SPELL_PREDICTABLE_WEATHER_WINDOW &&
            info->Effects[EFFECT_0].IsAura(SPELL_AURA_ADD_PCT_MODIFIER) &&
            info->Effects[EFFECT_0].MiscValue == SPELLMOD_CASTING_TIME &&
            info->ProcFlags == PROC_FLAG_DONE_MELEE_AUTO_ATTACK && !info->ProcCharges)
        {
            info->ProcFlags = PROC_FLAG_NONE;
            info->ProcCharges = 1;
        }
        if (info->Id == SPELL_HURRICANES_BUFF &&
            info->Effects[EFFECT_0].ApplyAuraName == SPELL_AURA_MOD_DAMAGE_PERCENT_DONE &&
            !info->Effects[EFFECT_0].MiscValue)
            info->Effects[EFFECT_0].MiscValue = SPELL_SCHOOL_MASK_ALL;
        if (info->Id == SPELL_UNBOUND_ELEMENTALIST)
            ApplyUnboundElementalistContract(info);
    }
};

class spell_ascension_stormbringer_cooldown_reduction : public SpellScript
{
    PrepareSpellScript(spell_ascension_stormbringer_cooldown_reduction);

    bool Load() override
    {
        return GetCaster()->IsPlayer() && GetCaster()->getClass() == CLASS_STORMBRINGER;
    }

    void Reduce(SpellEffIndex index)
    {
        PreventHitDefaultEffect(index);
        ReduceRankCooldowns(GetHitPlayer(), uint32(GetSpellInfo()->Effects[index].MiscValue), GetEffectValue());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ascension_stormbringer_cooldown_reduction::Reduce,
            EFFECT_ALL, SPELL_EFFECT_ASCENSION_MODIFY_COOLDOWN);
    }
};

class spell_ascension_stormbringer_waterfall : public SpellScript
{
    PrepareSpellScript(spell_ascension_stormbringer_waterfall);

    bool Load() override
    {
        return GetCaster()->IsPlayer() && GetCaster()->getClass() == CLASS_STORMBRINGER;
    }

    void Reduce(SpellEffIndex index)
    {
        PreventHitDefaultEffect(index);
        Player* player = GetHitPlayer();
        int32 const delta = GetEffectValue();
        if (index != EFFECT_0 || !player || delta >= 0)
            return;
        uint32 const family = GetSpellInfo()->SpellFamilyName;
        std::vector<uint32> cooldowns;
        for (auto const& entry : player->GetSpellCooldownMap())
            if (SpellInfo const* info = sSpellMgr->GetSpellInfo(entry.first))
                if (info->SpellFamilyName == family)
                    cooldowns.push_back(entry.first);
        for (uint32 spell : cooldowns)
        {
            if (uint64(-int64(delta)) >= player->GetSpellCooldownDelay(spell))
                player->RemoveSpellCooldown(spell, true);
            else
                player->ModifySpellCooldown(spell, delta);
        }
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ascension_stormbringer_waterfall::Reduce,
            EFFECT_ALL, SPELL_EFFECT_ASCENSION_MODIFY_COOLDOWN);
    }
};

class aura_ascension_barometric_pressure : public AuraScript
{
    PrepareAuraScript(aura_ascension_barometric_pressure);

    bool Validate(SpellInfo const*) override { return ValidateSpellInfo({SPELL_BAROMETRIC_SLOW}); }

    void Apply(AuraEffect const*, AuraEffectHandleModes)
    {
        if (GetCaster() && GetCaster() == GetTarget())
            GetCaster()->AddAura(SPELL_BAROMETRIC_SLOW, GetTarget());
    }

    void OnRemove(AuraEffect const*, AuraEffectHandleModes)
    {
        if (GetCasterGUID() == GetTarget()->GetGUID())
            GetTarget()->RemoveAurasDueToSpell(SPELL_BAROMETRIC_SLOW, GetCasterGUID());
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(aura_ascension_barometric_pressure::Apply,
            EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_barometric_pressure::OnRemove,
            EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

constexpr std::array<uint32, 2> CRUSHING_PRESSURE_FIELDS = {SPELL_CRUSHING_PRESSURE_FIELD,
    SPELL_CRUSHING_PRESSURE_HORROR_FIELD};

class stormbringer_crushing_pressure_field : public UnitScript
{
public:
    stormbringer_crushing_pressure_field() : UnitScript("stormbringer_crushing_pressure_field", true,
        {UNITHOOK_ON_AURA_APPLY, UNITHOOK_ON_AURA_REMOVE}) { }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        if (!aura || aura->GetId() != SPELL_CRUSHING_PRESSURE || aura->GetCasterGUID() != unit->GetGUID())
            return;
        for (uint32 field : CRUSHING_PRESSURE_FIELDS)
            unit->AddAura(field, unit);
    }

    void OnAuraRemove(Unit* unit, AuraApplication* application, AuraRemoveMode) override
    {
        Aura const* aura = application ? application->GetBase() : nullptr;
        if (!aura || aura->GetId() != SPELL_CRUSHING_PRESSURE || aura->GetCasterGUID() != unit->GetGUID())
            return;
        for (uint32 field : CRUSHING_PRESSURE_FIELDS)
            unit->RemoveAurasDueToSpell(field, unit->GetGUID());
    }
};

class stormbringer_overload_mechanical_player_duration : public AllSpellScript
{
public:
    stormbringer_overload_mechanical_player_duration() : AllSpellScript(
        "stormbringer_overload_mechanical_player_duration", {ALLSPELLHOOK_ON_CALC_MAX_DURATION}) { }

    void OnCalcMaxDuration(Aura const* aura, int32& duration) override
    {
        if (aura->GetId() != SPELL_OVERLOAD_MECHANICAL || !aura->GetOwner() || !aura->GetOwner()->IsPlayer() ||
            duration <= OVERLOAD_MECHANICAL_PLAYER_DURATION_MS)
            return;
        duration = OVERLOAD_MECHANICAL_PLAYER_DURATION_MS;
    }
};

class stormbringer_pressure_crowd_control_duration : public AllSpellScript
{
public:
    stormbringer_pressure_crowd_control_duration() : AllSpellScript("stormbringer_pressure_crowd_control_duration",
        {ALLSPELLHOOK_ON_CALC_MAX_DURATION}) { }

    void OnCalcMaxDuration(Aura const* aura, int32& duration) override
    {
        Unit const* target = aura->GetOwner() ? aura->GetOwner()->ToUnit() : nullptr;
        if (!target || duration <= 0)
            return;
        SpellInfo const* info = aura->GetSpellInfo();
        if (info->IsPositive() || info->HasAttribute(SPELL_ATTR7_NO_TARGET_DURATION_MOD))
            return;
        uint64 const mechanics = info->GetAllEffectsMechanicMask();
        int32 raised = 0;
        for (AuraEffect const* effect : target->GetAuraEffectsByType(SPELL_AURA_MECHANIC_DURATION_MOD))
        {
            int32 const mechanic = effect->GetMiscValue();
            if (effect->GetSpellInfo()->SpellFamilyName != 22 || effect->GetAmount() <= 0 || mechanic <= 0 ||
                mechanic > MECHANIC_ENRAGED || !(mechanics & (1ULL << mechanic)) ||
                (mechanic == MECHANIC_SNARE && (mechanics & (1ULL << MECHANIC_DISORIENTED))))
                continue;
            raised = std::max(raised, effect->GetAmount());
        }
        if (raised)
            AddPct(duration, raised);
    }
};

struct KineticEnergyExpiry final : DataMap::Base
{
    uint64 ApplySequence = std::numeric_limits<uint64>::max();
    Milliseconds Deadline = 0ms;
};

class stormbringer_kinetic_energy_duration : public UnitScript
{
public:
    stormbringer_kinetic_energy_duration() : UnitScript("stormbringer_kinetic_energy_duration", true,
        {UNITHOOK_ON_AURA_APPLY}) { }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        if (!aura || aura->GetId() != SPELL_KINETIC_ENERGY || !unit->IsPlayer() ||
            unit->getClass() != CLASS_STORMBRINGER || aura->GetCasterGUID() != unit->GetGUID())
            return;
        KineticEnergyExpiry* expiry = unit->CustomData.GetDefault<KineticEnergyExpiry>("stormbringer_kinetic_energy");
        Milliseconds const now = GameTime::GetGameTimeMS();
        if (expiry->ApplySequence == aura->GetApplySequence() && expiry->Deadline > now)
        {
            aura->SetDuration(int32((expiry->Deadline - now).count()));
            return;
        }
        expiry->ApplySequence = aura->GetApplySequence();
        expiry->Deadline = now + Milliseconds(aura->GetDuration());
    }
};

class aura_ascension_electrical_charge : public AuraScript
{
    PrepareAuraScript(aura_ascension_electrical_charge);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({SPELL_ELECTRICAL_CHARGE, SPELL_CHARGED_CONDUIT});
    }

    void Tick(AuraEffect const*)
    {
        PreventDefaultAction();
        Unit* owner = GetTarget();
        if (owner->isMoving() || owner->HasAura(SPELL_CHARGED_CONDUIT))
            return;
        owner->CastSpell(owner, SPELL_ELECTRICAL_CHARGE, true);
        if (Aura* charges = owner->GetAura(SPELL_ELECTRICAL_CHARGE))
            if (charges->GetStackAmount() >= sSpellMgr->GetSpellInfo(SPELL_ELECTRICAL_CHARGE)->StackAmount)
                owner->CastSpell(owner, SPELL_CHARGED_CONDUIT, true);
    }

    void OnRemove(AuraEffect const*, AuraEffectHandleModes)
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_CHARGED_CONDUIT);
        GetTarget()->RemoveAurasDueToSpell(SPELL_ELECTRICAL_CHARGE);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(aura_ascension_electrical_charge::Tick,
            EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_electrical_charge::OnRemove,
            EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

class aura_ascension_dark_skies : public AuraScript
{
    PrepareAuraScript(aura_ascension_dark_skies);

    bool Validate(SpellInfo const*) override { return ValidateSpellInfo({SPELL_DARK_SKIES_BUFF}); }

    bool Check(ProcEventInfo& event)
    {
        Unit* player = GetTarget();
        Unit* victim = event.GetActionTarget();
        return player->IsPlayer() && player->getClass() == CLASS_STORMBRINGER && player->IsAlive() &&
            GetCaster() == player && event.GetActor() == player && victim && victim != player &&
            !player->IsFriendlyTo(victim) && event.GetDamageInfo() && event.GetDamageInfo()->GetDamage();
    }

    void Proc(AuraEffect const*, ProcEventInfo& event)
    {
        PreventDefaultAction();
        Unit* player = GetTarget();
        if (event.GetHitMask() & PROC_HIT_CRITICAL)
            player->RemoveAurasDueToSpell(SPELL_DARK_SKIES_BUFF);
        else
            player->CastSpell(player, SPELL_DARK_SKIES_BUFF, true);
    }

    void Remove(AuraEffect const*, AuraEffectHandleModes)
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_DARK_SKIES_BUFF);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_dark_skies::Check);
        OnEffectProc += AuraEffectProcFn(aura_ascension_dark_skies::Proc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_dark_skies::Remove,
            EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

class aura_ascension_thorims_gift : public AuraScript
{
    PrepareAuraScript(aura_ascension_thorims_gift);

    bool Validate(SpellInfo const* info) override
    {
        return info->Id == SPELL_THORIMS_GIFT &&
            info->Effects[EFFECT_0].TriggerSpell == SPELL_THORIMS_GIFT_PATCH &&
            ValidateSpellInfo({SPELL_THORIMS_GIFT_PATCH});
    }

    bool Load() override
    {
        return GetUnitOwner()->IsPlayer() && GetUnitOwner()->getClass() == CLASS_STORMBRINGER;
    }

    bool Check(ProcEventInfo& event)
    {
        DamageInfo const* damage = event.GetDamageInfo();
        Unit* victim = event.GetActionTarget();
        return event.GetActor() == GetTarget() && victim && victim != GetTarget() &&
            !GetTarget()->IsFriendlyTo(victim) && damage && damage->GetDamage();
    }

    void Proc(AuraEffect const* effect, ProcEventInfo& event)
    {
        PreventDefaultAction();
        uint64 amount = uint64(event.GetDamageInfo()->GetDamage()) * std::clamp(effect->GetAmount(), 0, 100) / 100;
        if (amount)
            GetTarget()->CastCustomSpell(SPELL_THORIMS_GIFT_PATCH, SPELLVALUE_BASE_POINT0,
                int32(std::min<uint64>(amount, std::numeric_limits<int32>::max())),
                event.GetActionTarget(), TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_thorims_gift::Check);
        OnEffectProc += AuraEffectProcFn(aura_ascension_thorims_gift::Proc, EFFECT_0, AuraType(354));
    }
};

class aura_ascension_charged_conduit : public AuraScript
{
    PrepareAuraScript(aura_ascension_charged_conduit);

    void OnRemove(AuraEffect const*, AuraEffectHandleModes)
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_ELECTRICAL_CHARGE);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_charged_conduit::OnRemove,
            EFFECT_1, SPELL_AURA_HASTE_SPELLS, AURA_EFFECT_HANDLE_REAL);
    }
};

class aura_ascension_stormcloak : public AuraScript
{
    PrepareAuraScript(aura_ascension_stormcloak);

    void Calculate(AuraEffect const*, int32& amount, bool& recalculate)
    {
        amount = -1;
        recalculate = false;
    }

    void Absorb(AuraEffect*, DamageInfo& damage, uint32& absorb)
    {
        absorb = 0;
        AuraEffect const* halved = GetEffect(EFFECT_2);
        if (!halved || halved->GetAmount() <= 0 || damage.GetDamageType() == DOT)
            return;
        if (!roll_chance_i(int32(GetSpellInfo()->ProcChance)))
            return;
        absorb = uint32(uint64(damage.GetDamage()) * uint32(halved->GetAmount()) / 100);
    }

    void Register() override
    {
        DoEffectCalcAmount +=
            AuraEffectCalcAmountFn(aura_ascension_stormcloak::Calculate, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
        OnEffectAbsorb += AuraEffectAbsorbFn(aura_ascension_stormcloak::Absorb, EFFECT_0);
    }
};

class aura_ascension_invigorating_winds : public AuraScript
{
    PrepareAuraScript(aura_ascension_invigorating_winds);

    void SetImmunity(bool apply)
    {
        Unit* ally = GetTarget();
        ally->ApplySpellImmune(GetId(), IMMUNITY_MECHANIC, MECHANIC_SILENCE, apply);
        ally->ApplySpellImmune(GetId(), IMMUNITY_MECHANIC, MECHANIC_INTERRUPT, apply);
    }

    void Apply(AuraEffect const*, AuraEffectHandleModes)
    {
        SetImmunity(true);
    }

    void OnRemove(AuraEffect const*, AuraEffectHandleModes)
    {
        SetImmunity(false);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(aura_ascension_invigorating_winds::Apply,
            EFFECT_1, SPELL_AURA_REDUCE_PUSHBACK, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_invigorating_winds::OnRemove,
            EFFECT_1, SPELL_AURA_REDUCE_PUSHBACK, AURA_EFFECT_HANDLE_REAL);
    }
};

class aura_ascension_lightning_cage : public AuraScript
{
    PrepareAuraScript(aura_ascension_lightning_cage);

    bool Validate(SpellInfo const*) override { return ValidateSpellInfo({SPELL_LIGHTNING_CAGE_BARRIER}); }

    void Apply(AuraEffect const*, AuraEffectHandleModes)
    {
        Player* owner = GetTarget()->ToPlayer();
        if (!owner || !owner->HasSpell(SPELL_STORM_BARRIER))
            return;
        if (Aura* barrier = owner->AddAura(SPELL_LIGHTNING_CAGE_BARRIER, owner))
        {
            barrier->SetMaxDuration(GetAura()->GetMaxDuration());
            barrier->SetDuration(GetAura()->GetDuration());
        }
    }

    void OnRemove(AuraEffect const*, AuraEffectHandleModes)
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_LIGHTNING_CAGE_BARRIER);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(aura_ascension_lightning_cage::Apply,
            EFFECT_0, SPELL_AURA_MOD_DECREASE_SPEED, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_lightning_cage::OnRemove,
            EFFECT_0, SPELL_AURA_MOD_DECREASE_SPEED, AURA_EFFECT_HANDLE_REAL);
    }
};

class spell_ascension_stormbringer_aether_current : public SpellScript
{
    PrepareSpellScript(spell_ascension_stormbringer_aether_current);

    void SuppressHover(SpellEffIndex index)
    {
        PreventHitDefaultEffect(index);
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_ascension_stormbringer_aether_current::SuppressHover,
            EFFECT_1, SPELL_EFFECT_APPLY_AURA);
    }
};

class aura_ascension_stormbringer_aether_current : public AuraScript
{
    PrepareAuraScript(aura_ascension_stormbringer_aether_current);

    static constexpr uint32 SPELL_AETHER_CURRENT_GLIDE = 531516;

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({SPELL_AETHER_CURRENT_GLIDE});
    }

    void ApplyGlide(AuraEffect const*, AuraEffectHandleModes)
    {
        Unit* target = GetTarget();
        Unit* source = GetCaster();
        if (!source)
            source = target;
        if (Aura* glide = source->AddAura(SPELL_AETHER_CURRENT_GLIDE, target))
        {
            glide->SetMaxDuration(GetMaxDuration());
            glide->SetDuration(GetDuration());
        }
    }

    void RemoveGlide(AuraEffect const*, AuraEffectHandleModes)
    {
        Unit* target = GetTarget();
        target->RemoveAura(SPELL_AETHER_CURRENT_GLIDE, GetCasterGUID());
        if (!target->HasAura(GetId()))
            target->RemoveAurasDueToSpell(SPELL_AETHER_CURRENT_GLIDE);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(aura_ascension_stormbringer_aether_current::ApplyGlide,
            EFFECT_0, SPELL_AURA_FEATHER_FALL, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_stormbringer_aether_current::RemoveGlide,
            EFFECT_0, SPELL_AURA_FEATHER_FALL, AURA_EFFECT_HANDLE_REAL);
    }
};
}

void AddSC_AscensionStormbringerTalents()
{
    new stormbringer_talent_casts();
    new stormbringer_pulse_conversion();
    new stormbringer_resource_contracts();
    RegisterSpellScript(spell_ascension_stormbringer_cooldown_reduction);
    RegisterSpellScript(spell_ascension_stormbringer_waterfall);
    RegisterSpellAndAuraScriptPair(spell_ascension_stormbringer_aether_current,
        aura_ascension_stormbringer_aether_current);
    RegisterSpellScript(aura_ascension_barometric_pressure);
    new stormbringer_crushing_pressure_field();
    new stormbringer_overload_mechanical_player_duration();
    new stormbringer_pressure_crowd_control_duration();
    new stormbringer_kinetic_energy_duration();
    RegisterSpellScript(aura_ascension_electrical_charge);
    RegisterSpellScript(aura_ascension_thorims_gift);
    RegisterSpellScript(aura_ascension_charged_conduit);
    RegisterSpellScript(aura_ascension_dark_skies);
    RegisterSpellScript(aura_ascension_stormcloak);
    RegisterSpellScript(aura_ascension_invigorating_winds);
    RegisterSpellScript(aura_ascension_lightning_cage);
}
