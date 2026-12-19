/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionBattlegroundBrackets.h"
#include "AscensionBattlegroundBracketsPolicy.h"
#include "AscensionBattlegroundCatchUp.h"
#include "AscensionBattlegroundCombat.h"
#include "AscensionClassTuning.h"
#include "AscensionClassTuningConfig.h"
#include "AscensionCustomClassData.h"
#include "AscensionItemLadder.h"
#include "AscensionNativeItemScaling.h"
#include "AscensionScalingBaseData.h"
#include "AscensionSpellProgressionData.h"
#include "AscensionTemplar.h"
#include "Battleground.h"
#include "Config.h"
#include "DataMap.h"
#include "Item.h"
#include "Log.h"
#include "Map.h"
#include "ObjectMgr.h"
#include "Pet.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include <algorithm>
#include <atomic>
#include <limits>
#include <unordered_set>

namespace
{
namespace Policy = AscensionBattlegroundBracketsPolicy;

constexpr char LiftKey[] = "AscensionBattlegroundCatchUp.Lift";
uint32 MaxLiftLevels = 0;
bool GearCatchUpEnabled = true;
float GearCatchUpScale = 1.0f;

struct AppliedLift final : DataMap::Base
{
    Policy::Lift lift;
    float ratio = 1.0f;
    uint32 targetLevel = 0;
};

void ApplyModifierDelta(Unit* unit, UnitMods mod, float delta)
{
    if (delta > 0.0f)
        unit->HandleStatFlatModifier(mod, BASE_VALUE, delta, true);
    else if (delta < 0.0f)
        unit->HandleStatFlatModifier(mod, BASE_VALUE, -delta, false);
}

void ApplyArmorLiftDelta(Unit* unit, float oldArmor, float newArmor)
{
    unit->SetBattlegroundArmorLift(newArmor);
    ApplyModifierDelta(unit, UNIT_MOD_ARMOR, newArmor - oldArmor);
}

void DropLift(Unit* unit)
{
    AppliedLift const* applied = unit->CustomData.Get<AppliedLift>(LiftKey);
    if (!applied)
        return;

    Policy::Lift const lift = applied->lift;
    unit->CustomData.Erase(LiftKey);
    unit->SetBattlegroundOutputRatio(1.0f);
    unit->SetBattlegroundLiftLevel(0);
    ApplyModifierDelta(unit, UNIT_MOD_HEALTH, -lift.health);
    ApplyArmorLiftDelta(unit, lift.armor, 0.0f);
}

void RemoveLift(Unit* unit)
{
    if (!unit->CustomData.Get<AppliedLift>(LiftKey))
        return;

    uint32 const health = unit->GetHealth();
    uint32 const oldMax = unit->GetMaxHealth();
    DropLift(unit);
    unit->SetHealth(Policy::KeptHealth(health, oldMax, unit->GetMaxHealth()));
}

void ApplyLift(Unit* unit, Policy::Lift const& lift, float ratio, bool preserveHealthPct = true,
    uint32 targetLevel = 0)
{
    if (lift.Empty())
    {
        if (preserveHealthPct)
        {
            RemoveLift(unit);
            return;
        }
        if (!unit->CustomData.Get<AppliedLift>(LiftKey))
            return;
        uint32 const health = unit->GetHealth();
        DropLift(unit);
        uint32 const clamped = std::min(health, unit->GetMaxHealth());
        if (unit->GetHealth() != clamped)
            unit->SetHealth(clamped);
        return;
    }

    AppliedLift* existing = unit->CustomData.Get<AppliedLift>(LiftKey);
    if (existing && existing->lift.health == lift.health && existing->lift.armor == lift.armor &&
        existing->ratio == ratio && existing->targetLevel == targetLevel)
        return;

    Policy::Lift const oldLift = existing ? existing->lift : Policy::Lift{};
    uint32 const health = unit->GetHealth();
    uint32 const oldMax = unit->GetMaxHealth();
    if (!existing)
    {
        existing = new AppliedLift();
        unit->CustomData.Set(LiftKey, existing);
    }
    existing->lift = lift;
    existing->ratio = ratio;
    existing->targetLevel = targetLevel;
    unit->SetBattlegroundOutputRatio(ratio);
    unit->SetBattlegroundLiftLevel(uint8(std::min<uint32>(targetLevel, std::numeric_limits<uint8>::max())));
    ApplyModifierDelta(unit, UNIT_MOD_HEALTH, lift.health - oldLift.health);
    ApplyArmorLiftDelta(unit, oldLift.armor, lift.armor);

    uint32 const targetHealth = preserveHealthPct ? Policy::KeptHealth(health, oldMax, unit->GetMaxHealth())
        : std::min(health, unit->GetMaxHealth());
    if (unit->GetHealth() != targetHealth)
        unit->SetHealth(targetHealth);
}

uint32 LiftTargetLevel(Player const* player)
{
    Map const* map = player->FindMap();
    if (!map || !map->IsBattleground())
        return 0;

    Battleground const* battleground = player->GetBattleground();
    if (!battleground || battleground->isArena() || battleground->GetMapId() != map->GetId())
        return 0;

    return AscensionBattlegroundBrackets::WidenedMaxLevel(battleground->GetMapId(), battleground->GetBracketId());
}

Policy::LevelValues PlayerLevelValues(Player const* player, uint8 level)
{
    PlayerClassLevelInfo classInfo;
    sObjectMgr->GetPlayerClassLevelInfo(player->getClass(), level, &classInfo);

    PlayerLevelInfo levelInfo;
    sObjectMgr->GetPlayerLevelInfo(player->getRace(true), player->getClass(), level, &levelInfo);

    Policy::LevelValues values{ classInfo.basehealth, classInfo.basemana, {} };
    for (uint8 stat = STAT_STRENGTH; stat < MAX_STATS; ++stat)
        values.stats[stat] = levelInfo.stats[stat];
    return values;
}

Policy::ArmorTier PlayerArmorTier(Player const* player, uint8 level)
{
    Policy::ArmorTier tier = Policy::ArmorTier::Cloth;
    if (player->HasSkill(SKILL_PLATE_MAIL))
        tier = Policy::ArmorTier::Plate;
    else if (player->HasSkill(SKILL_MAIL))
        tier = Policy::ArmorTier::Mail;
    else if (player->HasSkill(SKILL_LEATHER))
        tier = Policy::ArmorTier::Leather;

    if (level >= 40)
    {
        uint8 const playerClass = player->getClass();
        if (playerClass == CLASS_WARRIOR || playerClass == CLASS_PALADIN)
            tier = Policy::ArmorTier::Plate;
        else if ((playerClass == CLASS_HUNTER || playerClass == CLASS_SHAMAN) && tier < Policy::ArmorTier::Mail)
            tier = Policy::ArmorTier::Mail;
    }
    return tier;
}

bool PlayerUsesRebornArmor(Player const* player)
{
    return NativeItemScaling::RebornArmorActive() && ItemLadder::WearsRebornArmor(player->getClass());
}

Policy::GearValues PlayerGearValues(Player const* player, bool removingOffhand = false)
{
    Policy::GearValues gear;
    gear.health = float(player->GetEquippedGearHealth());
    float const armor = player->GetItemArmorBySubclass(ITEM_SUBCLASS_ARMOR_CLOTH) +
        player->GetItemArmorBySubclass(ITEM_SUBCLASS_ARMOR_LEATHER) +
        player->GetItemArmorBySubclass(ITEM_SUBCLASS_ARMOR_MAIL) +
        player->GetItemArmorBySubclass(ITEM_SUBCLASS_ARMOR_PLATE) +
        float(player->GetEquippedGearBonusArmor());
    gear.armor = std::max(0.0f, armor);
    gear.shieldArmor = std::max(0.0f, player->GetItemArmorBySubclass(ITEM_SUBCLASS_ARMOR_SHIELD));
    if (!removingOffhand)
        if (Item const* offhand = player->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_OFFHAND))
            if (!offhand->IsBroken())
                if (ItemTemplate const* proto = offhand->GetTemplate())
                    gear.hasShield =
                        proto->Class == ITEM_CLASS_ARMOR && proto->SubClass == ITEM_SUBCLASS_ARMOR_SHIELD;
    return gear;
}

