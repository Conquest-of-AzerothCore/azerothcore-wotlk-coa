/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license:
 * https://github.com/azerothcore/azerothcore-wotlk/blob/master/LICENSE-AGPL3
 */

#include "GameTime.h"
#include "IntegrationTestFixture.h"
#include "Map.h"

namespace
{
constexpr uint32 MarkedCellId = 1234;

class MapSimulatedTickTest : public IntegrationTestFixture
{
protected:
    void SetUp() override
    {
        IntegrationTestFixture::SetUp();
        GameTime::DisableSimulation();
        map = GetTestMap();
    }

    void TearDown() override
    {
        GameTime::DisableSimulation();
        Map::SetSimulatedUpdatePhases(0);
        IntegrationTestFixture::TearDown();
    }

    void FullUpdate(uint32 diff)
    {
        GetTestMap()->Map::Update(diff, diff);
    }

    Map* map = nullptr;
};
}

TEST_F(MapSimulatedTickTest, TestModeOffClearsMarkedCellsOnEveryFullUpdate)
{
    ASSERT_FALSE(GameTime::IsSimulated());
    map->markCell(MarkedCellId);
    FullUpdate(10);
    EXPECT_FALSE(map->isCellMarked(MarkedCellId));
}

TEST_F(MapSimulatedTickTest, TestModeKeepsMarkedCellsUntilTheRecheck)
{
    GameTime::EnableSimulation();
    map->markCell(MarkedCellId);
    FullUpdate(10);
    EXPECT_TRUE(map->isCellMarked(MarkedCellId));
    FullUpdate(UPDATABLE_OBJECT_LIST_RECHECK_TIMER);
    EXPECT_FALSE(map->isCellMarked(MarkedCellId));
}

TEST_F(MapSimulatedTickTest, LeavingTestModeClearsOnTheNextFullUpdate)
{
    GameTime::EnableSimulation();
    map->markCell(MarkedCellId);
    FullUpdate(10);
    EXPECT_TRUE(map->isCellMarked(MarkedCellId));
    GameTime::DisableSimulation();
    FullUpdate(10);
    EXPECT_FALSE(map->isCellMarked(MarkedCellId));
}
