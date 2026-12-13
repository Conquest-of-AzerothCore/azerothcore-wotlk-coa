#ifndef AZZAR_FAIRE_BULLET_ROMPER_RULES_H
#define AZZAR_FAIRE_BULLET_ROMPER_RULES_H

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>

namespace AzzarFaire::BulletRomper
{
    struct Point
    {
        float x;
        float y;
        float z;
    };

    struct BossHealth
    {
        uint32_t max;
        uint32_t current;
    };

    constexpr uint32_t MapId = 960;
    constexpr Point Centre = { 5597.0f, -5066.5f, 10.0f };
    constexpr float FloorRadius = 80.0f;
    constexpr uint32_t FaireMap = 909;
    constexpr std::array<float, 4> FaireSpot = { -1595.4f, -12047.4f, 61.7f, 6.07f };
    constexpr uint32_t MaxSeats = 5;
    constexpr float JoinRange = 40.0f;
    constexpr uint32_t LivePilots = 5;

    constexpr float ArriveRadius = 62.0f;
    constexpr float ArriveGap = 5.0f;
    constexpr float ExitBack = 3.0f;
    constexpr float ArriveLift = 0.5f;
    constexpr float RikkyStop = 24.7f;
    constexpr float RikkySpeed = 1.6f;
    constexpr uint32_t HeadDisplay = 137819;
    constexpr uint32_t ExitDisplay = 137860;
    constexpr float ExitScale = 2.0f;

    constexpr float BossStandRadius = 3.0f;
    constexpr float LobbyBossRadius = 47.1f;
    constexpr float PortalRadius = 80.0f;
    constexpr float PortalLift = 16.0f;
    constexpr float PortalScale = 13.0f;
    constexpr uint32_t PortalDisplay = 136906;
    constexpr float BoltFront = 16.0f;
    constexpr std::array<std::pair<float, float>, 4> BeamPoints = { { { -38.0f, 30.0f }, { 36.0f, 44.0f },
        { 30.0f, 8.0f }, { -26.0f, 52.0f } } };
    constexpr std::array<float, 4> StrikeLaterals = { -43.0f, -33.0f, 34.0f, 44.0f };
    constexpr uint32_t BoltTwin = 2;
    constexpr float BoltTwinScale = 0.88f;
    constexpr float BoltScale = 0.45f;
    constexpr uint32_t BoltDisplay = 126744;
    constexpr uint32_t BoltHideDisplay = 11686;
    constexpr uint32_t BoltLifeMs = 1100;
    constexpr uint32_t BoltBusyMs = BoltLifeMs + 300;
    constexpr uint32_t BoltDoublePercent = 35;
    constexpr uint32_t BeamMinMs = 1200;
    constexpr uint32_t BeamMaxMs = 2200;
    constexpr uint32_t BoltMinMs = 600;
    constexpr uint32_t BoltMaxMs = 1600;
    constexpr uint32_t FirstBeamMs = 1500;
    constexpr uint32_t FirstStrikeMs = 2000;

    constexpr float LandFrom = 44.0f;
    constexpr float LandBack = 12.0f;
    constexpr uint32_t LandMs = 2200;
    constexpr uint32_t LandWatchFromMs = LandMs - 700;
    constexpr uint32_t LandLatestMs = LandMs + 800;
    constexpr float LandedDistance = 0.5f;
    constexpr float LandedHeight = 0.6f;
    constexpr float BaseSpeed = 7.0f;

    constexpr uint32_t BossRushMs = 2200;
    constexpr uint32_t SlideLeadMs = 250;
    constexpr uint32_t SlideMinMoveMs = 300;
    constexpr uint32_t SlideEmote = 617;
    constexpr float SlideArrivedDistance = 1.5f;
    constexpr uint32_t SlideWatchAfterMs = SlideLeadMs + 300;
    constexpr uint32_t SlideWatchStepMs = 100;
    constexpr uint32_t SlideLateMs = 1500;
    constexpr uint32_t StompAtMs = 3300;
    constexpr float StompSnapDistance = 6.0f;
    constexpr uint32_t MechFirstMs = 1200;
    constexpr uint32_t MechRestMs = 3000;
    constexpr uint32_t MechStepMs = 250;
    constexpr uint32_t SeatAtMs = 7000;

