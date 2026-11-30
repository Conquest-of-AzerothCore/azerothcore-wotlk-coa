/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "Item.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellScript.h"
#include <algorithm>
#include <limits>

namespace
{
bool IsDagger(Item const* weapon)
{
    return weapon && weapon->GetTemplate()->SubClass == ITEM_SUBCLASS_WEAPON_DAGGER;
}

bool HasDaggerInEitherHand(Player const* player)
{
    return player && (IsDagger(player->GetWeaponForAttack(BASE_ATTACK, true)) ||
        IsDagger(player->GetWeaponForAttack(OFF_ATTACK, true)));
}

bool IsRangerCaster(Unit const* caster)
{
    return caster && caster->IsPlayer() && caster->ToPlayer()->getClass() == CLASS_RANGER;
}

void ScaleWeaponPercent(Spell* spell, SpellEffIndex effect, SpellValueMod basePoint, int64 numerator,
    int64 denominator)
{
    int64 const percent = (int64(spell->GetSpellValue()->EffectBasePoints[effect]) + 1) * numerator / denominator;
    spell->SetSpellValue(basePoint, int32(std::clamp<int64>(percent, 0, std::numeric_limits<int32>::max())));
}

class spell_ascension_ranger_assault : public SpellScript
{
    PrepareSpellScript(spell_ascension_ranger_assault);

    bool _scaled = false;

    bool Validate(SpellInfo const* spellInfo) override
    {
        return spellInfo && (spellInfo->Id == 803108 || (spellInfo->Id >= 503099 && spellInfo->Id <= 503105)) &&
            spellInfo->SpellFamilyName == uint32(CLASS_RANGER) + 6 &&
            spellInfo->SpellFamilyFlags == flag96(0, 32768, 0) && spellInfo->DmgClass == SPELL_DAMAGE_CLASS_MELEE &&
            spellInfo->Effects[EFFECT_0].Effect == SPELL_EFFECT_SCHOOL_DAMAGE &&
            spellInfo->Effects[EFFECT_2].Effect == SPELL_EFFECT_WEAPON_PERCENT_DAMAGE &&
            spellInfo->Effects[EFFECT_2].BasePoints == 99 && spellInfo->Effects[EFFECT_2].DieSides == 1;
    }

    bool Load() override
    {
        return IsRangerCaster(GetCaster());
    }

    void ScaleWeaponDamage(SpellEffIndex)
    {
        if (_scaled)
            return;
        _scaled = true;

        if (!HasDaggerInEitherHand(GetCaster() ? GetCaster()->ToPlayer() : nullptr))
            return;

        ScaleWeaponPercent(GetSpell(), EFFECT_2, SPELLVALUE_BASE_POINT2, 7, 4);
    }

    void Register() override
    {
        OnEffectLaunch += SpellEffectFn(spell_ascension_ranger_assault::ScaleWeaponDamage, EFFECT_2, SPELL_EFFECT_WEAPON_PERCENT_DAMAGE);
    }
};

class spell_ascension_ranger_flank : public SpellScript
{
    PrepareSpellScript(spell_ascension_ranger_flank);

    bool _scaled = false;

    bool Validate(SpellInfo const* spellInfo) override
    {
        return spellInfo && (spellInfo->Id == 804940 || spellInfo->Id == 582530 ||
            (spellInfo->Id >= 805082 && spellInfo->Id <= 805088)) &&
            spellInfo->SpellFamilyName == uint32(CLASS_RANGER) + 6 &&
            spellInfo->SpellFamilyFlags == flag96(0, 131072, 0) && spellInfo->DmgClass == SPELL_DAMAGE_CLASS_MELEE &&
            spellInfo->Effects[EFFECT_0].Effect == SPELL_EFFECT_NORMALIZED_WEAPON_DMG &&
            spellInfo->Effects[EFFECT_1].Effect == SPELL_EFFECT_WEAPON_PERCENT_DAMAGE &&
            spellInfo->Effects[EFFECT_1].BasePoints == 149 && spellInfo->Effects[EFFECT_1].DieSides == 1;
    }

    bool Load() override
    {
        return IsRangerCaster(GetCaster());
    }

    void ScaleWeaponDamage(SpellEffIndex)
    {
        if (_scaled)
            return;
        _scaled = true;

        if (!HasDaggerInEitherHand(GetCaster() ? GetCaster()->ToPlayer() : nullptr))
            return;

        ScaleWeaponPercent(GetSpell(), EFFECT_1, SPELLVALUE_BASE_POINT1, 2, 1);
    }

    void Register() override
    {
        OnEffectLaunch += SpellEffectFn(spell_ascension_ranger_flank::ScaleWeaponDamage, EFFECT_1, SPELL_EFFECT_WEAPON_PERCENT_DAMAGE);
    }
};

class aura_ascension_ranger_marked_for_death : public AuraScript
{
    PrepareAuraScript(aura_ascension_ranger_marked_for_death);

    bool Check(ProcEventInfo&)
    {
        return HasDaggerInEitherHand(GetTarget()->ToPlayer());
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_ranger_marked_for_death::Check);
    }
};

class spell_ascension_ranger_vipers_bite_strike : public SpellScript
{
    PrepareSpellScript(spell_ascension_ranger_vipers_bite_strike);

    static constexpr uint32 VipersBite = 803104;
    static constexpr uint32 VipersBiteStrike = 803105;

    bool Validate(SpellInfo const* spellInfo) override
    {
        return spellInfo && spellInfo->Id == VipersBiteStrike &&
            spellInfo->SpellFamilyName == uint32(CLASS_RANGER) + 6 &&
            spellInfo->GetSchoolMask() == SPELL_SCHOOL_MASK_NORMAL &&
            spellInfo->Effects[EFFECT_0].Effect == SPELL_EFFECT_WEAPON_PERCENT_DAMAGE;
    }

    bool Load() override
    {
        return IsRangerCaster(GetCaster());
    }

    void ConvertToNature()
    {
        SpellInfo const* trigger = GetSpell()->GetTriggeredByAuraSpellInfo();
        Unit* target = GetExplTargetUnit();
        if (trigger && trigger->Id == VipersBite && target && target->HasAuraState(AURA_STATE_ASCENSION_POISONED))
            GetSpell()->SetSpellSchoolMask(SPELL_SCHOOL_MASK_NATURE);
    }

    void Register() override
    {
        BeforeCast += SpellCastFn(spell_ascension_ranger_vipers_bite_strike::ConvertToNature);
    }
};
}

void AddAscensionRangerAssaultScripts()
{
    RegisterSpellScript(spell_ascension_ranger_assault);
    RegisterSpellScript(spell_ascension_ranger_flank);
    RegisterSpellScript(aura_ascension_ranger_marked_for_death);
    RegisterSpellScript(spell_ascension_ranger_vipers_bite_strike);
}
