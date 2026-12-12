/*
 * mod-coa-challenges: host-side unit tests for the wait-free GuidFlagTable in
 * CoAChallengeFastFlags.h. Registered with the core unit_tests target through
 * ACORE_MODULE_TEST_SOURCES (see mod-coa-challenges.cmake).
 */
#include "CoAChallengeFastFlags.h"

#include <gtest/gtest.h>
#include <atomic>
#include <cstdint>
#include <limits>
#include <thread>
#include <vector>

using namespace CoAFastFlags;

TEST(CoAFastFlags, DefaultZeroAndQueryHelpers)
{
    GuidFlagTable table;
    EXPECT_EQ(table.Load(0), 0u);
    EXPECT_EQ(table.Load(1), 0u);
    EXPECT_EQ(table.Load(4095), 0u);
    EXPECT_EQ(table.Load(4096), 0u);
    EXPECT_EQ(table.Load(GuidFlagTable::MAX_GUID - 1), 0u);
    EXPECT_EQ(table.Load(GuidFlagTable::MAX_GUID), 0u);
    EXPECT_EQ(table.Load(std::numeric_limits<uint32_t>::max()), 0u);

    EXPECT_FALSE(HasNoChallenge(0));
    EXPECT_FALSE(HasActiveChallengeKnown(0));
    EXPECT_FALSE(HasZeroGameMode(0));
    EXPECT_FALSE(HasNoRuleGameMode(0));
    EXPECT_FALSE(HasRuleGameModeKnown(0));
    EXPECT_FALSE(HasNoAdventureMode(0));
    EXPECT_FALSE(HasNoPermaDeath(0));
    EXPECT_FALSE(HasPermaDeath(0));
    EXPECT_FALSE(HasCursesTracked(0));

    uint8_t const idle = uint8_t(FLAG_CHAR_NONE | FLAG_MODE_ZERO | FLAG_PERMA_NONE);
    EXPECT_TRUE(HasNoChallenge(idle));
    EXPECT_FALSE(HasActiveChallengeKnown(idle));
    EXPECT_TRUE(HasZeroGameMode(idle));
    EXPECT_TRUE(HasNoRuleGameMode(idle));
    EXPECT_TRUE(HasNoChallengeOrMode(idle));
    EXPECT_TRUE(HasNoChallengeOrRuleMode(idle));
    EXPECT_TRUE(HasNoAdventureMode(idle));
    EXPECT_TRUE(HasNoPermaDeath(idle));
    EXPECT_FALSE(HasPermaDeath(idle));

    uint8_t const wildcard = uint8_t(FLAG_CHAR_NONE | FLAG_MODE_NO_RULES);
    EXPECT_FALSE(HasZeroGameMode(wildcard));
    EXPECT_TRUE(HasNoRuleGameMode(wildcard));
    EXPECT_FALSE(HasNoChallengeOrMode(wildcard));
    EXPECT_TRUE(HasNoChallengeOrRuleMode(wildcard));

    uint8_t const nightmareModeOnly = uint8_t(FLAG_CHAR_NONE | FLAG_MODE_WITH_RULES);
    EXPECT_FALSE(HasNoRuleGameMode(nightmareModeOnly));
    EXPECT_TRUE(HasRuleGameModeKnown(nightmareModeOnly));
    EXPECT_FALSE(HasNoChallengeOrRuleMode(nightmareModeOnly));

    uint8_t const nonAdvChallenge = uint8_t(FLAG_CHAR_ACTIVE | FLAG_MODE_ZERO);
    EXPECT_TRUE(HasActiveChallengeKnown(nonAdvChallenge));
    EXPECT_TRUE(HasNoAdventureMode(nonAdvChallenge));
    EXPECT_FALSE(HasNoChallengeOrMode(nonAdvChallenge));

    uint8_t const advChallenge = uint8_t(FLAG_CHAR_ACTIVE | FLAG_CHAR_ADVENTURE);
    EXPECT_FALSE(HasNoAdventureMode(advChallenge));

    EXPECT_TRUE(HasPermaDeath(FLAG_PERMA_FAILED));
    EXPECT_FALSE(HasNoPermaDeath(FLAG_PERMA_FAILED));
    EXPECT_TRUE(HasCursesTracked(FLAG_CURSES_TRACKED));
}

