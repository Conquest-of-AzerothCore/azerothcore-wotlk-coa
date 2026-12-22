/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionClientSpellPatches.h"
#include "AscensionRangerDamage.h"
#include "Creature.h"
#include "ItemTemplate.h"
#include "LocalLevelScaling.h"
#include "Log.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "WorldSession.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <utility>

namespace
{
constexpr uint32 SPELL_RANGER_RUSTY_SHIV = 561315;
constexpr uint32 SPELL_RANGER_RUSTY_SHIV_DAMAGE = 681459;
constexpr uint32 RANGER_SPELL_FAMILY = 27;
constexpr uint32 SPELL_RANGER_WILD_STRIKE_OFF_HAND = 560962;
constexpr int32 WILD_STRIKE_OFF_HAND_COPIED_BASE_POINTS = 318;
constexpr uint32 RUSTY_SHIV_DAMAGE_DIVISOR = 5;
constexpr int32 FALCONSTRIKE_WEAPON_BASE_POINTS = 120;

struct FalconstrikeRank
{
    uint32 SpellId;
    int32 MalformedBasePoints;
};

constexpr std::array<FalconstrikeRank, 7> FALCONSTRIKE_RANKS = {{
    {806437, 928},
    {806438, 1143},
    {806439, 1404},
    {806440, 1725},
    {806441, 2119},
    {806442, 2603},
    {806443, 3196}
}};

constexpr std::array<uint32, 8> FALCONSTRIKE_WEAPON_SPELLS = {
    806345, 806437, 806438, 806439, 806440, 806441, 806442, 806443
};
constexpr int32 FALCONSTRIKE_MELEE_SUBCLASS_MASK = 41105;
constexpr int32 FALCONSTRIKE_RANGED_SUBCLASS_MASK =
    (1 << ITEM_SUBCLASS_WEAPON_BOW) | (1 << ITEM_SUBCLASS_WEAPON_CROSSBOW);

void ApplyFalconstrikeWeaponContract(SpellInfo* spellInfo)
{
    auto const rank = std::find_if(FALCONSTRIKE_RANKS.begin(), FALCONSTRIKE_RANKS.end(),
        [spellInfo](FalconstrikeRank const& value) { return value.SpellId == spellInfo->Id; });
    if (rank == FALCONSTRIKE_RANKS.end())
        return;

    SpellEffectInfo& percent = spellInfo->Effects[EFFECT_2];
    bool const shape = spellInfo->SpellFamilyName == RANGER_SPELL_FAMILY &&
        spellInfo->Effects[EFFECT_0].Effect == SPELL_EFFECT_NORMALIZED_WEAPON_DMG &&
        percent.Effect == SPELL_EFFECT_WEAPON_PERCENT_DAMAGE && percent.DieSides == 1 &&
        !percent.RealPointsPerLevel && !percent.PointsPerComboPoint;
    if (shape && percent.BasePoints == FALCONSTRIKE_WEAPON_BASE_POINTS)
        return;

    if (shape && percent.BasePoints == rank->MalformedBasePoints)
        percent.BasePoints = FALCONSTRIKE_WEAPON_BASE_POINTS;
    else
        LOG_ERROR("coa", "Skipped unexpected Falconstrike weapon record {}", spellInfo->Id);
}

void ApplyFalconstrikeRangedWeaponContract(SpellInfo* spellInfo)
{
    if (std::find(FALCONSTRIKE_WEAPON_SPELLS.begin(), FALCONSTRIKE_WEAPON_SPELLS.end(), spellInfo->Id) ==
        FALCONSTRIKE_WEAPON_SPELLS.end())
        return;

    if (spellInfo->EquippedItemSubClassMask & ITEM_SUBCLASS_MASK_WEAPON_RANGED)
        return;

    if (spellInfo->SpellFamilyName == RANGER_SPELL_FAMILY && spellInfo->DmgClass == SPELL_DAMAGE_CLASS_RANGED &&
        spellInfo->EquippedItemClass == -1 && spellInfo->EquippedItemSubClassMask == FALCONSTRIKE_MELEE_SUBCLASS_MASK)
        spellInfo->EquippedItemSubClassMask = FALCONSTRIKE_RANGED_SUBCLASS_MASK;
    else
        LOG_ERROR("coa", "Skipped unexpected Falconstrike ranged weapon record {}", spellInfo->Id);
}

void ApplyFalconstrikeCooldownContract(SpellInfo* spellInfo)
{
    auto const rank = std::find_if(FALCONSTRIKE_RANKS.begin(), FALCONSTRIKE_RANKS.end(),
        [spellInfo](FalconstrikeRank const& value) { return value.SpellId == spellInfo->Id; });
    if (rank == FALCONSTRIKE_RANKS.end())
        return;

    if (spellInfo->SpellFamilyName != RANGER_SPELL_FAMILY ||
        (spellInfo->RecoveryTime != 6000 && spellInfo->RecoveryTime != 0) ||
        (spellInfo->CategoryRecoveryTime != 6000 && spellInfo->CategoryRecoveryTime != 0))
    {
        LOG_ERROR("coa", "Skipped unexpected Falconstrike cooldown record {}", spellInfo->Id);
        return;
    }

    spellInfo->RecoveryTime = 0;
    spellInfo->CategoryRecoveryTime = 0;
    Ascension::ClientSpellPatches::Instance().Register(spellInfo->Id);
}

bool IsRustyShivContract(SpellInfo const* spellInfo)
{
    return spellInfo && spellInfo->Id == SPELL_RANGER_RUSTY_SHIV &&
        spellInfo->SpellFamilyName == RANGER_SPELL_FAMILY &&
        spellInfo->HasAttribute(SPELL_ATTR3_DOT_STACKING_RULE) &&
        spellInfo->Effects[EFFECT_0].IsAura(SPELL_AURA_DUMMY) &&
        spellInfo->Effects[EFFECT_0].TriggerSpell == SPELL_RANGER_RUSTY_SHIV_DAMAGE &&
        spellInfo->Effects[EFFECT_1].IsAura(SPELL_AURA_DUMMY) &&
        spellInfo->Effects[EFFECT_1].MiscValueB == 20;
}

class spell_ascension_ranger_rusty_shiv : public AuraScript
{
    PrepareAuraScript(spell_ascension_ranger_rusty_shiv);

