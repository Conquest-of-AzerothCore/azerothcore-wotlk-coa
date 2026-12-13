#ifndef AZZAR_FAIRE_WONKA_WONKA_RULES_H
#define AZZAR_FAIRE_WONKA_WONKA_RULES_H

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <numbers>
#include <optional>
#include <string>
#include <vector>

namespace AzzarFaire::WonkaWonka
{
    struct Point
    {
        float x;
        float y;
        float z;
    };

    struct Offset
    {
        float north;
        float west;
    };

    struct Colour
    {
        char const* name;
        uint32_t mount;
        uint32_t aura;
        uint32_t achievement;
    };

    constexpr float Pi = std::numbers::pi_v<float>;

    constexpr uint32_t MapId = 960;
    constexpr Point Centre = { 5600.99f, -5597.58f, 17.12f };
    constexpr float CentreRadius = 14.0f;
    constexpr Offset Arrive = { 52.0f, 0.0f };
    constexpr Offset PortalSpot = { 55.0f, -5.0f };
    constexpr float ArriveSpacing = 2.5f;
    constexpr float RoadZ = 13.6f;
    constexpr float ArriveLift = 0.5f;
    constexpr float PortalLift = 0.1f;
    constexpr float OttoLift = 0.1f;
    constexpr uint32_t MaxPlayers = 5;
    constexpr float JoinRange = 40.0f;
    constexpr uint32_t GameSeconds = 480;
    constexpr uint32_t ArriveWaitMs = 3000;
    constexpr uint32_t ArriveMaxMs = 30000;
    constexpr uint32_t CountdownSeconds = 10;
    constexpr uint32_t ReadyMaxMs = 300000;
    constexpr uint32_t ReadyLaterMs = 120000;
    constexpr uint32_t AbsentMs = 15000;
    constexpr uint32_t PendingTimeoutMs = 90000;
    constexpr uint32_t ShockMs = 3000;
    constexpr uint32_t StormFirstMs = 18000;
    constexpr uint32_t FirstBoltMs = 2000;
    constexpr uint32_t BoltEveryMs = 4000;
    constexpr uint32_t BoltWarnMs = 2000;
    constexpr uint32_t BoltMarkerExtraMs = 1500;
    constexpr float BoltRadius = 4.0f;
    constexpr float BoltNear = 4.0f;
    constexpr float BoltFar = 14.0f;
    constexpr float StormHeight = 25.0f;
    constexpr uint32_t ThunderEveryMs = 20000;
    constexpr uint32_t HydraFirstMs = 48000;
    constexpr uint32_t Hydras = 5;
    constexpr float HydraScale = 2.0f;
    constexpr float HydraSpeed = 1.2f;
    constexpr uint32_t HydraWarnMs = 2500;
    constexpr float HydraReach = 7.0f;
    constexpr uint32_t HydraResendMs = 8000;
    constexpr uint32_t Plants = 8;
    constexpr float PlantRadius = 6.0f;
    constexpr uint32_t PlantUpMs = 6000;
    constexpr uint32_t PlantRearmMs = 30000;
    constexpr uint32_t PlantEats = 2;
    constexpr uint32_t PlantHoldMs = 2000;
    constexpr float PlantRMin = 30.0f;
    constexpr float PlantRMax = 100.0f;
    constexpr float BombSpeed = 1.5f;
    constexpr float BombHopMin = 25.0f;
    constexpr float BombHopMax = 60.0f;
    constexpr float BombLegMin = 9.0f;
    constexpr uint32_t BombLegMs = 4000;
    constexpr float BombKeepOut = 20.0f;
    constexpr float BombHopRMin = 22.0f;
    constexpr float BombHopRMax = 165.0f;
    constexpr float BombArrived = 3.0f;
    constexpr uint32_t Bombs = 12;
    constexpr uint32_t BombEveryMs = 1000;
    constexpr uint32_t BombBackMs = 8000;
    constexpr uint32_t BombArmMs = 3000;
    constexpr float BombTouch = 3.0f;
    constexpr float BombBlast = 6.0f;
    constexpr float BombRMin = 30.0f;
    constexpr float BombRMax = 110.0f;
    constexpr uint32_t BombPushMs = 4000;
    constexpr uint32_t BombDespawnMs = 500;
    constexpr float GmBombOffset = 12.0f;
    constexpr uint32_t Eggs = 6;
    constexpr uint32_t EggEveryMs = 4000;
    constexpr float EggRMin = 25.0f;
    constexpr float EggRMax = 110.0f;
    constexpr float EggRadius = 3.0f;
    constexpr float EggLift = 0.2f;
    constexpr uint32_t GrenadeStealPercent = 50;
    constexpr float GrenadeBlast = 15.0f;
    constexpr uint32_t GrenadeHoldMs = 1500;
    constexpr uint32_t GrenadeMarkerMs = 2500;
    constexpr uint32_t GmGrenades = 3;
    constexpr uint32_t Wonkas = 40;
    constexpr uint32_t WonkaRestock = 3;
    constexpr float SpawnRMin = 35.0f;
    constexpr float SpawnRMax = 150.0f;
    constexpr float SpawnZMax = 22.0f;
    constexpr uint32_t SpawnTries = 8;
    constexpr uint32_t HopTries = 6;
    constexpr uint32_t LegTries = 4;
    constexpr float FallbackSpawnRadius = 40.0f;
    constexpr float FallbackRingMin = 30.0f;
    constexpr float FallbackRingMax = 45.0f;
    constexpr float FallbackZ = 14.5f;
    constexpr float WonkaLift = 0.3f;
    constexpr float FeedRadius = 8.0f;
    constexpr uint32_t FeedMax = 3;
    constexpr float Leash = 70.0f;
    constexpr float BlastRadius = 15.0f;
    constexpr float MountSpeed = 2.5f;
    constexpr float SprintSpeed = 3.5f;
    constexpr float WonkaSpeed = 1.5f;
    constexpr float FollowFactor = 1.15f;
    constexpr float BlastBack = 12.0f;
    constexpr float BlastUp = 7.0f;
    constexpr float LiftUp = 12.5f;
    constexpr float LiftBack = 6.0f;
    constexpr uint32_t LiftMs = 1400;
    constexpr uint32_t FireExtraMs = 400;
    constexpr float WonkaScale = 0.5f;
    constexpr float WanderRadius = 6.0f;
    constexpr float ScaredRadius = 15.0f;
    constexpr uint32_t Tickets = 300;
    constexpr uint32_t ResultMs = 16000;
    constexpr uint32_t PartyAfterMs = 5000;
    constexpr uint32_t FootAfterMs = 10000;
    constexpr uint32_t ConfettiAgainMs = 1200;
    constexpr uint32_t PodiumTeleportMs = 700;
    constexpr uint32_t PodiumRemountMs = 1900;
    constexpr float PodiumRadius = 5.0f;
    constexpr float PlatformRadius = 10.0f;
    constexpr float MountWaitRadius = 8.0f;
    constexpr float MountLift = 0.2f;
    constexpr uint32_t LowAtSeconds = 210;
    constexpr uint32_t MusicAgainMs = 178600;
    constexpr uint32_t BusyCountdownExtraMs = 3000;
    constexpr uint32_t BusyAfterGoMs = 3000;
    constexpr uint32_t ScoreDespawnMs = 1500;
    constexpr uint32_t EatenDespawnMs = 300;
    constexpr uint32_t MountDespawnMs = 300;
    constexpr uint32_t HudScoresEverySeconds = 15;
    constexpr uint32_t LifeMs = 30 * 60000;
    constexpr uint32_t TickMs = 500;
    constexpr uint32_t EmoteStubborn = 5;
    constexpr float JumpGravity = 19.29f;
    constexpr float BombStepFactor = 7.0f * 0.6f;
    constexpr float BombLegFactor = 2.2f;
    constexpr float BombAheadMin = 3.5f;
    constexpr float HydraThereMin = 4.0f;
    constexpr float SpeedTolerance = 0.02f;
    constexpr float FollowBase = 2.0f;
    constexpr float FollowStep = 0.6f;
    constexpr uint32_t FollowRows = 6;
    constexpr float FollowAngleStep = 1.3f;
    constexpr float FollowAngleWrap = 6.28f;
    constexpr float GroundMin = -100.0f;
    constexpr float GroundMax = 200.0f;

