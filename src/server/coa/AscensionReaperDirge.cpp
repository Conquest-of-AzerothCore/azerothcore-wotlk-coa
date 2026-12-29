/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionReaperDirge.h"
#include "AscensionReaperTalents.h"
#include "Item.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include <algorithm>
#include <set>

namespace
{
constexpr uint32 SPELL_DIRGE_HIT = 801311;
constexpr uint32 SPELL_SOUL_FRAGMENT = 805077;
constexpr uint32 NPC_SPECTRAL_REAPER = 850000;

Player const* DirgeWeaponOwner(Unit const* caster)
{
    if (!caster)
        return nullptr;
    if (Player const* player = caster->ToPlayer())
        return player->getClass() == CLASS_REAPER ? player : nullptr;
    if (caster->GetEntry() == NPC_SPECTRAL_REAPER)
        if (Unit* owner = caster->GetOwner())
            if (Player const* player = owner->ToPlayer(); player && player->getClass() == CLASS_REAPER)
                return player;
    return nullptr;
}

bool IsCurrentDirge(uint32 spellId)
{
    return spellId == 801328 || (spellId >= 803834 && spellId <= 803839);
}

bool IsDirgeHitContract(SpellInfo const* info)
{
    return info && info->Id == SPELL_DIRGE_HIT &&
        info->SpellFamilyName == uint32(CLASS_REAPER) + 6 &&
        info->DmgClass == SPELL_DAMAGE_CLASS_MELEE &&
        info->SchoolMask == (SPELL_SCHOOL_MASK_FROST | SPELL_SCHOOL_MASK_SHADOW) &&
        info->SpellFamilyFlags == flag96(8, 0, 0) &&
        info->EquippedItemClass == ITEM_CLASS_WEAPON &&
        info->EquippedItemSubClassMask == 34961 &&
        info->HasAttribute(SPELL_ATTR3_REQUIRES_OFF_HAND_WEAPON) &&
        info->Effects[EFFECT_0].Effect == SPELL_EFFECT_WEAPON_PERCENT_DAMAGE &&
        info->Effects[EFFECT_0].BasePoints == -1 && info->Effects[EFFECT_0].DieSides == 1 &&
        info->Effects[EFFECT_1].Effect == SPELL_EFFECT_TRIGGER_SPELL &&
        info->Effects[EFFECT_1].TriggerSpell == SPELL_SOUL_FRAGMENT &&
        !info->Effects[EFFECT_2].Effect;
}

SpellCastResult CheckDirgeWeapons(Player const* player)
{
    if (!player->GetWeaponForAttack(BASE_ATTACK, true))
        return SPELL_FAILED_EQUIPPED_ITEM_CLASS_MAINHAND;
    if (!player->GetWeaponForAttack(OFF_ATTACK, true))
        return SPELL_FAILED_EQUIPPED_ITEM_CLASS_OFFHAND;
    return SPELL_CAST_OK;
}

class spell_ascension_reaper_dirge_weapons : public SpellScript
{
    PrepareSpellScript(spell_ascension_reaper_dirge_weapons);

    bool Validate(SpellInfo const* info) override
    {
        if (!info || !IsCurrentDirge(info->Id) ||
            info->SpellFamilyName != uint32(CLASS_REAPER) + 6 ||
            info->DmgClass != SPELL_DAMAGE_CLASS_MELEE ||
            info->SchoolMask != (SPELL_SCHOOL_MASK_FROST | SPELL_SCHOOL_MASK_SHADOW) ||
            info->SpellFamilyFlags != flag96(0, 1048576, 65536) || info->Effects[EFFECT_2].Effect)
            return false;

        for (uint8 i = EFFECT_0; i <= EFFECT_1; ++i)
            if (info->Effects[i].Effect != SPELL_EFFECT_TRIGGER_SPELL_WITH_VALUE ||
                info->Effects[i].TriggerSpell != SPELL_DIRGE_HIT)
                return false;

        return IsDirgeHitContract(sSpellMgr->GetSpellInfo(SPELL_DIRGE_HIT));
    }

