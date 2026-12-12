/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#ifndef COA_FISHING_EVENTS_POLICY_H
#define COA_FISHING_EVENTS_POLICY_H

#include <cstddef>
#include <cstdint>
#include <iterator>
#include <limits>
#include <map>
#include <mutex>
#include <optional>
#include <unordered_map>
#include <utility>
#include <vector>

namespace CoAFishingEventsPolicy
{
enum class EventType : std::uint8_t
{
    GiantFish = 0,
    HostilePull = 1,
    RarePool = 2
};

struct EventRow
{
    EventType type;
    std::uint32_t entry;
    std::uint32_t weight;
    std::uint32_t durationSeconds;
    std::uint32_t rewardTokens = 0;
    std::uint32_t rewardRunes = 0;
    std::uint16_t gameEvent = 0;
};

enum class Currency : std::uint8_t
{
    Tokens,
    Runes
};

struct Reward
{
    Currency currency;
    std::uint32_t amount;
};

inline std::optional<Reward> ChooseReward(EventRow const& row, std::uint64_t roll)
{
    if (row.rewardTokens && row.rewardRunes)
        return roll % 2 ? Reward{ Currency::Runes, row.rewardRunes } : Reward{ Currency::Tokens, row.rewardTokens };
    if (row.rewardTokens)
        return Reward{ Currency::Tokens, row.rewardTokens };
    if (row.rewardRunes)
        return Reward{ Currency::Runes, row.rewardRunes };
    return std::nullopt;
}

inline bool IsValidEventType(std::uint32_t value)
{
    return value <= static_cast<std::uint32_t>(EventType::RarePool);
}

inline constexpr std::uint32_t MaxDurationSeconds = std::numeric_limits<std::uint32_t>::max() / 1000;

inline bool IsValidDuration(EventType type, std::uint32_t seconds)
{
    return type == EventType::GiantFish || (seconds && seconds <= MaxDurationSeconds);
}

inline std::vector<EventRow> const* SelectRows(std::unordered_map<std::uint32_t, std::vector<EventRow>> const& rows,
    std::uint32_t areaId, std::uint32_t zoneId)
{
    for (std::uint32_t const id : { areaId, zoneId })
    {
        auto const found = rows.find(id);
        if (found != rows.end() && !found->second.empty())
            return &found->second;
    }
    return nullptr;
}

inline std::vector<EventRow> FilterBySkill(std::vector<EventRow> const& rows, std::int32_t fishingSkill,
    std::int32_t zoneSkill)
{
    std::vector<EventRow> allowed;
    for (EventRow const& row : rows)
        if (row.type != EventType::HostilePull || fishingSkill >= zoneSkill)
            allowed.push_back(row);
    return allowed;
}

template <typename LivesHere>
std::vector<EventRow> FilterGiantFish(std::vector<EventRow> const& rows, LivesHere livesHere)
{
    std::vector<EventRow> allowed;
    for (EventRow const& row : rows)
        if (row.type != EventType::GiantFish || livesHere(row.entry))
            allowed.push_back(row);
    return allowed;
}

template <typename IsActive>
bool HasActiveContest(std::vector<EventRow> const& rows, IsActive isActive)
{
    for (EventRow const& row : rows)
        if (row.gameEvent && isActive(row.gameEvent))
            return true;
    return false;
}

template <typename IsActive>
std::vector<EventRow> FilterByContest(std::vector<EventRow> const& rows, IsActive isActive)
{
    bool const contest = HasActiveContest(rows, isActive);
    std::vector<EventRow> allowed;
    for (EventRow const& row : rows)
        if (contest ? row.gameEvent && isActive(row.gameEvent) : !row.gameEvent)
            allowed.push_back(row);
    return allowed;
}

inline float EffectiveChance(float chance, float contestChance, bool contestActive)
{
    return contestActive && contestChance > 0.0f ? contestChance : chance;
}

inline bool PityDue(std::uint32_t catchesWithoutEvent, std::uint32_t pityCatches)
{
    return pityCatches && std::uint64_t(catchesWithoutEvent) + 1 >= pityCatches;
}

inline std::uint32_t NextMissCount(std::uint32_t misses)
{
    return misses == std::numeric_limits<std::uint32_t>::max() ? misses : misses + 1;
}

inline std::optional<EventRow> PickEvent(std::vector<EventRow> const& rows, std::uint64_t roll)
{
    std::uint64_t total = 0;
    for (EventRow const& row : rows)
        total += row.weight;
    if (!total)
        return std::nullopt;

    std::uint64_t remaining = roll % total;
    for (EventRow const& row : rows)
    {
        if (remaining < row.weight)
            return row;
        remaining -= row.weight;
    }
    return std::nullopt;
}

inline bool CooldownElapsed(std::uint64_t nowSeconds, std::uint64_t lastEventSeconds, std::uint32_t cooldownSeconds)
{
    return !cooldownSeconds || (nowSeconds >= lastEventSeconds && nowSeconds - lastEventSeconds >= cooldownSeconds);
}

inline bool RollHits(float chancePercent, float roll)
{
    return roll < chancePercent;
}

inline std::uint32_t ResolveLootOwner(std::uint32_t rowId, std::uint32_t parentZoneId, bool rowHasLoot,
    bool parentHasLoot)
{
    if (rowHasLoot)
        return rowId;
    if (parentZoneId && parentHasLoot)
        return parentZoneId;
    return 1;
}

class PlayerEventState
{
public:
    void Arm(std::uint64_t player, EventRow row)
    {
        std::lock_guard lock(_lock);
        _armed[player] = row;
    }

