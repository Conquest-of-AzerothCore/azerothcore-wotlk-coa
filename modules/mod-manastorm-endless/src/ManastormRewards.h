#ifndef MANASTORM_REWARDS_H
#define MANASTORM_REWARDS_H

#include "AscensionBazaarTokenCap.h"
#include "DatabaseEnv.h"
#include "ManastormDefines.h"
#include "ManastormReleaseStage.h"
#include "ManastormCoALootPolicy.h"

#include <array>
#include <memory>
#include <map>
#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <utility>

class Creature;
class ManastormRun;
class Player;

struct ManastormRewardPublication;
struct ManastormStageReads;
struct ManastormStageMemberReads;

struct ManastormRewardStateSnapshot
{
    uint32 CacheChancePct = 0;
    uint32 BedlamRemainderBp = 0;
    uint32 BonzoRemainderBp = 0;
    uint32 CachesEarned = 0;
    uint64 BedlamEarned = 0;
    uint64 BonzoEarned = 0;
};

struct ManastormWeeklyCacheAllowance
{
    bool Enabled = false;
    uint32 SavedResetTime = 0;
    uint32 SavedEarned = 0;
    uint32 Earned = 0;
    uint32 Limit = 0;
    uint32 ResetTime = 0;

    bool CanEarn() const { return !Enabled || Earned < Limit; }
};

struct ManastormRewardVisibilityRecord
{
    uint32 ItemEntry = 0;
    uint8 Action = 0;
    uint32 LockEndTimestamp = 0;
    uint32 SecondsRemaining = 0;
    uint32 EarnedQuantity = 0;
    uint32 MaxQuantity = 0;
    uint32 RemainingQuantity = 0;
    uint32 WindowStart = 0;
    uint32 WindowEnd = 0;
};

struct ManastormCoATokenState
{
    ManastormCoALoot::Window Window;
    uint64 Revision = 0;
    std::vector<std::array<uint32, 3>> Clears;
};

class ManastormCoATokenClaims
{
public:
    ManastormCoATokenClaims() = default;
    ManastormCoATokenClaims(ManastormCoATokenClaims const&) = delete;
    ManastormCoATokenClaims& operator=(ManastormCoATokenClaims const&) = delete;
    ~ManastormCoATokenClaims();

    uint32 Claim(ObjectGuid::LowType characterGuid, uint32 requested);
    void Keep();

private:
    std::vector<std::pair<uint32, uint32>> _claims;
};

class ManastormRewards
{
public:
    static ManastormRewards& Instance();

    bool Load();
    bool IsLoaded() const { return _loaded; }
    bool AwardCoAGreedyReward(Player* player, ManastormRun const& run, ObjectGuid chestGuid,
        uint8 quality, uint32 gold, std::string& error) const;
    uint32 CoAEncounterTokens(uint8 source, uint8 quality) const;
    bool IsCoAMaterialCache(uint32 entry) const;
    bool IsCoALootMode(ObjectGuid::LowType characterGuid) const;
    static bool IsWildcardGameMode(uint32 gameModeMask);
    bool LoadCoATokenState(ObjectGuid::LowType characterGuid, ManastormCoATokenState& state) const;
    bool LoadCachedCoATokenState(ObjectGuid::LowType characterGuid, ManastormCoATokenState& state) const;
    bool IsCoAFirstClear(ManastormCoATokenState const& state, ManastormMode mode, bool endgame, uint32 depth) const;
    uint32 CoATokenReward(ManastormMode mode, bool endgame, uint32 depth, bool firstClear) const;
    std::string CoATokenClientState(ObjectGuid::LowType characterGuid, ManastormRun const* run,
        bool includeClock = true) const;
    AscensionBazaarTokenCap::Allowance CoAAccountAllowance(ObjectGuid::LowType characterGuid) const;

    bool LoadState(
        ObjectGuid::LowType characterGuid,
        ManastormMode mode,
        bool endgame,
        ManastormRewardStateSnapshot& snapshot,
        std::string& error) const;

    bool LoadCachedState(
        ObjectGuid::LowType characterGuid,
        ManastormMode mode,
        bool endgame,
        ManastormRewardStateSnapshot& snapshot,
        std::string& error) const;

    // Reads nothing from the database: every per-member row comes from `reads`.
    bool PrepareStageCompletion(
        ManastormRun const& run,
        ManastormStageReads const& reads,
        CharacterDatabaseTransaction const& transaction,
        ManastormCoATokenClaims& claims,
        std::vector<std::shared_ptr<ManastormRewardPublication>>& publications,
        std::vector<std::pair<ObjectGuid::LowType, ManastormRewardStateSnapshot>>& savedStates,
        std::string& error) const;

