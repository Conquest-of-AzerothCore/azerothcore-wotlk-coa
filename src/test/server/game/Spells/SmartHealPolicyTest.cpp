/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "AscensionSmartHealPolicy.h"
#include <array>
#include <gtest/gtest.h>
#include <numeric>
#include <vector>

using namespace AscensionSmartHeal;

namespace
{
std::uint32_t NextSplitMix32(std::uint64_t& state, std::uint32_t bound)
{
    if (bound <= 1)
        return 0;
    state += 0x9E3779B97F4A7C15ULL;
    std::uint64_t z = state;
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    z ^= (z >> 31);
    return static_cast<std::uint32_t>(z % bound);
}

std::size_t ZeroRngCalls(std::uint32_t)
{
    ADD_FAILURE() << "Unexpected RNG call";
    return 0;
}

std::vector<std::size_t> RunTop(std::vector<Candidate> const& candidates, std::size_t limit, TieBreak tieBreak,
    std::uint32_t seed = 42, std::size_t* rngCalls = nullptr)
{
    std::uint64_t state = seed;
    auto nextRand = [&](std::uint32_t bound) -> std::uint32_t
    {
        if (rngCalls)
            ++(*rngCalls);
        return bound > 1 ? NextSplitMix32(state, bound) : 0;
    };

    std::vector<std::size_t> out(std::min(limit, candidates.size()));
    std::size_t const written = SelectTopIndices(candidates, limit, tieBreak, nextRand, out);
    out.resize(written);
    return out;
}
}

TEST(SmartHealPolicyTest, ClassifiesAllEightPriorityTiers)
{
    EXPECT_EQ(ClassifyTier(true, false, false, false, false, 50, 100), Tier::InjuredPlayer);
    EXPECT_EQ(ClassifyTier(true, false, false, false, false, 100, 100), Tier::FullHealthPlayer);
    EXPECT_EQ(ClassifyTier(true, false, false, false, false, 0, 0), Tier::FullHealthPlayer);

    EXPECT_EQ(ClassifyTier(false, true, false, false, false, 50, 100), Tier::InjuredPetOrGuardian);
    EXPECT_EQ(ClassifyTier(false, true, false, false, false, 100, 100), Tier::FullHealthPetOrGuardian);
    EXPECT_EQ(ClassifyTier(false, false, true, false, false, 50, 100), Tier::InjuredPetOrGuardian);
    EXPECT_EQ(ClassifyTier(false, false, true, false, false, 100, 100), Tier::FullHealthPetOrGuardian);

    EXPECT_EQ(ClassifyTier(false, false, false, false, false, 50, 100), Tier::InjuredFriendlyNpc);
    EXPECT_EQ(ClassifyTier(false, false, false, false, false, 100, 100), Tier::FullHealthFriendlyNpc);

    EXPECT_EQ(ClassifyTier(false, true, false, true, false, 50, 100), Tier::InjuredClassDevice);
    EXPECT_EQ(ClassifyTier(false, true, false, true, false, 100, 100), Tier::FullHealthClassDevice);
    EXPECT_EQ(ClassifyTier(false, true, false, false, true, 50, 100), Tier::InjuredClassDevice);
    EXPECT_EQ(ClassifyTier(false, false, false, false, true, 100, 100), Tier::FullHealthClassDevice);
}

TEST(SmartHealPolicyTest, OrdersStrictEightTierPriority)
{
    std::vector<Candidate> candidates =
    {
        { 100, 100, 1, Tier::FullHealthClassDevice },
        { 10, 100, 2, Tier::InjuredClassDevice },
        { 100, 100, 3, Tier::FullHealthFriendlyNpc },
        { 10, 100, 4, Tier::InjuredFriendlyNpc },
        { 100, 100, 5, Tier::FullHealthPetOrGuardian },
        { 10, 100, 6, Tier::InjuredPetOrGuardian },
        { 100, 100, 7, Tier::FullHealthPlayer },
        { 10, 100, 8, Tier::InjuredPlayer }
    };

    std::array<std::size_t, 8> out{};
    std::size_t const written = SelectOrderedIndices(candidates, 8, TieBreak::Deterministic, ZeroRngCalls, out);
    ASSERT_EQ(written, 8u);
    for (std::size_t i = 0; i < 8; ++i)
        EXPECT_EQ(static_cast<std::size_t>(candidates[out[i]].Bucket), i);
}

TEST(SmartHealPolicyTest, InjuredTierOrdersLowestHealthPctViaExactCrossMultiplication)
{
    std::vector<Candidate> candidates =
    {
        { 90000000, 100000000, 1, Tier::InjuredPlayer },
        { 30000000, 200000000, 2, Tier::InjuredPlayer },
        { 50000000, 100000000, 3, Tier::InjuredPlayer },
        { 10000000, 100000000, 4, Tier::InjuredPlayer }
    };

    std::array<std::size_t, 3> out{};
    std::size_t const written = SelectOrderedIndices(candidates, 3, TieBreak::Deterministic, ZeroRngCalls, out);
    ASSERT_EQ(written, 3u);
    EXPECT_EQ(out[0], 3u);
    EXPECT_EQ(out[1], 1u);
    EXPECT_EQ(out[2], 2u);
}