void RefreshPlayerLift(Player* player, bool preserveHealthPct = true, bool removingOffhand = false)
{
    uint8 const level = player->GetLevel();
    uint32 const target = Policy::CappedLiftLevel(level, LiftTargetLevel(player), MaxLiftLevels);
    if (target <= level)
    {
        ApplyLift(player, {}, 1.0f, preserveHealthPct);
        return;
    }

    Policy::LevelValues const own = PlayerLevelValues(player, level);
    Policy::LevelValues const lifted = PlayerLevelValues(player, uint8(target));
    Policy::Lift lift = Policy::PlayerLiftBetween(own, lifted);
    if (GearCatchUpEnabled && GearCatchUpScale > 0.0f)
    {
        Policy::Lift const gear = Policy::PlayerGearLift(level, target, PlayerArmorTier(player, level),
            PlayerArmorTier(player, uint8(target)), PlayerUsesRebornArmor(player),
            PlayerGearValues(player, removingOffhand), GearCatchUpScale);
        lift.health += gear.health;
        lift.armor += gear.armor;
    }
    ApplyLift(player, lift,
        Policy::OutputRatio(Policy::PlayerOutputHealth(own), Policy::PlayerOutputHealth(lifted)),
        preserveHealthPct, target);
}

Policy::LevelValues PetLevelValues(PetLevelInfo const& info, bool hasMana)
{
    Policy::LevelValues values{ info.health, hasMana ? info.mana : 0, {} };
    for (uint8 stat = STAT_STRENGTH; stat < MAX_STATS; ++stat)
        values.stats[stat] = info.stats[stat];
    return values;
}

std::atomic<float> TemplarDamageScale{ 0.80f };
std::atomic<float> TemplarHealingScale{ 0.50f };
std::atomic<float> TemplarAbsorbScale{ 0.50f };
std::atomic<bool> ClassTuningFollowsLiftLevel{ false };

constexpr uint32 SPELL_BATTLEGROUND_DAMPENING = 74411;
constexpr uint32 SPELL_TEMPLAR_CLASS_TUNING = 887007;
constexpr uint32 SPELL_TEMPLAR_PVP_TUNING = 887107;
constexpr uint32 SPELL_TEMPLAR_OATHKEEPER_PVP_TUNING = 887144;

void RefreshTemplarTuningAuras(Player* player)
{
    if (!player || player->getClass() != CLASS_MONK)
        return;

    for (AscensionClassTuning::Entry const& entry : AscensionClassTuning::Entries)
    {
        if (entry.ClassId != CLASS_MONK)
            continue;

        for (uint32 spellId : { entry.SpellId, entry.SpellId + AscensionClassTuning::PvpSpellOffset })
            if (Aura* aura = player->GetAura(spellId))
                aura->RecalculateAmountOfEffects();
    }
}