    constexpr uint32_t OttoEntry = 99730;
    constexpr uint32_t PortalEntry = 9997810;
    constexpr uint32_t WonkaEntry = 99749;
    constexpr uint32_t ControllerEntry = 99734;
    constexpr uint32_t StormEntry = 99755;
    constexpr uint32_t StormZoneEntry = 99756;
    constexpr uint32_t HydraEntry = 99757;
    constexpr uint32_t PlantEntry = 99754;
    constexpr uint32_t BombEntry = 99751;
    constexpr uint32_t EggEntry = 99752;

    constexpr uint32_t CreditMatch = 379182;
    constexpr uint32_t CreditWin = 379183;
    constexpr uint32_t CreditScored = 379184;
    constexpr uint32_t CreditEggOpened = 379185;
    constexpr uint32_t CreditThrown = 379186;
    constexpr uint32_t CreditStolen = 379187;

    constexpr uint32_t SpellRide = 46598;
    constexpr uint32_t SpellStun = 255620;
    constexpr uint32_t SpellBananaLanding = 255758;
    constexpr uint32_t SpellAirBlast = 256056;
    constexpr uint32_t SpellSprint = 257449;
    constexpr uint32_t SpellHappy = 255759;
    constexpr uint32_t SpellFollowing = 256057;
    constexpr uint32_t SpellScore = 256062;
    constexpr uint32_t SpellZone = 256046;
    constexpr uint32_t SpellReady = 257210;
    constexpr uint32_t SpellGrenade = 256058;
    constexpr uint32_t SpellGrenadeLanding = 256059;
    constexpr uint32_t SpellBombRing = 256052;
    constexpr uint32_t SpellEmerge = 256055;
    constexpr uint32_t SpellShock = 256060;
    constexpr uint32_t SpellBoltZone = 256061;
    constexpr uint32_t SpellConfetti = 256066;
    constexpr uint32_t SpellApplause = 256067;
    constexpr uint32_t SpellFuse = 256065;
    constexpr uint32_t SpellOnFire = 36301;
    constexpr uint32_t SpellOnFireChest = 34658;
    constexpr uint32_t SpellAvoidedHydra = 257221;
    constexpr uint32_t SpellAvoidedBolt = 257222;
    constexpr uint32_t SpellAvoidedBomb = 257223;

