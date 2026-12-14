/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef HERO_CALL_BOARD_PVP_CHALLENGES_POLICY_H
#define HERO_CALL_BOARD_PVP_CHALLENGES_POLICY_H

#include <algorithm>
#include <array>
#include <cstdint>
#include <unordered_set>

namespace CallboardPvp
{
inline constexpr std::uint32_t QUEST_KILLING_BLOWS = 101100;
inline constexpr std::uint32_t QUEST_CLASSES = 101101;
inline constexpr std::uint32_t QUEST_WIN_STREAK = 101102;
inline constexpr std::uint32_t QUEST_HIGH_RISK_HUNTER = 101103;
inline constexpr std::uint32_t QUEST_HIGH_RISK_RAMPAGE = 101104;
inline constexpr std::uint32_t QUEST_RATED_1V1 = 865000;
inline constexpr std::uint32_t QUEST_RATED_2V2 = 865001;

inline constexpr std::uint32_t CREDIT_KILLING_BLOW = 101002;
inline constexpr std::uint32_t CREDIT_CLASS = 101003;
inline constexpr std::uint32_t CREDIT_WIN_STREAK = 101004;
inline constexpr std::uint32_t CREDIT_HIGH_RISK_VICTIM = 101005;
inline constexpr std::uint32_t CREDIT_HIGH_RISK_STREAK = 101006;
inline constexpr std::uint32_t CREDIT_ARENA_RATED_1V1 = 890002;
inline constexpr std::uint32_t CREDIT_ARENA_RATED_2V2 = 890003;
inline constexpr std::uint32_t CREDIT_ARENA_SKIRMISH_2V2 = 80417;
inline constexpr std::uint32_t CREDIT_ARENA_SKIRMISH_3V3 = 80418;

inline constexpr std::uint32_t HIGH_RISK_AURA = 1004019;
inline constexpr std::uint32_t WIN_STREAK_TARGET = 3;
inline constexpr std::uint32_t HIGH_RISK_STREAK_TARGET = 5;
inline constexpr std::size_t VICTIM_SLOTS = 5;

inline constexpr char const* SETTING_SOURCE = "core.hero_call_board_pvp";
inline constexpr std::uint32_t SETTING_CLASS_MASK = 0;
inline constexpr std::uint32_t SETTING_WIN_STREAK = 1;
inline constexpr std::uint32_t SETTING_HIGH_RISK_VICTIMS = 2;
inline constexpr std::uint32_t SETTING_RAMPAGE_VICTIMS = 7;

struct MatchContext
{
    bool arena = false;
    std::uint8_t arenaType = 0;
    bool rated = false;
    bool wargame = false;
};

inline bool MatchKillCounts(MatchContext const& match, bool sameInstance, bool opposingTeams)
{
    if (match.wargame || !sameInstance || !opposingTeams)
        return false;

    return !(match.arena && !match.rated && match.arenaType == 1);
}

inline std::uint32_t ArenaParticipationCredit(MatchContext const& match)
{
    if (!match.arena || match.wargame)
        return 0;

    if (match.rated)
    {
        switch (match.arenaType)
        {
            case 1: return CREDIT_ARENA_RATED_1V1;
            case 2: return CREDIT_ARENA_RATED_2V2;
            default: return 0;
        }
    }

    switch (match.arenaType)
    {
        case 2: return CREDIT_ARENA_SKIRMISH_2V2;
        case 3: return CREDIT_ARENA_SKIRMISH_3V3;
        default: return 0;
    }
}

enum class MatchOutcome
{
    Won,
    Lost,
    LeftEarly
};

inline std::uint32_t NextWinStreak(std::uint32_t streak, MatchOutcome outcome)
{
    return outcome == MatchOutcome::Won ? streak + 1 : 0;
}

inline std::uint32_t ClassBit(std::uint8_t classId)
{
    return classId >= 1 && classId <= 32 ? 1u << (classId - 1) : 0u;
}

inline bool HasClass(std::uint32_t mask, std::uint8_t classId)
{
    std::uint32_t const bit = ClassBit(classId);
    return bit != 0 && (mask & bit) != 0;
}

inline std::uint32_t AddClass(std::uint32_t mask, std::uint8_t classId)
{
    return mask | ClassBit(classId);
}

inline constexpr std::uint64_t BOT_VICTIM_FLAG = 1ull << 63;

inline std::uint64_t VictimKey(bool bot, std::uint32_t accountId, std::uint32_t characterLow)
{
    return bot ? (BOT_VICTIM_FLAG | characterLow) : accountId;
}

inline std::uint32_t StoredKey(std::uint64_t key)
{
    if (key & BOT_VICTIM_FLAG)
        return static_cast<std::uint32_t>(key) | 0x80000000u;

    return static_cast<std::uint32_t>(key) & 0x7FFFFFFFu;
}

class VictimLedger
{
public:
    bool TryCredit(std::uint64_t victim, std::int64_t day)
    {
        if (day != _day)
        {
            _day = day;
            _victims.clear();
        }

        return _victims.insert(victim).second;
    }

private:
    std::int64_t _day = -1;
    std::unordered_set<std::uint64_t> _victims;
};

inline bool HighRiskKillCounts(bool killerHighRisk, bool victimHighRisk, bool openWorld, bool honorable,
    bool sameAccount)
{
    return killerHighRisk && victimHighRisk && openWorld && honorable && !sameAccount;
}

struct VictimSlots
{
    std::array<std::uint32_t, VICTIM_SLOTS> keys{};
    std::uint32_t count = 0;

    bool Add(std::uint32_t key)
    {
        if (key == 0 || count >= VICTIM_SLOTS)
            return false;

        auto const end = keys.begin() + count;
        if (std::find(keys.begin(), end, key) != end)
            return false;

        keys[count++] = key;
        return true;
    }

    void Clear()
    {
        keys.fill(0);
        count = 0;
    }
};
}

#endif
