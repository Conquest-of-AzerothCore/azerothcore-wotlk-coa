#ifndef COA_GREENCH_RULES_H
#define COA_GREENCH_RULES_H

#include <algorithm>
#include <array>
#include <cstdint>
#include <ctime>
#include <utility>
#include <vector>

namespace CoAGreench
{
constexpr std::uint32_t MinParticipants = 10;

inline std::uint32_t ScaledHealth(std::uint32_t baseHealth, std::uint32_t participants, std::uint32_t perExtraPlayer,
    std::uint32_t minParticipants = MinParticipants)
{
    std::uint64_t const extra = participants > minParticipants ? participants - minParticipants : 0;
    std::uint64_t const health = std::uint64_t(baseHealth) + extra * perExtraPlayer;
    return std::uint32_t(std::min<std::uint64_t>(health, UINT32_MAX));
}

inline std::uint32_t MechanicCount(std::uint32_t base, std::uint32_t participants, std::uint32_t playersPerExtra,
    std::uint32_t minParticipants = MinParticipants)
{
    if (!playersPerExtra)
        return base;
    return base + (std::max(participants, minParticipants) - minParticipants) / playersPerExtra;
}

constexpr std::uint32_t MaxBlizzardZones = 5;

inline std::uint32_t BlizzardZones(std::uint32_t participants, std::uint32_t minParticipants = MinParticipants)
{
    return std::min(MechanicCount(3, participants, 5, minParticipants), MaxBlizzardZones);
}

constexpr std::uint32_t WinterspringZone = 618;

inline bool IsEligible(std::uint8_t level, bool hasDamaged, std::uint32_t zoneId)
{
    return level >= 60 && hasDamaged && zoneId == WinterspringZone;
}

struct ArenaRadii
{
    float trees;
    float sleighCircle;
    float patrol;
    float arena;
    float leash;
    float encounter;
    float clear;
};

inline ArenaRadii ArenaRadiiFor(float treeDistance, float arenaRadius, float clearRadius)
{
    ArenaRadii radii{};
    radii.trees = std::max(treeDistance, 10.0f);
    radii.sleighCircle = radii.trees + 8.0f;
    radii.patrol = radii.trees + 25.0f;
    radii.arena = std::max(arenaRadius, radii.trees + 10.0f);
    radii.leash = radii.arena - 5.0f;
    radii.encounter = radii.arena + 45.0f;
    radii.clear = clearRadius > 0.0f ? std::max(clearRadius, radii.arena) : 0.0f;
    return radii;
}

constexpr std::uint32_t DefaultIntervalHours = 3;
constexpr std::uint32_t MaxTunePct = 1000;

constexpr std::uint32_t ValidIntervalHours(std::uint32_t hours)
{
    return hours >= 1 && hours <= 24 && 24 % hours == 0 ? hours : DefaultIntervalHours;
}

constexpr std::uint32_t ClampTunePct(std::uint32_t pct)
{
    return pct < MaxTunePct ? pct : MaxTunePct;
}

constexpr bool MayLandOnSchedule(bool enabled, bool winterVeilActive)
{
    return enabled && winterVeilActive;
}

inline std::time_t NextSlot(std::time_t now, std::uint32_t intervalHours)
{
    intervalHours = std::max<std::uint32_t>(intervalHours, 1);
    std::tm local{};
#ifdef _WIN32
    localtime_s(&local, &now);
#else
    localtime_r(&now, &local);
#endif
    local.tm_hour = int((std::uint32_t(local.tm_hour) / intervalHours + 1) * intervalHours);
    local.tm_min = 0;
    local.tm_sec = 0;
    local.tm_isdst = -1;
    return std::mktime(&local);
}

inline std::time_t CurrentSlot(std::time_t now, std::uint32_t intervalHours)
{
    intervalHours = std::max<std::uint32_t>(intervalHours, 1);
    std::tm local{};
#ifdef _WIN32
    localtime_s(&local, &now);
#else
    localtime_r(&now, &local);
#endif
    local.tm_hour = int(std::uint32_t(local.tm_hour) / intervalHours * intervalHours);
    local.tm_min = 0;
    local.tm_sec = 0;
    local.tm_isdst = -1;
    return std::min(std::mktime(&local), now);
}

inline bool InLandingWindow(std::time_t now, std::time_t slot, std::time_t lateSeconds)
{
    return now >= slot && now - slot < lateSeconds;
}

inline std::time_t AnnounceTime(std::time_t slot, std::uint32_t warnMinutes)
{
    return slot - std::time_t(warnMinutes) * 60;
}

inline std::uint32_t ScaledUp(std::uint32_t current, std::uint32_t seen)
{
    return std::max(current, seen);
}

inline std::uint32_t PctOfMaxHealth(std::uint32_t maxHealth, float pct)
{
    double const amount = double(maxHealth) * double(pct) / 100.0 + 0.5;
    return std::max<std::uint32_t>(1, std::uint32_t(amount));
}

inline bool ReachedPct(std::uint32_t health, std::uint32_t maxHealth, float pct)
{
    return health <= PctOfMaxHealth(maxHealth, pct);
}

inline std::int64_t GiftPeriod(std::int64_t daysSinceAnchor, std::uint32_t periodDays)
{
    std::int64_t const length = periodDays ? std::int64_t(periodDays) : 1;
    std::int64_t const period = daysSinceAnchor / length;
    return (daysSinceAnchor % length < 0) ? period - 1 : period;
}

inline std::int64_t GiftSecondsLeft(std::int64_t daysSinceAnchor, std::uint32_t periodDays, std::uint32_t secondsIntoDay)
{
    std::int64_t const length = periodDays ? std::int64_t(periodDays) : 1;
    std::int64_t const nextStart = (GiftPeriod(daysSinceAnchor, periodDays) + 1) * length;
    return (nextStart - daysSinceAnchor) * 86400 - std::int64_t(secondsIntoDay);
}

constexpr std::size_t RaidLockSize = 22;

inline bool AppendRaidLock(std::vector<std::uint8_t>& packet, std::uint32_t mapId, std::uint64_t instanceGuid,
    std::uint32_t resetSeconds)
{
    auto const read32 = [&packet](std::size_t at)
    {
        return std::uint32_t(packet[at]) | std::uint32_t(packet[at + 1]) << 8 | std::uint32_t(packet[at + 2]) << 16 |
            std::uint32_t(packet[at + 3]) << 24;
    };
    auto const write32 = [](std::vector<std::uint8_t>& out, std::uint32_t value)
    {
        for (int i = 0; i < 4; ++i)
            out.push_back(std::uint8_t(value >> (8 * i)));
    };

    if (packet.size() < 4)
        return false;
    std::uint32_t const count = read32(0);
    if (packet.size() != 4 + std::size_t(count) * RaidLockSize)
        return false;
    for (std::uint32_t i = 0; i < count; ++i)
        if (read32(4 + i * RaidLockSize) == mapId)
            return false;

    write32(packet, mapId);
    write32(packet, 0);
    write32(packet, std::uint32_t(instanceGuid));
    write32(packet, std::uint32_t(instanceGuid >> 32));
    packet.push_back(1);
    packet.push_back(0);
    write32(packet, resetSeconds);
    std::uint32_t const total = count + 1;
    for (int i = 0; i < 4; ++i)
        packet[i] = std::uint8_t(total >> (8 * i));
    return true;
}

constexpr std::uint32_t WavesBeforeSwoop(std::uint32_t reindeerFreed)
{
    return reindeerFreed < 3 ? 1 : 2;
}

inline float FalloffPct(float dist, float nearPct, float farPct, float nearYd, float farYd)
{
    if (dist <= nearYd)
        return nearPct;
    if (dist >= farYd || farYd <= nearYd)
        return farPct;
    return nearPct + (farPct - nearPct) * (dist - nearYd) / (farYd - nearYd);
}

constexpr std::uint32_t StatStamina = 7;

inline bool IsTankSpec(std::array<std::uint8_t, 3> const& primaryStats)
{
    return std::find(primaryStats.begin(), primaryStats.end(), StatStamina) != primaryStats.end();
}

inline bool HasTankStats(std::vector<std::pair<std::uint32_t, std::int32_t>> const& stats)
{
    return std::any_of(stats.begin(), stats.end(), [](auto const& stat)
    {
        switch (stat.first)
        {
            case 12:
            case 13:
            case 14:
            case 15:
            case 48:
                return stat.second > 0;
            default:
                return false;
        }
    });
}

template <typename Candidate, typename TankOf>
std::vector<Candidate> FilterForRole(bool tankSpec, std::vector<Candidate> const& candidates, TankOf hasTankStats)
{
    std::vector<Candidate> tank;
    std::vector<Candidate> other;
    for (Candidate const& candidate : candidates)
        (hasTankStats(candidate) ? tank : other).push_back(candidate);
    if (!tankSpec)
        return other;
    return tank.empty() ? other : tank;
}

template <typename Candidate, typename Same>
std::vector<Candidate> WithoutTaken(std::vector<Candidate> const& candidates, Same taken)
{
    std::vector<Candidate> left;
    for (Candidate const& candidate : candidates)
        if (!taken(candidate))
            left.push_back(candidate);
    return left;
}
}

#endif
