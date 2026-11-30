/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license: https://github.com/azerothcore/azerothcore-wotlk/blob/master/LICENSE-AGPL3
 */

#ifndef COA_DUNGEON_TUNING_H
#define COA_DUNGEON_TUNING_H

#include <cstdint>
#include <map>
#include <optional>

namespace DungeonTuning
{
struct HeroicPercentages
{
    float health = 100.0f;
    float physicalDamage = 100.0f;
    float magicDamage = 100.0f;
};

struct HeroicMapPercentages
{
    std::optional<float> health;
    std::optional<float> physicalDamage;
    std::optional<float> magicDamage;
};

class TestOverride
{
public:
    explicit TestOverride(HeroicPercentages const& heroic,
        std::map<std::uint32_t, HeroicMapPercentages> const& maps = {});
    ~TestOverride();
    TestOverride(TestOverride const&) = delete;
    TestOverride& operator=(TestOverride const&) = delete;
};
}

#endif
