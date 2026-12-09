#include "ManastormStageReads.h"

#include "DatabaseEnv.h"
#include "Field.h"
#include "ManastormModuleConfig.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "QueryResult.h"
#include "ScriptMgr.h"

#include <algorithm>
#include <optional>

namespace
{
    constexpr uint32 BASIS_POINTS = 10000;

    std::string JoinIds(std::vector<uint32> const& ids)
    {
        std::string text;
        for (uint32 id : ids)
        {
            if (!text.empty())
                text += ',';
            text += std::to_string(id);
        }
        return text;
    }

    // Each query ends in `UNION ALL` one sentinel row with guid 0, so an empty
    // result means the query failed, never "no rows" (the per-member queries
    // these replace failed the stage on a read error; this keeps that).
    //
    // The sentinel's literal 0 widens every integer column of the union to
    // BIGINT, so all integers are read as uint64 and narrowed here. BIGINT
    // UNSIGNED columns take `CAST(0 AS UNSIGNED)` in the sentinel, or MySQL
    // widens them to DECIMAL.
    template <typename Fn>
    bool ForEachRow(QueryResult const& result, Fn&& fn)
    {
        if (!result)
            return false;
        do
        {
            Field* fields = result->Fetch();
            if (ObjectGuid::LowType const guid = ObjectGuid::LowType(fields[0].Get<uint64>()))
                fn(guid, fields);
        } while (result->NextRow());
        return true;
    }

    uint32 U32(Field* fields, std::size_t index)
    {
        return uint32(fields[index].Get<uint64>());
    }

    std::optional<uint32> OnlineGameModeMask(Player* player)
    {
        return player ? sScriptMgr->OnPlayerGetGameModeMask(player) : std::nullopt;
    }
}

ManastormStageMemberReads const& ManastormStageReads::For(ObjectGuid::LowType characterGuid) const
{
    static ManastormStageMemberReads const empty;
    auto itr = Members.find(characterGuid);
    return itr == Members.end() ? empty : itr->second;
}

