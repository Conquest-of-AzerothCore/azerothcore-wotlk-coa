/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionSpecLoot.h"
#include "AscensionCoATalentData.h"
#include "AscensionSpecialization.h"
#include "Config.h"
#include "DatabaseEnv.h"
#include "ItemTemplate.h"
#include "Log.h"
#include "Player.h"
#include "Random.h"
#include <algorithm>
#include <functional>
#include <mutex>
#include <optional>
#include <unordered_map>

namespace AscensionSpecLoot
{
namespace
{
enum Role : uint8
{
    ROLE_CASTER,
    ROLE_PHYSICAL,
    ROLE_TANK,
    ROLE_COUNT,
};

bool Lists(PrimaryStats const& stats, uint32 stat)
{
    return stat && std::find(stats.begin(), stats.end(), stat) != stats.end();
}

bool IsAttribute(uint32 stat)
{
    return stat == ITEM_MOD_AGILITY || stat == ITEM_MOD_STRENGTH || stat == ITEM_MOD_INTELLECT ||
        stat == ITEM_MOD_SPIRIT;
}

std::optional<Role> RoleOf(uint32 stat)
{
    switch (stat)
    {
        case ITEM_MOD_HIT_SPELL_RATING:
        case ITEM_MOD_CRIT_SPELL_RATING:
        case ITEM_MOD_SPELL_HEALING_DONE:
        case ITEM_MOD_SPELL_DAMAGE_DONE:
        case ITEM_MOD_MANA_REGENERATION:
        case ITEM_MOD_SPELL_POWER:
        case ITEM_MOD_SPELL_PENETRATION:
            return ROLE_CASTER;
        case ITEM_MOD_HIT_MELEE_RATING:
        case ITEM_MOD_HIT_RANGED_RATING:
        case ITEM_MOD_CRIT_MELEE_RATING:
        case ITEM_MOD_CRIT_RANGED_RATING:
        case ITEM_MOD_EXPERTISE_RATING:
        case ITEM_MOD_ATTACK_POWER:
        case ITEM_MOD_RANGED_ATTACK_POWER:
        case ITEM_MOD_ARMOR_PENETRATION_RATING:
            return ROLE_PHYSICAL;
        case ITEM_MOD_DEFENSE_SKILL_RATING:
        case ITEM_MOD_DODGE_RATING:
        case ITEM_MOD_PARRY_RATING:
        case ITEM_MOD_BLOCK_RATING:
        case ITEM_MOD_BLOCK_VALUE:
            return ROLE_TANK;
        default:
            return std::nullopt;
    }
}

uint32 MainAttribute(PrimaryStats const& stats)
{
    for (uint32 stat : stats)
        if (IsAttribute(stat))
            return stat;
    return 0;
}

bool SpecTakesRole(PrimaryStats const& stats, Role role)
{
    uint32 const mainAttribute = MainAttribute(stats);
    switch (role)
    {
        case ROLE_CASTER:
            return mainAttribute == ITEM_MOD_INTELLECT || mainAttribute == ITEM_MOD_SPIRIT;
        case ROLE_PHYSICAL:
            return mainAttribute == ITEM_MOD_STRENGTH || mainAttribute == ITEM_MOD_AGILITY;
        case ROLE_TANK:
            return Lists(stats, ITEM_MOD_STAMINA);
        default:
            return false;
    }
}
}

PrimaryStats ActivePrimaryStats(Player const* player)
{
    if (!player)
        return {};

    uint32 const active = GetAscensionActiveSpecialization(player);
    for (AscensionCompatData::CoASpecialization const& specialization : AscensionCompatData::CoASpecializations)
        if (specialization.SpecId == active && specialization.ClassId == player->getClass())
            return specialization.PrimaryStats;
    return {};
}

StatList TemplateStats(ItemTemplate const* item)
{
    StatList list;
    for (uint32 index = 0; item && index < item->StatsCount && index < MAX_ITEM_PROTO_STATS; ++index)
        list.emplace_back(item->ItemStat[index].ItemStatType, item->ItemStat[index].ItemStatValue);
    return list;
}

bool HasWearableStats(ItemTemplate const* item)
{
    return item->StatsCount > 0 || item->ScalingStatDistribution != 0 ||
        item->RandomProperty != 0 || item->RandomSuffix != 0;
}

Fit ItemFit(PrimaryStats const& stats, ItemTemplate const* item)
{
    return item ? StatsFit(stats, TemplateStats(item)) : Fit::None;
}

Fit StatsFit(PrimaryStats const& stats, StatList const& itemStats)
{
    if (stats == PrimaryStats{})
        return Fit::None;

    std::array<int32, ITEM_MOD_SPIRIT + 1> attributes{};
    std::array<int32, ROLE_COUNT> roles{};
    int32 stamina = 0;
    for (auto const& [type, value] : itemStats)
    {
        if (value <= 0)
            continue;
        if (IsAttribute(type))
            attributes[type] += value;
        else if (type == ITEM_MOD_STAMINA)
            stamina += value;
        else if (std::optional<Role> role = RoleOf(type))
            roles[*role] += value;
    }

    int32 const strongestAttribute = *std::max_element(attributes.begin(), attributes.end());
    if (strongestAttribute > 0)
    {
        uint32 const mainAttribute = MainAttribute(stats);
        if (mainAttribute && attributes[mainAttribute] == strongestAttribute)
            return Fit::Primary;
        for (uint32 attribute = 0; attribute < attributes.size(); ++attribute)
            if (attributes[attribute] && Lists(stats, attribute))
                return Fit::Shared;
        return Fit::None;
    }

    int32 const strongestRole = *std::max_element(roles.begin(), roles.end());
    if (strongestRole > 0)
    {
        for (uint8 role = 0; role < ROLE_COUNT; ++role)
            if (roles[role] == strongestRole && SpecTakesRole(stats, Role(role)))
                return Fit::Primary;
        return Fit::None;
    }

    return stamina > 0 && SpecTakesRole(stats, ROLE_TANK) ? Fit::Primary : Fit::None;
}

namespace
{
std::mutex g_profileLock;
std::unordered_map<uint16, Profile> g_profiles;
Chances g_chances;

float StatCost(uint32 stat)
{
    switch (stat)
    {
        case ITEM_MOD_ATTACK_POWER:
            return 0.5f;
        case ITEM_MOD_RANGED_ATTACK_POWER:
            return 0.4f;
        case ITEM_MOD_SPELL_POWER:
        case ITEM_MOD_SPELL_HEALING_DONE:
        case ITEM_MOD_SPELL_DAMAGE_DONE:
            return 0.86f;
        case ITEM_MOD_MANA_REGENERATION:
        case ITEM_MOD_HEALTH_REGEN:
            return 2.5f;
        case ITEM_MOD_BLOCK_VALUE:
            return 0.5f;
        case ITEM_MOD_SPELL_PENETRATION:
            return 0.8f;
        case ITEM_MOD_MANA:
        case ITEM_MOD_HEALTH:
            return 0.1f;
        default:
            return 1.0f;
    }
}

bool HasStat(StatList const& stats, std::initializer_list<uint32> wanted)
{
    return std::any_of(stats.begin(), stats.end(), [&wanted](auto const& stat)
    {
        return stat.second > 0 && std::find(wanted.begin(), wanted.end(), stat.first) != wanted.end();
    });
}

bool IsBodyArmor(uint32 subClass)
{
    return subClass >= ITEM_SUBCLASS_ARMOR_CLOTH && subClass <= ITEM_SUBCLASS_ARMOR_PLATE;
}

uint32 WeaponStyleOf(ItemView const& item)
{
    switch (item.SubClass)
    {
        case ITEM_SUBCLASS_WEAPON_STAFF:
            return STYLE_STAFF;
        case ITEM_SUBCLASS_WEAPON_WAND:
            return STYLE_WAND;
        case ITEM_SUBCLASS_WEAPON_BOW:
        case ITEM_SUBCLASS_WEAPON_GUN:
        case ITEM_SUBCLASS_WEAPON_CROSSBOW:
        case ITEM_SUBCLASS_WEAPON_THROWN:
            return STYLE_RANGED;
        case ITEM_SUBCLASS_WEAPON_AXE:
        case ITEM_SUBCLASS_WEAPON_AXE2:
        case ITEM_SUBCLASS_WEAPON_MACE:
        case ITEM_SUBCLASS_WEAPON_MACE2:
        case ITEM_SUBCLASS_WEAPON_POLEARM:
        case ITEM_SUBCLASS_WEAPON_SWORD:
        case ITEM_SUBCLASS_WEAPON_SWORD2:
        case ITEM_SUBCLASS_WEAPON_FIST:
        case ITEM_SUBCLASS_WEAPON_DAGGER:
            break;
        default:
            return 0;
    }

    switch (item.InventoryType)
    {
        case INVTYPE_2HWEAPON:
            return STYLE_TWO_HAND;
        case INVTYPE_WEAPONOFFHAND:
            return STYLE_OFF_HAND;
        case INVTYPE_WEAPON:
        case INVTYPE_WEAPONMAINHAND:
            return STYLE_ONE_HAND;
        default:
            return 0;
    }
}

void Narrow(std::vector<std::size_t>& pool, std::function<bool(std::size_t)> const& keep)
{
    std::vector<std::size_t> kept;
    std::copy_if(pool.begin(), pool.end(), std::back_inserter(kept), keep);
    if (!kept.empty())
        pool = std::move(kept);
}

void SetWeight(Profile& profile, std::initializer_list<uint32> stats, float weight)
{
    for (uint32 stat : stats)
        profile.Weights[stat] = weight;
}
}

bool Profile::UsesSpellPower() const
{
    return Weights[ITEM_MOD_SPELL_POWER] > Weights[ITEM_MOD_ATTACK_POWER];
}

bool Profile::WantsSpellPower() const
{
    return Weights[ITEM_MOD_SPELL_POWER] > 0.0f;
}

ItemView ViewOf(ItemTemplate const* item)
{
    ItemView view;
    if (!item)
        return view;
    view.Class = item->Class;
    view.SubClass = item->SubClass;
    view.InventoryType = item->InventoryType;
    view.Stats = TemplateStats(item);
    return view;
}

bool SpecWears(Profile const& profile, ItemView const& item)
{
    if (item.Class == ITEM_CLASS_ARMOR)
    {
        if (item.InventoryType == INVTYPE_CLOAK)
            return true;
        if (item.InventoryType == INVTYPE_BODY || item.InventoryType == INVTYPE_TABARD)
            return false;
        if (IsBodyArmor(item.SubClass))
            return !profile.ArmorSubclass || item.SubClass == profile.ArmorSubclass;
        if (item.SubClass == ITEM_SUBCLASS_ARMOR_SHIELD || item.SubClass == ITEM_SUBCLASS_ARMOR_BUCKLER)
            return profile.WeaponStyles & STYLE_SHIELD;
        if (item.SubClass == ITEM_SUBCLASS_ARMOR_MISC)
            return item.InventoryType != INVTYPE_HOLDABLE || (profile.WeaponStyles & STYLE_HELD);
        return false;
    }

    if (item.Class == ITEM_CLASS_WEAPON)
    {
        uint32 const style = WeaponStyleOf(item);
        return style && (profile.WeaponStyles & style);
    }

    return true;
}

float Fitness(Profile const& profile, StatList const& stats)
{
    float value = 0.0f;
    float budget = 0.0f;
    for (auto const& [type, amount] : stats)
    {
        if (amount <= 0 || type >= ProfileStatCount)
            continue;
        value += profile.Weights[type] * float(amount);
        budget += StatCost(type) * float(amount);
    }
    return budget > 0.0f ? value / budget : 0.0f;
}

bool HasSpellPower(StatList const& stats)
{
    return HasStat(stats, { ITEM_MOD_SPELL_POWER, ITEM_MOD_SPELL_DAMAGE_DONE, ITEM_MOD_SPELL_HEALING_DONE });
}

bool HasTankStats(StatList const& stats)
{
    return HasStat(stats, { ITEM_MOD_DEFENSE_SKILL_RATING, ITEM_MOD_DODGE_RATING, ITEM_MOD_PARRY_RATING,
        ITEM_MOD_BLOCK_RATING, ITEM_MOD_BLOCK_VALUE });
}

bool HasHealerStats(StatList const& stats)
{
    return HasStat(stats, { ITEM_MOD_SPIRIT, ITEM_MOD_MANA_REGENERATION });
}

std::vector<std::size_t> Choose(Profile const& profile, std::vector<ItemView> const& items, Rolls const& rolls,
    float band)
{
    std::vector<std::size_t> pool;
    for (std::size_t index = 0; index < items.size(); ++index)
        if (SpecWears(profile, items[index]))
            pool.push_back(index);
    if (pool.empty())
        return pool;

    std::vector<float> fitness(items.size(), 0.0f);
    for (std::size_t index : pool)
        fitness[index] = Fitness(profile, items[index].Stats);
    Narrow(pool, [&fitness](std::size_t index) { return fitness[index] > 0.0f; });

    if (profile.Role == SpecRole::Tank)
        Narrow(pool, [&](std::size_t index) { return HasTankStats(items[index].Stats) == rolls.TankStats; });

    bool const wantSpellPower = profile.WantsSpellPower() && profile.UsesSpellPower() == rolls.School;
    Narrow(pool, [&](std::size_t index) { return HasSpellPower(items[index].Stats) == wantSpellPower; });

    if (profile.Role == SpecRole::Healer)
        Narrow(pool, [&](std::size_t index) { return HasHealerStats(items[index].Stats) == rolls.HealerStats; });

    auto slotOf = [&items](std::size_t index)
    {
        switch (items[index].InventoryType)
        {
            case INVTYPE_ROBE:
                return uint32(INVTYPE_CHEST);
            case INVTYPE_WEAPON:
            case INVTYPE_WEAPONMAINHAND:
            case INVTYPE_2HWEAPON:
                return uint32(INVTYPE_WEAPON);
            case INVTYPE_WEAPONOFFHAND:
            case INVTYPE_SHIELD:
            case INVTYPE_HOLDABLE:
                return uint32(INVTYPE_SHIELD);
            case INVTYPE_RANGEDRIGHT:
            case INVTYPE_THROWN:
            case INVTYPE_RELIC:
                return uint32(INVTYPE_RANGED);
            default:
                return items[index].InventoryType;
        }
    };
    std::unordered_map<uint32, float> best;
    for (std::size_t index : pool)
    {
        float& slotBest = best[slotOf(index)];
        slotBest = std::max(slotBest, fitness[index]);
    }
    Narrow(pool, [&](std::size_t index) { return fitness[index] >= best[slotOf(index)] * band; });
    return pool;
}

std::optional<Profile> FindProfile(uint16 specId)
{
    std::lock_guard<std::mutex> guard(g_profileLock);
    auto it = g_profiles.find(specId);
    if (it == g_profiles.end())
        return std::nullopt;
    return it->second;
}

std::optional<Profile> ActiveProfile(Player const* player)
{
    if (!player)
        return std::nullopt;
    return FindProfile(uint16(GetAscensionActiveSpecialization(player)));
}

Chances CurrentChances()
{
    std::lock_guard<std::mutex> guard(g_profileLock);
    return g_chances;
}

Rolls RollFor(Chances const& chances)
{
    Rolls rolls;
    rolls.School = roll_chance_i(int32(chances.School));
    rolls.TankStats = roll_chance_i(int32(chances.TankStats));
    rolls.HealerStats = roll_chance_i(int32(chances.HealerStats));
    return rolls;
}

void LoadProfiles()
{
    Chances chances;
    chances.School = std::min<uint32>(100, sConfigMgr->GetOption<uint32>("CoA.SpecLoot.SpellPowerChance", 90));
    chances.TankStats = std::min<uint32>(100, sConfigMgr->GetOption<uint32>("CoA.SpecLoot.TankStatChance", 75));
    chances.HealerStats = std::min<uint32>(100, sConfigMgr->GetOption<uint32>("CoA.SpecLoot.HealerStatChance", 75));
    chances.Band = std::clamp(sConfigMgr->GetOption<float>("CoA.SpecLoot.FitnessBand", 0.6f), 0.0f, 1.0f);

    std::unordered_map<uint16, Profile> profiles;
    bool const enabled = sConfigMgr->GetOption<bool>("CoA.SpecLoot.Enable", true);
    if (enabled)
    {
        if (QueryResult result = WorldDatabase.Query("SELECT spec_id, role, armor_subclass, weapon_styles, strength, "
            "agility, intellect, spirit, stamina, spell_power, attack_power, ranged_attack_power, crit, hit, haste, "
            "expertise, armor_penetration, spell_penetration, mana_regeneration, defense, dodge, parry, block, "
            "block_value FROM coa_spec_loot_profile"))
        {
            do
            {
                Field* fields = result->Fetch();
                Profile profile;
                profile.SpecId = fields[0].Get<uint16>();
                profile.Role = SpecRole(std::min<uint8>(fields[1].Get<uint8>(), uint8(SpecRole::Healer)));
                profile.ArmorSubclass = fields[2].Get<uint8>();
                profile.WeaponStyles = fields[3].Get<uint16>();
                SetWeight(profile, { ITEM_MOD_STRENGTH }, fields[4].Get<float>());
                SetWeight(profile, { ITEM_MOD_AGILITY }, fields[5].Get<float>());
                SetWeight(profile, { ITEM_MOD_INTELLECT }, fields[6].Get<float>());
                SetWeight(profile, { ITEM_MOD_SPIRIT }, fields[7].Get<float>());
                SetWeight(profile, { ITEM_MOD_STAMINA }, fields[8].Get<float>());
                SetWeight(profile, { ITEM_MOD_SPELL_POWER, ITEM_MOD_SPELL_DAMAGE_DONE, ITEM_MOD_SPELL_HEALING_DONE },
                    fields[9].Get<float>());
                SetWeight(profile, { ITEM_MOD_ATTACK_POWER }, fields[10].Get<float>());
                SetWeight(profile, { ITEM_MOD_RANGED_ATTACK_POWER }, fields[11].Get<float>());
                SetWeight(profile, { ITEM_MOD_CRIT_RATING, ITEM_MOD_CRIT_MELEE_RATING, ITEM_MOD_CRIT_RANGED_RATING,
                    ITEM_MOD_CRIT_SPELL_RATING }, fields[12].Get<float>());
                SetWeight(profile, { ITEM_MOD_HIT_RATING, ITEM_MOD_HIT_MELEE_RATING, ITEM_MOD_HIT_RANGED_RATING,
                    ITEM_MOD_HIT_SPELL_RATING }, fields[13].Get<float>());
                SetWeight(profile, { ITEM_MOD_HASTE_RATING, ITEM_MOD_HASTE_MELEE_RATING, ITEM_MOD_HASTE_RANGED_RATING,
                    ITEM_MOD_HASTE_SPELL_RATING }, fields[14].Get<float>());
                SetWeight(profile, { ITEM_MOD_EXPERTISE_RATING }, fields[15].Get<float>());
                SetWeight(profile, { ITEM_MOD_ARMOR_PENETRATION_RATING }, fields[16].Get<float>());
                SetWeight(profile, { ITEM_MOD_SPELL_PENETRATION }, fields[17].Get<float>());
                SetWeight(profile, { ITEM_MOD_MANA_REGENERATION }, fields[18].Get<float>());
                SetWeight(profile, { ITEM_MOD_DEFENSE_SKILL_RATING }, fields[19].Get<float>());
                SetWeight(profile, { ITEM_MOD_DODGE_RATING }, fields[20].Get<float>());
                SetWeight(profile, { ITEM_MOD_PARRY_RATING }, fields[21].Get<float>());
                SetWeight(profile, { ITEM_MOD_BLOCK_RATING }, fields[22].Get<float>());
                SetWeight(profile, { ITEM_MOD_BLOCK_VALUE }, fields[23].Get<float>());
                profiles[profile.SpecId] = profile;
            } while (result->NextRow());
        }
        else
            LOG_WARN("coa", "coa_spec_loot_profile is empty or missing: caches and spoils fall back to primary stats.");
    }

    std::size_t const count = profiles.size();
    {
        std::lock_guard<std::mutex> guard(g_profileLock);
        g_profiles = std::move(profiles);
        g_chances = chances;
    }
    LOG_INFO("server.loading", ">> Loaded {} specialization loot profiles", count);
}
}