    bool LoadWeeklyCacheAllowance(ObjectGuid::LowType characterGuid,
        ManastormWeeklyCacheAllowance& allowance) const;

    bool LoadCachedWeeklyCacheAllowance(ObjectGuid::LowType characterGuid,
        ManastormWeeklyCacheAllowance& allowance) const;

    void InvalidateCharacterCache(ObjectGuid::LowType characterGuid) const;

    // After a stage commit: drop the character's cached reads, but keep the
    // reward state the commit itself wrote, so the next state push does not
    // read back what was just saved.
    void StoreCommittedRewardState(ObjectGuid::LowType characterGuid, ManastormMode mode, bool endgame,
        ManastormRewardStateSnapshot const& state) const;

    bool SettlePendingCurrency(ObjectGuid::LowType characterGuid) const;

    void PublishCommitted(
        std::vector<std::shared_ptr<ManastormRewardPublication>>& publications) const;

    std::vector<ManastormRewardVisibilityRecord>
        BuildVisibilityRecords(ObjectGuid::LowType characterGuid, bool endgame, uint32 bonusCaches = 0) const;

    bool ResolveCacheItemEntry(
        bool endgame,
        uint32 depth,
        uint32 playerLevel,
        uint32& itemEntry,
        ObjectGuid::LowType characterGuid = 0,
        uint8 mode = 0,
        uint32 completingDepth = 0,
        std::optional<uint32> knownCompletedDepth = std::nullopt) const;

    bool IsCacheItemEntry(
        uint32 itemEntry) const;

    uint32 GetReleasedItemLevelCap() const;

    double GetGroupRewardMultiplier(
        uint32 memberCount) const;

    bool IsTreasureKeeperEntry(
        uint32 entry) const;

    bool IsActiveTreasureKeeper(
        Creature const* creature,
        ManastormRun const& run) const;

    bool TrySpawnTreasureKeeper(
        Creature* killedTrash,
        ManastormRun& run) const;

    void OnTreasureKeeperKilled(
        ManastormRun& run) const;

private:
    ManastormRewards() = default;

    enum class CacheSelector : uint8
    {
        CharacterLevel = 1,
        Depth = 2,
    };

    struct CacheBracket
    {
        uint32 BracketId = 0;
        uint8 Track = 0;
        CacheSelector Selector =
            CacheSelector::CharacterLevel;
        uint32 MinValue = 0;
        uint32 MaxValue = 0;
        uint32 CacheItemEntry = 0;
    };

    struct CacheUnlockRequirement
    {
        uint32 ItemEntry = 0;
        uint8 Track = 0;
        uint32 CompletedDepth = 0;
    };

    struct RewardRule
    {
        std::string Key;
        bool EndgameOnly = false;
        bool WildcardOnly = false;
        bool NonWildcardOnly = false;
        uint32 ItemEntry = 0;
        uint32 BaseAmount = 0;
        uint32 DepthStep = 1;
        uint32 AmountPerStep = 0;
        bool FirstClearOnly = false;
        bool ApplyGroupMultiplier = false;
        bool ApplySegmentMultiplier = false;
    };

    struct GroupRewardRange
    {
        uint8 MinMembers = 1;
        uint8 MaxMembers = 1;
        double Multiplier = 1.0;
    };

    struct CoATokenRule
    {
        uint8 Mode = 0;
        uint8 Track = 0;
        uint32 MinDepth = 1;
        uint32 MaxDepth = 0;
        uint32 FirstClearTokens = 25;
        uint32 RepeatTokens = 10;
        uint32 MilestoneEvery = 0;
        uint32 MilestoneTokens = 0;
    };

    struct PotentialReward
    {
        uint8 DisplayOrder = 0;
        uint32 ItemEntry = 0;
        bool Enabled = true;
    };

    struct TreasureKeeperRule
    {
        bool Enabled = false;
        uint32 CreatureEntry = 0;
        uint32 BaseChanceBp = 0;
        uint32 ChancePerDepthBp = 0;
        uint32 ChancePerKillBp = 0;
        uint32 MaxChanceBp = 0;
        uint32 BonusCacheCount = 0;
        uint32 AbilityCaseItem = 0;
        uint32 TalentCaseItem = 0;
        uint32 CaseCount = 0;
    };

