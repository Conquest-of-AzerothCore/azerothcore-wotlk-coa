/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#ifndef COA_FISHING_EVENTS_POLICY_H
#define COA_FISHING_EVENTS_POLICY_H

#include <cstdint>
#include <optional>
#include <unordered_map>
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
};

inline bool IsValidEventType(std::uint32_t value)
{
    return value <= static_cast<std::uint32_t>(EventType::RarePool);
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
    return !cooldownSeconds || nowSeconds - lastEventSeconds >= cooldownSeconds;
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
}

#endif
