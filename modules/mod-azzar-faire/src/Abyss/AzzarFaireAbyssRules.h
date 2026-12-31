#ifndef AZZAR_FAIRE_ABYSS_RULES_H
#define AZZAR_FAIRE_ABYSS_RULES_H

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <string>

namespace AzzarFaire::Abyss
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

    struct Style
    {
        uint32_t tile;
        uint32_t collision;
    };

    enum class State : uint8_t
    {
        Arriving,
        Lobby,
        Countdown,
        Playing,
        Ending
    };

    enum class TileState : uint8_t
    {
        Up,
        Cracked,
        Down
    };

    enum class HitResult : uint8_t
    {
        Ignored,
        Cracks,
        Drops
    };

    enum class PhaseKind : uint8_t
    {
        Meteor,
        Starfall,
        Orbs,
        Pursuit,
        Portals,
        Next
    };

    constexpr uint32_t MizzleEntry = 371920;
    constexpr uint32_t PortalEntry = 9997810;
    constexpr uint32_t SerpentEntry = 99764;
    constexpr uint32_t MarkEntry = 99775;
    constexpr uint32_t OrbEntry = 99778;
    constexpr uint32_t MatchCreditEntry = 379164;
    constexpr uint32_t WinCreditEntry = 379165;
    constexpr uint32_t JumpCreditEntry = 379166;
    constexpr uint32_t SprintCreditEntry = 379167;
    constexpr uint32_t CreditTwoEntry = 372022;
    constexpr std::array<Style, 4> Styles = { { { 99496, 2300104 }, { 99500, 2300105 }, { 99501, 2300106 },
        { 99502, 2300107 } } };
    constexpr std::array<uint32_t, 8> LeftoverEntries = { 99496, 99500, 99501, 99502, SerpentEntry, MarkEntry, OrbEntry,
        PortalEntry };

    constexpr uint32_t SpellVortex = 255586;
    constexpr uint32_t SpellArcanePush = 255587;
    constexpr uint32_t SpellPreGame = 255876;
    constexpr uint32_t SpellSprint = 257449;
    constexpr uint32_t SpellCrack = 255878;
    constexpr uint32_t SpellFall = 255877;
    constexpr uint32_t SpellHeart = 255879;
    constexpr uint32_t SpellMark = 257495;
    constexpr uint32_t SpellStar = 257508;
    constexpr uint32_t SpellOrb = 257509;
    constexpr uint32_t SpellPortalVisual = 257522;

    constexpr uint32_t WorldStateRemainingShown = 50089;
    constexpr uint32_t WorldStateRemaining = 50088;
    constexpr uint32_t WorldStateTimeShown = 50090;
    constexpr uint32_t WorldStateMinutes = 50091;
    constexpr uint32_t WorldStateTens = 50092;
    constexpr uint32_t WorldStateOnes = 50093;

    constexpr uint32_t AchievementWin = 90248;
    constexpr uint32_t AchievementUntouched = 90282;
    constexpr uint32_t AchievementLeapOfFaith = 90356;
    constexpr uint32_t QuestTwo = 1650265;
    constexpr uint32_t TextGreet = 9997143;
    constexpr uint32_t TextRules = 1200144;
    constexpr uint32_t TextPortal = 1200245;
    constexpr uint32_t ItemTicket = 558530;
    constexpr uint32_t TicketsWin = 500;
    constexpr uint32_t TicketsOut = 50;

    constexpr Point Center = { 780.6f, 800.0f, 101.0f };
    constexpr Spot Lobby = { 681.4f, 800.0f, 111.6f, 0.0f };
    constexpr float LobbySpread = 7.0f;
    constexpr Point PortalAt = { 676.4f, 830.0f, 111.3f };
    constexpr uint32_t FaireMap = 909;
    constexpr Spot FaireSpot = { -1721.5f, -12131.0f, 63.0f, 4.6f };

    constexpr uint32_t MaxPlayers = 40;
    constexpr float JoinRange = 40.0f;
    constexpr uint32_t TickMs = 250;
    constexpr uint32_t PendingTimeoutMs = 30000;
    constexpr uint32_t ArrivalSettleMs = 3000;
    constexpr uint32_t ArrivalTimeoutMs = 30000;
    constexpr uint32_t PreGameSeconds = 20;
    constexpr uint32_t CountdownSeconds = 10;
    constexpr uint32_t LobbyWaitSeconds = PreGameSeconds - CountdownSeconds;
    constexpr uint32_t LaunchMs = 6000;
    constexpr float LaunchLiftSpeed = 33.76f;
    constexpr float DiverScale = 0.8f;
    constexpr uint32_t GameSeconds = 360;
    constexpr uint32_t Lives = 3;
    constexpr uint32_t LeapOfFaithJumps = 50;
    constexpr int32_t Columns = 11;
    constexpr int32_t Rows = 8;
    constexpr float Pitch = 14.2f;
    constexpr float TileHalf = 7.3f;
    constexpr float FallDepth = 22.0f;
    constexpr uint32_t TileBackMs = 10000;
    constexpr uint32_t FallMs = 2000;
    constexpr uint32_t PursuitCollapseVisualMs = 750;
    constexpr uint32_t CollisionSeconds = 900;
    constexpr uint32_t MarkMs = 4000;
    constexpr float MarkScale = 0.75f;
    constexpr float MarkLift = 0.4f;
    constexpr uint32_t MarkExtraLifeMs = 1500;
    constexpr uint32_t Stars = 8;
    constexpr uint32_t StarsPerCycle = 3;
    constexpr uint32_t StarFirstMs = 3000;
    constexpr uint32_t StarGapMs = 350;
    constexpr uint32_t StrikeShotLeadMs = 700;
    constexpr uint32_t VolleyEveryMs = 8000;
    constexpr uint32_t MinOrbWave = 8;
    constexpr uint32_t MaxActiveOrbs = 24;
    constexpr uint32_t OrbFirstMs = 800;
    constexpr uint32_t OrbEveryMs = 3000;
    constexpr uint32_t OrbEveryMinMs = 1600;
    constexpr uint32_t OrbBurstDespawnMs = 400;
    constexpr uint32_t OrbExtraLifeMs = 1500;
    constexpr float OrbHeight = 1.5f;
    constexpr float OrbScale = 1.5f;
    constexpr float OrbSpeed = Pitch;
    constexpr float OrbContactRadius = OrbScale;
    constexpr uint32_t CycleSeconds = 150;
    constexpr uint32_t LossEligibilitySeconds = 150;
    constexpr std::array<PhaseKind, 6> Phases = { PhaseKind::Meteor, PhaseKind::Starfall, PhaseKind::Orbs,
        PhaseKind::Pursuit, PhaseKind::Portals, PhaseKind::Next };
    constexpr uint32_t SweepStepMs = 1500;
    constexpr uint32_t SweepFirstMs = 2500;
    constexpr uint32_t PathAhead = 6;
    constexpr uint32_t PathMax = 60;
    constexpr float PathTurn = 0.6f;
    constexpr float PathWave = 0.3f;
    constexpr float PathRise = 0.25f;
    constexpr float PathRiseMax = 8.0f;
    constexpr uint32_t PathSafeAhead = 4;
    constexpr uint32_t PortalTilesKept = 2;
    constexpr uint32_t ChaseStepMs = 2200;
    constexpr uint32_t ChaseMinMs = 1500;
    constexpr uint32_t ChaseFasterMs = 25;
    constexpr uint32_t RebuildAtSeconds = 30;
    constexpr float PortalRadius = 5.0f;
    constexpr float PortalHeightRange = 8.0f;
    constexpr float PortalMarkLift = 0.5f;
    constexpr uint32_t PortalExtraLifeMs = 3000;
    constexpr uint32_t ReturnSafeMs = 2500;
    constexpr float LandingLift = 1.2f;
    constexpr float SerpentRadius = 55.0f;
    constexpr float SerpentHeight = 30.0f;
    constexpr float SerpentSpeed = 9.0f;
    constexpr float SerpentSpeedRate = SerpentSpeed / 7.0f;
    constexpr uint32_t SerpentStepMs = 2000;
    constexpr float SerpentChaseHeight = 10.0f;
    constexpr uint32_t EndWaitMs = 12000;
    constexpr uint32_t LifeMs = 20 * 60000;
    constexpr float LeftoverRadius = 300.0f;
    constexpr uint32_t MeteorPlayerTileChance = 7;
    constexpr uint32_t StarPlayerTileChance = 1;
    constexpr uint32_t StarPlayerTileOutOf = 2;
    constexpr uint32_t OrbPlayerTileChance = 6;
    constexpr uint32_t ChanceOutOfTen = 10;
    constexpr uint32_t PatternCount = 4;
    constexpr uint32_t FirstGappedPattern = 2;
    constexpr uint32_t FxLifeMs = 12000;
    constexpr float FxDistance = 8.0f;
    constexpr float FxLift = 0.3f;

    inline std::string const Tag = "|cffb070ff[A.B.Y.S.S.]|r ";
    inline std::string const EntityName = "|cff40ff40Celestial Serpent|r";

    constexpr float Magnitude(float value)
    {
        return value < 0.0f ? -value : value;
    }

    constexpr Point TilePosition(int32_t row, int32_t column)
    {
        return { Center.x + (float(row) - float(Rows + 1) / 2.0f) * Pitch,
            Center.y + (float(column) - float(Columns + 1) / 2.0f) * Pitch, Center.z };
    }

    constexpr uint32_t TileDescentMs(int32_t row)
    {
        return FallMs / 2 + FallMs / 2 * uint32_t(std::clamp(row, 1, Rows)) / uint32_t(Rows);
    }

    inline float LaunchSpeed(Point tile, float x, float y, float z)
    {
        return std::hypot(tile.x - x, tile.y - y, tile.z + LandingLift - z) * 1000.0f / float(LaunchMs);
    }

    constexpr Point OrbOrigin(Point target, bool alongRow)
    {
        if (alongRow)
            target.y = TilePosition(1, target.y < Center.y ? Columns : 1).y;
        else
            target.x = TilePosition(target.x < Center.x ? Rows : 1, 1).x;
        target.z += OrbHeight;
        return target;
    }

    constexpr bool OrbContact(Point from, Point to, Point player)
    {
        float const dx = to.x - from.x;
        float const dy = to.y - from.y;
        float const dz = to.z - from.z;
        float const lengthSq = dx * dx + dy * dy + dz * dz;
        float const x = player.x - from.x;
        float const y = player.y - from.y;
        float const z = player.z + LandingLift - from.z;
        float const t = lengthSq > 0 ? std::clamp((x * dx + y * dy + z * dz) / lengthSq, 0.0f, 1.0f) : 0.0f;
        float const rx = x - t * dx;
        float const ry = y - t * dy;
        float const rz = z - t * dz;
        return rx * rx + ry * ry + rz * rz <= OrbContactRadius * OrbContactRadius;
    }

    constexpr bool PatternHasTile(uint32_t pattern, int32_t row, int32_t column)
    {
        switch (pattern)
        {
            case 2:
                return !((row == 3 || row == Rows - 2) && column >= 3 && column <= Columns - 2 &&
                    column != (Columns + 1) / 2);
            case 3:
                return !(column % 4 == 0 && row > 1 && row < Rows);
            case 4:
                return (row + 2 * column) % 5 != 0 || row == Rows;
            default:
                return true;
        }
    }

    constexpr Spot LobbySpot(uint8_t slot)
    {
        int32_t const index = std::max<int32_t>(slot, 1) - 1;
        return { Lobby.x - float(index % 3) * 3.0f, Lobby.y + float(index % 7 - 3) * (LobbySpread / 2.0f), Lobby.z,
            Lobby.o };
    }

    constexpr bool OnTile(Point tile, float x, float y, float z)
    {
        return Magnitude(x - tile.x) <= TileHalf && Magnitude(y - tile.y) <= TileHalf && z > tile.z - 3.0f &&
            z < tile.z + 10.0f;
    }

    constexpr bool BelowAbyss(float z)
    {
        return z < Center.z - FallDepth;
    }

    enum class SupportAction : uint8_t
    {
        None,
        StartFall,
        LoseLife
    };

    struct SupportLoss
    {
        bool watching = false;
        uint32_t resolveAt = 0;

        void Watch()
        {
            watching = true;
        }

        SupportAction Update(uint32_t now, bool supported, bool protectedOrAirborne)
        {
            if (!watching)
                return SupportAction::None;

            if (supported)
            {
                *this = {};
                return SupportAction::None;
            }

            if (protectedOrAirborne)
            {
                resolveAt = 0;
                return SupportAction::None;
            }

            if (!resolveAt)
            {
                resolveAt = now + FallMs;
                return SupportAction::StartFall;
            }

            if (now < resolveAt)
                return SupportAction::None;

            *this = {};
            return SupportAction::LoseLife;
        }
    };

    constexpr bool UsePathForRecovery(bool pursuing, bool portalsOpen)
    {
        return pursuing && !portalsOpen;
    }

    constexpr bool ImpactHits(Point tile, Point player, bool airborne, bool recovering)
    {
        return !airborne && !recovering && OnTile(tile, player.x, player.y, player.z);
    }

    constexpr HitResult Hit(TileState state, bool occupied)
    {
        if (state == TileState::Down)
            return HitResult::Ignored;
        return state == TileState::Cracked || occupied ? HitResult::Drops : HitResult::Cracks;
    }

    constexpr uint32_t StarCount(uint32_t cycle)
    {
        return Stars + StarsPerCycle * (std::max<uint32_t>(cycle, 1) - 1);
    }

    constexpr uint32_t OrbWaveSize(uint32_t occupiedTiles, uint32_t cycle, uint32_t active)
    {
        if (active >= MaxActiveOrbs)
            return 0;
        return std::min(MaxActiveOrbs - active, std::clamp(occupiedTiles, MinOrbWave, StarCount(cycle)));
    }

    constexpr uint32_t StarDelayMs(uint32_t index)
    {
        return StarFirstMs + index * StarGapMs;
    }

    constexpr uint32_t PhaseOffsetSeconds(PhaseKind kind, uint32_t cycle = 1)
    {
        switch (kind)
        {
            case PhaseKind::Meteor:
                return 10;
            case PhaseKind::Starfall:
                return 16;
            case PhaseKind::Orbs:
                return 22;
            case PhaseKind::Pursuit:
                if (cycle == 1)
                    return 56;
                return cycle == 2 ? 53 : 46;
            case PhaseKind::Portals:
                return 130;
            default:
                return CycleSeconds;
        }
    }

    constexpr uint32_t PortalWindowMs()
    {
        return (CycleSeconds - PhaseOffsetSeconds(PhaseKind::Portals)) * 1000;
    }

    constexpr uint32_t PortalMarkLifeMs()
    {
        return PortalWindowMs() + PortalExtraLifeMs;
    }

    constexpr uint32_t NextOrbDelayMs(uint32_t msLeft)
    {
        float const left = std::min(1.0f, float(msLeft) / float(GameSeconds * 1000));
        return OrbEveryMinMs + uint32_t(float(OrbEveryMs - OrbEveryMinMs) * left);
    }

    constexpr uint32_t NextChaseStepMs(uint32_t step)
    {
        return std::max(ChaseMinMs, step > ChaseFasterMs ? step - ChaseFasterMs : 0);
    }

    inline Point NextPathPoint(Point previous, uint32_t index)
    {
        float const turn = PathTurn * std::sin(float(index) * PathWave);
        return { previous.x + Pitch * std::cos(turn), previous.y + Pitch * std::sin(turn),
            std::min(Center.z + PathRiseMax, previous.z + PathRise) };
    }

    constexpr Point PathStart()
    {
        return TilePosition(Rows, (Columns + 1) / 2);
    }

    constexpr uint32_t PathLength(uint32_t current, uint32_t leading, uint32_t dropped)
    {
        return std::max(current, std::min(std::max(leading, dropped) + PathAhead, PathMax));
    }

    constexpr uint32_t PathTilesKept(bool portalsOpen)
    {
        return portalsOpen ? PortalTilesKept : 0;
    }

    constexpr uint32_t SafePathStart(uint32_t length, uint32_t dropped)
    {
        return std::min(length, dropped + PathSafeAhead);
    }

    constexpr bool InPortal(Point portal, float x, float y, float z)
    {
        float const dx = x - portal.x;
        float const dy = y - portal.y;
        return dx * dx + dy * dy <= PortalRadius * PortalRadius && Magnitude(z - portal.z) < PortalHeightRange;
    }

    constexpr float SerpentOrbitStep()
    {
        return 2.0f * SerpentSpeed / SerpentRadius;
    }

    constexpr int32_t CountdownNumber(uint32_t elapsedMs)
    {
        return int32_t(CountdownSeconds) - int32_t(elapsedMs / 1000);
    }

    constexpr uint32_t SecondsLeft(uint32_t msLeft)
    {
        return (msLeft + 999) / 1000;
    }

    struct Clock
    {
        uint32_t minutes;
        uint32_t tens;
        uint32_t ones;
    };

    constexpr Clock HudClock(uint32_t seconds)
    {
        return { seconds / 60, seconds % 60 / 10, seconds % 10 };
    }

    struct Standing
    {
        bool present = false;
        bool out = false;
        uint32_t falls = 0;
        uint32_t playedMs = 0;
    };

    struct Reward
    {
        uint32_t tickets = 0;
        bool win = false;
        bool untouched = false;
        bool completed = false;
    };

    constexpr Reward RewardAtFinish(Standing standing)
    {
        if (!standing.present)
            return {};
        if (standing.out && standing.playedMs < LossEligibilitySeconds * 1000)
            return {};
        if (standing.out)
            return { TicketsOut, false, false, true };
        return { TicketsWin, true, standing.falls == 0, true };
    }

    constexpr bool StillPlaying(Standing standing)
    {
        return standing.present && !standing.out;
    }

    constexpr bool MatchOver(uint32_t now, uint32_t endAt, uint32_t stillPlaying)
    {
        return now >= endAt || stillPlaying == 0;
    }
}

#endif