bool ManastormStageReads::Load(
    std::vector<ObjectGuid::LowType> const& members,
    uint8 mode,
    uint8 track,
    uint32 depth,
    bool endgame,
    std::vector<uint32> const& unlockIds,
    ManastormStageReads& reads,
    std::string& error)
{
    reads.Members.clear();
    error.clear();
    if (members.empty())
        return true;

    std::vector<uint32> guids(members.begin(), members.end());
    std::vector<uint32> offline;
    std::vector<uint32> unresolvedGameMode;
    std::unordered_map<ObjectGuid::LowType, uint32> gameModes;
    for (ObjectGuid::LowType guid : members)
    {
        reads.Members[guid];
        Player* player = ObjectAccessor::FindConnectedPlayer(ObjectGuid::Create<HighGuid::Player>(guid));
        if (!player)
            offline.push_back(guid);
        if (std::optional<uint32> mask = OnlineGameModeMask(player))
            gameModes[guid] = *mask;
        else
            unresolvedGameMode.push_back(guid);
    }
    std::string const in = JoinIds(guids);
    auto member = [&reads](ObjectGuid::LowType guid) -> ManastormStageMemberReads*
    {
        auto itr = reads.Members.find(guid);
        return itr == reads.Members.end() ? nullptr : &itr->second;
    };

    if (!ForEachRow(CharacterDatabase.Query(
            "SELECT guid, cache_chance_pct, bedlam_remainder_bp, bonzo_remainder_bp, caches_earned, "
            "bedlam_earned, bonzo_earned FROM character_manastorm_reward_state "
            "WHERE guid IN ({}) AND mode = {} AND track = {} "
            "UNION ALL SELECT 0, 0, 0, 0, 0, CAST(0 AS UNSIGNED), CAST(0 AS UNSIGNED)",
            in, uint32(mode), uint32(track)),
        [&](ObjectGuid::LowType guid, Field* fields)
        {
            if (ManastormStageMemberReads* m = member(guid))
            {
                m->RewardState.CacheChancePct = std::min<uint32>(100, U32(fields, 1));
                m->RewardState.BedlamRemainderBp = U32(fields, 2) % BASIS_POINTS;
                m->RewardState.BonzoRemainderBp = U32(fields, 3) % BASIS_POINTS;
                m->RewardState.CachesEarned = U32(fields, 4);
                m->RewardState.BedlamEarned = fields[5].Get<uint64>();
                m->RewardState.BonzoEarned = fields[6].Get<uint64>();
            }
        }))
    {
        error = "Failed to query Manastorm reward state.";
        return false;
    }

    if (!ForEachRow(CharacterDatabase.Query(
            "SELECT guid, MAX(depth) AS max_depth, MAX(depth = {}) AS depth_completed "
            "FROM character_manastorm_completed_depth "
            "WHERE guid IN ({}) AND mode = {} AND track = {} GROUP BY guid "
            "UNION ALL SELECT 0, 0, 0",
            depth, in, uint32(mode), uint32(track)),
        [&](ObjectGuid::LowType guid, Field* fields)
        {
            if (ManastormStageMemberReads* m = member(guid))
            {
                m->MaxCompletedDepth = U32(fields, 1);
                m->DepthCompleted = fields[2].Get<uint64>() != 0;
            }
        }))
    {
        error = "Unable to read Manastorm first-clear state.";
        return false;
    }

    if (!offline.empty() && !ForEachRow(CharacterDatabase.Query(
            "SELECT guid, level, playerFlags FROM characters WHERE guid IN ({}) "
            "UNION ALL SELECT 0, 0, 0", JoinIds(offline)),
        [&](ObjectGuid::LowType guid, Field* fields)
        {
            if (ManastormStageMemberReads* m = member(guid))
            {
                m->HasCharacterRow = true;
                m->Level = uint8(fields[1].Get<uint64>());
                m->PlayerFlags = U32(fields, 2);
            }
        }))
    {
        error = "Unable to read Manastorm members' character levels.";
        return false;
    }

    // As the per-member read this replaces: a failed read (or no
    // coa_character_gamemode table) leaves the stored mask at 0.
    if (!unresolvedGameMode.empty())
        ForEachRow(CharacterDatabase.Query(
                "SELECT guid, gameMode FROM coa_character_gamemode WHERE guid IN ({}) "
                "UNION ALL SELECT 0, 0", JoinIds(unresolvedGameMode)),
            [&](ObjectGuid::LowType guid, Field* fields)
            {
                if (ManastormStageMemberReads* m = member(guid))
                {
                    m->StoredGameModeMask = U32(fields, 1);
                    gameModes[guid] = m->StoredGameModeMask;
                }
            });

    // The weekly lockout only applies to members on normal (non-CoA) loot.
    bool const anyNormalLoot = !ManastormModuleConfig::CoALootModeEnabled() ||
        std::any_of(members.begin(), members.end(), [&gameModes](ObjectGuid::LowType guid)
        {
            auto itr = gameModes.find(guid);
            return itr != gameModes.end() && ManastormRewards::IsWildcardGameMode(itr->second);
        });

    if (endgame && ManastormModuleConfig::WeeklyCacheLockoutEnabled() && anyNormalLoot &&
        !ForEachRow(CharacterDatabase.Query(
            "SELECT guid, reset_at, caches_received FROM manastorm_weekly_cache_lockout WHERE guid IN ({}) "
            "UNION ALL SELECT 0, 0, 0", in),
        [&](ObjectGuid::LowType guid, Field* fields)
        {
            if (ManastormStageMemberReads* m = member(guid))
            {
                m->WeeklyResetAt = U32(fields, 1);
                m->WeeklyEarned = U32(fields, 2);
            }
        }))
    {
        error = "Unable to read Manastorm weekly cache state.";
        return false;
    }

    if (ManastormModuleConfig::CoALootModeEnabled())
    {
        if (!ForEachRow(CharacterDatabase.Query(
                "SELECT guid, window_start, window_end, tokens_earned, revision "
                "FROM character_manastorm_coa_token_window WHERE guid IN ({}) "
                "UNION ALL SELECT 0, 0, 0, 0, CAST(0 AS UNSIGNED)", in),
            [&](ObjectGuid::LowType guid, Field* fields)
            {
                if (ManastormStageMemberReads* m = member(guid))
                {
                    m->SavedTokenWindow = {U32(fields, 1), U32(fields, 2), U32(fields, 3)};
                    m->TokenRevision = fields[4].Get<uint64>();
                }
            }) ||
            !ForEachRow(CharacterDatabase.Query(
                "SELECT guid, mode, track, depth, window_start FROM character_manastorm_coa_token_clear "
                "WHERE guid IN ({}) UNION ALL SELECT 0, 0, 0, 0, 0", in),
            [&](ObjectGuid::LowType guid, Field* fields)
            {
                if (ManastormStageMemberReads* m = member(guid))
                    m->TokenClears.push_back({U32(fields, 1), U32(fields, 2), U32(fields, 3), U32(fields, 4)});
            }))
        {
            error = "Unable to read CoA Manastorm token allowance.";
            return false;
        }
    }

    if (!ForEachRow(CharacterDatabase.Query(
            "SELECT guid, reward_key, remainder_bp, earned FROM character_manastorm_completion_reward_state "
            "WHERE guid IN ({}) AND mode = {} AND track = {} UNION ALL SELECT 0, '', 0, CAST(0 AS UNSIGNED)",
            in, uint32(mode), uint32(track)),
        [&](ObjectGuid::LowType guid, Field* fields)
        {
            if (ManastormStageMemberReads* m = member(guid))
                m->CompletionRewards[fields[1].Get<std::string>()] =
                    {U32(fields, 2) % BASIS_POINTS, fields[3].Get<uint64>()};
        }))
    {
        error = "Unable to read Manastorm completion reward state.";
        return false;
    }

    if (!ForEachRow(CharacterDatabase.Query(
            "SELECT guid, unlock_id FROM character_manastorm_pending_unlock "
            "WHERE guid IN ({}) AND mode = {} AND track = {} UNION ALL SELECT 0, 0",
            in, uint32(mode), uint32(track)),
        [&](ObjectGuid::LowType guid, Field* fields)
        {
            if (ManastormStageMemberReads* m = member(guid))
                m->PendingUnlockId = U32(fields, 1);
        }))
    {
        error = "Unable to query character Manastorm pending unlock state.";
        return false;
    }

    if (!unlockIds.empty() && !ForEachRow(CharacterDatabase.Query(
            "SELECT guid, unlock_id FROM character_manastorm_unlock "
            "WHERE guid IN ({}) AND unlock_id IN ({}) UNION ALL SELECT 0, 0",
            in, JoinIds(unlockIds)),
        [&](ObjectGuid::LowType guid, Field* fields)
        {
            if (ManastormStageMemberReads* m = member(guid))
                m->CompletedUnlocks.insert(U32(fields, 1));
        }))
    {
        error = "Unable to query character Manastorm unlock state.";
        return false;
    }

    return true;
}
