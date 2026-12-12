#ifndef AZZAR_FAIRE_DUCK_HUNT_RULES_H
#define AZZAR_FAIRE_DUCK_HUNT_RULES_H

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <numbers>
#include <optional>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace AzzarFaire::DuckHunt
{
    struct Point
    {
        float x;
        float y;
        float z;
    };

    constexpr uint32_t MapId = 960;
    constexpr Point Centre = { 5960.19f, -4898.84f, 12.48f };
    constexpr float CannonRadius = 7.9f;
    constexpr float GrassZ = 9.95f;
    constexpr float BushRadius = 73.0f;
    constexpr uint32_t HedgeCount = 110;
    constexpr uint32_t HedgeRows = 2;
    constexpr float HedgeRowStep = 3.5f;
    constexpr std::array<uint32_t, 4> HedgeDisplays = { 137621, 137622, 137623, 137624 };
    constexpr float HedgeScaleMin = 1.3f;
    constexpr float HedgeScaleMax = 2.0f;
    constexpr uint32_t TreeCount = 26;
    constexpr float TreeBack = 3.0f;
    constexpr std::array<uint32_t, 4> TreeDisplays = { 137625, 137626, 137627, 137628 };
    constexpr float TreeScaleMin = 0.8f;
    constexpr float TreeScaleMax = 1.15f;
    constexpr uint32_t FaireMap = 909;
    constexpr std::array<float, 4> TakkSpot = { -1795.91f, -11999.08f, 61.68f, 2.90f };
    constexpr uint32_t MaxPlayers = 5;
    constexpr float JoinRange = 60.0f;
    constexpr uint32_t TargetBase = 250;
    constexpr uint32_t TargetStep = 75;
    constexpr uint32_t GameSeconds = 300;
    constexpr uint32_t CountdownSeconds = 10;
    constexpr std::array<uint32_t, 5> SwarmCaps = { 110, 130, 150, 150, 150 };
    constexpr std::array<uint32_t, 5> SwarmSpawns = { 6, 7, 8, 9, 10 };
    constexpr uint32_t DuckLifeMs = 18000;
    constexpr float FlyZMin = 6.0f;
    constexpr float FlyZMax = 34.0f;
    constexpr float DuckCrossShare = 0.2f;
    constexpr float OrbitRMin = 48.0f;
    constexpr float OrbitRMax = 66.0f;
    constexpr float OrbitZMin = 8.0f;
    constexpr float OrbitZMax = 28.0f;
    constexpr float OrbitStep = 0.35f;
    constexpr uint32_t OrbitLegMs = 4500;
    constexpr float OrbitHeightJitter = 3.0f;
    constexpr float OrbitRadiusJitter = 2.0f;
    constexpr uint32_t OrbitLegs = (DuckLifeMs + OrbitLegMs - 1) / OrbitLegMs + 1;
    constexpr uint32_t BombEvery = 30;
    constexpr uint32_t BombDisplay = 34339;
    constexpr float BombScale = 1.6f;
    constexpr uint32_t GoldenMinSeconds = 30;
    constexpr uint32_t GoldenMaxSeconds = 60;
    constexpr uint32_t GoldenLifeMs = 14000;
    constexpr float GoldenScale = 1.4f;
    constexpr float GoldenSpeedRate = 2.0f;
    constexpr std::array<uint32_t, 5> FrogFirst = { 10, 10, 8, 8, 8 };
    constexpr uint32_t FrogEveryMin = 12;
    constexpr uint32_t FrogEveryMax = 20;
    constexpr std::array<uint32_t, 5> FrogGroups = { 5, 6, 7, 8, 8 };
    constexpr float FrogStartRadius = 66.0f;
    constexpr float FrogScale = 1.5f;
    constexpr float FrogStopRMin = 27.0f;
    constexpr float FrogStopRMax = 35.0f;
    constexpr uint32_t FrogSpitMsMin = 2500;
    constexpr uint32_t FrogSpitMsMax = 3500;
    constexpr uint32_t FrogFirstSpitMsMin = 400;
    constexpr uint32_t FrogFirstSpitMsMax = 1200;
    constexpr uint32_t FrogSpitPercent = 2;
    constexpr float FrogHop = 8.0f;
    constexpr uint32_t FrogHopMs = 1100;
    constexpr uint32_t FrogLifeMs = 180000;
    constexpr float BearHop = 12.0f;
    constexpr uint32_t BearHopMs = 1500;
    constexpr uint32_t BearFromRound = 2;
    constexpr uint32_t BearFirstSeconds = 90;
    constexpr uint32_t BearEveryMin = 55;
    constexpr uint32_t BearEveryMax = 80;
    constexpr uint32_t BearHp = 6;
    constexpr uint32_t BearMaulPercent = 10;
    constexpr uint32_t BearMaulMs = 3000;
    constexpr uint32_t BearThrowMs = 6000;
    constexpr float BearReach = 5.5f;
    constexpr uint32_t BearLifeMs = 240000;
    constexpr uint32_t GroundShieldMs = 20000;
    constexpr float ArrivedDistance = 1.5f;
    constexpr float AimLineRadius = 3.5f;
    constexpr float BlastRadius = 8.0f;
    constexpr float MuzzleHeight = 2.0f;
    constexpr float TargetHeight = 0.5f;
    constexpr float ShotReach = 1.1f;
    constexpr uint32_t HeatDrain = 3;
    constexpr uint32_t OverheatHeat = 100;
    constexpr uint32_t CooledHeat = 60;
    constexpr uint32_t OverheatStunMs = 3000;
    constexpr uint32_t LobbySeconds = 60;
    constexpr uint32_t StatusEverySeconds = 30;
    constexpr uint32_t LeaveDelayMs = 1500;
    constexpr uint32_t PendingTimeoutMs = 90000;
    constexpr uint32_t EmptyCleanupMs = 60000;
    constexpr uint32_t FixedLifeMs = 4 * 3600 * 1000;
    constexpr uint32_t TickMs = 500;

    enum class Phase : uint8_t
    {
        Lobby,
        Countdown,
        Play,
        Leaving
    };

    enum class Event : uint8_t
    {
        AllReady,
        CountdownExpired,
        TimeUp,
        NoCannons,
        LobbyTimeout,
        Empty,
        ForcedEnd,
        Stop
    };

    enum class TargetKind : uint8_t
    {
        Duck,
        Bomb,
        Frog,
        Bear
    };

    enum class SpawnKind : uint8_t
    {
        Golden,
        Frogs,
        Bear,
        Bomb
    };

    struct Score
    {
        std::string name;
        int32_t earned;
        int32_t lost;
    };

    struct HopResult
    {
        Point at;
        bool last;
    };

    constexpr Phase Next(Phase phase, Event event)
    {
        if (event == Event::Empty || event == Event::Stop)
            return Phase::Leaving;

        switch (phase)
        {
            case Phase::Lobby:
                if (event == Event::AllReady)
                    return Phase::Countdown;
                if (event == Event::LobbyTimeout)
                    return Phase::Leaving;
                return phase;
            case Phase::Countdown:
                return event == Event::CountdownExpired ? Phase::Play : phase;
            case Phase::Play:
                if (event == Event::TimeUp || event == Event::NoCannons || event == Event::ForcedEnd)
                    return Phase::Lobby;
                return phase;
            default:
                return phase;
        }
    }

    template <std::size_t Size>
    constexpr uint32_t PerRound(std::array<uint32_t, Size> const& table, uint32_t round)
    {
        return table[std::clamp<std::size_t>(round, 1, Size) - 1];
    }

    constexpr uint32_t RoundTarget(uint32_t round, uint32_t players)
    {
        return (TargetBase + TargetStep * (std::max<uint32_t>(round, 1) - 1)) * players;
    }

    constexpr uint32_t SwarmCap(uint32_t round)
    {
        return PerRound(SwarmCaps, round);
    }

    constexpr uint32_t SwarmSpawn(uint32_t round)
    {
        return PerRound(SwarmSpawns, round);
    }

    constexpr uint32_t FrogFirstSeconds(uint32_t round)
    {
        return PerRound(FrogFirst, round);
    }

    constexpr uint32_t FrogGroup(uint32_t round)
    {
        return PerRound(FrogGroups, round);
    }

    constexpr uint32_t DucksToSpawn(uint32_t alive, uint32_t round)
    {
        uint32_t const cap = SwarmCap(round);
        return alive < cap ? std::min(SwarmSpawn(round), cap - alive) : 0;
    }

    constexpr bool IsBombSpawn(uint32_t spawnedCount)
    {
        return spawnedCount % BombEvery == 0;
    }

    constexpr int32_t Points(TargetKind kind, bool golden)
    {
        switch (kind)
        {
            case TargetKind::Duck:
                return golden ? 50 : 1;
            case TargetKind::Bomb:
                return -20;
            default:
                return 0;
        }
    }

    constexpr bool IsVictory(uint32_t cannonsAlive, int32_t score, uint32_t target)
    {
        return cannonsAlive > 0 && score >= int32_t(target);
    }

    inline int32_t TeamScore(std::span<Score const> members)
    {
        int32_t total = 0;
        for (Score const& member : members)
            total += member.earned - member.lost;
        return total;
    }

    inline int32_t TeamScore(std::initializer_list<Score> members)
    {
        return TeamScore(std::span<Score const>(members.begin(), members.size()));
    }

    constexpr uint32_t BearCount(uint32_t players)
    {
        return std::max<uint32_t>(1, players / 2);
    }

    constexpr bool BearsInRound(uint32_t round)
    {
        return round >= BearFromRound;
    }

    constexpr uint32_t HeatAfterTick(uint32_t heat)
    {
        return heat >= HeatDrain ? heat - HeatDrain : 0;
    }

    constexpr bool Overheated(uint32_t heat)
    {
        return heat >= OverheatHeat;
    }

    constexpr uint32_t HeatAfterStun(uint32_t heat)
    {
        return std::min(heat, CooledHeat);
    }

    constexpr uint32_t PercentDamage(uint32_t maxHealth, uint32_t percent)
    {
        return std::max<uint32_t>(1, maxHealth * percent / 100);
    }

    constexpr float CannonAngle(uint8_t slot)
    {
        return float(slot - 1) * (2.0f * std::numbers::pi_v<float> / float(MaxPlayers));
    }

    inline Point Polar(float radius, float angle, float z)
    {
        return { Centre.x + radius * std::cos(angle), Centre.y + radius * std::sin(angle), z };
    }

    inline std::optional<float> ShotLineHit(Point muzzle, Point dest, Point target)
    {
        float const dx = dest.x - muzzle.x;
        float const dy = dest.y - muzzle.y;
        float const dz = dest.z - muzzle.z;
        float const length = dx * dx + dy * dy + dz * dz;
        if (length <= 0.0f)
            return std::nullopt;

        float const tx = target.x - muzzle.x;
        float const ty = target.y - muzzle.y;
        float const tz = target.z + TargetHeight - muzzle.z;
        float const along = (tx * dx + ty * dy + tz * dz) / length;
        if (along <= 0.0f || along > ShotReach)
            return std::nullopt;

        float const px = tx - along * dx;
        float const py = ty - along * dy;
        float const pz = tz - along * dz;
        if (px * px + py * py + pz * pz > AimLineRadius * AimLineRadius)
            return std::nullopt;

        return along;
    }

    constexpr bool InBlast(Point centre, Point point)
    {
        float const dx = point.x - centre.x;
        float const dy = point.y - centre.y;
        float const dz = point.z - centre.z;
        return dx * dx + dy * dy + dz * dz <= BlastRadius * BlastRadius;
    }

    inline std::string FormatClock(int32_t seconds)
    {
        int32_t const clamped = std::max(0, seconds);
        std::string result = std::to_string(clamped / 60) + ":";
        if (clamped % 60 < 10)
            result += "0";
        return result + std::to_string(clamped % 60);
    }

    constexpr uint32_t CountdownLeft(int64_t msToEnd)
    {
        return msToEnd <= 0 ? 0 : uint32_t((msToEnd + 999) / 1000);
    }

    constexpr bool GroundTargetShootable(bool arrived, uint32_t msSinceSpawn)
    {
        return arrived || msSinceSpawn >= GroundShieldMs;
    }

    inline std::vector<Score> RankForGameOver(std::vector<Score> scores)
    {
        std::stable_sort(scores.begin(), scores.end(), [](Score const& left, Score const& right)
        {
            return left.earned - left.lost > right.earned - right.lost;
        });
        return scores;
    }

    inline std::vector<Point> BuildOrbitPath(float startAngle, int direction, float radius, float height,
        std::span<float const> jitter)
    {
        std::vector<Point> path;
        path.reserve(OrbitLegs);
        float angle = startAngle;
        float climb = height;
        for (uint32_t leg = 0; leg < OrbitLegs; ++leg)
        {
            float const heightJitter = 2 * leg < jitter.size() ? jitter[2 * leg] : 0.0f;
            float const radiusJitter = 2 * leg + 1 < jitter.size() ? jitter[2 * leg + 1] : 0.0f;
            angle += float(direction) * OrbitStep;
            climb = std::clamp(climb + heightJitter, OrbitZMin, OrbitZMax);
            path.push_back(Polar(radius + radiusJitter, angle, Centre.z + climb));
        }
        return path;
    }

    inline HopResult HopStep(Point from, Point to, float hop)
    {
        float const dx = to.x - from.x;
        float const dy = to.y - from.y;
        float const distance = std::sqrt(dx * dx + dy * dy);
        if (distance <= hop)
            return { to, true };

        float const step = hop / distance;
        return { { from.x + dx * step, from.y + dy * step, from.z }, false };
    }
}

#endif
