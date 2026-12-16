/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionBattlegroundCombat.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include <algorithm>
#include <cmath>
#include <limits>

namespace
{
class spell_ascension_ranger_skullpiercer : public SpellScript
{
    PrepareSpellScript(spell_ascension_ranger_skullpiercer);

    bool Validate(SpellInfo const* spellInfo) override
    {
        return spellInfo && (spellInfo->Id == 802036 || (spellInfo->Id >= 501715 && spellInfo->Id <= 501723)) &&
            spellInfo->SpellFamilyName == uint32(CLASS_RANGER) + 6 &&
            spellInfo->SpellFamilyFlags == flag96(0, 134217728, 0) &&
            spellInfo->DmgClass == SPELL_DAMAGE_CLASS_RANGED &&
            spellInfo->Effects[EFFECT_0].Effect == SPELL_EFFECT_SCHOOL_DAMAGE &&
            spellInfo->Effects[EFFECT_0].BonusMultiplier == 0.0f &&
            !spellInfo->Effects[EFFECT_1].Effect && !spellInfo->Effects[EFFECT_2].Effect &&
            !sSpellMgr->GetSpellBonusData(spellInfo->Id);
    }

    bool Load() override
    {
        Unit* caster = GetCaster();
        return caster && caster->IsPlayer() && caster->ToPlayer()->getClass() == CLASS_RANGER;
    }

