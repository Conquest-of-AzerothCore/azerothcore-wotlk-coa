/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef COA_ASCENSION_SPEC_LOOT_H
#define COA_ASCENSION_SPEC_LOOT_H

#include "Define.h"
#include <array>
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

class Player;
struct ItemTemplate;

namespace AscensionSpecLoot
{
using PrimaryStats = std::array<uint8, 3>;
using StatList = std::vector<std::pair<uint32, int32>>;

enum class Fit : uint8
{
    None,
    Shared,
    Primary,
};

PrimaryStats ActivePrimaryStats(Player const* player);

StatList TemplateStats(ItemTemplate const* item);
bool HasWearableStats(ItemTemplate const* item);

Fit ItemFit(PrimaryStats const& stats, ItemTemplate const* item);

Fit StatsFit(PrimaryStats const& stats, StatList const& itemStats);

template <typename Candidate, typename FitOf>
std::vector<Candidate> PreferFit(std::vector<Candidate> const& candidates, FitOf fitOf)
{
    std::vector<Candidate> primary;
    std::vector<Candidate> shared;
    for (Candidate const& candidate : candidates)
    {
        switch (fitOf(candidate))
        {
            case Fit::Primary:
                primary.push_back(candidate);
                break;
            case Fit::Shared:
                shared.push_back(candidate);
                break;
            case Fit::None:
                break;
        }
    }

    if (!primary.empty())
        return primary;
    return shared.empty() ? candidates : shared;
}

enum WeaponStyle : uint32
{
    STYLE_TWO_HAND = 0x01,
    STYLE_STAFF    = 0x02,
    STYLE_ONE_HAND = 0x04,
    STYLE_OFF_HAND = 0x08,
    STYLE_SHIELD   = 0x10,
    STYLE_HELD     = 0x20,
    STYLE_RANGED   = 0x40,
    STYLE_WAND     = 0x80,
};

enum class SpecRole : uint8
{
    Damage,
    Tank,
    Healer,
};

constexpr uint32 ProfileStatCount = 49;

struct Profile
{
    uint16 SpecId = 0;
    SpecRole Role = SpecRole::Damage;
    uint8 ArmorSubclass = 0;
    uint32 WeaponStyles = 0;
    std::array<float, ProfileStatCount> Weights{};

    bool UsesSpellPower() const;
    bool WantsSpellPower() const;
};

struct ItemView
{
    uint32 Class = 0;
    uint32 SubClass = 0;
    uint32 InventoryType = 0;
    StatList Stats;
};

struct Rolls
{
    bool School = true;
    bool TankStats = true;
    bool HealerStats = true;
};

struct Chances
{
    uint32 School = 90;
    uint32 TankStats = 75;
    uint32 HealerStats = 75;
    float Band = 0.6f;
};

ItemView ViewOf(ItemTemplate const* item);

bool SpecWears(Profile const& profile, ItemView const& item);

float Fitness(Profile const& profile, StatList const& stats);

bool HasSpellPower(StatList const& stats);

bool HasTankStats(StatList const& stats);

bool HasHealerStats(StatList const& stats);

std::vector<std::size_t> Choose(Profile const& profile, std::vector<ItemView> const& items, Rolls const& rolls,
    float band);

std::optional<Profile> ActiveProfile(Player const* player);

std::optional<Profile> FindProfile(uint16 specId);

Chances CurrentChances();

Rolls RollFor(Chances const& chances);

void LoadProfiles();

template <typename Candidate, typename ViewOfCandidate>
std::vector<Candidate> PreferProfile(Player const* player, std::vector<Candidate> const& candidates,
    ViewOfCandidate viewOf)
{
    std::optional<Profile> const profile = ActiveProfile(player);
    if (!profile || candidates.empty())
        return {};

    std::vector<ItemView> views;
    views.reserve(candidates.size());
    for (Candidate const& candidate : candidates)
        views.push_back(viewOf(candidate));

    Chances const chances = CurrentChances();
    std::vector<Candidate> chosen;
    for (std::size_t index : Choose(*profile, views, RollFor(chances), chances.Band))
        chosen.push_back(candidates[index]);
    return chosen;
}

template <typename Candidate, typename TemplateOf>
std::vector<Candidate> PreferSpecialization(Player const* player, std::vector<Candidate> const& candidates,
    TemplateOf templateOf)
{
    std::vector<Candidate> chosen = PreferProfile(player, candidates,
        [&](Candidate const& candidate) { return ViewOf(templateOf(candidate)); });
    if (!chosen.empty())
        return chosen;

    PrimaryStats const stats = ActivePrimaryStats(player);
    return PreferFit(candidates, [&](Candidate const& candidate) { return ItemFit(stats, templateOf(candidate)); });
}
}

#endif