TEST(CoAFastFlags, DisjointDomainsAndBoundaryGuids)
{
    GuidFlagTable table;
    uint32_t const guids[] = { 0u, 1u, 4095u, 4096u, GuidFlagTable::MAX_GUID - 1u };

    for (uint32_t const guid : guids)
    {
        table.UpdateBits(guid, FLAG_CHAR_MASK | FLAG_CHAR_ADVENTURE, FLAG_CHAR_UNKNOWN);
        table.ResetGuid(guid);
        EXPECT_EQ(table.Load(guid), 0u);

        table.UpdateBits(guid, FLAG_CHAR_MASK | FLAG_CHAR_ADVENTURE,
            uint8_t(FLAG_CHAR_ACTIVE | FLAG_CHAR_ADVENTURE));
        table.UpdateBits(guid, FLAG_MODE_MASK, FLAG_MODE_WITH_RULES);
        table.UpdateBits(guid, FLAG_PERMA_MASK, FLAG_PERMA_FAILED);
        table.UpdateBits(guid, FLAG_CURSES_TRACKED, FLAG_CURSES_TRACKED);

        uint8_t const allSet = uint8_t(
            FLAG_CHAR_ACTIVE | FLAG_CHAR_ADVENTURE | FLAG_MODE_WITH_RULES
            | FLAG_PERMA_FAILED | FLAG_CURSES_TRACKED);
        EXPECT_EQ(table.Load(guid), allSet);

        table.UpdateBits(guid, FLAG_CHAR_MASK | FLAG_CHAR_ADVENTURE, FLAG_CHAR_UNKNOWN);
        EXPECT_EQ(uint8_t(table.Load(guid) & (FLAG_CHAR_MASK | FLAG_CHAR_ADVENTURE)), 0u);
        EXPECT_EQ(uint8_t(table.Load(guid) & FLAG_MODE_MASK), FLAG_MODE_WITH_RULES);
        EXPECT_EQ(uint8_t(table.Load(guid) & FLAG_PERMA_MASK), FLAG_PERMA_FAILED);
        EXPECT_TRUE(HasCursesTracked(table.Load(guid)));

        table.UpdateBits(guid, FLAG_CURSES_TRACKED, 0u);
        EXPECT_FALSE(HasCursesTracked(table.Load(guid)));
        EXPECT_EQ(uint8_t(table.Load(guid) & FLAG_MODE_MASK), FLAG_MODE_WITH_RULES);
        EXPECT_EQ(uint8_t(table.Load(guid) & FLAG_PERMA_MASK), FLAG_PERMA_FAILED);

        table.ResetGuid(guid);
        EXPECT_EQ(table.Load(guid), 0u);
    }

    table.UpdateBits(4095u, FLAG_CHAR_MASK, FLAG_CHAR_ACTIVE);
    EXPECT_EQ(table.Load(4096u), 0u);

    table.UpdateBits(GuidFlagTable::MAX_GUID, FLAG_CHAR_MASK, FLAG_CHAR_ACTIVE);
    table.UpdateBits(std::numeric_limits<uint32_t>::max(), FLAG_MODE_MASK, FLAG_MODE_WITH_RULES);
    EXPECT_EQ(table.Load(GuidFlagTable::MAX_GUID), 0u);
    EXPECT_EQ(table.Load(std::numeric_limits<uint32_t>::max()), 0u);
}