    void ScaleDamage(SpellEffIndex)
    {
        Unit* target = GetHitUnit();
        Unit* caster = GetCaster();
        if (!target || !caster)
            return;

        double melee = caster->GetTotalAttackPowerValue(BASE_ATTACK);
        melee += target->GetTotalAuraModifier(SPELL_AURA_MELEE_ATTACK_POWER_ATTACKER_BONUS);
        double ranged = caster->GetTotalAttackPowerValue(RANGED_ATTACK);
        ranged += target->GetTotalAuraModifier(SPELL_AURA_RANGED_ATTACK_POWER_ATTACKER_BONUS);
        double bonus = 0.25 * ranged + 0.10 * melee;
        float const multiplier = caster->GetSpellAttackPowerCoefficientMultiplier(GetSpellInfo(), false);
        if (multiplier != 1.0f)
            bonus = float(bonus) * multiplier;
        if (!std::isfinite(bonus) || bonus < std::numeric_limits<int32>::min() || bonus > std::numeric_limits<int32>::max())
            return;

        int64 amount = int64(GetEffectValue()) + int32(bonus);
        SetEffectValue(int32(std::clamp<int64>(amount, 0, std::numeric_limits<int32>::max())));
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(spell_ascension_ranger_skullpiercer::ScaleDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

class spell_ascension_ranger_nerve_venom : public SpellScript
{
    PrepareSpellScript(spell_ascension_ranger_nerve_venom);

    bool Validate(SpellInfo const* spellInfo) override
    {
        return spellInfo && spellInfo->Id == 570244 &&
            spellInfo->SpellFamilyName == uint32(CLASS_RANGER) + 6 &&
            spellInfo->DmgClass == SPELL_DAMAGE_CLASS_RANGED &&
            spellInfo->Effects[EFFECT_0].Effect == SPELL_EFFECT_SCHOOL_DAMAGE &&
            spellInfo->Effects[EFFECT_0].BonusMultiplier == 0.0f &&
            !sSpellMgr->GetSpellBonusData(spellInfo->Id);
    }

    bool Load() override
    {
        Unit* caster = GetCaster();
        return caster && caster->IsPlayer() && caster->ToPlayer()->getClass() == CLASS_RANGER;
    }

    void ScaleDamage(SpellEffIndex)
    {
        Unit* target = GetHitUnit();
        Unit* caster = GetCaster();
        if (!target || !caster)
            return;

        double melee = caster->GetTotalAttackPowerValue(BASE_ATTACK);
        melee += target->GetTotalAuraModifier(SPELL_AURA_MELEE_ATTACK_POWER_ATTACKER_BONUS);
        double bonus = 0.05 * melee;
        float const multiplier = caster->GetSpellAttackPowerCoefficientMultiplier(GetSpellInfo(), false);
        if (multiplier != 1.0f)
            bonus = float(bonus) * multiplier;
        if (!std::isfinite(bonus) || bonus < std::numeric_limits<int32>::min() || bonus > std::numeric_limits<int32>::max())
            return;

        int64 amount = int64(GetEffectValue()) + int32(bonus);
        SetEffectValue(int32(std::clamp<int64>(amount, 0, std::numeric_limits<int32>::max())));
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(spell_ascension_ranger_nerve_venom::ScaleDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

class spell_ascension_ranger_burning_toxin : public SpellScript
{
    PrepareSpellScript(spell_ascension_ranger_burning_toxin);

    bool Validate(SpellInfo const* spellInfo) override
    {
        return spellInfo && spellInfo->Id == 570245 &&
            spellInfo->SpellFamilyName == uint32(CLASS_RANGER) + 6 &&
            spellInfo->DmgClass == SPELL_DAMAGE_CLASS_RANGED &&
            spellInfo->Effects[EFFECT_0].Effect == SPELL_EFFECT_SCHOOL_DAMAGE &&
            spellInfo->Effects[EFFECT_0].BonusMultiplier == 0.0f &&
            !sSpellMgr->GetSpellBonusData(spellInfo->Id);
    }

    bool Load() override
    {
        Unit* caster = GetCaster();
        return caster && caster->IsPlayer() && caster->ToPlayer()->getClass() == CLASS_RANGER;
    }

    void ScaleDamage(SpellEffIndex)
    {
        Unit* target = GetHitUnit();
        Unit* caster = GetCaster();
        if (!target || !caster)
            return;

        double melee = caster->GetTotalAttackPowerValue(BASE_ATTACK);
        melee += target->GetTotalAuraModifier(SPELL_AURA_MELEE_ATTACK_POWER_ATTACKER_BONUS);
        double bonus = 0.10 * melee;
        float const multiplier = caster->GetSpellAttackPowerCoefficientMultiplier(GetSpellInfo(), false);
        if (multiplier != 1.0f)
            bonus = float(bonus) * multiplier;
        if (!std::isfinite(bonus) || bonus < std::numeric_limits<int32>::min() || bonus > std::numeric_limits<int32>::max())
            return;

        int64 amount = int64(GetEffectValue()) + int32(bonus);
        SetEffectValue(int32(std::clamp<int64>(amount, 0, std::numeric_limits<int32>::max())));
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(spell_ascension_ranger_burning_toxin::ScaleDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

bool IsToxicDart(SpellInfo const* spellInfo)
{
    return spellInfo && (spellInfo->Id == 807237 || (spellInfo->Id >= 807324 && spellInfo->Id <= 807330)) &&
        spellInfo->SpellFamilyName == uint32(CLASS_RANGER) + 6 &&
        spellInfo->SpellFamilyFlags == flag96(32768, 0, 0) &&
        spellInfo->Effects[EFFECT_0].Effect == SPELL_EFFECT_APPLY_AURA &&
        spellInfo->Effects[EFFECT_0].ApplyAuraName == SPELL_AURA_PERIODIC_DAMAGE &&
        spellInfo->GetMaxDuration() > 0;
}

bool IsRangerCaster(Unit const* caster)
{
    return caster && caster->IsPlayer() && caster->ToPlayer()->getClass() == CLASS_RANGER;
}

float RangedHasteFactor(Unit const* caster)
{
    float const factor = caster->m_modAttackSpeedPct[RANGED_ATTACK];
    return std::isfinite(factor) && factor > 0.0f ? factor : 1.0f;
}

uint32 EffectMask(SpellInfo const* spellInfo)
{
    uint32 mask = 0;
    for (uint8 index = 0; index < MAX_SPELL_EFFECTS; ++index)
        if (spellInfo->Effects[index].IsEffect())
            mask |= 1 << index;
    return mask;
}

class spell_ascension_ranger_toxic_dart : public SpellScript
{
    PrepareSpellScript(spell_ascension_ranger_toxic_dart);

    bool Validate(SpellInfo const* spellInfo) override
    {
        return IsToxicDart(spellInfo);
    }

    bool Load() override
    {
        return IsRangerCaster(GetCaster());
    }

    void HasteDuration(SpellMissInfo missInfo)
    {
        Unit* caster = GetOriginalCaster();
        Unit* target = GetHitUnit();
        if (missInfo != SPELL_MISS_NONE || !caster || !target)
            return;

        SpellInfo const* spellInfo = GetSpellInfo();
        int32 duration = spellInfo->GetMaxDuration();
        if (Player* modOwner = caster->GetSpellModOwner())
            modOwner->ApplySpellMod(spellInfo->Id, SPELLMOD_DURATION, duration);
        duration = caster->ModSpellDuration(spellInfo, target, duration, spellInfo->IsPositive(),
            EffectMask(spellInfo));
        duration = int32(duration * RangedHasteFactor(caster));
        if (duration > 0)
            GetSpell()->SetSpellValue(SPELLVALUE_AURA_DURATION, duration);
    }

    void Register() override
    {
        BeforeHit += BeforeSpellHitFn(spell_ascension_ranger_toxic_dart::HasteDuration);
    }
};

class aura_ascension_ranger_toxic_dart : public AuraScript
{
    PrepareAuraScript(aura_ascension_ranger_toxic_dart);

    bool Validate(SpellInfo const* spellInfo) override
    {
        return IsToxicDart(spellInfo);
    }

    void HastePeriod(AuraEffect const*, bool& isPeriodic, int32& amplitude)
    {
        Unit* caster = GetCaster();
        if (isPeriodic && amplitude > 0 && IsRangerCaster(caster))
            amplitude = std::max(1, int32(amplitude * RangedHasteFactor(caster)));
    }

    void Register() override
    {
        DoEffectCalcPeriodic += AuraEffectCalcPeriodicFn(aura_ascension_ranger_toxic_dart::HastePeriod, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE);
    }
};

class ranger_quick_witted_scaling : public UnitScript
{
public:
    ranger_quick_witted_scaling() : UnitScript("ranger_quick_witted_scaling", true,
        {UNITHOOK_MODIFY_SPELL_EFFECT_BASE_VALUE}) { }

    void ModifySpellEffectBaseValue(Unit const* caster, SpellInfo const* info, uint8 index, float& value) override
    {
        constexpr uint32 QuickWittedStab = 704314;
        Player const* player = caster ? caster->ToPlayer() : nullptr;
        if (info->Id != QuickWittedStab || index != EFFECT_1 || !player || player->getClass() != CLASS_RANGER)
            return;
        value += std::max(0.0f, AscensionBattlegroundCombat::StatTermReader(const_cast<Player*>(player), info, index)
            .AttackPower(BASE_ATTACK));
        value = std::min(value, float(std::numeric_limits<int32>::max() / 2));
    }
};

enum class SharpshooterShare : uint8
{
    None,
    Percent,
    Duration
};

constexpr uint32 SharpshooterPassive = 582855;
constexpr uint32 AdvantageQuillsCompanion = 801429;
constexpr uint32 AdvantageDurationCompanion = 801700;
constexpr uint32 AdvantageStacks = 804329;
constexpr uint32 AdvantageFamilyFlags = 2097152;

SharpshooterShare GetSharpshooterShare(uint32 spellId, uint8 index)
{
    switch (spellId)
    {
        case AdvantageQuillsCompanion:
            return index == EFFECT_1 ? SharpshooterShare::None : SharpshooterShare::Percent;
        case AdvantageDurationCompanion:
            return index == EFFECT_1 ? SharpshooterShare::Percent : SharpshooterShare::Duration;
        case AdvantageStacks:
            return index == EFFECT_1 ? SharpshooterShare::Duration : SharpshooterShare::Percent;
        default:
            return SharpshooterShare::None;
    }
}

void NeutralizeSharpshooterFlatModifier(SpellInfo* info)
{
    if (info->Id != SharpshooterPassive)
        return;
    SpellEffectInfo& modifier = info->Effects[EFFECT_0];
    if (info->SpellFamilyName == uint32(CLASS_RANGER) + 6 && modifier.Effect == SPELL_EFFECT_APPLY_AURA &&
        modifier.ApplyAuraName == SPELL_AURA_ADD_FLAT_MODIFIER && modifier.MiscValue == SPELLMOD_ALL_EFFECTS &&
        modifier.BasePoints == 24 && modifier.DieSides == 1 &&
        modifier.TargetA.GetTarget() == TARGET_UNIT_CASTER &&
        modifier.SpellClassMask == flag96(0, AdvantageFamilyFlags, 0))
        modifier.ApplyAuraName = SPELL_AURA_DUMMY;
    else
        LOG_ERROR("coa", "Skipped unexpected Sharpshooter record {}", info->Id);
}

class ranger_sharpshooter_contract : public GlobalScript
{
public:
    ranger_sharpshooter_contract() : GlobalScript("ranger_sharpshooter_contract",
        {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR}) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (info)
            NeutralizeSharpshooterFlatModifier(info);
    }
};

class ranger_sharpshooter_scaling : public UnitScript
{
public:
    ranger_sharpshooter_scaling() : UnitScript("ranger_sharpshooter_scaling", true,
        {UNITHOOK_MODIFY_SPELL_EFFECT_BASE_VALUE}) { }

    void ModifySpellEffectBaseValue(Unit const* caster, SpellInfo const* info, uint8 index, float& value) override
    {
        SharpshooterShare const share = GetSharpshooterShare(info->Id, index);
        if (share == SharpshooterShare::None)
            return;
        Player const* player = caster ? caster->ToPlayer() : nullptr;
        if (!player || player->getClass() != CLASS_RANGER || !player->HasAura(SharpshooterPassive))
            return;
        SpellInfo const* passive = sSpellMgr->GetSpellInfo(SharpshooterPassive);
        if (!passive)
            return;
        float const percent = float(passive->Effects[EFFECT_0].CalcValue());
        if (share == SharpshooterShare::Percent)
            value += value * percent / 100.0f;
        else
            value += percent;
    }
};

class ranger_sharpshooter_recalculation : public PlayerScript
{
public:
    ranger_sharpshooter_recalculation() : PlayerScript("ranger_sharpshooter_recalculation",
        {PLAYERHOOK_ON_LEARN_SPELL, PLAYERHOOK_ON_FORGOT_SPELL}) { }

    void OnPlayerLearnSpell(Player* player, uint32 spellId) override
    {
        Recalculate(player, spellId);
    }

    void OnPlayerForgotSpell(Player* player, uint32 spellId) override
    {
        Recalculate(player, spellId);
    }

private:
    static void Recalculate(Player* player, uint32 spellId)
    {
        if (spellId != SharpshooterPassive || !player || player->getClass() != CLASS_RANGER)
            return;
        for (uint32 id : {AdvantageQuillsCompanion, AdvantageDurationCompanion, AdvantageStacks})
            if (Aura* aura = player->GetAura(id, player->GetGUID()))
                aura->RecalculateAmountOfEffects();
    }
};

class spell_ascension_ranger_waterskin : public SpellScript
{
    PrepareSpellScript(spell_ascension_ranger_waterskin);

    bool Validate(SpellInfo const* spellInfo) override
    {
        return spellInfo && (spellInfo->Id == 800269 || (spellInfo->Id >= 501748 && spellInfo->Id <= 501756)) &&
            spellInfo->SpellFamilyName == uint32(CLASS_RANGER) + 6 &&
            spellInfo->Effects[EFFECT_1].Effect == SPELL_EFFECT_ENERGIZE_PCT &&
            spellInfo->Effects[EFFECT_1].MiscValueB == 1 &&
            spellInfo->Effects[EFFECT_2].Effect == SPELL_EFFECT_ENERGIZE_PCT &&
            spellInfo->Effects[EFFECT_2].MiscValueB == 1;
    }

    void EnergizeMissingPower(SpellEffIndex index)
    {
        PreventHitDefaultEffect(index);
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!caster || !target || !target->IsAlive())
            return;
        if (target->HasUnitState(UNIT_STATE_ISOLATED))
        {
            caster->SendSpellDamageImmune(target, GetSpellInfo()->Id);
            return;
        }
        int32 misc = GetSpellInfo()->Effects[index].MiscValue;
        if (misc < 0 || misc >= int32(MAX_POWERS))
            return;
        Powers power = Powers(misc);
        if (target->IsPlayer() && !target->CanReceivePowerFromSpell(power))
            return;
        uint32 maximum = target->GetMaxPower(power);
        uint32 current = target->GetPower(power);
        if (maximum <= current)
            return;
        if (uint32 gain = CalculatePct(maximum - current, GetEffectValue()))
            caster->EnergizeBySpell(target, GetSpellInfo()->Id, gain, power);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ascension_ranger_waterskin::EnergizeMissingPower,
            EFFECT_1, SPELL_EFFECT_ENERGIZE_PCT);
        OnEffectHitTarget += SpellEffectFn(spell_ascension_ranger_waterskin::EnergizeMissingPower,
            EFFECT_2, SPELL_EFFECT_ENERGIZE_PCT);
    }
};
}

void AddAscensionRangerScalingScripts()
{
    RegisterSpellScript(spell_ascension_ranger_skullpiercer);
    RegisterSpellScript(spell_ascension_ranger_nerve_venom);
    RegisterSpellScript(spell_ascension_ranger_burning_toxin);
    RegisterSpellAndAuraScriptPair(spell_ascension_ranger_toxic_dart, aura_ascension_ranger_toxic_dart);
    RegisterSpellScript(spell_ascension_ranger_waterskin);
    new ranger_quick_witted_scaling();
    new ranger_sharpshooter_contract();
    new ranger_sharpshooter_scaling();
    new ranger_sharpshooter_recalculation();
}
