/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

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
        value += std::max(0.0f, player->GetTotalAttackPowerValue(BASE_ATTACK));
        value = std::min(value, float(std::numeric_limits<int32>::max() / 2));
    }
};
}

void AddAscensionRangerScalingScripts()
{
    RegisterSpellScript(spell_ascension_ranger_skullpiercer);
    RegisterSpellScript(spell_ascension_ranger_nerve_venom);
    RegisterSpellScript(spell_ascension_ranger_burning_toxin);
    RegisterSpellAndAuraScriptPair(spell_ascension_ranger_toxic_dart, aura_ascension_ranger_toxic_dart);
    new ranger_quick_witted_scaling();
}