    constexpr float MechAhead = 18.0f;
    constexpr float MechRow = 6.0f;
    constexpr float MechGap = 8.0f;
    constexpr float MechBehind = 14.0f;
    constexpr float MechDrop = 10.0f;
    constexpr float MechInSpeed = 16.0f;
    constexpr float MechJumpUp = 3.0f;
    constexpr float MechSpeed = 1.5f;
    constexpr float MechFly = 4.4f;
    constexpr float MechLandSlack = 3.0f;
    constexpr float MechLandHeight = 2.0f;
    constexpr float PilotReach = 8.0f;
    constexpr float AirSafe = 3.0f;
    constexpr float AirGuard = 5.0f;
    constexpr float StartRadius = 28.0f;
    constexpr float TentRadius = 110.0f;
    constexpr float TentFloorDrop = 15.0f;

    constexpr uint32_t PortalAfterMs = 5000;
    constexpr uint32_t BossOutAfterMs = 5000;
    constexpr uint32_t PortalTimeMs = 12500;
    constexpr uint32_t ArriveWaitMs = 1000;
    constexpr uint32_t ArriveMaxMs = 30000;
    constexpr uint32_t ReadyMaxMs = 300000;
    constexpr uint32_t CountdownSeconds = 8;
    constexpr uint32_t GameSeconds = 360;
    constexpr uint32_t LastWarningMs = 30000;
    constexpr uint32_t DoneToLobbyMs = 8000;
    constexpr uint32_t EmptyCleanupMs = 15000;
    constexpr uint32_t PendingTimeoutMs = 90000;
    constexpr uint32_t ReboardMs = 800;
    constexpr uint32_t BusySetUpMs = 12000;
    constexpr uint32_t BusyFightMs = 3000;
    constexpr uint32_t BusyLandMs = 2500;
    constexpr uint32_t BusyBoardMs = 3000;
    constexpr uint32_t LandCheckMs = 1200;
    constexpr uint32_t FlightGuardMs = 1500;
    constexpr uint32_t HelperRemoveMs = 300;
    constexpr uint32_t SummonLifeMs = 30 * 60000;
    constexpr uint32_t TickMs = 250;

    constexpr uint32_t BossHealthPerPlayer = 110000;
    constexpr uint8_t BossLevel = 77;
    constexpr float BossScale = 1.0f;
    constexpr float EdgeRadius = 62.0f;
    constexpr float EdgeUp = 14.0f;
    constexpr uint32_t EdgeSlideMs = 1800;
    constexpr uint32_t EdgeRiseMs = 2700;
    constexpr uint32_t EdgeRootMs = 2500;
    constexpr float EdgeSpeed = 1.2f;
    constexpr float AirUp = 22.0f;
    constexpr uint32_t ShockAtPercent = 20;

    constexpr uint32_t OrbDamage = 10;
    constexpr uint32_t ZoneDamage = 20;
    constexpr uint32_t VortexDamage = 25;
    constexpr uint32_t FloorDamage = 40;
    constexpr uint32_t FloorBase = 20;
    constexpr uint32_t FloorPerPillar = 20;
    constexpr uint32_t FloorLethalDamage = 100;
    constexpr uint32_t RainDamage = 10;
    constexpr uint32_t ShockDamage = 15;

