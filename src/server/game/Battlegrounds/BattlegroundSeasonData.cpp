#include "BattlegroundSeasonData.h"
#include "DatabaseEnv.h"
#include "Field.h"
#include "Log.h"
#include "QueryResult.h"
#include "StringFormat.h"
#include "Timer.h"
#include <algorithm>
#include <map>
#include <set>

namespace
{
    std::map<BattlegroundTypeId, BattlegroundSeason::Season> Seasons;
    std::set<BattlegroundTypeId> SeasonalRows;
}

std::string BattlegroundSeason::ValidateSeason(Season const& season)
{
    if (season.TypeId == BATTLEGROUND_TYPE_NONE)
        return "TypeId is required";

    if (season.ReplacesTypeId == BATTLEGROUND_TYPE_NONE)
        return "ReplacesTypeId is required";

    if (season.TypeId == season.ReplacesTypeId)
        return "a type cannot replace itself";

    if (IsSeasonal(season.ReplacesTypeId))
        return Acore::StringFormat("type {} is itself seasonal", uint32(season.ReplacesTypeId));

    if (!season.GameEventId)
        return "GameEventId is required";

    return "";
}

std::string BattlegroundSeason::CheckSeason(Season const& season,
    std::function<bool(BattlegroundTypeId)> const& hasTemplate, std::function<bool(uint16)> const& eventExists,
    std::function<bool(Season const&)> const& classFits)
{
    std::string error = ValidateSeason(season);
    if (!error.empty())
        return error;

    if (!hasTemplate(season.TypeId) || !hasTemplate(season.ReplacesTypeId))
        return "both types need a `battleground_template` row";

    if (!eventExists(season.GameEventId))
        return Acore::StringFormat("game event {} does not exist", season.GameEventId);

    if (!classFits(season))
        return Acore::StringFormat("type {} is not played by a class of type {}", uint32(season.TypeId),
            uint32(season.ReplacesTypeId));

    return "";
}

void BattlegroundSeason::Load(std::function<bool(BattlegroundTypeId)> const& hasTemplate,
    std::function<bool(uint16)> const& eventExists, std::function<bool(Season const&)> const& classFits)
{
    uint32 oldMSTime = getMSTime();
    Seasons.clear();

    QueryResult result = WorldDatabase.Query(
        "SELECT TypeId, ReplacesTypeId, GameEventId, Enabled, InRandom FROM coa_battleground_season");
    if (!result)
    {
        Publish({}, hasTemplate, eventExists, classFits);
        LOG_INFO("server.loading", ">> Loaded 0 battleground seasons. DB table `coa_battleground_season` is empty.");
        return;
    }

    std::vector<Season> rows;
    do
    {
        Field* fields = result->Fetch();
        rows.push_back({BattlegroundTypeId(fields[0].Get<uint32>()), BattlegroundTypeId(fields[1].Get<uint32>()),
            fields[2].Get<uint16>(), fields[3].Get<bool>(), fields[4].Get<bool>()});
    } while (result->NextRow());

    for (auto const& [season, error] : Publish(rows, hasTemplate, eventExists, classFits))
        LOG_ERROR("sql.sql", "Table `coa_battleground_season` row {} skipped: {}.", uint32(season.TypeId), error);

    LOG_INFO("server.loading", ">> Loaded {} battleground seasons in {} ms", Seasons.size(),
        GetMSTimeDiffToNow(oldMSTime));
}

std::vector<std::pair<BattlegroundSeason::Season, std::string>> BattlegroundSeason::Publish(
    std::vector<Season> const& rows, std::function<bool(BattlegroundTypeId)> const& hasTemplate,
    std::function<bool(uint16)> const& eventExists, std::function<bool(Season const&)> const& classFits)
{
    Seasons.clear();
    SeasonalRows.clear();
    for (Season const& row : rows)
        SeasonalRows.insert(row.TypeId);

    std::vector<std::pair<Season, std::string>> rejected;
    for (Season const& row : rows)
    {
        std::string error = SeasonalRows.contains(row.ReplacesTypeId)
            ? Acore::StringFormat("type {} is itself seasonal", uint32(row.ReplacesTypeId))
            : CheckSeason(row, hasTemplate, eventExists, classFits);
        if (!error.empty())
        {
            rejected.emplace_back(row, std::move(error));
            continue;
        }

        Seasons[row.TypeId] = row;
    }

    return rejected;
}