TEST(SmartHealPolicyTest, EqualHealthRatioRandomTieBreakAvoidsStarvation)
{
    std::vector<Candidate> candidates;
    for (std::uint64_t i = 0; i < 10; ++i)
        candidates.push_back({ 100, 100, i + 1, Tier::FullHealthPlayer });

    std::array<int, 10> hits{};
    for (std::uint32_t seed = 1; seed <= 40; ++seed)
    {
        std::vector<std::size_t> picked = RunTop(candidates, 8, TieBreak::Random, seed);
        ASSERT_EQ(picked.size(), 8u);
        for (std::size_t idx : picked)
            ++hits[idx];
    }

    for (std::size_t i = 0; i < 10; ++i)
        EXPECT_GT(hits[i], 0);
}

TEST(SmartHealPolicyTest, EqualHealthRatioDeterministicTieBreakPicksLowestKey)
{
    std::vector<Candidate> candidates =
    {
        { 100, 100, 50, Tier::FullHealthPlayer },
        { 100, 100, 10, Tier::FullHealthPlayer },
        { 100, 100, 30, Tier::FullHealthPlayer },
        { 100, 100, 20, Tier::FullHealthPlayer }
    };

    std::array<std::size_t, 2> out{};
    std::size_t const written = SelectTopIndices(candidates, 2, TieBreak::Deterministic, ZeroRngCalls, out);
    ASSERT_EQ(written, 2u);
    EXPECT_EQ(candidates[out[0]].DeterministicKey, 10u);
    EXPECT_EQ(candidates[out[1]].DeterministicKey, 20u);
}

TEST(SmartHealPolicyTest, InjuredBoundaryTieIncludesStrictlyLowerAndRandomizesTieGroup)
{
    std::vector<Candidate> candidates =
    {
        { 20, 100, 1, Tier::InjuredPlayer },
        { 20, 100, 2, Tier::InjuredPlayer },
        { 20, 100, 3, Tier::InjuredPlayer },
        { 10, 100, 4, Tier::InjuredPlayer },
        { 50, 100, 5, Tier::InjuredPlayer }
    };

    std::array<int, 5> hits{};
    for (std::uint32_t seed = 1; seed <= 30; ++seed)
    {
        std::vector<std::size_t> picked = RunTop(candidates, 2, TieBreak::Random, seed);
        ASSERT_EQ(picked.size(), 2u);
        EXPECT_TRUE(picked[0] == 3u || picked[1] == 3u);
        for (std::size_t idx : picked)
            ++hits[idx];
    }

    EXPECT_EQ(hits[3], 30);
    EXPECT_GT(hits[0], 0);
    EXPECT_GT(hits[1], 0);
    EXPECT_GT(hits[2], 0);
    EXPECT_EQ(hits[4], 0);
}

TEST(SmartHealPolicyTest, RngCallCountIsBoundedAndZeroWhenUnderLimitOrDistinct)
{
    std::vector<Candidate> underLimit =
    {
        { 100, 100, 1, Tier::FullHealthPlayer },
        { 50, 100, 2, Tier::InjuredPlayer },
        { 10, 100, 3, Tier::InjuredPetOrGuardian }
    };
    std::array<std::size_t, 5> out{};
    EXPECT_EQ(SelectTopIndices(underLimit, 5, TieBreak::Random, ZeroRngCalls, out), 3u);
    EXPECT_EQ(SelectTopIndices(underLimit, 0, TieBreak::Random, ZeroRngCalls, out), 0u);

    std::vector<Candidate> distinctInjured;
    for (std::uint32_t i = 0; i < 12; ++i)
        distinctInjured.push_back({ 10 + i * 5, 100, i + 1, Tier::InjuredPlayer });
    std::size_t rngCallsDistinct = 0;
    std::vector<std::size_t> pickedDistinct = RunTop(distinctInjured, 8, TieBreak::Random, 7, &rngCallsDistinct);
    ASSERT_EQ(pickedDistinct.size(), 8u);
    EXPECT_EQ(rngCallsDistinct, 0u);

    std::vector<Candidate> raidForty;
    for (std::uint32_t i = 0; i < 3; ++i)
        raidForty.push_back({ 40 + i * 10, 100, i + 1, Tier::InjuredPlayer });
    for (std::uint32_t i = 0; i < 2; ++i)
        raidForty.push_back({ 30 + i * 10, 100, 10 + i, Tier::InjuredPetOrGuardian });
    for (std::uint32_t i = 0; i < 22; ++i)
        raidForty.push_back({ 100, 100, 20 + i, Tier::FullHealthPlayer });
    for (std::uint32_t i = 0; i < 13; ++i)
        raidForty.push_back({ 100, 100, 50 + i, Tier::FullHealthPetOrGuardian });

    std::size_t rngCallsRaid = 0;
    std::vector<std::size_t> pickedRaid = RunTop(raidForty, 8, TieBreak::Random, 13, &rngCallsRaid);
    ASSERT_EQ(pickedRaid.size(), 8u);
    EXPECT_LE(rngCallsRaid, 3u);
}