    bool _paid = false;

    bool Validate(SpellInfo const* spellInfo) override
    {
        return IsRustyShivContract(spellInfo) && ValidateSpellInfo({ SPELL_RANGER_RUSTY_SHIV_DAMAGE });
    }

    bool Load() override
    {
        Unit* caster = GetCaster();
        return caster && caster->IsPlayer() && caster->ToPlayer()->getClass() == CLASS_RANGER;
    }

    void CalculateAmount(AuraEffect const*, int32& amount, bool& canBeRecalculated)
    {
        amount = 0;
        canBeRecalculated = false;
    }

    void ResetWindow(AuraEffect const*, AuraEffectHandleModes)
    {
        GetEffect(EFFECT_0)->SetAmount(0);
        GetEffect(EFFECT_1)->SetAmount(0);
        _paid = false;
    }

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        DamageInfo const* damage = eventInfo.GetDamageInfo();
        Unit* caster = GetCaster();
        return caster && damage && damage->GetDamage() &&
            eventInfo.GetActor() == caster && damage->GetAttacker() == caster &&
            damage->GetVictim() == GetTarget() &&
            (!damage->GetSpellInfo() || damage->GetSpellInfo()->Id != SPELL_RANGER_RUSTY_SHIV_DAMAGE);
    }

    void Accumulate(AuraEffect const* effect, ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();
        if (!CheckProc(eventInfo))
            return;

        AuraEffect* remainder = GetEffect(EFFECT_1);
        uint64 total = uint64(std::max(0, effect->GetAmount())) * RUSTY_SHIV_DAMAGE_DIVISOR;
        total += std::clamp(remainder->GetAmount(), 0, int32(RUSTY_SHIV_DAMAGE_DIVISOR - 1));
        total += eventInfo.GetDamageInfo()->GetDamage();
        uint64 maximum = uint64(std::numeric_limits<int32>::max()) * RUSTY_SHIV_DAMAGE_DIVISOR;
        total = std::min(total, maximum);
        GetEffect(EFFECT_0)->SetAmount(int32(total / RUSTY_SHIV_DAMAGE_DIVISOR));
        remainder->SetAmount(int32(total % RUSTY_SHIV_DAMAGE_DIVISOR));
    }