bool IsTemplarLiftedTuningEffect(uint32 spellId, uint8 index)
{
    return (spellId == SPELL_TEMPLAR_CLASS_TUNING && index == EFFECT_2) ||
        (spellId == SPELL_TEMPLAR_PVP_TUNING && index == EFFECT_0) ||
        (spellId == SPELL_TEMPLAR_OATHKEEPER_PVP_TUNING && (index == EFFECT_0 || index == EFFECT_1));
}

bool TemplarFollowsLiftLevel(SpellInfo const* info, uint8 index)
{
    if (!info || index >= MAX_SPELL_EFFECTS)
        return false;

    AscensionClassTuning::Entry const* entry = AscensionClassTuning::FindEntry(info->Id);
    if (!entry || entry->ClassId != CLASS_MONK)
        return false;

    if (auto const overrideValue = AscensionClassTuningConfig::GetOverride(info, index))
        return Policy::TuningEffectFollowsLift(AscensionClassTuning::ScopeOf(info->Effects[index]),
            overrideValue->ScalesWithLevel() ? 1.0f : 0.0f);

    return IsTemplarLiftedTuningEffect(info->Id, index);
}

void AdjustTemplarTuningBaseValue(Unit const* caster, SpellInfo const* info, uint8 index, float& value)
{
    if (!caster || !info || !IsTemplarLiftedTuningEffect(info->Id, index) ||
        AscensionClassTuningConfig::HasOverride(info, index))
        return;

    Player const* player = caster->ToPlayer();
    if (!player || player->getClass() != CLASS_MONK)
        return;

    AppliedLift const* applied = player->CustomData.Get<AppliedLift>(LiftKey);
    if (!applied || applied->targetLevel <= player->GetLevel())
        return;

    value += float(Policy::LevelScaledPointsDelta(player->GetLevel(), applied->targetLevel, info->BaseLevel,
        info->SpellLevel, info->MaxLevel, info->Effects[index].RealPointsPerLevel));
}

constexpr char ClassTuningLiftKey[] = "AscensionBattlegroundCatchUp.ClassTuningLift";

struct ClassTuningLift final : DataMap::Base
{
};

bool IsClassTuningSpell(uint32 spellId)
{
    return (spellId >= AscensionClassTuning::Entries.front().SpellId &&
        spellId <= AscensionClassTuning::Entries.back().SpellId) || AscensionClassTuning::IsPvpTuningSpell(spellId) ||
        AscensionClassTuning::FindSummonEntry(spellId) != nullptr;
}

bool FollowsLiftLevel(uint8 playerClass, SpellInfo const* info, uint8 index)
{
    if (playerClass == CLASS_MONK || index >= MAX_SPELL_EFFECTS)
        return false;

    AscensionClassTuning::Entry const* entry = AscensionClassTuning::FindEntry(info->Id);
    if (!entry)
        entry = AscensionClassTuning::FindSummonEntry(info->Id);
    if (!entry || entry->ClassId != playerClass)
        return false;

    SpellEffectInfo const& effect = info->Effects[index];
    if (auto const overrideValue = AscensionClassTuningConfig::GetOverride(info, index))
        return Policy::TuningEffectFollowsLift(AscensionClassTuning::ScopeOf(effect),
            overrideValue->ScalesWithLevel() ? 1.0f : 0.0f);

    return Policy::TuningEffectFollowsLift(AscensionClassTuning::ScopeOf(effect), effect.RealPointsPerLevel);
}

void AdjustClassTuningBaseValue(Unit const* caster, SpellInfo const* info, uint8 index, float& value)
{
    if (!caster || !info || !IsClassTuningSpell(info->Id) ||
        AscensionClassTuningConfig::HasOverride(info, index))
        return;

    uint8 const liftLevel = caster->GetBattlegroundLiftLevel();
    if (liftLevel <= caster->GetLevel())
        return;

    Player const* player = caster->ToPlayer();
    if (!player || !player->CustomData.Get<ClassTuningLift>(ClassTuningLiftKey) ||
        !FollowsLiftLevel(player->getClass(), info, index))
        return;

    value += float(Policy::LevelScaledPointsDelta(player->GetLevel(), liftLevel, info->BaseLevel, info->SpellLevel,
        info->MaxLevel, info->Effects[index].RealPointsPerLevel));
}

void RefreshClassTuningAuras(Player* player)
{
    if (!player)
        return;

    bool const followed = player->CustomData.Get<ClassTuningLift>(ClassTuningLiftKey) != nullptr;
    bool const follows = ClassTuningFollowsLiftLevel.load(std::memory_order_relaxed) &&
        player->getClass() != CLASS_MONK && player->GetBattlegroundLiftLevel() > player->GetLevel();
    if (!followed && !follows)
        return;

    if (follows)
        player->CustomData.GetDefault<ClassTuningLift>(ClassTuningLiftKey);
    else
        player->CustomData.Erase(ClassTuningLiftKey);

    uint8 const playerClass = player->getClass();
    for (AscensionClassTuning::Entry const& entry : AscensionClassTuning::Entries)
    {
        if (entry.ClassId != playerClass)
            continue;

        for (uint32 spellId : { entry.SpellId, entry.SpellId + AscensionClassTuning::PvpSpellOffset })
            if (Aura* aura = player->GetAura(spellId))
                for (uint8 index = 0; index < MAX_SPELL_EFFECTS; ++index)
                    if (FollowsLiftLevel(playerClass, aura->GetSpellInfo(), index))
                        if (AuraEffect* effect = aura->GetEffect(index))
                            effect->RecalculateAmount(player);
    }

    for (AscensionClassTuning::Entry const& entry : AscensionClassTuning::SummonEntries)
    {
        if (entry.ClassId != playerClass)
            continue;

        if (Aura* aura = player->GetAura(entry.SpellId))
            for (uint8 index = 0; index < MAX_SPELL_EFFECTS; ++index)
                if (FollowsLiftLevel(playerClass, aura->GetSpellInfo(), index))
                    if (AuraEffect* effect = aura->GetEffect(index))
                        effect->RecalculateAmount(player);
    }
}