    constexpr float OrbRadius = 1.2f;
    constexpr float OrbRange = 75.0f;
    constexpr float OrbLift = 1.5f;
    constexpr float OrbLiveShare = 0.04f;
    constexpr uint32_t OrbLingerMs = 500;
    constexpr uint32_t RingFirstMs = 10500;
    constexpr uint32_t RingEveryMs = 5000;
    constexpr uint32_t RingOrbs = 28;
    constexpr float RingSpeed = 9.0f;
    constexpr uint32_t RingDoubleChance = 2;
    constexpr uint32_t RingDoubleDelayMs = 900;
    constexpr uint32_t WaveBeforeAirMs = 4500;
    constexpr uint32_t WaveRings = 4;
    constexpr uint32_t WaveStepMs = 1000;
    constexpr uint32_t CarpetFirstMs = 22000;
    constexpr uint32_t CarpetEveryMs = 13000;
    constexpr uint32_t CarpetOrbs = 26;
    constexpr float CarpetMinSpeed = 6.0f;
    constexpr float CarpetMaxSpeed = 14.0f;
    constexpr uint32_t FanFirstMs = 13000;
    constexpr uint32_t FanEveryMs = 5000;
    constexpr uint32_t FanOrbs = 7;
    constexpr float FanSpeed = 13.0f;
    constexpr float FanSpread = 0.5f;
    constexpr uint32_t SpiralFirstMs = 3500;
    constexpr uint32_t SpiralEveryMs = 16000;
    constexpr uint32_t SpiralTimeMs = 5000;
    constexpr uint32_t SpiralStepMs = 100;
    constexpr uint32_t SpiralArms = 2;
    constexpr float SpiralTurn = 0.09f;
    constexpr float SpiralSpeed = 12.0f;
    constexpr uint32_t SpiralArmTwoAfterMs = 2000;
    constexpr uint32_t SpiralCatchUpOrbs = 6;
    constexpr uint32_t QuietAfterCrashMs = 6000;
    constexpr uint32_t PillarFlashOrbs = 16;
    constexpr float PillarFlashReach = 20.0f;
    constexpr float PillarFlashSpeed = 3.0f;
    constexpr uint32_t PillarFlashLifeMs = 1400;
    constexpr float PillarFlashLift = 1.0f;

    constexpr uint32_t ZoneFirstMs = 17000;
    constexpr uint32_t ZoneEveryMs = 8000;
    constexpr uint32_t ZoneWarnMs = 1500;
    constexpr uint32_t ZoneFlashMs = 900;
    constexpr float ZoneRadius = 6.0f;
    constexpr float ZoneScale = 0.4f;
    constexpr uint32_t VortexFirstMs = 20000;
    constexpr uint32_t VortexEveryMs = 25000;
    constexpr uint32_t VortexTimeMs = 12000;
    constexpr uint32_t VortexLingerMs = 1500;
    constexpr float VortexRadius = 6.0f;
    constexpr float VortexUp = 8.0f;
    constexpr uint32_t VortexSoakMs = 200;
    constexpr float VortexScale = 3.0f;
    constexpr float VortexMinRadius = 15.0f;
    constexpr float VortexMaxRadius = 50.0f;

    constexpr uint32_t PillarFirstMs = 68500;
    constexpr uint32_t PillarDelayMs = 4000;
    constexpr uint32_t PillarEveryMs = 100000;
    constexpr uint32_t PillarTimeMs = 60000;
    constexpr uint32_t PillarHealth = 6000;
    constexpr uint32_t PillarMax = 4;
    constexpr float PillarMinRadius = 72.0f;
    constexpr float PillarMaxRadius = 78.0f;
    constexpr uint32_t PillarRingOrbs = 18;
    constexpr uint32_t PillarBody = 11686;
    constexpr float PillarScale = 2.0f;
    constexpr uint32_t PillarLookMs = 500;
    constexpr uint32_t PillarRemoveMs = 500;
    constexpr uint32_t PillarCrashRemoveMs = 400;
    constexpr uint32_t NoPillarAirMs = 8000;
    constexpr uint32_t FloorWarnMs = 7000;
    constexpr uint32_t FloorZonesBeforeMs = 3000;
    constexpr uint32_t FloorZoneLifeMs = 3500;
    constexpr std::array<std::pair<float, uint32_t>, 4> FloorRings = { { { 22.0f, 8 }, { 48.0f, 12 }, { 66.0f, 30 },
        { 84.0f, 38 } } };

    constexpr uint32_t BeamAfterCrashMs = 25000;
    constexpr uint32_t ShockEveryMs = 2500;
    constexpr uint32_t ShockWarnMs = 1200;
    constexpr uint32_t ShockHelperLingerMs = 2600;
    constexpr uint32_t ShockFlashLifeMs = 2400;
    constexpr float ShockSpeed = 14.0f;
    constexpr float ShockRadius = 35.0f;
    constexpr float ShockBand = 2.5f;
    constexpr uint32_t RainEveryMs = 1200;
    constexpr uint32_t RainWarnMs = 1500;
    constexpr uint32_t RainLingerMs = 1500;
    constexpr float RainRadius = 5.0f;
    constexpr float RainNear = 7.0f;

