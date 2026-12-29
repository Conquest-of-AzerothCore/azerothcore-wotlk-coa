/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellScript.h"

namespace
{
enum BoulderSpells : uint32
{
    BoulderDash = 500692,
    BoulderDamage = 500693,
    BoulderImmunity = 680473,
    BoulderPacify = 681302
};

constexpr uint32 BoulderDashAoECap = 6;

class primalist_boulder_metadata : public GlobalScript
{
public:
    primalist_boulder_metadata() : GlobalScript("primalist_boulder_metadata",
        {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR}) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (info->SpellFamilyName != 37)
            return;
        if (info->Id == BoulderImmunity)
        {
            info->Effects[EFFECT_2].MiscValue = 1733;
            info->Effects[EFFECT_0].MiscValue = MECHANIC_DISARM;
            info->Effects[EFFECT_1].ApplyAuraName = SPELL_AURA_MECHANIC_IMMUNITY;
            info->Effects[EFFECT_1].MiscValue = MECHANIC_SILENCE;
            info->Effects[EFFECT_1].BasePoints = 0;
            info->Effects[EFFECT_1].DieSides = 0;
        }
        else if (info->Id == BoulderPacify)
        {
            info->Effects[EFFECT_2].ApplyAuraName = SPELL_AURA_MOD_PACIFY;
            info->Effects[EFFECT_2].MiscValue = 0;
        }
        if (info->Id == BoulderImmunity || info->Id == BoulderPacify || info->Id == BoulderDamage)
            info->AttributesCu |= SPELL_ATTR0_CU_AURA_CANNOT_BE_SAVED;
    }
};

class primalist_boulder_cast_lock : public AllSpellScript
{
public:
    primalist_boulder_cast_lock() : AllSpellScript("primalist_boulder_cast_lock",
        {ALLSPELLHOOK_ON_SPELL_CHECK_CAST}) { }

    void OnSpellCheckCast(Spell* spell, bool, SpellCastResult& result) override
    {
        Unit* caster = spell->GetCaster();
        if (caster->IsPlayer() && caster->getClass() == CLASS_WILDWALKER && !spell->IsTriggered() &&
            caster->HasAura(BoulderDash, caster->GetGUID()))
            result = SPELL_FAILED_SPELL_IN_PROGRESS;
    }
};

class spell_ascension_boulder_dash_damage : public SpellScript
{
    PrepareSpellScript(spell_ascension_boulder_dash_damage);

    bool Validate(SpellInfo const* info) override
    {
        return info->Id == BoulderDamage;
    }

    void ApplyCap()
    {
        int32 const damage = GetHitDamage();
        if (damage <= 0)
            return;
        Spell const* spell = GetSpell();
        std::list<TargetInfo> const* targets = spell ? spell->GetUniqueTargetInfo() : nullptr;
        if (!targets)
            return;
        uint32 enemyCount = 0;
        for (TargetInfo const& entry : *targets)
            if ((entry.effectMask & (1u << EFFECT_0)) != 0)
                ++enemyCount;
        uint32 const uniqueTargets = uint32(targets->size());
        bool const undoCoreCap = GetCaster() && GetCaster()->IsPlayer() && uniqueTargets > 10;
        if (!undoCoreCap && enemyCount <= BoulderDashAoECap)
            return;
        int64 numerator = int64(damage);
        int64 denominator = 1;
        if (undoCoreCap)
        {
            numerator *= int64(uniqueTargets);
            denominator *= 10;
        }
        if (enemyCount > BoulderDashAoECap)
        {
            numerator *= BoulderDashAoECap;
            denominator *= int64(enemyCount);
        }
        SetHitDamage(int32(numerator / denominator));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_ascension_boulder_dash_damage::ApplyCap);
    }
};
}

void AddSC_AscensionPrimalistBoulder()
{
    new primalist_boulder_metadata();
    new primalist_boulder_cast_lock();
    RegisterSpellScript(spell_ascension_boulder_dash_damage);
}