uint32 ClassTuningLiftEffectCount()
{
    uint32 count = 0;
    for (AscensionClassTuning::Entry const& entry : AscensionClassTuning::Entries)
        for (uint32 spellId : { entry.SpellId, entry.SpellId + AscensionClassTuning::PvpSpellOffset })
            if (SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId))
                for (uint8 index = 0; index < MAX_SPELL_EFFECTS; ++index)
                    count += FollowsLiftLevel(entry.ClassId, info, index);
    for (AscensionClassTuning::Entry const& entry : AscensionClassTuning::SummonEntries)
        if (SpellInfo const* info = sSpellMgr->GetSpellInfo(entry.SpellId))
            for (uint8 index = 0; index < MAX_SPELL_EFFECTS; ++index)
                count += FollowsLiftLevel(entry.ClassId, info, index);
    return count;
}

bool IsTemplarBattlegroundCombat(Unit const* source, Unit const* target, bool healing)
{
    if (!source || !target || !source->IsControlledByPlayer() || !target->IsControlledByPlayer())
        return false;

    if (source->IsHostileTo(target) == healing)
        return false;

    Player const* sourcePlayer = source->GetCharmerOrOwnerPlayerOrPlayerItself();
    Player const* targetPlayer = target->GetCharmerOrOwnerPlayerOrPlayerItself();
    if (!sourcePlayer || !targetPlayer || sourcePlayer->getClass() != CLASS_MONK)
        return false;

    Map const* map = source->FindMap();
    if (!map || !map->IsBattleground() || target->FindMap() != map)
        return false;

    Battleground const* battleground = sourcePlayer->GetBattleground();
    return battleground && !battleground->isArena() && battleground == targetPlayer->GetBattleground() &&
        battleground->GetMapId() == map->GetId();
}

bool IsTemplarDerivedDamageCopy(SpellInfo const* spell)
{
    return spell && (spell->AscensionInheritsResolvedAmount || spell->Id == 525028 || spell->Id == 801456);
}

bool IsTemplarDampeningBypassHealCopy(SpellInfo const* spell)
{
    return spell && spell->HasAttribute(SPELL_ATTR3_IGNORE_CASTER_MODIFIERS) &&
        (spell->Id == 707302 || spell->Id == 803331 || spell->Id == 807414);
}

uint32 ApplyTemplarBattlegroundDamageScale(Unit const* source, Unit const* target, uint32 amount,
    SpellInfo const* spell)
{
    if (amount == 0 || !IsTemplarBattlegroundCombat(source, target, false) || IsTemplarDerivedDamageCopy(spell))
        return amount;

    if (spell && spell->SpellFamilyName == SPELLFAMILY_POTION)
        return amount;

    float const scale = TemplarDamageScale.load(std::memory_order_relaxed);
    return scale == 1.0f ? amount : Policy::ScaleAmount(amount, scale);
}

int32 ApplyTemplarBattlegroundDamageScaleSigned(Unit const* source, Unit const* target, int32 amount,
    SpellInfo const* spell)
{
    if (amount <= 0)
        return amount;

    uint32 const scaled = ApplyTemplarBattlegroundDamageScale(source, target, uint32(amount), spell);
    return int32(std::min<uint32>(scaled, uint32(std::numeric_limits<int32>::max())));
}

uint32 ApplyTemplarBattlegroundHealing(Unit const* healer, Unit const* target, uint32 amount, SpellInfo const* spell)
{
    if (amount == 0 || !IsTemplarBattlegroundCombat(healer, target, true))
        return amount;

    if (spell && spell->SpellFamilyName == SPELLFAMILY_POTION)
        return amount;

    float factor = TemplarHealingScale.load(std::memory_order_relaxed);
    if (IsTemplarDampeningBypassHealCopy(spell))
    {
        AuraEffect const* bgDampening = healer->GetAuraEffect(SPELL_BATTLEGROUND_DAMPENING, EFFECT_0);
        if (!bgDampening)
        {
            Player const* owner = healer->GetCharmerOrOwnerPlayerOrPlayerItself();
            bgDampening = owner ? owner->GetAuraEffect(SPELL_BATTLEGROUND_DAMPENING, EFFECT_0) : nullptr;
        }
        if (bgDampening && bgDampening->GetAmount() < 0)
            factor *= std::max(0.0f, 1.0f + float(bgDampening->GetAmount()) / 100.0f);
    }

    if (factor == 1.0f)
        return amount;

    return Policy::BoundedSignedHeal(Policy::ScaleAmount(amount, factor),
        std::max(target->GetHealth(), target->GetMaxHealth()));
}