    constexpr uint32_t HolyEveryMs = 10000;
    constexpr uint32_t HolyJitterMs = 4000;
    constexpr uint32_t HolyLowEveryMs = 7000;
    constexpr uint32_t HolyLifeMs = 15000;
    constexpr int32_t HolyHeal = 13;
    constexpr float HolyRadius = 3.5f;
    constexpr int32_t HolyLow = 50;
    constexpr int32_t HolyFull = 85;
    constexpr float HolyNearMin = 12.0f;
    constexpr float HolyNearMax = 30.0f;
    constexpr float HolyEdgeMargin = 5.0f;
    constexpr float HolyFallbackMinRadius = 15.0f;
    constexpr float HolyFallbackMaxRadius = 55.0f;
    constexpr uint32_t HolyMax = 3;

    constexpr uint32_t EnergyEveryMs = 500;
    constexpr uint32_t EnergyAddPercent = 3;
    constexpr uint32_t DefaultMaxEnergy = 100;
    constexpr uint32_t FlyMs = 6000;
    constexpr uint32_t FlyCooldownMs = 15000;
    constexpr float BoostEndLift = 0.3f;
    constexpr uint32_t MusicAgainMs = 252000;
    constexpr int32_t FullMecha = 100;
    constexpr uint32_t ExplodedMechaRemoveMs = 1500;
    constexpr uint32_t WonBossRemoveMs = 3500;
    constexpr uint32_t TicketsPerWin = 500;

    enum class Phase : uint8_t
    {
        Arriving,
        Ready,
        Countdown,
        Playing,
        Done
    };

    enum class SpawnKind : uint8_t
    {
        Pillar,
        Vortex,
        Floor,
        Ring,
        Rain,
        Smash
    };

    inline float Planar(Point from, Point to)
    {
        return std::hypot(to.x - from.x, to.y - from.y);
    }

    constexpr float MoveRate(float distance, uint32_t ms)
    {
        return std::max(1.0f, distance / (float(ms) / 1000.0f) / BaseSpeed);
    }

    constexpr Point ArriveSpot(uint32_t slot, float back, uint32_t count)
    {
        float const offset = (float(slot) - float(std::max<uint32_t>(count, 1) + 1) / 2.0f) * ArriveGap;
        return { Centre.x + ArriveRadius + back, Centre.y + offset, Centre.z + ArriveLift };
    }

    constexpr Point ExitSpot = { Centre.x + ArriveRadius + ExitBack, Centre.y, Centre.z + 0.1f };
    constexpr Point RikkyRideEnd = { Centre.x + ArriveRadius + ExitBack - RikkyStop, Centre.y, Centre.z + 0.1f };
    constexpr Point StandSpot = { Centre.x - BossStandRadius, Centre.y, Centre.z + 0.1f };
    constexpr Point WaitSpot = { Centre.x - LobbyBossRadius, Centre.y, Centre.z + 0.1f };
    constexpr Point PortalSpot = { Centre.x - PortalRadius, Centre.y, Centre.z + PortalLift };
    constexpr Point BeamOrigin = { PortalSpot.x + BoltFront, Centre.y, Centre.z + PortalLift };
    constexpr Point LandStart = { PortalSpot.x - LandBack, Centre.y, Centre.z + LandFrom };
    constexpr Point ReturnSpot = { Centre.x + StartRadius, Centre.y, Centre.z + 0.5f };

    constexpr Point BeamPoint(std::size_t index)
    {
        return { BeamOrigin.x, Centre.y + BeamPoints[index].first, Centre.z + BeamPoints[index].second };
    }

    constexpr Point StrikePoint(std::size_t spot, uint32_t twin)
    {
        return { PortalSpot.x + BoltFront + float(twin), Centre.y + StrikeLaterals[spot] + 2.0f * float(twin),
            Centre.z + 0.1f };
    }