    bool Load() override
    {
        return DirgeWeaponOwner(GetCaster()) != nullptr;
    }

    SpellCastResult CheckWeapons()
    {
        if (Player const* player = GetCaster()->ToPlayer())
            return CheckDirgeWeapons(player);
        return SPELL_CAST_OK;
    }

    void SuppressDefault(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void LaunchWeapon(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        Unit* target = GetHitUnit();
        Unit* caster = GetCaster();
        Player* player = caster->ToPlayer();
        SpellInfo const* helper = sSpellMgr->GetSpellInfo(SPELL_DIRGE_HIT);
        if (!target || !helper || (player && CheckDirgeWeapons(player) != SPELL_CAST_OK) ||
            !helper->NeedsToBeTriggeredByCaster(GetSpellInfo(), effIndex) ||
            !_launched.insert({target->GetGUID(), effIndex}).second)
            return;

        SpellCastTargets targets;
        targets.SetUnitTarget(target);
        CustomSpellValues values;
        values.AddSpellMod(SPELLVALUE_BASE_POINT0, GetEffectValue());
        values.AddSpellMod(SPELLVALUE_BASE_POINT1, GetEffectValue());
        values.AddSpellMod(SPELLVALUE_BASE_POINT2, GetEffectValue());
        values.AddSpellMod(SPELLVALUE_MELEE_ATTACK_TYPE, effIndex == EFFECT_0 ? BASE_ATTACK : OFF_ATTACK);

        if (player && helper->CategoryRecoveryTime && GetSpellInfo()->GetCategory() == helper->GetCategory())
            player->RemoveSpellCooldown(helper->Id);

        caster->CastSpell(targets, helper, &values,
            TriggerCastFlags(TRIGGERED_FULL_MASK & ~TRIGGERED_NO_PERIODIC_RESET),
            nullptr, nullptr, GetSpell()->GetOriginalCasterGUID());
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_ascension_reaper_dirge_weapons::CheckWeapons);
        OnEffectLaunch += SpellEffectFn(spell_ascension_reaper_dirge_weapons::SuppressDefault,
            EFFECT_0, SPELL_EFFECT_TRIGGER_SPELL_WITH_VALUE);
        OnEffectLaunch += SpellEffectFn(spell_ascension_reaper_dirge_weapons::SuppressDefault,
            EFFECT_1, SPELL_EFFECT_TRIGGER_SPELL_WITH_VALUE);
        OnEffectLaunchTarget += SpellEffectFn(spell_ascension_reaper_dirge_weapons::LaunchWeapon,
            EFFECT_0, SPELL_EFFECT_TRIGGER_SPELL_WITH_VALUE);
        OnEffectLaunchTarget += SpellEffectFn(spell_ascension_reaper_dirge_weapons::LaunchWeapon,
            EFFECT_1, SPELL_EFFECT_TRIGGER_SPELL_WITH_VALUE);
    }

    std::set<std::pair<ObjectGuid, SpellEffIndex>> _launched;
};

class spell_ascension_reaper_dirge_dagger : public SpellScript
{
    PrepareSpellScript(spell_ascension_reaper_dirge_dagger);

    bool Validate(SpellInfo const* info) override
    {
        return IsDirgeHitContract(info);
    }

    bool Load() override
    {
        return DirgeWeaponOwner(GetCaster()) != nullptr;
    }

