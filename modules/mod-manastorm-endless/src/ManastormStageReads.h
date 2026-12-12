#ifndef MANASTORM_STAGE_READS_H
#define MANASTORM_STAGE_READS_H

#include "ManastormCoALootPolicy.h"
#include "ManastormRewards.h"

#include <array>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

// Every per-character row the stage-completion commit reads, for one member.
// Missing rows keep the defaults below, which match what the per-member queries
// returned for a character without a row.
struct ManastormStageMemberReads
{
    // character_manastorm_reward_state for the run's mode and track.
    ManastormRewardStateSnapshot RewardState;

    // character_manastorm_completed_depth for the run's mode and track.
    bool DepthCompleted = false;   // a row exists for the run's depth
    uint32 MaxCompletedDepth = 0;

    // characters: the stored level and flags (read for offline members only).
    bool HasCharacterRow = false;
    uint8 Level = 0;
    uint32 PlayerFlags = 0;

    // coa_character_gamemode, read only when the online hook has no answer;
    // stays 0 if that read fails.
    uint32 StoredGameModeMask = 0;

    // manastorm_weekly_cache_lockout (loaded for endgame runs with the lockout on
    // when a member is on normal, non-CoA loot).
    uint32 WeeklyResetAt = 0;
    uint32 WeeklyEarned = 0;

    // character_manastorm_coa_token_window / _clear (loaded in CoA loot mode).
    ManastormCoALoot::Window SavedTokenWindow;
    uint64 TokenRevision = 0;
    std::vector<std::array<uint32, 4>> TokenClears;   // mode, track, depth, window_start

    // character_manastorm_completion_reward_state: reward_key -> (remainder_bp, earned).
    std::unordered_map<std::string, std::pair<uint32, uint64>> CompletionRewards;

    // character_manastorm_pending_unlock for the run's mode and track (0 = none).
    uint32 PendingUnlockId = 0;

    // character_manastorm_unlock rows among the unlock ids asked for.
    std::unordered_set<uint32> CompletedUnlocks;
};

// The stage-completion reads for a whole group: one query per table with
// `guid IN (members)`, instead of one query per member per table (about a hundred
// synchronous round trips per 15-player floor, each stalling the world update).
struct ManastormStageReads
{
    std::unordered_map<ObjectGuid::LowType, ManastormStageMemberReads> Members;

    ManastormStageMemberReads const& For(ObjectGuid::LowType characterGuid) const;

    static bool Load(
        std::vector<ObjectGuid::LowType> const& members,
        uint8 mode,
        uint8 track,
        uint32 depth,
        bool endgame,
        std::vector<uint32> const& unlockIds,
        ManastormStageReads& reads,
        std::string& error);
};

#endif