    constexpr float StrikeScale(uint32_t twin)
    {
        return twin == 0 ? BoltScale : BoltScale * BoltTwinScale;
    }

    constexpr std::size_t OppositeStrikeSpot(std::size_t spot)
    {
        std::size_t const count = StrikeLaterals.size();
        return (spot + count / 2) % count;
    }

    inline float LandRate()
    {
        float const across = Planar(LandStart, WaitSpot);
        return MoveRate(std::sqrt(across * across + LandFrom * LandFrom), LandMs);
    }

    constexpr bool Landed(float distance, float height, uint32_t elapsedMs)
    {
        return (distance <= LandedDistance && height <= LandedHeight) || elapsedMs >= LandLatestMs;
    }

    constexpr uint32_t SlideMoveMs(uint32_t ms)
    {
        return std::max(SlideMinMoveMs, ms - std::min(ms, SlideLeadMs));
    }

    constexpr bool SlideOver(float distance, uint32_t sinceStartMs, uint32_t ms)
    {
        return distance <= SlideArrivedDistance ||
            sinceStartMs + SlideWatchStepMs >= SlideWatchAfterMs + ms + SlideLateMs;
    }

    constexpr Point MechLanding(uint32_t slot, uint32_t count)
    {
        float const n = float(std::max<uint32_t>(count, 1));
        float const x = Centre.x + ArriveRadius - MechAhead - (slot % 2 == 0 ? MechRow : 0.0f);
        float const y = Centre.y + (float(slot) - (n + 1.0f) / 2.0f) * MechGap;
        return { x, y, Centre.z + 0.2f };
    }

    constexpr Point MechDropStart(uint32_t slot, uint32_t count)
    {
        return { Centre.x + ArriveRadius + MechBehind, MechLanding(slot, count).y, Centre.z + MechDrop };
    }

    constexpr uint32_t MechDropDueMs(uint32_t index)
    {
        return index == 0 ? MechFirstMs : MechRestMs + (index - 1) * MechStepMs;
    }

    constexpr int32_t CountdownNumber(uint32_t elapsedMs)
    {
        return int32_t(CountdownSeconds) - int32_t(elapsedMs / 1000);
    }

    constexpr uint32_t Aimed(uint32_t ms, uint32_t count)
    {
        return ms * LivePilots / std::clamp<uint32_t>(count, 1, LivePilots);
    }

    constexpr uint32_t VortexCount(uint32_t count)
    {
        return std::max<uint32_t>(1, (count + 1) / 2);
    }

    constexpr uint32_t VortexIntervalMs(uint32_t count)
    {
        uint32_t const liveVortices = (LivePilots + 1) / 2;
        return VortexEveryMs * VortexCount(count) * LivePilots / (std::max<uint32_t>(count, 1) * liveVortices);
    }

    constexpr uint32_t PillarCount(uint32_t count)
    {
        return std::min(PillarMax, std::max<uint32_t>(count, 1) + 1);
    }

    constexpr uint32_t FloorTimeoutDamage(uint32_t pillarsLeft)
    {
        return std::min(FloorDamage + 20, FloorBase + FloorPerPillar * pillarsLeft);
    }

    constexpr uint32_t FloorHit(bool lethal, uint32_t floorDamage)
    {
        return lethal ? FloorLethalDamage : floorDamage;
    }

    constexpr float FloorZoneTurn(std::size_t ring, uint32_t index)
    {
        float const count = float(FloorRings[ring].second);
        if (ring == 0)
            return float(index) / count;
        if (ring == 1)
            return float(index + FloorRings[0].second) / count;
        return (float(index) + 0.5f) / count;
    }

    constexpr uint32_t BossMaxHealth(uint32_t players)
    {
        return BossHealthPerPlayer * std::max<uint32_t>(players, 1);
    }

    constexpr BossHealth RescaledBoss(uint32_t remainingPlayers, uint64_t damageByRemaining)
    {
        uint32_t const max = BossMaxHealth(remainingPlayers);
        uint32_t const current = damageByRemaining >= max ? 1 :
            std::max<uint32_t>(1, max - uint32_t(damageByRemaining));
        return { max, current };
    }