int32 ApplyTemplarBattlegroundAbsorbScale(Unit const* caster, Unit const* target, int32 amount,
    SpellInfo const* spell)
{
    if (amount <= 0 || !IsTemplarBattlegroundCombat(caster, target, true))
        return amount;

    if (spell && spell->SpellFamilyName == SPELLFAMILY_POTION)
        return amount;

    float const scale = TemplarAbsorbScale.load(std::memory_order_relaxed);
    if (scale == 1.0f)
        return amount;

    uint32 const scaled = Policy::ScaleAmount(uint32(amount), scale);
    return int32(std::min<uint32>(scaled, uint32(std::numeric_limits<int32>::max())));
}

void RefreshPetLift(Pet* pet)
{
    PetType const type = pet->getPetType();
    Player const* owner = pet->GetOwner();
    bool const combatPet = type == HUNTER_PET || type == SUMMON_PET;
    uint8 const level = pet->GetLevel();
    uint32 const target =
        owner && combatPet ? Policy::CappedLiftLevel(level, LiftTargetLevel(owner), MaxLiftLevels) : 0;
    bool const hunterStats = pet->IsHunterPet();
    uint32 const statsCreatureId = hunterStats ? 1 : pet->GetEntry();
    PetLevelInfo const* own = target > level ? sObjectMgr->GetPetLevelInfo(statsCreatureId, level) : nullptr;
    PetLevelInfo const* top = own ? sObjectMgr->GetPetLevelInfo(statsCreatureId, uint8(target)) : nullptr;
    if (!top)
    {
        RemoveLift(pet);
        return;
    }

    ApplyLift(pet, Policy::LiftBetween(PetLevelValues(*own, !hunterStats), PetLevelValues(*top, !hunterStats)),
        Policy::OutputRatio(static_cast<float>(own->health), static_cast<float>(top->health)));
}

void RefreshOwnerLifts(Player* player)
{
    RefreshPlayerLift(player);
    if (Pet* pet = player->GetPet())
        RefreshPetLift(pet);
    RefreshTemplarTuningAuras(player);
    RefreshClassTuningAuras(player);
}

void RemoveOwnerLifts(Player* player)
{
    RemoveLift(player);
    if (Pet* pet = player->GetPet())
        RemoveLift(pet);
    RefreshTemplarTuningAuras(player);
    RefreshClassTuningAuras(player);
}

uint8 BattlegroundCatchUpSkipForSpell(uint32 spellId)
{
    switch (spellId)
    {
        case 12654:
        case 12723:
        case 20625:
        case 22482:
        case 25373:
        case 25997:
        case 29142:
        case 29879:
        case 33619:
        case 35139:
        case 38441:
        case 42393:
        case 45284:
        case 45297:
        case 47496:
        case 49882:
        case 50526:
        case 50536:
        case 51460:
        case 55269:
        case 56578:
        case 56698:
        case 59102:
        case 60532:
        case 61840:
        case 62379:
        case 63468:
        case 64930:
        case 66316:
        case 67100:
        case 67101:
        case 67102:
        case 69034:
        case 69189:
        case 70890:
        case 71023:
        case 71824:
        case 71879:
        case 272355:
        case 277083:
        case 277787:
        case 277820:
        case 278563:
        case 278564:
        case 278662:
        case 280221:
        case 280376:
        case 281051:
        case 300870:
        case 500689:
        case 504606:
        case 520544:
        case 524091:
        case 524740:
        case 525028:
        case 561318:
        case 570050:
        case 570182:
        case 572837:
        case 573242:
        case 574166:
        case 575831:
        case 578346:
        case 583921:
        case 680204:
        case 680532:
        case 680681:
        case 681109:
        case 681308:
        case 681404:
        case 681459:
        case 704974:
        case 705124:
        case 705380:
        case 705425:
        case 705644:
        case 705798:
        case 705929:
        case 706808:
        case 706898:
        case 707111:
        case 707469:
        case 707575:
        case 707660:
        case 707708:
        case 707720:
        case 707759:
        case 782754:
        case 782801:
        case 783054:
        case 801129:
        case 801241:
        case 801456:
        case 802608:
        case 802620:
        case 802850:
        case 803287:
        case 803467:
        case 803706:
        case 804934:
        case 805748:
        case 805979:
        case 806112:
        case 806946:
        case 807262:
        case 807347:
        case 807651:
        case 807672:
        case 986053:
        case 1180001:
        case 1180392:
        case 1181271:
        case 1556016:
        case 1571152:
            return BG_CATCH_UP_SKIP_DAMAGE;
        case 15290:
        case 20267:
        case 22845:
        case 23493:
        case 23880:
        case 24379:
        case 26170:
        case 27813:
        case 27817:
        case 27818:
        case 30294:
        case 31616:
        case 34299:
        case 37382:
        case 39373:
        case 45470:
        case 48153:
        case 48210:
        case 48503:
        case 48743:
        case 48843:
        case 48844:
        case 50181:
        case 50454:
        case 50475:
        case 52724:
        case 52752:
        case 54172:
        case 54181:
        case 54203:
        case 54755:
        case 54968:
        case 55533:
        case 56131:
        case 56160:
        case 56161:
        case 58879:
        case 59913:
        case 63106:
        case 64891:
        case 66235:
        case 66922:
        case 67535:
        case 69190:
        case 70677:
        case 70691:
        case 70772:
        case 70809:
        case 98900:
        case 275981:
        case 276986:
        case 280366:
        case 282095:
        case 289262:
        case 301004:
        case 301307:
        case 500522:
        case 500534:
        case 504306:
        case 504565:
        case 504830:
        case 520419:
        case 520793:
        case 520880:
        case 521643:
        case 523526:
        case 524675:
        case 524703:
        case 524972:
        case 560355:
        case 560627:
        case 560747:
        case 560839:
        case 561095:
        case 561308:
        case 570156:
        case 570185:
        case 572374:
        case 572786:
        case 574335:
        case 574337:
        case 653241:
        case 680374:
        case 681032:
        case 681206:
        case 681270:
        case 681463:
        case 706654:
        case 706753:
        case 707302:
        case 707449:
        case 712356:
        case 712433:
        case 712453:
        case 712482:
        case 800179:
        case 802271:
        case 802399:
        case 803160:
        case 803331:
        case 804150:
        case 804736:
        case 805187:
        case 806073:
        case 806352:
        case 807170:
        case 807414:
        case 807420:
        case 807545:
        case 807561:
        case 807652:
        case 807857:
        case 807934:
        case 807942:
        case 810040:
        case 954269:
        case 954283:
        case 1571402:
        case 1581957:
        case 1582343:
        case 1584444:
            return BG_CATCH_UP_SKIP_HEAL;
        case 26470:
        case 47753:
        case 48707:
        case 64413:
        case 70845:
        case 288805:
        case 547574:
        case 560374:
        case 653283:
        case 704277:
        case 706583:
        case 706759:
        case 805422:
        case 805718:
            return BG_CATCH_UP_SKIP_ABSORB;
        default:
            return BG_CATCH_UP_SKIP_NONE;
    }
}

