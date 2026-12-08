#include "ManastormStageReads.h"

#include "DatabaseEnv.h"
#include "Field.h"
#include "ManastormModuleConfig.h"
#include "QueryResult.h"

#include <algorithm>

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
    template <typename Fn>
    bool ForEachRow(QueryResult const& result, Fn&& fn)
    {
        if (!result)
            return false;
        do
        {
            Field* fields = result->Fetch();
            if (ObjectGuid::LowType const guid = fields[0].Get<uint32>())
                fn(guid, fields);
        } while (result->NextRow());
        return true;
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
    for (ObjectGuid::LowType guid : members)
        reads.Members[guid];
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
            "UNION ALL SELECT 0, 0, 0, 0, 0, 0, 0",
            in, uint32(mode), uint32(track)),
        [&](ObjectGuid::LowType guid, Field* fields)
        {
            if (ManastormStageMemberReads* m = member(guid))
            {
                m->RewardState.CacheChancePct = std::min<uint32>(100, fields[1].Get<uint8>());
                m->RewardState.BedlamRemainderBp = uint32(fields[2].Get<uint16>()) % BASIS_POINTS;
                m->RewardState.BonzoRemainderBp = uint32(fields[3].Get<uint16>()) % BASIS_POINTS;
                m->RewardState.CachesEarned = fields[4].Get<uint32>();
                m->RewardState.BedlamEarned = fields[5].Get<uint64>();
                m->RewardState.BonzoEarned = fields[6].Get<uint64>();
            }
        }))
    {
        error = "Failed to query Manastorm reward state.";
        return false;
    }

    if (!ForEachRow(CharacterDatabase.Query(
            "SELECT guid, MAX(depth), MAX(depth = {}) FROM character_manastorm_completed_depth "
            "WHERE guid IN ({}) AND mode = {} AND track = {} GROUP BY guid "
            "UNION ALL SELECT 0, 0, 0",
            depth, in, uint32(mode), uint32(track)),
        [&](ObjectGuid::LowType guid, Field* fields)
        {
            if (ManastormStageMemberReads* m = member(guid))
            {
                m->MaxCompletedDepth = fields[1].Get<uint32>();
                m->DepthCompleted = fields[2].Get<uint32>() != 0;
            }
        }))
    {
        error = "Unable to read Manastorm first-clear state.";
        return false;
    }

    if (!ForEachRow(CharacterDatabase.Query(
            "SELECT guid, level, playerFlags FROM characters WHERE guid IN ({}) "
            "UNION ALL SELECT 0, 0, 0", in),
        [&](ObjectGuid::LowType guid, Field* fields)
        {
            if (ManastormStageMemberReads* m = member(guid))
            {
                m->HasCharacterRow = true;
                m->Level = fields[1].Get<uint8>();
                m->PlayerFlags = fields[2].Get<uint32>();
            }
        }))
    {
        error = "Unable to read Manastorm members' character levels.";
        return false;
    }

    if (!ForEachRow(CharacterDatabase.Query(
            "SELECT guid, gameMode FROM coa_character_gamemode WHERE guid IN ({}) "
            "UNION ALL SELECT 0, 0", in),
        [&](ObjectGuid::LowType guid, Field* fields)
        {
            if (ManastormStageMemberReads* m = member(guid))
                m->StoredGameModeMask = fields[1].Get<uint32>();
        }))
    {
        error = "Unable to read Manastorm members' game modes.";
        return false;
    }

    if (endgame && ManastormModuleConfig::WeeklyCacheLockoutEnabled() &&
        !ForEachRow(CharacterDatabase.Query(
            "SELECT guid, reset_at, caches_received FROM manastorm_weekly_cache_lockout WHERE guid IN ({}) "
            "UNION ALL SELECT 0, 0, 0", in),
        [&](ObjectGuid::LowType guid, Field* fields)
        {
            if (ManastormStageMemberReads* m = member(guid))
            {
                m->WeeklyResetAt = fields[1].Get<uint32>();
                m->WeeklyEarned = fields[2].Get<uint32>();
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
                "UNION ALL SELECT 0, 0, 0, 0, 0", in),
            [&](ObjectGuid::LowType guid, Field* fields)
            {
                if (ManastormStageMemberReads* m = member(guid))
                {
                    m->SavedTokenWindow = {fields[1].Get<uint32>(), fields[2].Get<uint32>(), fields[3].Get<uint32>()};
                    m->TokenRevision = fields[4].Get<uint64>();
                }
            }) ||
            !ForEachRow(CharacterDatabase.Query(
                "SELECT guid, mode, track, depth, window_start FROM character_manastorm_coa_token_clear "
                "WHERE guid IN ({}) UNION ALL SELECT 0, 0, 0, 0, 0", in),
            [&](ObjectGuid::LowType guid, Field* fields)
            {
                if (ManastormStageMemberReads* m = member(guid))
                    m->TokenClears.push_back({fields[1].Get<uint32>(), fields[2].Get<uint32>(),
                        fields[3].Get<uint32>(), fields[4].Get<uint32>()});
            }))
        {
            error = "Unable to read CoA Manastorm token allowance.";
            return false;
        }
    }

    if (!ForEachRow(CharacterDatabase.Query(
            "SELECT guid, reward_key, remainder_bp, earned FROM character_manastorm_completion_reward_state "
            "WHERE guid IN ({}) AND mode = {} AND track = {} UNION ALL SELECT 0, '', 0, 0",
            in, uint32(mode), uint32(track)),
        [&](ObjectGuid::LowType guid, Field* fields)
        {
            if (ManastormStageMemberReads* m = member(guid))
                m->CompletionRewards[fields[1].Get<std::string>()] =
                    {fields[2].Get<uint32>() % BASIS_POINTS, fields[3].Get<uint64>()};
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
                m->PendingUnlockId = fields[1].Get<uint32>();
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
                m->CompletedUnlocks.insert(fields[1].Get<uint32>());
        }))
    {
        error = "Unable to query character Manastorm unlock state.";
        return false;
    }

    return true;
}