    constexpr uint32_t BossPercent(uint32_t health, uint32_t max)
    {
        return uint32_t(uint64_t(health) * 100 / std::max<uint32_t>(max, 1));
    }

    constexpr bool StartsEdgePhase(uint32_t percent)
    {
        return percent <= ShockAtPercent;
    }

    constexpr bool Shielded(bool boosting, float heightAboveFloor)
    {
        return boosting || heightAboveFloor > AirSafe;
    }

    constexpr int32_t MechaAfterHit(int32_t hp, uint32_t percent)
    {
        return hp - int32_t(percent);
    }

    constexpr uint32_t MechaHealth(uint32_t maxHealth, int32_t hp)
    {
        return std::max<uint32_t>(1, uint32_t(uint64_t(maxHealth) * uint32_t(std::max(hp, 0)) / 100));
    }

    constexpr bool WantsLightOrb(int32_t lowestHp, uint32_t orbsOnFloor)
    {
        return lowestHp < HolyFull && orbsOnFloor < HolyMax;
    }

    constexpr uint32_t LightOrbDelayMs(int32_t lowestHp, uint32_t jitterMs)
    {
        return lowestHp < HolyLow ? HolyLowEveryMs : HolyEveryMs + jitterMs;
    }

    constexpr bool PicksLightOrb(int32_t hp, float distance)
    {
        return hp < FullMecha && distance <= HolyRadius;
    }

    constexpr int32_t LightOrbHeal(int32_t hp)
    {
        return std::min(FullMecha, hp + HolyHeal);
    }

    constexpr uint32_t EnergyStep(uint32_t maxEnergy)
    {
        return std::max<uint32_t>(1, maxEnergy * EnergyAddPercent / 100);
    }

    constexpr uint32_t EnergyAfterStep(uint32_t energy, uint32_t maxEnergy)
    {
        return std::min(maxEnergy, energy + EnergyStep(maxEnergy));
    }

    constexpr uint32_t BoostSecondsLeft(uint32_t msLeft)
    {
        return (msLeft + 999) / 1000;
    }

    constexpr uint32_t OrbLifeMs(float lead, float speed)
    {
        return uint32_t((OrbRange - lead) / speed * 1000.0f);
    }

    constexpr uint32_t SpiralArmsAt(uint32_t sinceSpiralStartMs)
    {
        return sinceSpiralStartMs >= SpiralArmTwoAfterMs ? SpiralArms : 1;
    }

    constexpr float FanAngle(float aim, uint32_t index)
    {
        return aim + FanSpread * (float(index) / float(FanOrbs - 1) - 0.5f) * 2.0f;
    }

    inline float SegmentDistance(Point point, Point from, Point to)
    {
        float const dx = to.x - from.x;
        float const dy = to.y - from.y;
        float const length = dx * dx + dy * dy;
        if (length < 0.0001f)
            return Planar(point, from);

        float const along = std::clamp(((point.x - from.x) * dx + (point.y - from.y) * dy) / length, 0.0f, 1.0f);
        return Planar(point, { from.x + along * dx, from.y + along * dy, 0.0f });
    }

    inline bool OrbHits(Point mecha, Point from, Point to)
    {
        return SegmentDistance(mecha, from, to) <= OrbRadius;
    }

    constexpr float ShockRingRadius(uint32_t sinceWarnMs)
    {
        return float(sinceWarnMs) / 1000.0f * ShockSpeed;
    }

    inline bool ShockRingHits(float distance, float radius)
    {
        return std::abs(distance - radius) <= ShockBand;
    }

    constexpr bool OutOfTent(float distanceFromCentre, float z)
    {
        return distanceFromCentre > TentRadius || z < Centre.z - TentFloorDrop;
    }

    constexpr bool GetsReward(bool won, bool rewarded)
    {
        return won && !rewarded;
    }

    inline std::string FormatClock(int32_t seconds)
    {
        int32_t const clamped = std::max(0, seconds);
        std::string result = std::to_string(clamped / 60) + ":";
        if (clamped % 60 < 10)
            result += "0";
        return result + std::to_string(clamped % 60);
    }
}

#endif
