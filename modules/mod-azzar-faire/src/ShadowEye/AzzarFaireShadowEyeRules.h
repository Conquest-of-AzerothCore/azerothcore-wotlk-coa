#ifndef AZZAR_FAIRE_SHADOW_EYE_RULES_H
#define AZZAR_FAIRE_SHADOW_EYE_RULES_H

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <numbers>
#include <optional>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace AzzarFaire::ShadowEye
{
    struct Point
    {
        float x;
        float y;
        float z;
    };

    struct Spot
    {
        float x;
        float y;
        float z;
        float o;
    };

    constexpr float Pi = std::numbers::pi_v<float>;
    constexpr float TwoPi = 2.0f * Pi;

    constexpr uint32_t MapId = 960;
    constexpr Point Centre = { 5961.1f, -5232.8f, 10.0f };
    constexpr float FloorRadius = 54.0f;
    constexpr float CentreFree = 24.0f;
    constexpr float OutOfTentRadius = 110.0f;
    constexpr float OutOfTentDrop = 15.0f;
    constexpr uint32_t FaireMap = 909;
    constexpr Spot FaireSpot = { -1795.9f, -11999.1f, 61.7f, 0.0f };

    constexpr uint32_t MaxPlayers = 5;
    constexpr float JoinRange = 40.0f;
    constexpr uint32_t PendingTimeoutMs = 90000;
    constexpr uint32_t TickMs = 250;

    constexpr uint32_t GameSeconds = 300;
    constexpr uint32_t ArriveWaitMs = 3000;
    constexpr uint32_t ArriveMaxMs = 30000;
    constexpr uint32_t CountdownSeconds = 5;
    constexpr uint32_t Rounds = 7;
    constexpr uint32_t LobbyAutoMs = 20000;
    constexpr uint32_t LobbyIdleMs = 300000;
    constexpr uint32_t RoundGapMs = 13500;
    constexpr uint32_t EndOverMs = 2500;
    constexpr uint32_t EndScoresMs = 8500;
    constexpr uint32_t FinalCloseMs = 5000;
    constexpr uint32_t SendHomeDelayMs = 600;
    constexpr float ArenaSweepRange = 170.0f;

    constexpr uint32_t StartBusyMs = 4000;
    constexpr uint32_t StartSwirlMs = 250;
    constexpr uint32_t StartTeleportMs = 1000;
    constexpr uint32_t StartBoardMs = 1600;
    constexpr uint32_t OutOfTentBusyMs = 2500;
    constexpr uint32_t OutOfTentBoardMs = 800;
    constexpr uint32_t ReboardBusyMs = 3000;

    constexpr float ArriveRadius = 38.0f;
    constexpr float ArriveAngle = -Pi / 2.0f;
    constexpr float SlotStep = 0.08f;
    constexpr float StartRadius = 44.0f;
    constexpr float SnaggRadius = 31.0f;
    constexpr float PortalRadius = 49.0f;
    constexpr float PortalAngle = -0.5f;
    constexpr float SpotLift = 0.5f;
    constexpr float StandLift = 0.3f;

    constexpr float DwarfSpeedRate = 1.3f;
    constexpr float DwarfLift = 0.2f;
    constexpr uint32_t LifeMs = 60 * 60000;

    constexpr uint32_t CrystalCap = 50;
    constexpr float CrystalReach = 1.5f;
    constexpr uint32_t BigChance = 6;
    constexpr float CrystalGap = 5.0f;
    constexpr float StartClearance = 5.0f;
    constexpr int32_t CrystalCountAt = 2;
    constexpr uint32_t CrystalStart = 10;
    constexpr uint32_t CrystalEveryMs = 400;
    constexpr uint32_t CrystalTries = 6;
    constexpr float CrystalRadiusMin = CentreFree + 2.0f;
    constexpr float CrystalRadiusMax = FloorRadius - 2.0f;
    constexpr float FallHeight = 22.0f;
    constexpr float FallSpeed = 14.0f;
    constexpr float CrystalLift = 1.2f;
    constexpr uint32_t CrystalDisplay = 141855;
    constexpr uint32_t CrystalHideDisplay = 11686;
    constexpr uint32_t CrystalGoneMs = 400;
    constexpr uint32_t CrystalLifeMs = (GameSeconds + 120) * 1000;
    constexpr float BigCrystalScale = 2.0f;
    constexpr float HiddenCrystalScale = 0.01f;
    constexpr uint32_t BigWorth = 5;
    constexpr uint32_t SmallWorth = 1;
    constexpr uint32_t HaloKit = 21884;
    constexpr float HaloLift = -1.2f;
    constexpr uint32_t HaloAfterMs = 300;
    constexpr uint32_t HaloLifeMs = 6000;

    constexpr float ReviveReach = 4.0f;
    constexpr uint32_t ReviveWindowMs = 30000;
    constexpr uint32_t RevivesPerRound = 1;
    constexpr uint32_t SoloReviveMs = 3000;
    constexpr uint32_t AegisMs = 5000;
    constexpr uint32_t LateLineMs = 10000;
    constexpr uint32_t StunEmote = 64;

    constexpr uint32_t MarkFirstMs = 18000;
    constexpr uint32_t MarkEveryMs = 20000;
    constexpr uint32_t MarkMs = 15000;

    constexpr uint32_t ChaserEveryMs = 1300;
    constexpr uint32_t ChaserJitterMs = 300;
    constexpr float ChaserBehind = 5.0f;
    constexpr uint32_t ChaserChaseMs = 1200;
    constexpr float ChaserSpeed = 10.0f;
    constexpr uint32_t ChaserPoolMs = 6000;
    constexpr uint32_t ChaserLifeMs = ChaserChaseMs + ChaserPoolMs + 500;
    constexpr uint32_t ChaserThrowLeadMs = 600;
    constexpr uint32_t ChaserArmAfterMs = 300;
    constexpr uint32_t ChaserMoveMs = 250;
    constexpr float ChaserReach = 2.8f;
    constexpr float ChaserRadiusMin = CentreFree + 2.0f;
    constexpr float ChaserRadiusMax = FloorRadius;
    constexpr uint32_t LaunchCooldownMs = 2000;
    constexpr float ThrowHeight = 14.0f;
    constexpr uint32_t ThrowHelperLifeMs = 4000;
    constexpr float FloorLift = 0.1f;

    constexpr float EyeHeight = 12.0f;
    constexpr float EyeRoam = 5.0f;
    constexpr float EyeHeightLow = 11.0f;
    constexpr float EyeHeightHigh = 15.0f;
    constexpr float EyeSpeed = 2.5f;
    constexpr uint32_t EyeEveryMs = 2500;
    constexpr uint32_t EyeJitterMs = 1500;
    constexpr float EyeScale = 0.15f;
    constexpr uint32_t EyeFirstMoveMs = 800;

    constexpr float PitHeight = 12.0f;
    constexpr float SkirtScale = 16.0f;
    constexpr float SkirtLift = 0.2f;
    constexpr uint32_t SkirtCheckMs = 3000;

    constexpr float SkyLift = 0.6f;
    constexpr float SkyScale = 0.9f;
    constexpr float RimIn = 0.65f;
    constexpr uint32_t RimCloseMs = 45000;
    constexpr uint32_t RimHoldMs = 5000;
    constexpr uint32_t RimOpenMs = 10000;
    constexpr uint32_t RimRestMs = 10000;
    constexpr float RimScaleStep = 0.004f;

    constexpr uint32_t WallTentacles = 14;
    constexpr float WallRadius = 60.0f;
    constexpr float WallScale = 1.0f;

    constexpr uint32_t TentacleEveryMs = 7000;
    constexpr uint32_t TentacleMinMs = 3500;
    constexpr uint32_t TentacleStepMs = 600;
    constexpr uint32_t TentacleArmMs = 1500;
    constexpr uint32_t TentacleLifeMs = 20000;
    constexpr float TentacleReach = 2.2f;
    constexpr uint32_t TentacleMax = 2;
    constexpr float TentacleSpread = 9.0f;
    constexpr float TentacleAheadMin = 11.0f;
    constexpr float TentacleAheadSpan = 7.0f;

    constexpr uint32_t ConeCount = 3;
    constexpr uint32_t ConeAfterMs = 2000;
    constexpr uint32_t ConeWarnMs = 2800;
    constexpr uint32_t ConeHitMs = 600;
    constexpr float ConeInner = 14.0f;
    constexpr float ConeLength = 62.0f;
    constexpr float ConeHalfAngle = 0.14f;
    constexpr float ConeApart = 0.9f;
    constexpr float ConeAim = 0.5f;
    constexpr uint32_t ConeTries = 12;
    constexpr float ConeLift = 0.2f;

    constexpr uint32_t VoidWaveEveryMs = 2600;
    constexpr uint32_t VoidWaveMinMs = 1500;
    constexpr uint32_t VoidWaveStepMs = 150;
    constexpr uint32_t VoidWaveJitterMs = 1400;
    constexpr float VoidWaveApart = 0.8f;
    constexpr uint32_t VoidWaveHoldMs = 600;
    constexpr uint32_t VoidWaveFirstMs = 10000;
    constexpr float VoidWaveSpeed = 3.0f;
    constexpr float VoidWaveFrom = 4.0f;
    constexpr float VoidWaveTo = 62.0f;
    constexpr float VoidWaveReach = 2.2f;
    constexpr uint32_t VoidWaveTries = 12;

    constexpr uint32_t Spokes = 3;
    constexpr uint32_t SpokeOrbs = 4;
    constexpr uint32_t SpokeOrbsMax = 6;
    constexpr float SpokeFirstRadius = 26.0f;
    constexpr float SpokeGap = 9.0f;
    constexpr float SpokeClear = 0.3f;
    constexpr float SpokeClearLoose = 0.15f;
    constexpr uint32_t SpokeStrictTries = 12;
    constexpr uint32_t SpokeTries = 30;
    constexpr float OrbSpeedMin = 1.5f;
    constexpr float OrbSpeedMax = 3.0f;
    constexpr uint32_t OrbLegMinMs = 4000;
    constexpr uint32_t OrbLegMaxMs = 8000;
    constexpr float OrbTurn = 1.6f;
    constexpr float OrbRadiusIn = 10.0f;
    constexpr float OrbRadiusOut = 60.0f;
    constexpr uint32_t OrbLegTries = 8;
    constexpr float OrbReach = 2.3f;
    constexpr uint32_t OrbLifeMs = GameSeconds * 1000 + 10000;
    constexpr uint32_t OrbFirstMoveMinMs = 700;
    constexpr uint32_t OrbFirstMoveMaxMs = 2200;
    constexpr uint32_t OrbArmMs = 800;
    constexpr uint32_t OrbMinNextMs = 1000;

    constexpr uint32_t AmbienceEveryMs = 2500;
    constexpr uint32_t AmbienceFirstMs = 1000;
    constexpr float AmbienceSourceLift = 8.0f;
    constexpr float AmbienceTargetLift = 0.3f;
    constexpr uint32_t AmbienceLifeMs = 5000;

    constexpr std::array<uint32_t, 11> TimerAt = { 180, 120, 60, 30, 10, 5, 4, 3, 2, 1, 0 };
    constexpr uint32_t TimerWindowMs = 1300;

    constexpr float WalkSpeedBase = 2.5f;
    constexpr float RunSpeedBase = 7.0f;

    constexpr uint32_t SparksVisit = 50;
    constexpr uint32_t AddictWindowMs = 30000;
    constexpr uint32_t AddictWorth = 75;
    constexpr uint32_t PurposeMs = 10000;
    constexpr uint32_t CrewRevives = 8;
    constexpr uint32_t PassingWindowMs = 10000;
    constexpr uint32_t OnlyScore = 888;

    constexpr uint32_t SnaggEntry = 371922;
    constexpr uint32_t DwarfEntry = 99735;
    constexpr uint32_t StillCrystalEntry = 379183;
    constexpr uint32_t StrikeEntry = 99564;
    constexpr uint32_t SkyEntry = 99524;
    constexpr uint32_t CreditEntry = 372024;
    constexpr uint32_t StillEyeEntry = 99560;
    constexpr uint32_t PitEntry = 99525;
    constexpr uint32_t TentacleEntry = 99526;
    constexpr uint32_t PoolEntry = 99527;
    constexpr uint32_t HoleEntry = 99528;
    constexpr uint32_t PortalEntry = 9997810;
    constexpr uint32_t MoverEntry = 99519;

    constexpr uint32_t SpellRide = 46598;
    constexpr uint32_t SpellStun = 255620;
    constexpr uint32_t SpellAutomove = 255634;
    constexpr uint32_t SpellZone = 255636;
    constexpr uint32_t SpellMeteor = 255637;
    constexpr uint32_t SpellSky = 255628;
    constexpr uint32_t SpellRim = 256005;
    constexpr uint32_t SpellScoreOne = 255647;
    constexpr uint32_t SpellScoreFive = 257231;
    constexpr uint32_t SpellReady = 257210;
    constexpr uint32_t SpellHit = 256025;
    constexpr uint32_t SpellVehicleStun = 257214;
    constexpr uint32_t SpellAegis = 257216;
    constexpr uint32_t SpellTrail = 257218;
    constexpr uint32_t SpellConsume = 257219;
    constexpr uint32_t SpellSkirt = 256827;
    constexpr uint32_t SpellLaunch = 33673;
    constexpr uint32_t SpellEye = 255657;
    constexpr uint32_t SpellTentacle = 255652;
    constexpr uint32_t SpellTentacleHit = 255631;
    constexpr uint32_t SpellAmbience = 257416;
    constexpr uint32_t SpellOrb = 256068;
    constexpr uint32_t SpellMark = 257524;
    constexpr uint32_t SpellPit = 255629;
    constexpr uint32_t SpellCone = 255632;
    constexpr uint32_t SpellVoidWave = 255633;
    constexpr uint32_t SpellBurst = 256022;

    constexpr uint32_t MusicId = 215023;
    constexpr uint32_t MusicStop = 0;
    constexpr uint32_t QuestBase = 1650228;
    constexpr uint32_t QuestDaily = 1650267;
    constexpr uint32_t TextGreet = 1200147;
    constexpr uint32_t TextMore = 1200148;
    constexpr uint32_t TextPortal = 1200245;
    constexpr uint32_t TicketItem = 558530;
    constexpr uint32_t WinCreditEntry = 379188;
    constexpr uint32_t ReviveCreditEntry = 379189;
    constexpr uint32_t CrystalCreditEntry = 379190;
    constexpr uint32_t Tickets = 500;

    constexpr uint32_t WorldStateChargesShown = 6000;
    constexpr uint32_t WorldStateCharges = 6001;
    constexpr uint32_t WorldStateTimeShown = 3564;
    constexpr uint32_t WorldStateMinutes = 3559;
    constexpr uint32_t WorldStateTens = 3560;
    constexpr uint32_t WorldStateOnes = 3561;
    constexpr uint32_t WorldStateCrystalsShown = 2579;
    constexpr uint32_t WorldStateCrystals = 1588;

    namespace Achievement
    {
        constexpr uint32_t Friends = 90284;
        constexpr uint32_t Stand = 90291;
        constexpr uint32_t NoTouch = 90292;
        constexpr uint32_t AllAlive = 90293;
        constexpr uint32_t Nobody = 90294;
        constexpr uint32_t Only = 90295;
        constexpr uint32_t Dodge = 90296;
        constexpr uint32_t Hand = 90297;
        constexpr uint32_t Sparks = 90300;
        constexpr uint32_t Crew = 90303;
        constexpr uint32_t Passing = 90305;
        constexpr uint32_t Addict = 90306;
        constexpr uint32_t Purpose = 90307;
    }

    constexpr std::array<uint32_t, 10> SweptEntries = { StillCrystalEntry, StrikeEntry, SkyEntry, StillEyeEntry,
        TentacleEntry, PoolEntry, HoleEntry, SnaggEntry, PortalEntry, MoverEntry };

    enum class State : uint8_t
    {
        Arriving,
        Lobby,
        Countdown,
        Playing,
        RoundEnd,
        Closing
    };

    enum class SpawnKind : uint8_t
    {
        Crystal,
        BigCrystal,
        Mark,
        Tentacle,
        VoidWave
    };

    struct Score
    {
        std::string name;
        uint32_t score;
    };

    struct Fate
    {
        bool down;
        bool out;
    };

    struct Tally
    {
        uint32_t standing;
        uint32_t down;
        uint32_t count;
    };

    struct Finisher
    {
        uint32_t hits;
        uint32_t score;
        bool down;
        bool out;
    };

    struct Pickup
    {
        uint32_t at;
        uint32_t worth;
    };

    inline float NormalizeAngle(float angle)
    {
        float const wrapped = std::fmod(angle, TwoPi);
        return wrapped < 0.0f ? wrapped + TwoPi : wrapped;
    }

    inline float AngleGap(float left, float right)
    {
        float const gap = std::fmod(std::abs(left - right), TwoPi);
        return gap > Pi ? TwoPi - gap : gap;
    }

    inline Point Polar(float radius, float angle, float z)
    {
        return { Centre.x + radius * std::cos(angle), Centre.y + radius * std::sin(angle), z };
    }

    inline float Planar(Point from, Point to)
    {
        return std::hypot(to.x - from.x, to.y - from.y);
    }

    inline float DistanceToPath(Point at, Point from, Point to)
    {
        float const dx = to.x - from.x;
        float const dy = to.y - from.y;
        float const squared = dx * dx + dy * dy;
        float const along = squared > 0.0f
            ? std::clamp(((at.x - from.x) * dx + (at.y - from.y) * dy) / squared, 0.0f, 1.0f) : 0.0f;
        return Planar(at, { from.x + along * dx, from.y + along * dy, at.z });
    }

    inline float RadiusOf(Point point)
    {
        return Planar(point, Centre);
    }

    inline float BearingOf(Point point)
    {
        return std::atan2(point.y - Centre.y, point.x - Centre.x);
    }

    inline Spot RingSpot(float radius, float angle)
    {
        Point const at = Polar(radius, angle, Centre.z + SpotLift);
        return { at.x, at.y, at.z, NormalizeAngle(angle + Pi) };
    }

    inline Spot ArrivalSpot(uint8_t slot)
    {
        return RingSpot(ArriveRadius, ArriveAngle + (float(slot) - 3.0f) * SlotStep);
    }

    inline Spot RecoverySpot()
    {
        return RingSpot(ArriveRadius, ArriveAngle);
    }

    inline Spot StartSpot(std::size_t index, std::size_t count)
    {
        return RingSpot(StartRadius, ArriveAngle + float(index) * TwoPi / float(std::max<std::size_t>(count, 1)));
    }

    inline bool ClearOfStart(Point at, Spot const& start)
    {
        return Planar(at, { start.x, start.y, start.z }) >= StartClearance;
    }

    inline Spot SnaggSpot()
    {
        Point const at = Polar(SnaggRadius, ArriveAngle, Centre.z + StandLift);
        return { at.x, at.y, at.z, NormalizeAngle(ArriveAngle) };
    }

    inline Spot PortalSpot()
    {
        float const angle = ArriveAngle + PortalAngle;
        Point const at = Polar(PortalRadius, angle, Centre.z + StandLift);
        return { at.x, at.y, at.z, NormalizeAngle(angle + Pi) };
    }

    inline Point ClampToRing(Point point, float radiusMin, float radiusMax)
    {
        float const radius = RadiusOf(point);
        if (radius <= 0.1f)
            return point;

        float const clamped = std::clamp(radius, radiusMin, radiusMax);
        return { Centre.x + (point.x - Centre.x) * clamped / radius, Centre.y + (point.y - Centre.y) * clamped / radius,
            point.z };
    }

    inline bool OutOfTent(Point point)
    {
        return RadiusOf(point) > OutOfTentRadius || point.z < Centre.z - OutOfTentDrop;
    }

    constexpr uint32_t CrystalReadyMs()
    {
        return uint32_t(FallHeight / FallSpeed * 1000.0f) + 300;
    }

    constexpr uint32_t CrystalWorth(bool big)
    {
        return big ? BigWorth : SmallWorth;
    }

    constexpr uint32_t Shortened(uint32_t start, uint32_t step, uint32_t minimum, uint32_t round)
    {
        int64_t const value = int64_t(start) - int64_t(step) * (int64_t(std::max<uint32_t>(round, 1)) - 1);
        return uint32_t(std::max<int64_t>(minimum, value));
    }

    constexpr uint32_t TentacleIntervalMs(uint32_t round)
    {
        return Shortened(TentacleEveryMs, TentacleStepMs, TentacleMinMs, round);
    }

    constexpr uint32_t VoidWaveIntervalMs(uint32_t round)
    {
        return Shortened(VoidWaveEveryMs, VoidWaveStepMs, VoidWaveMinMs, round);
    }

    constexpr uint32_t OrbsPerSpoke(uint32_t round)
    {
        return std::min(SpokeOrbsMax, SpokeOrbs + std::max<uint32_t>(round, 1) - 1);
    }

    constexpr uint32_t VoidWaveLifeMs()
    {
        return uint32_t((VoidWaveTo - VoidWaveFrom) / VoidWaveSpeed * 1000.0f) + VoidWaveHoldMs + 800;
    }

    constexpr float VoidWaveRadius(uint32_t msMoving)
    {
        return VoidWaveFrom + VoidWaveSpeed * float(msMoving) / 1000.0f;
    }

    constexpr float RimFraction(uint32_t msSinceGo)
    {
        uint32_t const phase = msSinceGo % (RimCloseMs + RimHoldMs + RimOpenMs + RimRestMs);
        if (phase < RimCloseMs)
            return float(phase) / float(RimCloseMs);
        if (phase < RimCloseMs + RimHoldMs)
            return 1.0f;
        if (phase < RimCloseMs + RimHoldMs + RimOpenMs)
            return 1.0f - float(phase - RimCloseMs - RimHoldMs) / float(RimOpenMs);
        return 0.0f;
    }

    constexpr float RimScale(uint32_t msSinceGo)
    {
        return SkyScale + (RimIn - SkyScale) * RimFraction(msSinceGo);
    }

    constexpr int32_t CountdownNumber(uint32_t msSinceCountdown)
    {
        return int32_t(CountdownSeconds) - int32_t(msSinceCountdown / 1000);
    }

    inline bool InCone(Point point, float angle)
    {
        float const radius = RadiusOf(point);
        return radius >= ConeInner && radius <= ConeLength && AngleGap(BearingOf(point), angle) <= ConeHalfAngle;
    }

    inline bool FarFromAll(float angle, std::span<float const> others, float apart)
    {
        return std::ranges::all_of(others, [angle, apart](float other) { return AngleGap(angle, other) >= apart; });
    }

    constexpr bool TimerDue(int64_t leftMs, uint32_t seconds)
    {
        return leftMs <= int64_t(seconds) * 1000 && leftMs > int64_t(seconds) * 1000 - int64_t(TimerWindowMs);
    }

    inline std::string TimerLine(uint32_t seconds)
    {
        std::string const line = seconds >= 60
            ? std::to_string(seconds / 60) + " minute" + (seconds >= 120 ? "s" : "") + " remaining!"
            : std::to_string(seconds) + "s remaining!";
        return "|cffffa040[TIMER]|r " + line;
    }

    inline std::string FormatClock(int32_t seconds)
    {
        int32_t const clamped = std::max(0, seconds);
        std::string result = std::to_string(clamped / 60) + ":";
        if (clamped % 60 < 10)
            result += "0";
        return result + std::to_string(clamped % 60);
    }

    constexpr uint32_t HudSecondsLeft(int64_t leftMs)
    {
        return leftMs <= 0 ? 0 : uint32_t((leftMs + 999) / 1000);
    }

    constexpr bool ShowCharges(uint32_t round, uint32_t count)
    {
        return round >= 2 || count <= 1;
    }

    constexpr bool ArrivalDone(bool everyoneIn, uint32_t msSinceArrival)
    {
        return (everyoneIn && msSinceArrival >= ArriveWaitMs) || msSinceArrival >= ArriveMaxMs;
    }

    constexpr bool LobbyCanStart(uint32_t present, bool everyoneReady, uint32_t round, uint32_t msInLobby)
    {
        return present > 0 && (everyoneReady || (round > 1 && msInLobby >= LobbyAutoMs));
    }

    inline Tally TallyOf(std::span<Fate const> members)
    {
        Tally tally = { 0, 0, uint32_t(members.size()) };
        for (Fate const& member : members)
        {
            if (member.down)
                ++tally.down;
            else if (!member.out)
                ++tally.standing;
        }
        return tally;
    }

    inline std::optional<bool> RoundOutcome(bool timeUp, Tally const& tally, uint32_t revives)
    {
        if (timeUp)
            return tally.standing > 0;
        if (tally.standing == 0 && !(tally.count <= 1 && tally.down > 0 && revives > 0))
            return false;
        return std::nullopt;
    }

    constexpr bool IsSolo(uint32_t count)
    {
        return count <= 1;
    }

    constexpr bool SoloReviveDue(uint32_t now, uint32_t downAt, uint32_t revives)
    {
        return revives > 0 && now > downAt + SoloReviveMs;
    }

    constexpr bool ReviveWindowOver(uint32_t now, uint32_t downAt)
    {
        return now > downAt + ReviveWindowMs;
    }

    constexpr bool LateLineDue(uint32_t now, uint32_t downAt)
    {
        return now > downAt + LateLineMs;
    }

    inline uint32_t TeamTotal(std::span<uint32_t const> scores)
    {
        uint32_t total = 0;
        for (uint32_t score : scores)
            total += score;
        return total;
    }

    inline uint32_t RecentWorth(std::vector<Pickup>& pickups, uint32_t now)
    {
        std::erase_if(pickups, [now](Pickup const& pickup) { return now - pickup.at > AddictWindowMs; });
        uint32_t sum = 0;
        for (Pickup const& pickup : pickups)
            sum += pickup.worth;
        return sum;
    }

    constexpr bool EarnsSparks(uint32_t visitWorth)
    {
        return visitWorth >= SparksVisit;
    }

    constexpr bool EarnsAddict(uint32_t recentWorth)
    {
        return recentWorth >= AddictWorth;
    }

    constexpr bool EarnsPurpose(uint32_t msSinceGo)
    {
        return msSinceGo <= PurposeMs;
    }

    constexpr bool EarnsCrew(uint32_t revived)
    {
        return revived >= CrewRevives;
    }

    inline bool EarnsPassing(std::span<uint32_t const> reviveTimes)
    {
        std::size_t const count = reviveTimes.size();
        return count >= 3 && reviveTimes[count - 1] - reviveTimes[count - 3] <= PassingWindowMs;
    }

    inline std::vector<uint32_t> WinAchievements(Finisher const& self, uint32_t count, bool allAlive, uint32_t standing)
    {
        if (self.down || self.out)
            return {};

        std::vector<uint32_t> earned = { Achievement::Stand, Achievement::NoTouch };
        if (self.hits == 0 && self.score == 0)
            earned.push_back(Achievement::Dodge);
        if (count >= 2 && allAlive)
        {
            earned.push_back(Achievement::AllAlive);
            earned.push_back(Achievement::Nobody);
        }
        if (count >= 2 && standing == 1 && self.score >= OnlyScore)
            earned.push_back(Achievement::Only);
        return earned;
    }

    inline std::vector<Score> RankScores(std::vector<Score> scores)
    {
        std::stable_sort(scores.begin(), scores.end(), [](Score const& left, Score const& right)
        {
            return left.score > right.score;
        });
        return scores;
    }

    inline std::string ScoreLine(std::size_t rank, Score const& entry)
    {
        return "#" + std::to_string(rank) + " " + entry.name + " - " + std::to_string(entry.score) + " pts";
    }
}

#endif