    void PayAtExpiry(AuraEffect const* effect, AuraEffectHandleModes)
    {
        if (_paid || GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;
        _paid = true;

        Unit* caster = GetCaster();
        Unit* target = GetTarget();
        int32 amount = effect->GetAmount();
        if (!caster || !caster->IsPlayer() || caster->ToPlayer()->getClass() != CLASS_RANGER ||
            !caster->IsAlive() || !caster->IsInWorld() || !target->IsAlive() || !target->IsInWorld() ||
            caster->GetMap() != target->GetMap() || !caster->ToPlayer()->GetSession() ||
            caster->ToPlayer()->GetSession()->PlayerLogout() || amount <= 0)
            return;

        caster->CastCustomSpell(SPELL_RANGER_RUSTY_SHIV_DAMAGE, SPELLVALUE_BASE_POINT0,
            amount, target, TRIGGERED_FULL_MASK, nullptr, effect);
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_ascension_ranger_rusty_shiv::CalculateAmount,
            EFFECT_ALL, SPELL_AURA_DUMMY);
        AfterEffectApply += AuraEffectApplyFn(spell_ascension_ranger_rusty_shiv::ResetWindow,
            EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAPPLY);
        DoCheckProc += AuraCheckProcFn(spell_ascension_ranger_rusty_shiv::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_ascension_ranger_rusty_shiv::Accumulate,
            EFFECT_0, SPELL_AURA_DUMMY);
        AfterEffectRemove += AuraEffectRemoveFn(spell_ascension_ranger_rusty_shiv::PayAtExpiry,
            EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

class spell_ascension_ranger_rusty_shiv_damage : public SpellScript
{
    PrepareSpellScript(spell_ascension_ranger_rusty_shiv_damage);

    bool Validate(SpellInfo const* spellInfo) override
    {
        SpellEffectInfo const& effect = spellInfo->Effects[EFFECT_0];
        return spellInfo->Id == SPELL_RANGER_RUSTY_SHIV_DAMAGE &&
            spellInfo->SpellFamilyName == RANGER_SPELL_FAMILY &&
            effect.Effect == SPELL_EFFECT_SCHOOL_DAMAGE && effect.DieSides == 1 &&
            !effect.RealPointsPerLevel && !effect.PointsPerComboPoint;
    }

    bool Load() override
    {
        return GetCaster()->IsPlayer() && GetCaster()->ToPlayer()->getClass() == CLASS_RANGER &&
            GetSpell()->IsTriggered();
    }

    void SetAccumulatedDamage(SpellEffIndex index)
    {
        PreventHitDefaultEffect(index);
        int64 amount = int64(GetSpellValue()->EffectBasePoints[EFFECT_0]) + 1;
        SetHitDamage(int32(std::clamp<int64>(amount, 0, std::numeric_limits<int32>::max())));
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(spell_ascension_ranger_rusty_shiv_damage::SetAccumulatedDamage,
            EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

constexpr std::array<std::pair<uint32, uint32>, 8> ASSAULT_LEGACY_TRIGGERS = {{
    {803108, 803109},
    {503099, 582824},
    {503100, 582825},
    {503101, 582826},
    {503102, 582827},
    {503103, 582828},
    {503104, 582829},
    {503105, 582830}
}};

void ApplyAssaultLegacyTriggerContract(SpellInfo* spellInfo)
{
    auto const rank = std::find_if(ASSAULT_LEGACY_TRIGGERS.begin(), ASSAULT_LEGACY_TRIGGERS.end(),
        [spellInfo](std::pair<uint32, uint32> const& value) { return value.first == spellInfo->Id; });
    if (rank == ASSAULT_LEGACY_TRIGGERS.end() || spellInfo->SpellFamilyName != RANGER_SPELL_FAMILY)
        return;

    SpellEffectInfo& legacy = spellInfo->Effects[EFFECT_1];
    if (legacy.Effect == 0)
        return;

    if (legacy.Effect == SPELL_EFFECT_TRIGGER_SPELL_WITH_VALUE && legacy.TriggerSpell == rank->second)
    {
        legacy.Effect = 0;
        legacy.TriggerSpell = 0;
        legacy.BasePoints = 0;
        legacy.DieSides = 0;
        legacy.RealPointsPerLevel = 0.0f;
    }
    else
        LOG_ERROR("coa", "Skipped unexpected Assault legacy trigger record {}", spellInfo->Id);
}

class spell_ascension_ranger_wild_strike : public SpellScript
{
    PrepareSpellScript(spell_ascension_ranger_wild_strike);

    bool Validate(SpellInfo const* spellInfo) override
    {
        return spellInfo->SpellFamilyName == RANGER_SPELL_FAMILY &&
            spellInfo->Effects[EFFECT_1].Effect == SPELL_EFFECT_TRIGGER_SPELL &&
            spellInfo->Effects[EFFECT_1].TriggerSpell == SPELL_RANGER_WILD_STRIKE_OFF_HAND &&
            spellInfo->Effects[EFFECT_2].Effect == SPELL_EFFECT_NORMALIZED_WEAPON_DMG &&
            ValidateSpellInfo({ SPELL_RANGER_WILD_STRIKE_OFF_HAND });
    }

    bool Load() override
    {
        Unit* caster = GetCaster();
        return caster && caster->IsPlayer() && caster->ToPlayer()->getClass() == CLASS_RANGER;
    }

    void LaunchOffHand(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        Player* player = GetCaster()->ToPlayer();
        Unit* target = GetHitUnit();
        if (!player || !target || !target->IsAlive() || !player->GetWeaponForAttack(OFF_ATTACK, true))
            return;

        int32 flatBonus = std::max(0, GetSpellInfo()->Effects[EFFECT_2].CalcValue(player));
        player->CastCustomSpell(target, SPELL_RANGER_WILD_STRIKE_OFF_HAND, &flatBonus, nullptr, nullptr, true);
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(spell_ascension_ranger_wild_strike::LaunchOffHand,
            EFFECT_1, SPELL_EFFECT_TRIGGER_SPELL);
    }
};

void ApplyWildStrikeOffHandContract(SpellInfo* spellInfo)
{
    if (spellInfo->Id != SPELL_RANGER_WILD_STRIKE_OFF_HAND ||
        spellInfo->SpellFamilyName != RANGER_SPELL_FAMILY)
        return;

    SpellEffectInfo& offHand = spellInfo->Effects[EFFECT_0];
    bool const copied = offHand.Effect == SPELL_EFFECT_NORMALIZED_WEAPON_DMG &&
        offHand.BasePoints == WILD_STRIKE_OFF_HAND_COPIED_BASE_POINTS && offHand.DieSides == 1;
    if (copied && !spellInfo->Effects[EFFECT_1].IsEffect() && !spellInfo->Effects[EFFECT_2].IsEffect())
    {
        offHand.BasePoints = 0;
        offHand.DieSides = 0;
    }
    else
        LOG_ERROR("coa", "Skipped unexpected Wild Strike off-hand record {}", spellInfo->Id);
}
}

void ApplyAscensionRangerDamageContracts(SpellInfo* spellInfo)
{
    if (!spellInfo)
        return;

    ApplyAssaultLegacyTriggerContract(spellInfo);
    ApplyWildStrikeOffHandContract(spellInfo);
    ApplyFalconstrikeWeaponContract(spellInfo);
    ApplyFalconstrikeRangedWeaponContract(spellInfo);
    ApplyFalconstrikeCooldownContract(spellInfo);

    if (spellInfo->Id == SPELL_RANGER_RUSTY_SHIV_DAMAGE && spellInfo->SpellFamilyName == RANGER_SPELL_FAMILY)
    {
        spellInfo->AscensionInheritsResolvedAmount = true;
        spellInfo->AscensionInheritsPowerScaling = true;
        return;
    }

    if (spellInfo->Id != SPELL_RANGER_RUSTY_SHIV ||
        spellInfo->SpellFamilyName != RANGER_SPELL_FAMILY)
        return;

    SpellEffectInfo& effect = spellInfo->Effects[EFFECT_1];
    if (spellInfo->Effects[EFFECT_0].IsAura(SPELL_AURA_DUMMY) &&
        spellInfo->Effects[EFFECT_0].TriggerSpell == SPELL_RANGER_RUSTY_SHIV_DAMAGE &&
        effect.IsAura(SPELL_AURA_SCHOOL_ABSORB) && effect.BasePoints == 0 &&
        effect.DieSides == 1 && effect.MiscValue == SPELL_SCHOOL_MASK_ALL &&
        (effect.MiscValueB == 10 || effect.MiscValueB == 20))
    {
        effect.ApplyAuraName = SPELL_AURA_DUMMY;
        effect.BasePoints = -1;
        effect.MiscValueB = 20;
    }

    if (effect.IsAura(SPELL_AURA_DUMMY) && effect.MiscValueB == 20)
        spellInfo->AttributesEx3 |= SPELL_ATTR3_DOT_STACKING_RULE;

    if (IsRustyShivContract(spellInfo))
        spellInfo->AttributesEx &= ~SPELL_ATTR1_ALLOW_WHILE_STEALTHED;
}

void AddAscensionRangerDamageScripts()
{
    RegisterSpellScript(spell_ascension_ranger_wild_strike);
    RegisterSpellScript(spell_ascension_ranger_rusty_shiv);
    RegisterSpellScript(spell_ascension_ranger_rusty_shiv_damage);
}

uint32 AscensionRangerShownDamage(Spell const* spell, Player const* player, Unit const* target, uint32 damage)
{
    if (!player || !target)
        return damage;
    Creature const* creature = target->ToCreature();
    if (!creature)
        return damage;
    uint32 const viewMaxHealth = LocalLevelScaling::ViewMaxHealthFor(player, creature);
    if (!viewMaxHealth)
        return damage;
    uint32 const leechDamage = spell ? spell->GetScriptHealthLeechDamage() : 0;
    if (leechDamage && target->IsAlive())
        return leechDamage;
    uint32 const realMaxHealth = std::max<uint32>(creature->GetMaxHealth(), 1u);
    uint32 const inverted = damage ? std::max<uint32>(1u, uint32(std::min<double>(
        std::round(double(damage) * double(viewMaxHealth) / double(realMaxHealth)),
        double(std::numeric_limits<uint32>::max())))) : 0;
    return std::max(leechDamage, inverted);
}
