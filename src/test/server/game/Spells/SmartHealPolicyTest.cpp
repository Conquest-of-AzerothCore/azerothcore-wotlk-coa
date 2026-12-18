/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "AscensionSmartHealPolicy.h"
#include <array>
#include <gtest/gtest.h>
#include <numeric>
#include <random>
#include <vector>

using namespace AscensionSmartHeal;

namespace
{
std::size_t ZeroRngCalls(std::uint32_t)
{
    ADD_FAILURE() << "Unexpected RNG call";
    return 0;
}

std::vector<std::size_t> RunTop(std::vector<Candidate> const& candidates, std::size_t limit, TieBreak tieBreak,
    std::uint32_t seed = 42, std::size_t* rngCalls = nullptr)
{
    std::mt19937 rng(seed);
    auto nextRand = [&](std::uint32_t bound) -> std::uint32_t
    {
        if (rngCalls)
            ++(*rngCalls);
        return std::uniform_int_distribution<std::uint32_t>(0, bound - 1)(rng);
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