    constexpr uint32_t KitBoom = 163183;
    constexpr uint32_t KitBolt = 163329;
    constexpr uint32_t KitConfetti = 163339;
    constexpr uint32_t SoundHydra = 215018;
    constexpr uint32_t SoundThunder = 215020;
    constexpr uint32_t SoundLow = 8457;
    constexpr uint32_t SoundEnd = 25478;
    constexpr uint32_t Music = 215019;

    constexpr std::array<Colour, 5> Colours = { {
        { "Yellow", 99741, 256047, 90233 },
        { "Blue", 99745, 256048, 90234 },
        { "Purple", 99744, 256049, 90235 },
        { "Green", 99742, 256050, 90236 },
        { "Orange", 99743, 256051, 90237 },
    } };
    constexpr std::array<uint32_t, 4> WonkaLooks = { 137759, 137760, 137761, 137762 };

    constexpr uint32_t AchievementFirstMatch = 90211;
    constexpr uint32_t AchievementWinner = 90215;
    constexpr uint32_t AchievementSingle = 90224;
    constexpr uint32_t AchievementMama = 90225;
    constexpr uint32_t AchievementDominator = 90239;
    constexpr uint32_t AchievementNoHydra = 90219;
    constexpr uint32_t AchievementNoBolt = 90220;
    constexpr uint32_t AchievementNoBomb = 90221;
    constexpr uint32_t AchievementTakeThat = 90223;
    constexpr uint32_t MamaFollowers = 10;
    constexpr uint32_t DominatorScore = 50;

    constexpr uint32_t QuestBase = 1650232;
    constexpr uint32_t QuestDaily = 1650273;
    constexpr uint32_t TextGreet = 1200246;
    constexpr uint32_t TextMore = 1200247;
    constexpr uint32_t TextPortal = 1200245;
    constexpr uint32_t TextTent = 1200305;
    constexpr uint32_t TicketItem = 558530;