TEST(CoAFastFlags, ConcurrentDisjointDomainUpdates)
{
    GuidFlagTable table;
    std::vector<uint32_t> guids = { 100u };
    for (uint32_t g = 4090u; g < 4110u; ++g)
        guids.push_back(g);

    std::atomic<bool> stop{false};
    constexpr int iterations = 4000;

    std::thread charWriter([&]()
    {
        uint8_t const states[] = {
            FLAG_CHAR_NONE,
            FLAG_CHAR_ACTIVE,
            uint8_t(FLAG_CHAR_ACTIVE | FLAG_CHAR_ADVENTURE),
            FLAG_CHAR_UNKNOWN,
        };
        for (int i = 0; i < iterations; ++i)
        {
            uint8_t const val = states[i & 3];
            for (uint32_t const g : guids)
                table.UpdateBits(g, FLAG_CHAR_MASK | FLAG_CHAR_ADVENTURE, val);
        }
        for (uint32_t const g : guids)
            table.UpdateBits(g, FLAG_CHAR_MASK | FLAG_CHAR_ADVENTURE,
                uint8_t(FLAG_CHAR_ACTIVE | FLAG_CHAR_ADVENTURE));
    });

    std::thread modeWriter([&]()
    {
        uint8_t const states[] = { FLAG_MODE_ZERO, FLAG_MODE_NO_RULES, FLAG_MODE_WITH_RULES, FLAG_MODE_UNKNOWN };
        for (int i = 0; i < iterations; ++i)
        {
            uint8_t const val = states[i & 3];
            for (uint32_t const g : guids)
                table.UpdateBits(g, FLAG_MODE_MASK, val);
        }
        for (uint32_t const g : guids)
            table.UpdateBits(g, FLAG_MODE_MASK, FLAG_MODE_NO_RULES);
    });

    std::thread permaWriter([&]()
    {
        uint8_t const states[] = { FLAG_PERMA_NONE, FLAG_PERMA_FAILED, FLAG_PERMA_UNKNOWN };
        for (int i = 0; i < iterations; ++i)
        {
            uint8_t const val = states[i % 3];
            for (uint32_t const g : guids)
                table.UpdateBits(g, FLAG_PERMA_MASK, val);
        }
        for (uint32_t const g : guids)
            table.UpdateBits(g, FLAG_PERMA_MASK, FLAG_PERMA_FAILED);
    });

    std::thread curseWriter([&]()
    {
        for (int i = 0; i < iterations; ++i)
        {
            uint8_t const val = (i & 1) ? FLAG_CURSES_TRACKED : uint8_t(0);
            for (uint32_t const g : guids)
                table.UpdateBits(g, FLAG_CURSES_TRACKED, val);
        }
        for (uint32_t const g : guids)
            table.UpdateBits(g, FLAG_CURSES_TRACKED, FLAG_CURSES_TRACKED);
    });

    std::vector<std::thread> readers;
    for (int r = 0; r < 2; ++r)
    {
        readers.emplace_back([&]()
        {
            while (!stop.load(std::memory_order_acquire))
            {
                for (uint32_t const g : guids)
                {
                    uint8_t const bits = table.Load(g);
                    EXPECT_NE(uint8_t(bits & FLAG_CHAR_MASK), 0x03u);
                    EXPECT_NE(uint8_t(bits & FLAG_PERMA_MASK), 0x30u);
                    if (bits & FLAG_CHAR_ADVENTURE)
                        EXPECT_EQ(uint8_t(bits & FLAG_CHAR_MASK), FLAG_CHAR_ACTIVE);
                }
            }
        });
    }

    charWriter.join();
    modeWriter.join();
    permaWriter.join();
    curseWriter.join();
    stop.store(true, std::memory_order_release);
    for (std::thread& reader : readers)
        reader.join();

    uint8_t const expected = uint8_t(
        FLAG_CHAR_ACTIVE | FLAG_CHAR_ADVENTURE | FLAG_MODE_NO_RULES
        | FLAG_PERMA_FAILED | FLAG_CURSES_TRACKED);
    for (uint32_t const g : guids)
        EXPECT_EQ(table.Load(g), expected);
}