class ascension_battleground_catch_up_spell_attr : public GlobalScript
{
public:
    ascension_battleground_catch_up_spell_attr()
        : GlobalScript("ascension_battleground_catch_up_spell_attr", {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR}) { }

    void OnLoadSpellCustomAttr(SpellInfo* spellInfo) override
    {
        if (!spellInfo)
            return;

        if (uint8 const skip = BattlegroundCatchUpSkipForSpell(spellInfo->Id))
            spellInfo->AscensionBattlegroundCatchUpSkip |= skip;
    }
};

std::vector<std::vector<Policy::RankStep>> RankChainsFromProgression()
{
    std::vector<Policy::RankRow> rows;
    rows.reserve(AscensionProgression::Ranks.size());
    for (AscensionProgression::Rank const& rank : AscensionProgression::Ranks)
        rows.push_back({ rank.ClassId, rank.FirstSpellId, rank.SpellId, rank.RequiredLevel });

    std::vector<Policy::FirstRankLevel> firstLevels;
    firstLevels.reserve(AscensionCompatData::ClassSpells.size());
    for (AscensionCompatData::ClassSpell const& spell : AscensionCompatData::ClassSpells)
        firstLevels.push_back({ spell.ClassId, spell.SpellId, spell.RequiredLevel });

    return Policy::BuildRankChains(rows, firstLevels);
}

std::vector<std::pair<uint32, uint8>> LevelDependentBaseValueEffects(
    std::vector<std::vector<Policy::RankStep>> const& chains)
{
    std::unordered_set<uint32> members;
    for (std::vector<Policy::RankStep> const& chain : chains)
        for (Policy::RankStep const& step : chain)
            members.insert(step.spellId);

    std::vector<std::pair<uint32, uint8>> excluded;
    for (uint32 spellId : members)
        for (uint8 effIndex = 0; effIndex < MAX_SPELL_EFFECTS; ++effIndex)
            if (AscensionTemplar::CancelsStockPointsPerLevel(spellId, effIndex))
                excluded.emplace_back(spellId, effIndex);

    for (AscensionCompatData::ScalingBaseEntry const& entry : AscensionCompatData::ScalingBaseSpells)
        if (members.count(entry.Spell))
            for (uint8 effIndex = 0; effIndex < MAX_SPELL_EFFECTS; ++effIndex)
                if (entry.EffectMask & (1 << effIndex))
                    excluded.emplace_back(entry.Spell, effIndex);

    return excluded;
}

class ascension_battleground_wide_brackets_config : public WorldScript
{
public:
    ascension_battleground_wide_brackets_config()
        : WorldScript("ascension_battleground_wide_brackets_config",
            {WORLDHOOK_ON_AFTER_CONFIG_LOAD, WORLDHOOK_ON_STARTUP}) { }

    void OnStartup() override
    {
        LOG_INFO("server.loading", ">> Found {} battleground class tuning effects that can follow the lift level",
            ClassTuningLiftEffectCount());
    }