    std::optional<EventRow> TakeArmed(std::uint64_t player)
    {
        std::lock_guard lock(_lock);
        auto const found = _armed.find(player);
        if (found == _armed.end())
            return std::nullopt;
        EventRow const row = found->second;
        _armed.erase(found);
        return row;
    }

    bool IsArmed(std::uint64_t player) const
    {
        std::lock_guard lock(_lock);
        return _armed.contains(player);
    }

    bool IsReady(std::uint64_t player, std::uint64_t now, std::uint32_t cooldownSeconds) const
    {
        std::lock_guard lock(_lock);
        auto const found = _lastEventTimes.find(player);
        return found == _lastEventTimes.end() || CooldownElapsed(now, found->second.seconds, cooldownSeconds);
    }

    void Record(std::uint64_t player, std::uint64_t now)
    {
        std::lock_guard lock(_lock);
        _lastEventTimes[player] = { now, false };
        _misses.erase(player);
    }

    void CountMiss(std::uint64_t player)
    {
        std::lock_guard lock(_lock);
        std::uint32_t& misses = _misses[player];
        misses = NextMissCount(misses);
    }

    std::uint32_t CatchesWithoutEvent(std::uint64_t player) const
    {
        std::lock_guard lock(_lock);
        auto const found = _misses.find(player);
        return found == _misses.end() ? 0 : found->second;
    }

    void Logout(std::uint64_t player, std::uint64_t now, std::uint32_t cooldownSeconds)
    {
        std::lock_guard lock(_lock);
        _armed.erase(player);
        _misses.erase(player);
        auto const found = _lastEventTimes.find(player);
        if (found == _lastEventTimes.end())
            return;
        if (CooldownElapsed(now, found->second.seconds, cooldownSeconds))
            _lastEventTimes.erase(found);
        else
            found->second.loggedOut = true;
    }

    void PruneLoggedOut(std::uint64_t now, std::uint32_t cooldownSeconds)
    {
        std::lock_guard lock(_lock);
        std::erase_if(_lastEventTimes, [now, cooldownSeconds](auto const& entry)
        {
            auto const& record = entry.second;
            return record.loggedOut && CooldownElapsed(now, record.seconds, cooldownSeconds);
        });
    }

    std::size_t TrackedPlayers() const
    {
        std::lock_guard lock(_lock);
        std::size_t count = _lastEventTimes.size();
        for (auto const& [player, row] : _armed)
            if (!_lastEventTimes.contains(player))
                ++count;
        for (auto const& [player, misses] : _misses)
            if (!_lastEventTimes.contains(player) && !_armed.contains(player))
                ++count;
        return count;
    }

private:
    struct LastEvent
    {
        std::uint64_t seconds;
        bool loggedOut;
    };

    mutable std::mutex _lock;
    std::unordered_map<std::uint64_t, LastEvent> _lastEventTimes;
    std::unordered_map<std::uint64_t, EventRow> _armed;
    std::unordered_map<std::uint64_t, std::uint32_t> _misses;
};

class PendingKills
{
public:
    void Track(std::uint64_t creature, std::uint64_t place, std::uint64_t fisher, EventRow const& row,
        std::uint64_t expiresAt)
    {
        std::lock_guard lock(_lock);
        _kills[{ creature, place }] = Pending{ fisher, row, expiresAt };
    }

    std::optional<std::pair<std::uint64_t, EventRow>> Take(std::uint64_t creature, std::uint64_t place)
    {
        std::lock_guard lock(_lock);
        auto const found = _kills.find({ creature, place });
        if (found == _kills.end())
            return std::nullopt;
        std::pair<std::uint64_t, EventRow> const taken{ found->second.fisher, found->second.row };
        _kills.erase(found);
        return taken;
    }

    void Prune(std::uint64_t now)
    {
        std::lock_guard lock(_lock);
        for (auto entry = _kills.begin(); entry != _kills.end();)
            entry = entry->second.expiresAt <= now ? _kills.erase(entry) : std::next(entry);
    }

    std::size_t Size() const
    {
        std::lock_guard lock(_lock);
        return _kills.size();
    }

private:
    struct Pending
    {
        std::uint64_t fisher;
        EventRow row;
        std::uint64_t expiresAt;
    };

    mutable std::mutex _lock;
    std::map<std::pair<std::uint64_t, std::uint64_t>, Pending> _kills;
};
}

#endif
