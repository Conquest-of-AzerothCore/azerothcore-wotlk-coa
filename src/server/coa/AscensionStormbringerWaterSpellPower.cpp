/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "Player.h"
#include "ScriptMgr.h"
#include "SpellDefines.h"
#include "SpellInfo.h"

#include <algorithm>
#include <array>

namespace
{
struct HigherSchoolSpellPowerTerm
{
    uint32 FirstSpellId;
    uint32 LastSpellId;
    float FrostCoefficient;
    float NatureCoefficient;
    SpellEffIndex DamageEffect = EFFECT_0;
};

constexpr std::array<HigherSchoolSpellPowerTerm, 9> HIGHER_SCHOOL_SPELL_POWER_TERMS =
{{
    { 807105, 807111, 0.571f, 0.871f },
    { 503352, 503360, 1.0f, 1.5f },
    { 804017, 804017, 1.0f, 1.5f },
    { 806400, 806400, 0.3f, 0.3f },
    { 807713, 807717, 0.3f, 0.3f },
    { 806308, 806308, 0.42f, 0.42f },
    { 806455, 806455, 0.64f, 0.64f, EFFECT_1 },
    { 806408, 806408, 1.0f, 1.0f },
    { 567560, 567560, 0.585f, 0.35f }
}};

HigherSchoolSpellPowerTerm const* FindHigherSchoolSpellPowerTerm(uint32 spellId)
{
    auto const term = std::find_if(HIGHER_SCHOOL_SPELL_POWER_TERMS.begin(), HIGHER_SCHOOL_SPELL_POWER_TERMS.end(),
        [spellId](HigherSchoolSpellPowerTerm const& candidate)
        {
            return spellId >= candidate.FirstSpellId && spellId <= candidate.LastSpellId;
        });
    return term != HIGHER_SCHOOL_SPELL_POWER_TERMS.end() ? &*term : nullptr;
}

class stormbringer_higher_school_spell_power : public UnitScript
{
public:
    stormbringer_higher_school_spell_power() : UnitScript("stormbringer_higher_school_spell_power", true,
        {UNITHOOK_MODIFY_SPELL_EFFECT_BASE_VALUE}) { }

    void ModifySpellEffectBaseValue(Unit const* caster, SpellInfo const* info, uint8 index, float& value) override
    {
        if (!caster || !caster->IsPlayer() || caster->getClass() != CLASS_STORMBRINGER || index >= MAX_SPELL_EFFECTS ||
            !info->Effects[index].IsEffect(SPELL_EFFECT_SCHOOL_DAMAGE))
            return;

        HigherSchoolSpellPowerTerm const* term = FindHigherSchoolSpellPowerTerm(info->Id);
        if (!term || index != term->DamageEffect)
            return;

        Player* player = const_cast<Unit*>(caster)->ToPlayer();
        int32 const frostPower = player->SpellBaseDamageBonusDone(SPELL_SCHOOL_MASK_FROST);
        int32 const naturePower = player->SpellBaseDamageBonusDone(SPELL_SCHOOL_MASK_NATURE);
        bool const frostIsHigher = frostPower > naturePower;
        int32 const power = std::max(0, frostIsHigher ? frostPower : naturePower);
        if (!power)
            return;

        float coefficient = frostIsHigher ? term->FrostCoefficient : term->NatureCoefficient;
        coefficient += player->GetSpellPowerCoefficientFlatBonus(info);
        coefficient = player->ApplyAscensionCoefficientMods(info, false, false, coefficient) * 100.0f;
        player->ApplySpellMod(info->Id, SPELLMOD_BONUS_MULTIPLIER, coefficient);
        value += float(power) * coefficient / 100.0f * player->CalculateLevelPenalty(info);
    }
};
}

void AddSC_AscensionStormbringerWaterSpellPower()
{
    new stormbringer_higher_school_spell_power();
}