    void OnAfterConfigLoad(bool reload) override
    {
        TemplarDamageScale.store(
            Policy::ClampOutputScale(sConfigMgr->GetOption<float>("CoA.Battleground.Templar.DamageScale", 0.80f)),
            std::memory_order_relaxed);
        TemplarHealingScale.store(
            Policy::ClampOutputScale(sConfigMgr->GetOption<float>("CoA.Battleground.Templar.HealingScale", 0.50f)),
            std::memory_order_relaxed);
        TemplarAbsorbScale.store(
            Policy::ClampOutputScale(sConfigMgr->GetOption<float>("CoA.Battleground.Templar.AbsorbScale", 0.50f)),
            std::memory_order_relaxed);
        AscensionBattlegroundCombat::SetRankCatchUpDirections(Policy::RankCatchUpDirections{
            sConfigMgr->GetOption<bool>("CoA.Battleground.WideBrackets.SpellParity.RaiseSpellsBelowTop", false),
            sConfigMgr->GetOption<bool>("CoA.Battleground.WideBrackets.SpellParity.LowerSpellsAboveTop", false) });
        ClassTuningFollowsLiftLevel.store(
            sConfigMgr->GetOption<bool>("CoA.Battleground.WideBrackets.ClassTuning.FollowLiftLevel", false),
            std::memory_order_relaxed);
        AscensionBattlegroundCombat::SetStatTermParity(
            sConfigMgr->GetOption<bool>("CoA.Battleground.WideBrackets.SpellParity.MatchStatTermsToTop", false));

        if (reload)
            return;

        std::vector<std::vector<Policy::RankStep>> chains = RankChainsFromProgression();
        std::vector<std::pair<uint32, uint8>> const excluded = LevelDependentBaseValueEffects(chains);
        LOG_INFO("server.loading", ">> Loaded {} battleground spell parity rank chains ({} excluded effects)",
            chains.size(), excluded.size());
        AscensionBattlegroundCombat::SetRankChains(std::move(chains), excluded);

        AscensionBattlegroundBrackets::Configure(
            sConfigMgr->GetOption<bool>("CoA.Battleground.WideBrackets.Enable", true),
            sConfigMgr->GetOption<std::string>("CoA.Battleground.WideBrackets.Ranges", "10-29,30-49,50-59"));
        MaxLiftLevels = uint32(std::max<int32>(
            sConfigMgr->GetOption<int32>("CoA.Battleground.WideBrackets.MaxLiftLevels", 0), 0));
        GearCatchUpEnabled = sConfigMgr->GetOption<bool>("CoA.Battleground.WideBrackets.GearCatchUp.Enable", true);
        GearCatchUpScale = std::max(
            sConfigMgr->GetOption<float>("CoA.Battleground.WideBrackets.GearCatchUp.Scale", 1.0f), 0.0f);
    }
};

class ascension_battleground_catch_up_battleground : public AllBattlegroundScript
{
public:
    ascension_battleground_catch_up_battleground()
        : AllBattlegroundScript("ascension_battleground_catch_up_battleground",
            {ALLBATTLEGROUNDHOOK_ON_BATTLEGROUND_ADD_PLAYER,
                ALLBATTLEGROUNDHOOK_ON_BATTLEGROUND_REMOVE_PLAYER_AT_LEAVE})
    { }

    void OnBattlegroundAddPlayer(Battleground*, Player* player) override
    {
        RefreshOwnerLifts(player);
    }

    void OnBattlegroundRemovePlayerAtLeave(Battleground*, Player* player) override
    {
        RemoveOwnerLifts(player);
    }
};

class ascension_battleground_catch_up_player : public PlayerScript
{
public:
    ascension_battleground_catch_up_player()
        : PlayerScript("ascension_battleground_catch_up_player",
            {PLAYERHOOK_ON_LEVEL_CHANGED, PLAYERHOOK_ON_MAP_CHANGED, PLAYERHOOK_ON_LOGOUT,
                PLAYERHOOK_ON_AFTER_APPLY_ITEM_MODS, PLAYERHOOK_ON_AFTER_APPLY_ENCHANTMENT})
    { }

    void OnPlayerLevelChanged(Player* player, uint8) override
    {
        if (player->CustomData.Get<AppliedLift>(LiftKey))
        {
            RefreshPlayerLift(player);
            RefreshTemplarTuningAuras(player);
        }
        RefreshClassTuningAuras(player);
    }

    void OnPlayerMapChanged(Player* player) override
    {
        RefreshOwnerLifts(player);
    }

    void OnPlayerLogout(Player* player) override
    {
        RemoveOwnerLifts(player);
    }

    void OnPlayerAfterApplyItemMods(Player* player, Item*, uint8 slot, bool apply) override
    {
        if (player->CustomData.Get<AppliedLift>(LiftKey))
            RefreshPlayerLift(player, false, !apply && slot == EQUIPMENT_SLOT_OFFHAND);
    }

    void OnPlayerAfterApplyEnchantment(Player* player, Item*, EnchantmentSlot, bool) override
    {
        if (player->CustomData.Get<AppliedLift>(LiftKey))
            RefreshPlayerLift(player, false);
    }
};

class ascension_battleground_catch_up_pet : public PetScript
{
public:
    ascension_battleground_catch_up_pet()
        : PetScript("ascension_battleground_catch_up_pet",
            {PETHOOK_ON_INIT_STATS_FOR_LEVEL, PETHOOK_ON_PET_ADD_TO_WORLD})
    { }

    void OnInitStatsForLevel(Guardian* guardian, uint8) override
    {
        Pet* pet = guardian->ToPet();
        if (!pet)
            return;

        pet->CustomData.Erase(LiftKey);
        pet->SetBattlegroundOutputRatio(1.0f);
        pet->SetBattlegroundLiftLevel(0);
        pet->SetBattlegroundArmorLift(0.0f);
        if (pet->IsInWorld())
            RefreshPetLift(pet);
    }

    void OnPetAddToWorld(Pet* pet) override
    {
        RefreshPetLift(pet);
    }
};

int32 ScaledSigned(Unit const* source, Unit const* target, int32 amount, SpellInfo const* spell, bool healing,
    bool absorb = false)
{
    if (amount <= 0)
        return amount;

    uint32 const scaled = AscensionBattlegroundCombat::ScaledOutput(source, target, uint32(amount), spell, healing,
        absorb);
    return int32(std::min<uint32>(scaled, uint32(std::numeric_limits<int32>::max())));
}

