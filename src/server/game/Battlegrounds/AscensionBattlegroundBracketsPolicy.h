/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef ASCENSION_BATTLEGROUND_BRACKETS_POLICY_H
#define ASCENSION_BATTLEGROUND_BRACKETS_POLICY_H

#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <cstdint>
#include <iterator>
#include <limits>
#include <optional>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace AscensionBattlegroundBracketsPolicy
{
    inline constexpr std::uint32_t HighestWidenableLevel = 59;

    struct LevelRange
    {
        std::uint32_t minLevel;
        std::uint32_t maxLevel;
    };

    struct BracketRow
    {
        std::uint32_t bracketId;
        std::uint32_t minLevel;
        std::uint32_t maxLevel;
    };

    enum class ArmorTier : std::uint8_t
    {
        Cloth = 0,
        Leather = 1,
        Mail = 2,
        Plate = 3
    };

    struct GearValues
    {
        float health = 0.0f;
        float armor = 0.0f;
        float shieldArmor = 0.0f;
        bool hasShield = false;
    };

    struct LevelValues
    {
        std::uint32_t health;
        std::uint32_t mana;
        std::array<std::uint32_t, 5> stats;
    };

    struct Lift
    {
        float health = 0.0f;
        float armor = 0.0f;

        bool Empty() const
        {
            return health == 0.0f && armor == 0.0f;
        }
    };

    inline std::string_view Trim(std::string_view text)
    {
        while (!text.empty() && (text.front() == ' ' || text.front() == '\t'))
            text.remove_prefix(1);
        while (!text.empty() && (text.back() == ' ' || text.back() == '\t'))
            text.remove_suffix(1);
        return text;
    }

    inline std::optional<std::uint32_t> ParseLevel(std::string_view text)
    {
        text = Trim(text);
        if (text.empty())
            return std::nullopt;
        std::uint32_t value = 0;
        auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), value);
        if (error != std::errc() || end != text.data() + text.size())
            return std::nullopt;
        return value;
    }

    inline std::optional<LevelRange> ParseRange(std::string_view token)
    {
        std::size_t const dash = token.find('-');
        if (dash == std::string_view::npos || token.find('-', dash + 1) != std::string_view::npos)
            return std::nullopt;
        auto minLevel = ParseLevel(token.substr(0, dash));
        auto maxLevel = ParseLevel(token.substr(dash + 1));
        if (!minLevel || !maxLevel || *minLevel < 1 || *minLevel > *maxLevel || *maxLevel > HighestWidenableLevel)
            return std::nullopt;
        return LevelRange{ *minLevel, *maxLevel };
    }

    inline std::optional<std::vector<LevelRange>> ParseRanges(std::string_view text)
    {
        std::vector<LevelRange> ranges;
        while (true)
        {
            std::size_t const comma = text.find(',');
            auto range = ParseRange(text.substr(0, comma));
            if (!range || (!ranges.empty() && ranges.back().maxLevel >= range->minLevel))
                return std::nullopt;
            ranges.push_back(*range);
            if (comma == std::string_view::npos)
                return ranges;
            text.remove_prefix(comma + 1);
        }
    }

    inline std::optional<std::vector<BracketRow>> Widen(std::vector<BracketRow> const& stockBelowSixty,
        std::vector<LevelRange> const& ranges)
    {
        std::vector<BracketRow> widened;
        for (LevelRange const& range : ranges)
        {
            std::optional<BracketRow> merged;
            for (BracketRow const& row : stockBelowSixty)
            {
                bool const overlaps = row.minLevel <= range.maxLevel && row.maxLevel >= range.minLevel;
                if (!overlaps)
                    continue;
                if (row.minLevel < range.minLevel || row.maxLevel > range.maxLevel)
                    return std::nullopt;
                if (!merged)
                {
                    merged = row;
                    continue;
                }
                merged->bracketId = std::min(merged->bracketId, row.bracketId);
                merged->minLevel = std::min(merged->minLevel, row.minLevel);
                merged->maxLevel = std::max(merged->maxLevel, row.maxLevel);
            }
            if (merged)
                widened.push_back(*merged);
        }
        return widened;
    }

    inline std::size_t RangeIndexOf(std::vector<LevelRange> const& ranges, BracketRow const& row)
    {
        for (std::size_t index = 0; index < ranges.size(); ++index)
            if (ranges[index].minLevel <= row.minLevel && row.maxLevel <= ranges[index].maxLevel)
                return index;
        return ranges.size();
    }

    inline std::optional<std::size_t> FirstMapWithMisalignedId(
        std::vector<std::vector<BracketRow>> const& widenedPerMap, std::vector<LevelRange> const& ranges)
    {
        std::vector<std::optional<std::uint32_t>> leadIds(ranges.size() + 1);
        for (std::size_t map = 0; map < widenedPerMap.size(); ++map)
        {
            for (BracketRow const& row : widenedPerMap[map])
            {
                std::optional<std::uint32_t>& leadId = leadIds[RangeIndexOf(ranges, row)];
                if (leadId && *leadId != row.bracketId)
                    return map;
                leadId = row.bracketId;
            }
        }
        return std::nullopt;
    }

    inline float Gain(std::uint32_t own, std::uint32_t target)
    {
        return target > own ? static_cast<float>(target - own) : 0.0f;
    }

    inline float Gain(float own, float target)
    {
        return target > own ? target - own : 0.0f;
    }

    inline float PlayerStaminaHealth(std::uint32_t stamina)
    {
        std::uint32_t const base = std::min<std::uint32_t>(stamina, 20);
        std::uint32_t const extra = stamina > 20 ? stamina - 20 : 0;
        return static_cast<float>(base + 10 * extra);
    }

    inline float PlayerOutputHealth(LevelValues const& values)
    {
        return static_cast<float>(values.health) + PlayerStaminaHealth(values.stats[2]);
    }

    inline constexpr std::array<std::uint32_t, 12> GearAnchorLevels = {
        10, 15, 20, 25, 29, 35, 40, 45, 46, 49, 55, 59
    };

    template <std::size_t Count>
    inline float InterpolateAnchoredTable(std::uint32_t level, std::array<std::uint32_t, Count> const& anchors,
        std::array<float, Count> const& values)
    {
        if (level <= anchors.front())
            return values.front();
        if (level >= anchors.back())
            return values.back();

        for (std::size_t index = 1; index < anchors.size(); ++index)
        {
            if (level <= anchors[index])
            {
                std::uint32_t const lowLevel = anchors[index - 1];
                std::uint32_t const highLevel = anchors[index];
                float const fraction = static_cast<float>(level - lowLevel) /
                    static_cast<float>(highLevel - lowLevel);
                return values[index - 1] + (values[index] - values[index - 1]) * fraction;
            }
        }
        return values.back();
    }

    inline float InterpolateLevelTable(std::uint32_t level, std::array<float, 12> const& values)
    {
        return InterpolateAnchoredTable(level, GearAnchorLevels, values);
    }

    inline float GearHealthBudget(std::uint32_t level)
    {
        static constexpr std::array<float, 12> Values = {
            140.0f, 185.0f, 240.0f, 305.0f, 365.0f, 460.0f, 545.0f, 650.0f, 665.0f, 705.0f, 820.0f, 900.0f
        };
        return InterpolateLevelTable(level, Values);
    }

    inline float GearArmorBudget(ArmorTier tier, std::uint32_t level, bool rebornArmor)
    {
        static constexpr std::array<std::array<float, 12>, 4> RebornValues = {{
            {  98.0f, 130.0f, 162.0f, 195.0f,  221.0f,  260.0f,  291.0f,  321.0f,  327.0f,  344.0f,  376.0f,  394.0f },
            { 192.0f, 250.0f, 310.0f, 375.0f,  422.0f,  496.0f,  556.0f,  613.0f,  624.0f,  659.0f,  718.0f,  757.0f },
            { 386.0f, 505.0f, 625.0f, 751.0f,  852.0f,  999.0f, 1121.0f, 1235.0f, 1267.0f, 1362.0f, 1490.0f, 1569.0f },
            { 496.0f, 638.0f, 780.0f, 929.0f, 1046.0f, 1220.0f, 1367.0f, 1512.0f, 2258.0f, 2397.0f, 2649.0f, 2798.0f }
        }};
        static constexpr std::array<std::array<float, 12>, 4> StockValues = {{
            { 460.0f, 518.0f, 583.0f, 657.0f, 722.0f, 832.0f, 938.0f, 1055.0f, 1081.0f, 1160.0f, 1338.0f, 1471.0f },
            { 615.0f, 693.0f, 780.0f, 878.0f, 966.0f, 1114.0f, 1254.0f, 1412.0f, 1447.0f, 1552.0f, 1789.0f, 1967.0f },
            { 706.0f, 794.0f, 894.0f, 1007.0f, 1107.0f, 1277.0f, 1437.0f, 1618.0f, 1658.0f, 1779.0f, 2051.0f, 2255.0f },
            { 793.0f, 893.0f, 1006.0f, 1132.0f, 1245.0f, 1435.0f, 1616.0f, 1819.0f, 1864.0f, 2000.0f, 2306.0f, 2536.0f }
        }};
        std::size_t const index = std::min<std::size_t>(static_cast<std::size_t>(tier), 3);
        return InterpolateLevelTable(level, (rebornArmor ? RebornValues : StockValues)[index]);
    }

    inline float GearShieldArmorBudget(std::uint32_t level, bool rebornArmor)
    {
        static constexpr std::array<float, 12> RebornValues = {
            130.0f, 231.0f, 364.0f, 520.0f, 644.0f, 833.0f, 985.0f, 1132.0f, 1160.0f, 1244.0f, 1408.0f, 1513.0f
        };
        static constexpr std::array<float, 12> StockValues = {
            326.0f, 367.0f, 414.0f, 466.0f, 512.0f, 590.0f, 665.0f,  748.0f,  767.0f,  823.0f,  948.0f, 1043.0f
        };
        return InterpolateLevelTable(level, rebornArmor ? RebornValues : StockValues);
    }

    inline float GearCatchUpAmount(float ownBudget, float targetBudget, float currentGear, float scale)
    {
        if (scale <= 0.0f)
            return 0.0f;
        float const scaledOwn = ownBudget * scale;
        float const scaledTarget = targetBudget * scale;
        float const floorGap = Gain(std::max(currentGear, 0.0f), scaledTarget);
        float const levelGap = Gain(scaledOwn, scaledTarget);
        return std::round(std::min(levelGap, floorGap));
    }

    inline Lift PlayerGearLift(std::uint32_t ownLevel, std::uint32_t targetLevel, ArmorTier ownTier,
        ArmorTier targetTier, bool rebornArmor, GearValues const& gear, float scale = 1.0f)
    {
        Lift lift;
        if (targetLevel <= ownLevel || scale <= 0.0f)
            return lift;

        lift.health = GearCatchUpAmount(GearHealthBudget(ownLevel), GearHealthBudget(targetLevel),
            gear.health, scale);
        lift.armor = GearCatchUpAmount(GearArmorBudget(ownTier, ownLevel, rebornArmor),
            GearArmorBudget(targetTier, targetLevel, rebornArmor), gear.armor, scale);
        if (gear.hasShield)
            lift.armor += GearCatchUpAmount(GearShieldArmorBudget(ownLevel, rebornArmor),
                GearShieldArmorBudget(targetLevel, rebornArmor), gear.shieldArmor, scale);
        return lift;
    }

    inline Lift LiftBetween(LevelValues const& own, LevelValues const& target)
    {
        Lift lift;
        lift.health = Gain(own.health, target.health);
        return lift;
    }

    inline Lift PlayerLiftBetween(LevelValues const& own, LevelValues const& target)
    {
        Lift lift;
        lift.health = Gain(PlayerOutputHealth(own), PlayerOutputHealth(target));
        return lift;
    }

    inline std::uint32_t CappedLiftLevel(std::uint32_t level, std::uint32_t top, std::uint32_t maxLiftLevels)
    {
        std::uint32_t const capped = maxLiftLevels == 0 ? top : std::min(top, level + maxLiftLevels);
        return std::max(capped, level);
    }

    inline float OutputRatio(float ownHealth, float liftedHealth)
    {
        return ownHealth > 0.0f && liftedHealth > ownHealth ? liftedHealth / ownHealth : 1.0f;
    }

    inline float ClampOutputScale(float scale)
    {
        return std::isfinite(scale) && scale >= 0.0f ? scale : 1.0f;
    }

    inline std::int32_t EffectiveSpellLevel(std::uint32_t level, std::uint32_t baseLevel, std::uint32_t spellLevel,
        std::uint32_t maxLevel)
    {
        std::int32_t effective = static_cast<std::int32_t>(level);
        if (maxLevel > 0 && effective > static_cast<std::int32_t>(maxLevel))
            effective = static_cast<std::int32_t>(maxLevel);
        else if (effective < static_cast<std::int32_t>(baseLevel))
            effective = static_cast<std::int32_t>(baseLevel);
        effective -= static_cast<std::int32_t>(std::max(baseLevel, spellLevel));
        return effective;
    }

    inline std::int32_t LevelScaledPointsDelta(std::uint32_t ownLevel, std::uint32_t liftedLevel,
        std::uint32_t baseLevel, std::uint32_t spellLevel, std::uint32_t maxLevel, float pointsPerLevel)
    {
        if (liftedLevel <= ownLevel || pointsPerLevel == 0.0f)
            return 0;

        std::int32_t const ownPoints = static_cast<std::int32_t>(
            static_cast<float>(EffectiveSpellLevel(ownLevel, baseLevel, spellLevel, maxLevel)) * pointsPerLevel);
        std::int32_t const liftedPoints = static_cast<std::int32_t>(
            static_cast<float>(EffectiveSpellLevel(liftedLevel, baseLevel, spellLevel, maxLevel)) * pointsPerLevel);
        return liftedPoints - ownPoints;
    }

    enum class TuningEffectScope
    {
        Other,
        DamageToPlayers,
        DamageTaken,
        HealingDone
    };

    inline bool TuningEffectFollowsLift(TuningEffectScope scope, float pointsPerLevel)
    {
        return scope != TuningEffectScope::Other && pointsPerLevel != 0.0f;
    }

    struct RankEffectPoints
    {
        std::int32_t basePoints;
        std::int32_t dieSides;
        float pointsPerLevel;
        std::uint32_t baseLevel;
        std::uint32_t spellLevel;
        std::uint32_t maxLevel;
    };

    inline float MeanEffectPoints(RankEffectPoints const& rank, std::uint32_t casterLevel)
    {
        std::int32_t points = rank.basePoints;
        if (rank.pointsPerLevel != 0.0f)
        {
            std::int32_t const level =
                EffectiveSpellLevel(casterLevel, rank.baseLevel, rank.spellLevel, rank.maxLevel);
            points += static_cast<std::int32_t>(static_cast<float>(level) * rank.pointsPerLevel);
        }
        float const dieMean = rank.dieSides == 0 ? 0.0f : static_cast<float>(rank.dieSides + 1) / 2.0f;
        return static_cast<float>(points) + dieMean;
    }

    struct RankStep
    {
        std::uint32_t spellId;
        std::uint32_t requiredLevel;
    };

    struct RankCatchUpRanks
    {
        std::size_t top;
        std::size_t denominator;
    };

    inline std::optional<std::size_t> HighestRankAtLevel(std::vector<RankStep> const& chain, std::uint32_t level,
        std::uint32_t firstRankFallbackLevel)
    {
        std::optional<std::size_t> highest;
        for (std::size_t index = 0; index < chain.size(); ++index)
        {
            std::uint32_t const required = index == 0 && chain[index].requiredLevel == 0
                ? firstRankFallbackLevel : chain[index].requiredLevel;
            if (required <= level)
                highest = index;
        }
        return highest;
    }

    inline std::optional<RankCatchUpRanks> ResolveCatchUpRanks(std::vector<RankStep> const& chain,
        std::uint32_t castSpellId, std::uint32_t ownLevel, std::uint32_t liftLevel,
        std::uint32_t firstRankFallbackLevel)
    {
        if (liftLevel <= ownLevel)
            return std::nullopt;

        auto const cast = std::find_if(chain.begin(), chain.end(),
            [castSpellId](RankStep const& step) { return step.spellId == castSpellId; });
        if (cast == chain.end())
            return std::nullopt;

        std::optional<std::size_t> const ownBest = HighestRankAtLevel(chain, ownLevel, firstRankFallbackLevel);
        std::optional<std::size_t> const top = HighestRankAtLevel(chain, liftLevel, firstRankFallbackLevel);
        if (!ownBest || !top)
            return std::nullopt;

        std::size_t const castIndex = static_cast<std::size_t>(std::distance(chain.begin(), cast));
        return RankCatchUpRanks{ *top, std::max(*ownBest, castIndex) };
    }

    struct RankCatchUpDirections
    {
        bool raiseBelowTop = false;
        bool lowerAboveTop = false;
    };

    enum class RankCatchUpEffect : std::uint8_t
    {
        Other,
        SchoolDamageOrHeal,
        FlatWeapon
    };

    inline RankCatchUpDirections RankCatchUpEffectDirections(RankCatchUpEffect effect,
        RankCatchUpDirections spellParity, bool statTermParity)
    {
        switch (effect)
        {
            case RankCatchUpEffect::SchoolDamageOrHeal:
                return spellParity;
            case RankCatchUpEffect::FlatWeapon:
                return statTermParity ? RankCatchUpDirections{ true, true } : RankCatchUpDirections{};
            case RankCatchUpEffect::Other:
                break;
        }
        return RankCatchUpDirections{};
    }

    inline float RankCatchUpFactor(float topMean, float ownMean, float ratio, RankCatchUpDirections directions)
    {
        if (!std::isfinite(ratio) || ratio <= 1.0f || !(topMean > 0.0f) || !(ownMean > 0.0f))
            return 1.0f;

        float const factor = topMean / (ownMean * ratio);
        if (!std::isfinite(factor))
            return 1.0f;
        if (factor > 1.0f && directions.raiseBelowTop)
            return factor;
        if (factor < 1.0f && directions.lowerAboveTop)
            return factor;
        return 1.0f;
    }

    struct RankRow
    {
        std::uint8_t classId;
        std::uint32_t firstSpellId;
        std::uint32_t spellId;
        std::uint32_t requiredLevel;
    };

    struct FirstRankLevel
    {
        std::uint8_t classId;
        std::uint32_t spellId;
        std::uint32_t level;
    };

    inline std::vector<std::vector<RankStep>> BuildRankChains(std::vector<RankRow> const& rows,
        std::vector<FirstRankLevel> const& firstLevels)
    {
        std::vector<RankRow> sorted = rows;
        std::stable_sort(sorted.begin(), sorted.end(),
            [](RankRow const& left, RankRow const& right) { return left.requiredLevel < right.requiredLevel; });

        std::vector<std::vector<RankStep>> chains;
        std::unordered_map<std::uint32_t, std::size_t> chainIndexByFirstSpell;
        for (RankRow const& row : rows)
        {
            if (chainIndexByFirstSpell.count(row.firstSpellId))
                continue;
            std::uint32_t firstLevel = 0;
            for (FirstRankLevel const& first : firstLevels)
                if (first.classId == row.classId && first.spellId == row.firstSpellId)
                    firstLevel = first.level;
            chainIndexByFirstSpell.emplace(row.firstSpellId, chains.size());
            chains.push_back({ RankStep{ row.firstSpellId, firstLevel } });
        }
        for (RankRow const& row : sorted)
            chains[chainIndexByFirstSpell.at(row.firstSpellId)].push_back({ row.spellId, row.requiredLevel });
        return chains;
    }

    template <typename Integer>
    inline Integer SaturatedScale(Integer amount, float ratio)
    {
        double const scaled = std::round(static_cast<double>(amount) * static_cast<double>(ratio));
        if (scaled >= static_cast<double>(std::numeric_limits<Integer>::max()))
            return std::numeric_limits<Integer>::max();
        if (scaled <= static_cast<double>(std::numeric_limits<Integer>::min()))
            return std::numeric_limits<Integer>::min();
        return static_cast<Integer>(scaled);
    }

    inline std::uint32_t ScaleAmount(std::uint32_t amount, float ratio)
    {
        return SaturatedScale(amount, ratio);
    }

    inline std::int32_t ScaleAmount(std::int32_t amount, float ratio)
    {
        return SaturatedScale(amount, ratio);
    }

    inline std::uint32_t BoundedSignedHeal(std::uint32_t scaled, std::uint32_t targetHealth)
    {
        std::uint32_t const limit = static_cast<std::uint32_t>(std::numeric_limits<std::int32_t>::max());
        std::uint32_t const headroom = targetHealth < limit ? limit - targetHealth : 0u;
        return std::min(scaled, headroom);
    }

    inline std::uint32_t KeptHealth(std::uint32_t health, std::uint32_t oldMax, std::uint32_t newMax)
    {
        if (oldMax == 0 || health == 0)
            return health;
        double const scaled = static_cast<double>(health) * static_cast<double>(newMax) / static_cast<double>(oldMax);
        std::uint32_t const kept = static_cast<std::uint32_t>(std::lround(scaled));
        return std::min(std::max(kept, 1u), newMax);
    }

    enum class StatTermKind : std::uint8_t
    {
        AttackPower,
        RangedAttackPower,
        SpellPower,
        HealingPower,
        Weapon
    };

    inline constexpr std::array<std::uint32_t, 6> StatTermAnchorLevels = { 10, 15, 20, 29, 45, 59 };

    inline float StatTermBudget(StatTermKind kind, std::uint32_t level)
    {
        static constexpr std::array<float, 6> AttackPowerValues = { 75.0f, 122.5f, 168.5f, 250.0f, 383.5f, 700.5f };
        static constexpr std::array<float, 6> SpellPowerValues = { 19.0f, 45.5f, 67.5f, 102.5f, 255.0f, 388.0f };
        static constexpr std::array<float, 6> WeaponValues = { 9.79f, 14.0f, 23.12f, 28.86f, 41.9f, 47.6f };
        switch (kind)
        {
            case StatTermKind::AttackPower:
            case StatTermKind::RangedAttackPower:
                return InterpolateAnchoredTable(level, StatTermAnchorLevels, AttackPowerValues);
            case StatTermKind::SpellPower:
            case StatTermKind::HealingPower:
                return InterpolateAnchoredTable(level, StatTermAnchorLevels, SpellPowerValues);
            case StatTermKind::Weapon:
                return InterpolateAnchoredTable(level, StatTermAnchorLevels, WeaponValues);
        }
        return 0.0f;
    }

    inline float StatTermFactor(float growth, float appliedRatio)
    {
        if (!std::isfinite(growth) || !std::isfinite(appliedRatio) || growth <= 0.0f || appliedRatio < 1.0f)
            return 1.0f;
        float const factor = growth / appliedRatio;
        return std::isfinite(factor) ? factor : 1.0f;
    }

    struct StatTermFactors
    {
        float attackPower = 1.0f;
        float rangedAttackPower = 1.0f;
        float spellPower = 1.0f;
        float healingPower = 1.0f;
        float weapon = 1.0f;
        std::array<float, 5> stats{ 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
    };

    inline float StatTermKindFactor(std::uint32_t ownLevel, std::uint32_t liftLevel, StatTermKind kind,
        float appliedRatio)
    {
        return StatTermFactor(StatTermBudget(kind, liftLevel) / StatTermBudget(kind, ownLevel), appliedRatio);
    }

    inline StatTermFactors ComputeStatTermFactors(LevelValues const& own, LevelValues const& lifted,
        std::uint32_t ownLevel, std::uint32_t liftLevel, float appliedRatio)
    {
        StatTermFactors factors;
        if (liftLevel <= ownLevel || ownLevel < StatTermAnchorLevels.front() ||
            liftLevel > StatTermAnchorLevels.back())
            return factors;

        factors.attackPower = StatTermKindFactor(ownLevel, liftLevel, StatTermKind::AttackPower, appliedRatio);
        factors.rangedAttackPower =
            StatTermKindFactor(ownLevel, liftLevel, StatTermKind::RangedAttackPower, appliedRatio);
        factors.spellPower = StatTermKindFactor(ownLevel, liftLevel, StatTermKind::SpellPower, appliedRatio);
        factors.healingPower = StatTermKindFactor(ownLevel, liftLevel, StatTermKind::HealingPower, appliedRatio);
        factors.weapon = StatTermKindFactor(ownLevel, liftLevel, StatTermKind::Weapon, appliedRatio);
        for (std::size_t stat = 0; stat < factors.stats.size(); ++stat)
            if (own.stats[stat] != 0)
                factors.stats[stat] = StatTermFactor(
                    static_cast<float>(lifted.stats[stat]) / static_cast<float>(own.stats[stat]), appliedRatio);
        return factors;
    }

    enum class CatchUpSkipReason : std::uint8_t
    {
        None,
        PeriodicDamagePercent,
        InheritedAmount,
        ExplicitChannel,
        Leech,
        MaxHealthHeal,
        PercentHealthHeal
    };

    inline std::optional<float> StatTermAppliedRatio(CatchUpSkipReason reason, float ratio)
    {
        switch (reason)
        {
            case CatchUpSkipReason::None:
                return ratio;
            case CatchUpSkipReason::PercentHealthHeal:
                return 1.0f;
            default:
                return std::nullopt;
        }
    }

    inline float StatTermKindFactorOf(StatTermFactors const& factors, StatTermKind kind)
    {
        switch (kind)
        {
            case StatTermKind::AttackPower:
                return factors.attackPower;
            case StatTermKind::RangedAttackPower:
                return factors.rangedAttackPower;
            case StatTermKind::SpellPower:
                return factors.spellPower;
            case StatTermKind::HealingPower:
                return factors.healingPower;
            case StatTermKind::Weapon:
                return factors.weapon;
        }
        return 1.0f;
    }

    inline float ApplyStatTerm(StatTermFactors const* factors, StatTermKind kind, float value)
    {
        return factors ? value * StatTermKindFactorOf(*factors, kind) : value;
    }

    inline std::int32_t ApplyStatTerm(StatTermFactors const* factors, StatTermKind kind, std::int32_t value)
    {
        return factors ? SaturatedScale(value, StatTermKindFactorOf(*factors, kind)) : value;
    }

    inline float ApplyPrimaryStatTerm(StatTermFactors const* factors, std::size_t stat, float value)
    {
        return factors && stat < factors->stats.size() ? value * factors->stats[stat] : value;
    }

    template <typename Caster, typename Spell>
    class StatTermContextStack
    {
    public:
        struct Entry
        {
            Caster const* caster = nullptr;
            Spell const* spell = nullptr;
            std::uint8_t effectMask = 0;
            StatTermFactors factors;
            bool active = false;
        };

        class Scope
        {
        public:
            Scope(StatTermContextStack& stack, Entry const& entry) : _stack(stack)
            {
                _stack._entries.push_back(entry);
            }

            ~Scope()
            {
                _stack._entries.pop_back();
            }

            Scope(Scope const&) = delete;
            Scope& operator=(Scope const&) = delete;
            static void* operator new(std::size_t) = delete;
            static void* operator new[](std::size_t) = delete;

        private:
            StatTermContextStack& _stack;
        };

        StatTermContextStack()
        {
            _entries.reserve(16);
        }

        StatTermContextStack(StatTermContextStack const&) = delete;
        StatTermContextStack& operator=(StatTermContextStack const&) = delete;

        std::size_t Depth() const
        {
            return _entries.size();
        }

        StatTermFactors const* MatchWithoutEffectIndex(Caster const* caster, Spell const* spell) const
        {
            if (_entries.empty())
                return nullptr;
            Entry const& top = _entries.back();
            if (!top.active || top.caster != caster || top.spell != spell)
                return nullptr;
            return &top.factors;
        }

        StatTermFactors const* Match(Caster const* caster, Spell const* spell, std::uint8_t effIndex) const
        {
            StatTermFactors const* factors = MatchWithoutEffectIndex(caster, spell);
            if (!factors || effIndex >= 8 || (_entries.back().effectMask & (1u << effIndex)) == 0)
                return nullptr;
            return factors;
        }

    private:
        std::vector<Entry> _entries;
    };
}

#endif