BattlegroundSeason::Season const* BattlegroundSeason::Find(BattlegroundTypeId seasonalTypeId)
{
    auto itr = Seasons.find(seasonalTypeId);
    return itr != Seasons.end() ? &itr->second : nullptr;
}

bool BattlegroundSeason::IsSeasonal(BattlegroundTypeId typeId)
{
    return Find(typeId) != nullptr;
}

bool BattlegroundSeason::IsSeasonalRow(BattlegroundTypeId typeId)
{
    return SeasonalRows.contains(typeId);
}

BattlegroundTypeId BattlegroundSeason::CreditType(BattlegroundTypeId typeId)
{
    Season const* season = Find(typeId);
    return season ? season->ReplacesTypeId : typeId;
}

BattlegroundTypeId BattlegroundSeason::ReplacementFor(BattlegroundTypeId typeId, EventActive const& active,
    CanHost const& canHost)
{
    for (auto const& [seasonalTypeId, season] : Seasons)
        if (season.Enabled && season.ReplacesTypeId == typeId && active(season.GameEventId) && canHost(seasonalTypeId))
            return seasonalTypeId;

    return BATTLEGROUND_TYPE_NONE;
}

bool BattlegroundSeason::SetEnabled(BattlegroundTypeId seasonalTypeId, bool enabled)
{
    auto itr = Seasons.find(seasonalTypeId);
    if (itr == Seasons.end())
        return false;

    itr->second.Enabled = enabled;
    return true;
}

bool BattlegroundSeason::SetInRandom(BattlegroundTypeId seasonalTypeId, bool inRandom)
{
    auto itr = Seasons.find(seasonalTypeId);
    if (itr == Seasons.end())
        return false;

    itr->second.InRandom = inRandom;
    return true;
}

std::vector<BattlegroundSeason::Season> BattlegroundSeason::All()
{
    std::vector<Season> seasons;
    for (auto const& [typeId, season] : Seasons)
        seasons.push_back(season);

    return seasons;
}

std::vector<Ctf::RandomCandidate> BattlegroundSeason::SeasonalPool(std::vector<Ctf::RandomCandidate> pool,
    std::function<BattlegroundTypeId(BattlegroundTypeId)> const& replacement)
{
    for (Ctf::RandomCandidate& candidate : pool)
    {
        BattlegroundTypeId const seasonal = replacement(candidate.TypeId);
        if (seasonal != BATTLEGROUND_TYPE_NONE)
            candidate.TypeId = seasonal;
    }

    return pool;
}

std::vector<Ctf::RandomCandidate> BattlegroundSeason::AllYearPool(std::vector<Ctf::RandomCandidate> pool,
    std::function<uint32(BattlegroundTypeId)> const& weight)
{
    for (auto const& [seasonalTypeId, season] : Seasons)
    {
        if (!season.InRandom)
            continue;

        if (std::any_of(pool.begin(), pool.end(),
            [seasonalTypeId](Ctf::RandomCandidate const& candidate) { return candidate.TypeId == seasonalTypeId; }))
            continue;

        if (uint32 const seasonalWeight = weight(seasonalTypeId))
            pool.push_back({seasonalTypeId, seasonalWeight});
    }

    return pool;
}

uint32 BattlegroundSeason::AllYearWeight(uint8 templateMinLevel, uint8 templateWeight, uint32 bracketMinLevel,
    bool canHost)
{
    return canHost && templateMinLevel <= bracketMinLevel ? templateWeight : 0;
}

std::vector<Ctf::RandomCandidate> BattlegroundSeason::WithoutSeasonalTypes(std::vector<Ctf::RandomCandidate> candidates)
{
    std::erase_if(candidates,
        [](Ctf::RandomCandidate const& candidate) { return IsSeasonalRow(candidate.TypeId); });
    return candidates;
}

void BattlegroundSeason::RegisterForTest(Season season)
{
    SeasonalRows.insert(season.TypeId);
    Seasons[season.TypeId] = season;
}

void BattlegroundSeason::ResetForTest()
{
    Seasons.clear();
    SeasonalRows.clear();
}
