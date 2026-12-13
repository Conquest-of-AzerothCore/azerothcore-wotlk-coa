#ifndef ACORE_CTF_BATTLEGROUND_DATA_H
#define ACORE_CTF_BATTLEGROUND_DATA_H

#include "Define.h"
#include "Position.h"
#include "SharedDefines.h"
#include <array>
#include <functional>
#include <string>
#include <vector>

namespace Ctf
{
    enum class ObjectKind : uint8
    {
        Gate = 0,
        Buff = 1
    };

    struct ObjectSpawn
    {
        ObjectKind Kind;
        uint32 Entry;
        TeamId Team;
        Position Pos;
        std::array<float, 4> Rotation;
        uint16 DespawnAfterSeconds = 15;
    };

    struct MapData
    {
        BattlegroundTypeId TypeId = BATTLEGROUND_TYPE_NONE;
        uint32 MapId = 0;
        uint32 ZoneId = 0;
        bool Enabled = false;
        bool InRandom = false;
        uint8 RandomWeight = 1;
        std::array<Position, PVP_TEAMS_COUNT> FlagStands;
        float CaptureRadius = 0.0f;
        uint8 CapturesToWin = 3;
        uint32 FlagReturnAfterCaptureSeconds = 23;
        std::array<uint32, PVP_TEAMS_COUNT> RezGraveyards{};
        uint32 StartTextOneMinute = 0;
        uint32 StartTextHalfMinute = 0;
        std::vector<ObjectSpawn> Objects;
    };

    struct RandomCandidate
    {
        BattlegroundTypeId TypeId;
        uint32 Weight;
    };

    AC_GAME_API std::string ValidateMapData(MapData const& data);

    AC_GAME_API void Load();
    AC_GAME_API MapData const* Find(BattlegroundTypeId typeId);
    AC_GAME_API std::vector<MapData const*> All();
    AC_GAME_API bool IsCaptureTheFlagType(BattlegroundTypeId typeId);
    AC_GAME_API bool IsCaptureTheFlagMap(uint32 mapId);
    AC_GAME_API bool IsEnabled(BattlegroundTypeId typeId);
    AC_GAME_API void SetEnabled(BattlegroundTypeId typeId, bool enabled);
    AC_GAME_API bool InCaptureRange(Position const& carrier, Position const& stand, float radius);
    AC_GAME_API std::vector<RandomCandidate> RandomCandidates();
    AC_GAME_API BattlegroundTypeId PickWeighted(std::vector<RandomCandidate> const& candidates, uint32 roll);
    AC_GAME_API std::vector<BattlegroundTypeId> OrderWeighted(std::vector<RandomCandidate> pool,
        std::function<uint32(uint32 total)> const& roll);

    AC_GAME_API void RegisterForTest(MapData data);
    AC_GAME_API void ResetForTest();
}

#endif