TEST(SmartHealPolicyTest, HandlesHeapFallbackAboveInlineCapacity)
{
    std::vector<Candidate> large;
    large.reserve(200);
    for (std::uint32_t i = 0; i < 190; ++i)
        large.push_back({ 100, 100, i + 1, Tier::FullHealthPlayer });
    for (std::uint32_t i = 0; i < 10; ++i)
        large.push_back({ 10 + i, 100, 200 + i, Tier::InjuredPlayer });

    std::array<std::size_t, 8> out{};
    std::size_t const written = SelectOrderedIndices(large, 8, TieBreak::Deterministic, ZeroRngCalls, out);
    ASSERT_EQ(written, 8u);
    for (std::size_t i = 0; i < 8; ++i)
        EXPECT_EQ(out[i], 190u + i);
}

TEST(SmartHealPolicyTest, SelectOrderedRandomTieBreakPreservesOrderAndShufflesTies)
{
    std::vector<Candidate> mixed =
    {
        { 100, 100, 1, Tier::FullHealthPlayer },
        { 100, 100, 2, Tier::FullHealthPlayer },
        { 40, 100, 3, Tier::InjuredPlayer },
        { 40, 100, 4, Tier::InjuredPlayer },
        { 40, 100, 5, Tier::InjuredPlayer },
        { 10, 100, 6, Tier::InjuredPlayer },
        { 20, 100, 7, Tier::InjuredPetOrGuardian }
    };

    std::array<int, 3> firstTiedSlotHits{};
    std::array<int, 2> fullHpSlotHits{};
    for (std::uint32_t seed = 1; seed <= 40; ++seed)
    {
        std::uint64_t state = seed;
        auto nextRand = [&](std::uint32_t bound) -> std::uint32_t
        {
            return bound > 1 ? NextSplitMix32(state, bound) : 0;
        };

        std::array<std::size_t, 7> out{};
        std::size_t const written = SelectOrderedIndices(mixed, 0, TieBreak::Random, nextRand, out);
        ASSERT_EQ(written, 7u);
        EXPECT_EQ(out[0], 5u);
        for (std::size_t i = 1; i <= 3; ++i)
        {
            ASSERT_GE(out[i], 2u);
            ASSERT_LE(out[i], 4u);
        }
        EXPECT_EQ(out[4], 6u);
        EXPECT_TRUE((out[5] == 0u && out[6] == 1u) || (out[5] == 1u && out[6] == 0u));
        ++firstTiedSlotHits[out[1] - 2u];
        ++fullHpSlotHits[out[5]];
    }

    for (int count : firstTiedSlotHits)
        EXPECT_GT(count, 0);
    for (int count : fullHpSlotHits)
        EXPECT_GT(count, 0);

    std::vector<Candidate> large;
    large.reserve(140);
    for (std::uint32_t i = 0; i < 60; ++i)
        large.push_back({ 100, 100, i + 1, Tier::FullHealthPlayer });
    for (std::uint32_t i = 0; i < 40; ++i)
        large.push_back({ 50, 100, 100 + i, Tier::InjuredPlayer });
    for (std::uint32_t i = 0; i < 40; ++i)
        large.push_back({ 20, 100, 200 + i, Tier::InjuredPlayer });

    std::uint64_t largeState = 99;
    std::array<std::size_t, 140> largeOut{};
    std::size_t const largeWritten = SelectOrderedIndices(large, 140, TieBreak::Random,
        [&](std::uint32_t bound) -> std::uint32_t
        {
            return bound > 1 ? NextSplitMix32(largeState, bound) : 0;
        }, largeOut);
    ASSERT_EQ(largeWritten, 140u);
    for (std::size_t i = 0; i < 40; ++i)
    {
        EXPECT_GE(largeOut[i], 100u);
        EXPECT_LT(largeOut[i], 140u);
    }
    for (std::size_t i = 40; i < 80; ++i)
    {
        EXPECT_GE(largeOut[i], 60u);
        EXPECT_LT(largeOut[i], 100u);
    }
    for (std::size_t i = 80; i < 140; ++i)
        EXPECT_LT(largeOut[i], 60u);
}
