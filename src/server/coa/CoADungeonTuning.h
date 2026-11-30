/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license: https://github.com/azerothcore/azerothcore-wotlk/blob/master/LICENSE-AGPL3
 */

#ifndef COA_DUNGEON_TUNING_H
#define COA_DUNGEON_TUNING_H

namespace DungeonTuning
{
struct HeroicPercentages
{
    float health = 100.0f;
    float physicalDamage = 100.0f;
    float magicDamage = 100.0f;
};

class TestOverride
{
public:
    explicit TestOverride(HeroicPercentages const& heroic);
    ~TestOverride();
    TestOverride(TestOverride const&) = delete;
    TestOverride& operator=(TestOverride const&) = delete;
};
}

#endif
