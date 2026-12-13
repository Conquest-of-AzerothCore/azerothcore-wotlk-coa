#ifndef ACORE_BATTLEGROUND_SEASON_DATA_H
#define ACORE_BATTLEGROUND_SEASON_DATA_H

#include "CtfBattlegroundData.h"
#include "Define.h"
#include "SharedDefines.h"
#include <functional>
#include <string>
#include <utility>
#include <vector>

namespace BattlegroundSeason
{
    struct Season
    {
        BattlegroundTypeId TypeId = BATTLEGROUND_TYPE_NONE;
        BattlegroundTypeId ReplacesTypeId = BATTLEGROUND_TYPE_NONE;
        uint16 GameEventId = 0;
        bool Enabled = true;
        bool InRandom = false;
    };

    using EventActive = std::function<bool(uint16)>;
    using CanHost = std::function<bool(BattlegroundTypeId)>;

    AC_GAME_API std::string ValidateSeason(Season const& season);
    AC_GAME_API std::string CheckSeason(Season const& season, std::function<bool(BattlegroundTypeId)> const& hasTemplate,
        std::function<bool(uint16)> const& eventExists, std::function<bool(Season const&)> const& classFits);
    AC_GAME_API void Load(std::function<bool(BattlegroundTypeId)> const& hasTemplate,
        std::function<bool(uint16)> const& eventExists, std::function<bool(Season const&)> const& classFits);
    AC_GAME_API std::vector<std::pair<Season, std::string>> Publish(std::vector<Season> const& rows,
        std::function<bool(BattlegroundTypeId)> const& hasTemplate, std::function<bool(uint16)> const& eventExists,
        std::function<bool(Season const&)> const& classFits);
    AC_GAME_API Season const* Find(BattlegroundTypeId seasonalTypeId);
    AC_GAME_API bool IsSeasonal(BattlegroundTypeId typeId);
    AC_GAME_API bool IsSeasonalRow(BattlegroundTypeId typeId);
    AC_GAME_API BattlegroundTypeId CreditType(BattlegroundTypeId typeId);
    AC_GAME_API BattlegroundTypeId ReplacementFor(BattlegroundTypeId typeId, EventActive const& active,
        CanHost const& canHost);
    AC_GAME_API bool SetEnabled(BattlegroundTypeId seasonalTypeId, bool enabled);
    AC_GAME_API bool SetInRandom(BattlegroundTypeId seasonalTypeId, bool inRandom);
    AC_GAME_API std::vector<Season> All();
    AC_GAME_API std::vector<Ctf::RandomCandidate> SeasonalPool(std::vector<Ctf::RandomCandidate> pool,
        std::function<BattlegroundTypeId(BattlegroundTypeId)> const& replacement);
    AC_GAME_API std::vector<Ctf::RandomCandidate> AllYearPool(std::vector<Ctf::RandomCandidate> pool,
        std::function<uint32(BattlegroundTypeId)> const& weight);
    AC_GAME_API uint32 AllYearWeight(uint8 templateMinLevel, uint8 templateWeight, uint32 bracketMinLevel,
        bool canHost);
    AC_GAME_API std::vector<Ctf::RandomCandidate> WithoutSeasonalTypes(std::vector<Ctf::RandomCandidate> candidates);
    AC_GAME_API void RegisterForTest(Season season);
    AC_GAME_API void ResetForTest();
}

#endif