class ascension_battleground_catch_up_output : public UnitScript
{
public:
    ascension_battleground_catch_up_output()
        : UnitScript("ascension_battleground_catch_up_output", true,
            {UNITHOOK_MODIFY_SPELL_EFFECT_BASE_VALUE, UNITHOOK_MODIFY_SPELL_DAMAGE_TAKEN,
                UNITHOOK_MODIFY_MELEE_DAMAGE, UNITHOOK_MODIFY_PERIODIC_DAMAGE_AURAS_TICK,
                UNITHOOK_ON_BEFORE_HEAL_ABSORB, UNITHOOK_ON_AFTER_AURA_EFFECT_CALCULATE_AMOUNT})
    { }

    void ModifySpellEffectBaseValue(Unit const* caster, SpellInfo const* info, uint8 index, float& value) override
    {
        AdjustTemplarTuningBaseValue(caster, info, index, value);
        AdjustClassTuningBaseValue(caster, info, index, value);
    }

    void ModifySpellDamageTaken(Unit* target, Unit* attacker, int32& amount, SpellInfo const* spell) override
    {
        amount = ScaledSigned(attacker, target, amount, spell, false);
        amount = ApplyTemplarBattlegroundDamageScaleSigned(attacker, target, amount, spell);
    }

    void ModifyMeleeDamage(Unit* target, Unit* attacker, uint32& amount) override
    {
        amount = AscensionBattlegroundCombat::ScaledOutput(attacker, target, amount, nullptr, false);
        amount = ApplyTemplarBattlegroundDamageScale(attacker, target, amount, nullptr);
    }

    void ModifyPeriodicDamageAurasTick(Unit* target, Unit* attacker, uint32& amount, SpellInfo const* spell) override
    {
        amount = AscensionBattlegroundCombat::ScaledOutput(attacker, target, amount, spell, false);
        amount = ApplyTemplarBattlegroundDamageScale(attacker, target, amount, spell);
    }

    void OnBeforeHealAbsorb(HealInfo& healInfo) override
    {
        uint32 heal = AscensionBattlegroundCombat::ScaledOutput(healInfo.GetHealer(), healInfo.GetTarget(),
            healInfo.GetHeal(), healInfo.GetSpellInfo(), true);
        heal = ApplyTemplarBattlegroundHealing(healInfo.GetHealer(), healInfo.GetTarget(), heal,
            healInfo.GetSpellInfo());
        healInfo.SetHeal(heal);
    }

    void OnAfterAuraEffectCalculateAmount(AuraEffect const* effect, Unit* caster, int32& amount) override
    {
        AuraType const type = effect->GetAuraType();
        if (type != SPELL_AURA_SCHOOL_ABSORB && type != SPELL_AURA_MANA_SHIELD)
            return;

        WorldObject* const owner = effect->GetBase()->GetOwner();
        Unit* const target = owner ? owner->ToUnit() : nullptr;
        amount = ScaledSigned(caster, target, amount, effect->GetSpellInfo(), true, true);
        amount = ApplyTemplarBattlegroundAbsorbScale(caster, target, amount, effect->GetSpellInfo());
    }
};
}

namespace AscensionBattlegroundCatchUp
{
bool SetClassTuningFollowsLiftLevel(bool enabled)
{
    return ClassTuningFollowsLiftLevel.exchange(enabled, std::memory_order_relaxed);
}

uint8 EffectiveClassTuningLevel(Unit const* caster, SpellInfo const* info, uint8 index)
{
    if (!caster)
        return 0;

    uint8 const ownLevel = caster->GetLevel();
    if (!info)
        return ownLevel;

    Player const* player = caster->ToPlayer();
    if (!player)
        return ownLevel;

    if (player->getClass() == CLASS_MONK)
    {
        if (!TemplarFollowsLiftLevel(info, index))
            return ownLevel;

        AppliedLift const* applied = player->CustomData.Get<AppliedLift>(LiftKey);
        return applied && applied->targetLevel > ownLevel
            ? uint8(std::min<uint32>(applied->targetLevel, std::numeric_limits<uint8>::max()))
            : ownLevel;
    }

    uint8 const liftLevel = caster->GetBattlegroundLiftLevel();
    if (liftLevel <= ownLevel || !player->CustomData.Get<ClassTuningLift>(ClassTuningLiftKey) ||
        !FollowsLiftLevel(player->getClass(), info, index))
        return ownLevel;

    return liftLevel;
}

float OutputRatio(Unit const* unit)
{
    return AscensionBattlegroundCombat::OutputRatio(unit);
}

uint32 ScaledOutput(Unit const* source, Unit const* target, uint32 amount, SpellInfo const* spell, bool healing,
    bool absorb)
{
    return AscensionBattlegroundCombat::ScaledOutput(source, target, amount, spell, healing, absorb);
}

float UnscaledFactor(Unit const* source, Unit const* target, SpellInfo const* spell, bool healing, bool absorb)
{
    return AscensionBattlegroundCombat::UnscaledFactor(source, target, spell, healing, absorb);
}
}

void AddSC_AscensionBattlegroundCatchUp()
{
    new ascension_battleground_catch_up_spell_attr();
    new ascension_battleground_catch_up_output();
    new ascension_battleground_wide_brackets_config();
    new ascension_battleground_catch_up_battleground();
    new ascension_battleground_catch_up_player();
    new ascension_battleground_catch_up_pet();
}
