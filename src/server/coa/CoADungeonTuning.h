/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license: https://github.com/azerothcore/azerothcore-wotlk/blob/master/LICENSE-AGPL3
 */

#ifndef COA_DUNGEON_TUNING_H
#define COA_DUNGEON_TUNING_H

#include <cstdint>
#include <map>
#include <optional>

class Map;

namespace DungeonTuning
{
struct TierPercentages
{
    float health = 100.0f;
    float physicalDamage = 100.0f;
    float magicDamage = 100.0f;
};

struct TierMapPercentages
{
    std::optional<float> health;
    std::optional<float> physicalDamage;
    std::optional<float> magicDamage;
};

struct TierSettings
{
    TierPercentages global;
    std::map<std::uint32_t, TierMapPercentages> maps;
    TierPercentages boss;
    std::map<std::uint32_t, TierMapPercentages> bossMaps;
};

struct DifficultyOverrides
{
    TierSettings heroic;
    TierSettings mythic;
    bool applyToMythicPlus = true;
};

class TestOverride
{
public:
    explicit TestOverride(DifficultyOverrides const& overrides);
    ~TestOverride();
    TestOverride(TestOverride const&) = delete;
    TestOverride& operator=(TestOverride const&) = delete;
};

void OnMythicPlusStart(Map* map);
bool IsMythicPlusRun(Map const* map);
}

#endif