    constexpr uint32_t WorldStateTime = 3564;
    constexpr uint32_t WorldStateMinutes = 3559;
    constexpr uint32_t WorldStateTens = 3560;
    constexpr uint32_t WorldStateOnes = 3561;
    constexpr uint32_t WorldStateScores = 2577;
    constexpr std::array<uint32_t, 5> WorldStateColours = { 1583, 1584, 1585, 1586, 1587 };

    constexpr std::array<uint32_t, 5> SpokeBearings = { 0, 68, 142, 218, 290 };
    constexpr std::array<std::array<Offset, 15>, 5> Spokes = { {
        { { { 36.0f, 1.3f }, { 44.0f, -1.5f }, { 51.9f, -2.7f }, { 60.0f, -2.1f }, { 67.9f, -3.6f }, { 76.0f, 0.0f },
            { 84.0f, 0.0f }, { 92.0f, 1.6f }, { 100.0f, 0.0f }, { 108.0f, 0.0f }, { 116.0f, 0.0f }, { 124.0f, 0.0f },
            { 132.0f, 2.3f }, { 140.0f, 0.0f }, { 148.0f, -2.6f } } },
        { { { 11.1f, -34.2f }, { 15.0f, -41.3f }, { 17.8f, -48.9f }, { 23.4f, -55.2f }, { 26.6f, -62.6f },
            { 32.1f, -68.9f }, { 35.5f, -76.1f }, { 35.9f, -84.7f }, { 34.2f, -94.0f }, { 38.7f, -100.8f },
            { 41.6f, -108.3f }, { 46.5f, -115.0f }, { 49.4f, -122.4f }, { 54.7f, -128.9f }, { 60.2f, -135.2f } } },
        { { { -30.2f, -19.6f }, { -35.6f, -25.9f }, { -42.6f, -29.8f }, { -47.9f, -36.1f }, { -53.6f, -41.9f },
            { -59.9f, -46.8f }, { -66.2f, -51.7f }, { -72.5f, -56.6f }, { -79.9f, -60.2f }, { -83.9f, -68.0f },
            { -88.9f, -74.6f }, { -99.0f, -74.6f }, { -105.4f, -79.4f }, { -111.8f, -84.3f }, { -116.6f, -91.1f } } },
        { { { -26.3f, 24.6f }, { -34.2f, 27.7f }, { -41.0f, 32.0f }, { -47.3f, 36.9f }, { -52.8f, 42.8f },
            { -59.1f, 47.8f }, { -65.3f, 52.9f }, { -71.5f, 57.9f }, { -77.7f, 62.9f }, { -85.1f, 66.5f },
            { -92.6f, 69.8f }, { -99.0f, 74.6f }, { -104.0f, 81.3f }, { -110.3f, 86.2f }, { -116.6f, 91.1f } } },
        { { { 9.3f, 34.8f }, { 13.6f, 41.8f }, { 18.6f, 48.5f }, { 21.5f, 56.0f }, { 23.3f, 63.9f }, { 24.7f, 71.9f },
            { 27.3f, 79.4f }, { 26.9f, 88.0f }, { 30.9f, 95.1f }, { 36.9f, 101.5f }, { 39.7f, 109.0f },
            { 44.4f, 115.8f }, { 49.4f, 122.4f }, { 50.2f, 130.7f }, { 55.4f, 137.2f } } },
    } };
    constexpr uint32_t RingStepDegrees = 3;
    constexpr std::array<uint16_t, 120> RingRadii = {
        142, 148, 154, 156, 158, 157, 156, 156, 156, 155, 154, 154, 154, 153, 152, 153, 154, 155, 156, 157,
        158, 154, 150, 154, 158, 159, 160, 160, 160, 158, 156, 157, 158, 158, 158, 158, 158, 159, 160, 160,
        159, 160, 160, 160, 160, 160, 160, 160, 160, 159, 158, 158, 158, 157, 156, 157, 158, 160, 162, 162,
        162, 160, 158, 158, 158, 158, 158, 158, 158, 159, 160, 160, 160, 160, 160, 160, 160, 160, 159, 160,
        160, 159, 158, 158, 158, 157, 156, 157, 158, 159, 160, 159, 158, 158, 158, 159, 160, 158, 156, 156,
        156, 157, 158, 157, 156, 156, 156, 157, 158, 158, 158, 157, 156, 156, 156, 156, 156, 156, 156, 149,
    };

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
        Storm,
        Hydras,
        Bomb
    };

    struct Standing
    {
        uint8_t slot;
        uint32_t score;
        bool present;
    };

    struct ClockDigits
    {
        uint32_t minutes;
        uint32_t tens;
        uint32_t ones;
    };

    struct Jump
    {
        float speedXY;
        float speedZ;
    };

    constexpr Point AtOffset(Offset offset)
    {
        return { Centre.x + offset.north, Centre.y + offset.west, Centre.z };
    }

    inline Point Polar(float radius, float angle, float z)
    {
        return { Centre.x + radius * std::cos(angle), Centre.y + radius * std::sin(angle), z };
    }

    inline float Planar(float ax, float ay, float bx, float by)
    {
        return std::hypot(ax - bx, ay - by);
    }

    inline std::vector<std::vector<Point>> BuildRoutes()
    {
        std::vector<std::vector<Point>> routes;
        std::size_t const count = Spokes.size();
        for (std::size_t k = 0; k < count; ++k)
        {
            std::size_t const next = (k + 1) % count;
            std::vector<Point> route;
            for (Offset const& offset : Spokes[k])
                route.push_back(AtOffset(offset));

            uint32_t const from = SpokeBearings[k];
            uint32_t to = SpokeBearings[next];
            if (to <= from)
                to += 360;
            for (uint32_t degrees = from / RingStepDegrees * RingStepDegrees + RingStepDegrees; degrees < to;
                degrees += RingStepDegrees)
            {
                float const radius = float(RingRadii[(degrees % 360) / RingStepDegrees]);
                float const radians = float(degrees) * Pi / 180.0f;
                route.push_back({ Centre.x + radius * std::cos(radians), Centre.y - radius * std::sin(radians),
                    Centre.z });
            }

            for (auto offset = Spokes[next].rbegin(); offset != Spokes[next].rend(); ++offset)
                route.push_back(AtOffset(*offset));
            routes.push_back(std::move(route));
        }
        return routes;
    }

    constexpr std::size_t HydraRouteFor(uint32_t hydra, std::size_t routes)
    {
        return hydra % routes;
    }

    constexpr int32_t HydraDirection(uint32_t oneBasedHydra)
    {
        return oneBasedHydra % 2 == 0 ? 1 : -1;
    }

    constexpr std::size_t HydraStartMin(std::size_t routeSize)
    {
        return routeSize / 3;
    }

    constexpr std::size_t HydraStartMax(std::size_t routeSize)
    {
        return routeSize - 3;
    }

    constexpr Point ArrivalSpot(uint32_t index, uint32_t count, float z)
    {
        float const across = (float(index) - float(count - 1) / 2.0f) * ArriveSpacing;
        return { Centre.x + Arrive.north, Centre.y + Arrive.west + across, z + ArriveLift };
    }

    constexpr float SlotAngle(uint8_t slot)
    {
        return float(slot - 1) * (2.0f * Pi / float(MaxPlayers));
    }

    constexpr float PodiumAngle(std::size_t rankIndex)
    {
        return float(rankIndex) * (2.0f * Pi / float(MaxPlayers));
    }

    constexpr Colour const& ColourOf(uint8_t slot)
    {
        return Colours[std::clamp<std::size_t>(slot, 1, Colours.size()) - 1];
    }

    constexpr uint32_t PodiumSize(uint32_t players)
    {
        if (players < 2)
            return 0;
        return std::max<uint32_t>(1, players * 3 / 5);
    }

    inline std::vector<Standing> RankForRoundEnd(std::vector<Standing> standings)
    {
        std::erase_if(standings, [](Standing const& standing) { return !standing.present; });
        std::stable_sort(standings.begin(), standings.end(), [](Standing const& a, Standing const& b)
        {
            return a.score != b.score ? a.score > b.score : a.slot < b.slot;
        });
        return standings;
    }

    constexpr bool IsWinner(std::size_t rankIndex, uint32_t podium, uint32_t score)
    {
        return rankIndex < podium && score > 0;
    }

    constexpr bool IsDominator(std::size_t rankIndex, uint32_t podium, uint32_t score)
    {
        return IsWinner(rankIndex, podium, score) && score >= DominatorScore;
    }

    constexpr bool EarnsSingle(uint32_t delivered)
    {
        return delivered == 1;
    }

    constexpr bool EarnsMama(uint32_t delivered)
    {
        return delivered >= MamaFollowers;
    }

    constexpr uint32_t WonkaNeed(uint32_t rollOneToFour)
    {
        return rollOneToFour == 1 ? 2 : 1;
    }

    constexpr bool Follows(uint32_t trust, uint32_t need)
    {
        return trust >= need;
    }

    constexpr bool GrenadeSteals(uint32_t rollOneToHundred)
    {
        return rollOneToHundred <= GrenadeStealPercent;
    }

    constexpr float FollowDistance(uint32_t alreadyFollowing)
    {
        return FollowBase + FollowStep * float(alreadyFollowing % FollowRows);
    }

    inline float FollowAngle(uint32_t alreadyFollowing)
    {
        return std::fmod(float(alreadyFollowing) * FollowAngleStep, FollowAngleWrap);
    }

    constexpr float MountRate(bool sprinting)
    {
        return sprinting ? SprintSpeed : MountSpeed;
    }

    constexpr float FollowerRate(bool sprinting)
    {
        return MountRate(sprinting) * FollowFactor;
    }

    constexpr bool NeedsSpeedFix(float have, float want)
    {
        return have - want > SpeedTolerance || want - have > SpeedTolerance;
    }

    constexpr Jump JumpFor(float back, float up)
    {
        float const air = 2.0f * up / JumpGravity;
        return { back / air, up };
    }

    constexpr float BombAhead(float speed)
    {
        return std::max(BombAheadMin, speed * BombStepFactor);
    }

    constexpr float BombLeg(float speed)
    {
        return std::max(BombLegMin, BombAhead(speed) * BombLegFactor);
    }

    constexpr float HydraThere(float speed)
    {
        return std::max(HydraThereMin, speed * BombStepFactor);
    }

    constexpr uint32_t ReadyTimeoutMs(uint32_t round)
    {
        return round > 1 ? ReadyLaterMs : ReadyMaxMs;
    }

    constexpr uint32_t FireMs()
    {
        return ShockMs + LiftMs + FireExtraMs;
    }

    constexpr bool IsValidGround(float z)
    {
        return z > GroundMin && z < GroundMax;
    }

    constexpr uint32_t CountdownNumber(uint32_t elapsedMs)
    {
        uint32_t const elapsed = elapsedMs / 1000;
        return elapsed >= CountdownSeconds ? 0 : CountdownSeconds - elapsed;
    }

    constexpr bool ShowsCountdown(uint32_t number)
    {
        return number > 0 && (number <= 5 || number == CountdownSeconds);
    }

    constexpr uint32_t SecondsLeft(int64_t leftMs)
    {
        return leftMs <= 0 ? 0 : uint32_t((leftMs + 999) / 1000);
    }

    constexpr ClockDigits Digits(uint32_t secondsLeft)
    {
        uint32_t const seconds = secondsLeft % 60;
        return { secondsLeft / 60, seconds / 10, seconds % 10 };
    }

    inline std::string FormatClock(uint32_t secondsLeft)
    {
        std::string const seconds = std::to_string(secondsLeft % 60);
        return std::to_string(secondsLeft / 60) + ":" + (seconds.size() < 2 ? "0" : "") + seconds;
    }

    inline std::optional<std::string> TimerLine(uint32_t secondsLeft)
    {
        if (secondsLeft == 180 || secondsLeft == 120)
            return std::to_string(secondsLeft / 60) + " minutes remaining!";
        if (secondsLeft == 60)
            return std::string("1 minute remaining!");
        if (secondsLeft <= 9)
            return std::to_string(secondsLeft) + "s remaining!";
        return std::nullopt;
    }

    constexpr char const* PlaceName(std::size_t rankIndex)
    {
        constexpr std::array<char const*, 3> Places = { "First", "Second", "Third" };
        return rankIndex < Places.size() ? Places[rankIndex] : nullptr;
    }
}

#endif