    void ApplyDaggerMultiplier()
    {
        WeaponAttackType hand = GetSpell()->GetScriptMeleeAttackType();
        if (hand != BASE_ATTACK && hand != OFF_ATTACK)
            return;

        Unit const* caster = GetCaster();
        bool hasDagger = false;
        if (Player const* player = caster ? caster->ToPlayer() : nullptr)
            hasDagger = player->getClass() == CLASS_REAPER && HasDaggerInEitherHand(player);
        else if (caster && caster->GetEntry() == NPC_SPECTRAL_REAPER)
            hasDagger = HasAscensionReaperSpectralReaperDagger(caster);

        _daggerMultiplier = hasDagger ? 1.85f : 1.0f;
        GetSpell()->SetScriptWeaponDamageMultiplier(_daggerMultiplier);
    }

    void HandleSpectralReaperHit(SpellEffIndex effIndex)
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!caster || caster->IsPlayer() || caster->GetEntry() != NPC_SPECTRAL_REAPER || !target)
            return;

        WeaponAttackType const hand = GetSpell()->GetScriptMeleeAttackType();
        if (hand != BASE_ATTACK && hand != OFF_ATTACK)
            return;

        PreventHitDefaultEffect(effIndex);
        if (hand == OFF_ATTACK && !caster->HasOffhandWeaponForAttack())
            return;

        float const speed = float(caster->GetAttackTime(hand)) / 1000.0f;
        UnitMods const unitMod = hand == OFF_ATTACK ? UNIT_MOD_DAMAGE_OFFHAND : UNIT_MOD_DAMAGE_MAINHAND;
        float const baseValue = caster->GetFlatModifierValue(unitMod, BASE_VALUE) +
            caster->GetTotalAttackPowerValue(hand) / 14.0f * speed;
        float const basePct = caster->GetPctModifierValue(unitMod, BASE_PCT);
        float const totalValue = caster->GetFlatModifierValue(unitMod, TOTAL_VALUE);
        float minDamage = std::max(0.0f,
            (caster->GetWeaponDamageRange(hand, MINDAMAGE) + baseValue) * basePct + totalValue);
        float maxDamage = std::max(minDamage,
            (caster->GetWeaponDamageRange(hand, MAXDAMAGE) + baseValue) * basePct + totalValue);
        if (caster->HasWeapon(hand) && !caster->HasWeaponForAttack(hand))
        {
            minDamage *= 0.5f;
            maxDamage *= 0.5f;
        }

        int32 weaponDamage = int32(urand(uint32(minDamage), uint32(maxDamage)));
        float const weaponDamagePercentMod =
            float(GetSpell()->CalculateSpellDamage(effIndex, target)) * _daggerMultiplier;
        ApplyPct(weaponDamage, weaponDamagePercentMod);
        uint32 effDamage = uint32(std::max(weaponDamage, 0));
        effDamage = caster->MeleeDamageBonusDone(target, effDamage, hand, GetSpellInfo(),
            GetSpell()->GetSpellSchoolMask());
        effDamage = target->MeleeDamageBonusTaken(caster, effDamage, hand, GetSpellInfo(),
            GetSpell()->GetSpellSchoolMask());
        SetHitDamage(GetHitDamage() + int32(effDamage));
    }

    static bool HasDaggerInEitherHand(Player const* player)
    {
        for (WeaponAttackType hand : {BASE_ATTACK, OFF_ATTACK})
            if (Item const* weapon = player->GetWeaponForAttack(hand, true))
                if (weapon->GetTemplate()->SubClass == ITEM_SUBCLASS_WEAPON_DAGGER)
                    return true;
        return false;
    }

    void Register() override
    {
        BeforeCast += SpellCastFn(spell_ascension_reaper_dirge_dagger::ApplyDaggerMultiplier);
        OnEffectHitTarget += SpellEffectFn(spell_ascension_reaper_dirge_dagger::HandleSpectralReaperHit,
            EFFECT_0, SPELL_EFFECT_WEAPON_PERCENT_DAMAGE);
    }

    float _daggerMultiplier = 1.0f;
};
}

void AddSC_AscensionReaperDirge()
{
    RegisterSpellScript(spell_ascension_reaper_dirge_weapons);
    RegisterSpellScript(spell_ascension_reaper_dirge_dagger);
}
