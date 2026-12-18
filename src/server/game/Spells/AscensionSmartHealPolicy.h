/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace AscensionSmartHeal
{
enum class Tier : std::uint8_t
{
    InjuredPlayer = 0,
    InjuredPetOrGuardian = 1,
    FullHealthPlayer = 2,
    FullHealthPetOrGuardian = 3,
    InjuredFriendlyNpc = 4,
    FullHealthFriendlyNpc = 5,
    InjuredClassDevice = 6,
    FullHealthClassDevice = 7,
    Count = 8
};

enum class TieBreak : std::uint8_t
{
    Random = 0,
    Deterministic = 1
};

struct Candidate
{
    std::uint32_t Health = 0;
    std::uint32_t MaxHealth = 0;
    std::uint64_t DeterministicKey = 0;
    Tier Bucket = Tier::FullHealthClassDevice;
};

inline constexpr std::size_t BucketCount = static_cast<std::size_t>(Tier::Count);
inline constexpr std::size_t InlineCapacity = 128;

constexpr bool IsInjuredTier(Tier tier)
{
    return tier == Tier::InjuredPlayer || tier == Tier::InjuredPetOrGuardian ||
        tier == Tier::InjuredFriendlyNpc || tier == Tier::InjuredClassDevice;
}

constexpr Tier ClassifyTier(bool isPlayer, bool isPetOrGuardian, bool isRaidUnitNpc, bool isClassDevice,
    bool isNonCombatPet, std::uint32_t health, std::uint32_t maxHealth)
{
    bool const injured = maxHealth > 0 && health < maxHealth;
    if (isPlayer)
        return injured ? Tier::InjuredPlayer : Tier::FullHealthPlayer;
    if (isClassDevice || isNonCombatPet)
        return injured ? Tier::InjuredClassDevice : Tier::FullHealthClassDevice;
    if (isPetOrGuardian || isRaidUnitNpc)
        return injured ? Tier::InjuredPetOrGuardian : Tier::FullHealthPetOrGuardian;
    return injured ? Tier::InjuredFriendlyNpc : Tier::FullHealthFriendlyNpc;
}

constexpr int CompareHealthRatio(std::uint32_t healthA, std::uint32_t maxA,
    std::uint32_t healthB, std::uint32_t maxB)
{
    std::uint64_t const normHealthA = maxA > 0 ? healthA : 1u;
    std::uint64_t const normMaxA = maxA > 0 ? maxA : 1u;
    std::uint64_t const normHealthB = maxB > 0 ? healthB : 1u;
    std::uint64_t const normMaxB = maxB > 0 ? maxB : 1u;
    std::uint64_t const lhs = normHealthA * normMaxB;
    std::uint64_t const rhs = normHealthB * normMaxA;
    return lhs < rhs ? -1 : (lhs > rhs ? 1 : 0);
}

template <typename RngFn>
std::size_t SelectTopIndices(std::span<Candidate const> candidates, std::size_t limit, TieBreak tieBreak,
    RngFn&& nextRand, std::span<std::size_t> outIndices)
{
    std::size_t const total = candidates.size();
    std::size_t const effectiveLimit = std::min({ total, limit, outIndices.size() });
    if (effectiveLimit == 0)
        return 0;

    if (total <= effectiveLimit)
    {
        for (std::size_t i = 0; i < total; ++i)
            outIndices[i] = i;
        return total;
    }

    std::array<std::size_t, BucketCount> counts{};
    for (std::size_t i = 0; i < total; ++i)
    {
        std::size_t const bucketIndex = static_cast<std::size_t>(candidates[i].Bucket);
        ++counts[bucketIndex < BucketCount ? bucketIndex : BucketCount - 1];
    }

    std::array<std::size_t, BucketCount + 1> offsets{};
    for (std::size_t b = 0; b < BucketCount; ++b)
        offsets[b + 1] = offsets[b] + counts[b];

    std::array<std::size_t, BucketCount> cursor{};
    for (std::size_t b = 0; b < BucketCount; ++b)
        cursor[b] = offsets[b];

    std::array<std::size_t, InlineCapacity> inlineStorage{};
    std::vector<std::size_t> heapStorage;
    std::size_t* bucket = inlineStorage.data();
    if (total > InlineCapacity)
    {
        heapStorage.resize(total);
        bucket = heapStorage.data();
    }

    for (std::size_t i = 0; i < total; ++i)
    {
        std::size_t const bucketIndex = static_cast<std::size_t>(candidates[i].Bucket);
        bucket[cursor[bucketIndex < BucketCount ? bucketIndex : BucketCount - 1]++] = i;
    }

    auto deterministicLess = [&candidates](std::size_t left, std::size_t right)
    {
        return candidates[left].DeterministicKey < candidates[right].DeterministicKey;
    };

    std::size_t written = 0;
    auto selectFromSlice = [&](std::size_t* slice, std::size_t count, std::size_t pickCount)
    {
        if (tieBreak == TieBreak::Random)
        {
            for (std::size_t i = 0; i < pickCount; ++i)
            {
                std::size_t const choices = count - i;
                std::size_t const offset = choices > 1
                    ? static_cast<std::size_t>(nextRand(static_cast<std::uint32_t>(choices)))
                    : 0;
                std::size_t const pick = i + (offset < choices ? offset : 0);
                std::swap(slice[i], slice[pick]);
                outIndices[written++] = slice[i];
            }
            return;
        }

        std::partial_sort(slice, slice + pickCount, slice + count, deterministicLess);
        for (std::size_t i = 0; i < pickCount; ++i)
            outIndices[written++] = slice[i];
    };

    for (std::size_t b = 0; b < BucketCount && written < effectiveLimit; ++b)
    {
        std::size_t const start = offsets[b];
        std::size_t const end = offsets[b + 1];
        std::size_t const count = end - start;
        if (count == 0)
            continue;

        std::size_t const remaining = effectiveLimit - written;
        if (count <= remaining)
        {
            for (std::size_t k = start; k < end; ++k)
                outIndices[written++] = bucket[k];
            continue;
        }

        Tier const tier = static_cast<Tier>(b);
        if (!IsInjuredTier(tier))
        {
            selectFromSlice(bucket + start, count, remaining);
            break;
        }

        auto lessRatio = [&candidates](std::size_t left, std::size_t right)
        {
            return CompareHealthRatio(candidates[left].Health, candidates[left].MaxHealth,
                candidates[right].Health, candidates[right].MaxHealth) < 0;
        };

        std::nth_element(bucket + start, bucket + start + remaining, bucket + end, lessRatio);
        Candidate const pivot = candidates[bucket[start + remaining]];

        std::size_t tieCount = 0;
        for (std::size_t k = start; k < end; ++k)
        {
            std::size_t const idx = bucket[k];
            int const cmp = CompareHealthRatio(candidates[idx].Health, candidates[idx].MaxHealth,
                pivot.Health, pivot.MaxHealth);
            if (cmp < 0)
            {
                if (written < effectiveLimit)
                    outIndices[written++] = idx;
            }
            else if (cmp == 0)
                bucket[start + tieCount++] = idx;
        }

        if (written < effectiveLimit && tieCount > 0)
            selectFromSlice(bucket + start, tieCount, std::min(effectiveLimit - written, tieCount));
        break;
    }

    return written;
}

template <typename RngFn>
std::size_t SelectOrderedIndices(std::span<Candidate const> candidates, std::size_t limit, TieBreak tieBreak,
    RngFn&& nextRand, std::span<std::size_t> outIndices)
{
    std::size_t const total = candidates.size();
    std::size_t const targetCount = limit == 0
        ? std::min(total, outIndices.size())
        : std::min({ total, limit, outIndices.size() });
    if (targetCount == 0)
        return 0;

    std::size_t const count = SelectTopIndices(candidates, targetCount, tieBreak, nextRand, outIndices);
    if (count <= 1)
        return count;

    if (tieBreak == TieBreak::Random)
    {
        for (std::size_t i = 0; i + 1 < count; ++i)
        {
            std::size_t const choices = count - i;
            std::size_t const offset = static_cast<std::size_t>(nextRand(static_cast<std::uint32_t>(choices)));
            std::size_t const pick = i + (offset < choices ? offset : 0);
            std::swap(outIndices[i], outIndices[pick]);
        }

        struct RankedIndex
        {
            std::size_t Index = 0;
            std::size_t Rank = 0;
        };

        std::array<RankedIndex, InlineCapacity> inlineRanked{};
        std::vector<RankedIndex> heapRanked;
        RankedIndex* ranked = inlineRanked.data();
        if (count > InlineCapacity)
        {
            heapRanked.resize(count);
            ranked = heapRanked.data();
        }

        for (std::size_t i = 0; i < count; ++i)
            ranked[i] = { outIndices[i], i };

        std::sort(ranked, ranked + count,
            [&candidates](RankedIndex const& left, RankedIndex const& right)
            {
                Tier const leftTier = candidates[left.Index].Bucket;
                Tier const rightTier = candidates[right.Index].Bucket;
                if (leftTier != rightTier)
                    return static_cast<std::uint8_t>(leftTier) < static_cast<std::uint8_t>(rightTier);
                if (IsInjuredTier(leftTier))
                {
                    int const cmp = CompareHealthRatio(
                        candidates[left.Index].Health, candidates[left.Index].MaxHealth,
                        candidates[right.Index].Health, candidates[right.Index].MaxHealth);
                    if (cmp != 0)
                        return cmp < 0;
                }
                return left.Rank < right.Rank;
            });

        for (std::size_t i = 0; i < count; ++i)
            outIndices[i] = ranked[i].Index;
        return count;
    }

    std::sort(outIndices.data(), outIndices.data() + count,
        [&candidates](std::size_t left, std::size_t right)
        {
            Tier const leftTier = candidates[left].Bucket;
            Tier const rightTier = candidates[right].Bucket;
            if (leftTier != rightTier)
                return static_cast<std::uint8_t>(leftTier) < static_cast<std::uint8_t>(rightTier);
            if (IsInjuredTier(leftTier))
            {
                int const cmp = CompareHealthRatio(candidates[left].Health, candidates[left].MaxHealth,
                    candidates[right].Health, candidates[right].MaxHealth);
                if (cmp != 0)
                    return cmp < 0;
            }
            return candidates[left].DeterministicKey < candidates[right].DeterministicKey;
        });
    return count;
}
}