    bool PrepareNormalCacheReward(ObjectGuid::LowType characterGuid, bool endgame,
        ManastormRewardStateSnapshot const& state, ManastormStageMemberReads const& reads,
        CharacterDatabaseTransaction const& transaction,
        bool& wonNormalCache, uint32& nextCacheChance, ManastormWeeklyCacheAllowance& allowance,
        std::string& error) const;

    bool BuildWeeklyCacheAllowance(uint32 savedResetTime, uint32 savedEarned,
        ManastormWeeklyCacheAllowance& allowance) const;

    ManastormCoATokenState BuildCoATokenState(ManastormCoALoot::Window savedWindow, uint64 revision,
        std::vector<std::array<uint32, 4>> const& clears) const;

    uint32 GetActiveGameModeMask(ObjectGuid::LowType characterGuid, uint32 storedMask) const;

    bool PrepareItemDelivery(
        ObjectGuid::LowType characterGuid,
        std::vector<std::pair<uint32, uint32>> const& stacks,
        CharacterDatabaseTransaction const& transaction,
        std::vector<std::shared_ptr<ManastormRewardPublication>>& publications,
        std::string& error,
        std::string const& subject,
        uint32 money = 0) const;

    uint32 GetActiveGameModeMask(ObjectGuid::LowType characterGuid) const;

    bool LoadCacheBrackets();
    bool LoadCoATokenRules();
    void AppendCoAAllowance(ObjectGuid::LowType guid, uint32 requested,
        CharacterDatabaseTransaction const& transaction, ManastormCoATokenClaims& claims,
        ManastormCoATokenState& state, uint32& quantity) const;
    bool PrepareCoATokenReward(ObjectGuid::LowType characterGuid, ManastormRun const& run,
        ManastormStageMemberReads const& reads,
        CharacterDatabaseTransaction const& transaction, ManastormCoATokenClaims& claims, uint32& quantity,
        ManastormCoATokenState& state, std::string& error, uint32 extraTokens = 0) const;
    bool LoadCacheUnlockRequirements();
    void LoadReleasedItemLevelCaps();
    bool LoadRewardRules();
    bool LoadGroupRewardMultipliers();
    bool LoadPotentialRewards();
    bool LoadTreasureKeeperRule();
    bool ValidateCharacterSchema() const;

    uint32 CalculateBaseAmount(
        RewardRule const& rule,
        uint32 depth) const;

    uint32 ScaleCurrencyAmount(
        uint32 baseAmount,
        RewardRule const& rule,
        double groupMultiplier,
        double segmentMultiplier,
        uint32 previousRemainderBp,
        uint32& nextRemainderBp) const;

    std::vector<CacheBracket> _cacheBrackets;
    std::vector<CacheUnlockRequirement> _cacheUnlockRequirements;
    std::array<uint32, ManastormReleaseStage::AllReleased + 1> _releasedItemLevelCaps{};
    RewardRule _bedlam;
    RewardRule _bonzo;
    std::vector<RewardRule> _completionRewards;
    std::vector<GroupRewardRange> _groupRewardRanges;
    std::vector<PotentialReward> _potentialRewards;
    std::vector<CoATokenRule> _coaTokenRules;
    std::map<std::pair<uint8, uint8>, uint32> _coaEncounterTokens;
    TreasureKeeperRule _treasureKeeper;
    bool _loaded = false;

    struct CachedCoATokenState
    {
        ManastormCoATokenState State;
        bool FirstClearResetsWithWindow = false;
    };

    struct CharacterReadCache
    {
        std::optional<CachedCoATokenState> CoATokenState;
        std::optional<ManastormWeeklyCacheAllowance> WeeklyCacheAllowance;
        std::unordered_map<uint16, ManastormRewardStateSnapshot> RewardStates;
    };

    mutable std::mutex _cacheMutex;
    mutable uint64 _cacheGeneration = 0;
    mutable std::unordered_map<ObjectGuid::LowType, CharacterReadCache> _characterCaches;

    void OnPendingCurrencySettled(ObjectGuid::LowType characterGuid, bool success) const;
    mutable std::mutex _settlementMutex;
    mutable std::unordered_set<ObjectGuid::LowType> _inFlightSettlements;
    mutable std::unordered_set<ObjectGuid::LowType> _deferredSettlements;
    mutable std::mutex _greedyRewardMutex;
    mutable std::unordered_set<ObjectGuid::LowType> _inFlightGreedyRewards;
};

#endif
