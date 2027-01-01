#ifndef COA_WINTER_VEIL_GREENCH_H
#define COA_WINTER_VEIL_GREENCH_H

#include "CoAGreenchRules.h"
#include "Config.h"
#include "Define.h"
#include "ObjectGuid.h"
#include <list>
#include <mutex>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

class Creature;
class GameObject;
class GameObjectAI;
class Map;
class Player;
struct Loot;
struct LootStoreItem;

namespace Greench
{
enum Creatures : uint32
{
    NPC_GREENCH            = 9426000,
    NPC_GREATFATHER_WINTER = 9426001,
    NPC_SLEIGH             = 9426002,
    NPC_METZEN             = 9426003,
    NPC_HARNESSED_REINDEER = 9426004,
    NPC_FREED_REINDEER     = 9426007,
    NPC_BOMB_BOT           = 9426008,
    NPC_WRAPPED_PRESENT    = 9426009,
    NPC_PRESENT_BOMB       = 9426011,
    NPC_WAVE_GREMLIN       = 9426012,
    NPC_WAVE_BRUTE         = 9426013,
    NPC_WAVE_SNOWMAN       = 9426014,
    NPC_SLEIGH_BODY        = 9426015,
    NPC_PRESENT_BOMB_RING  = 9426016,
    NPC_BLIZZARD_RING      = 9426017,
};

constexpr uint32 DISPLAY_INVISIBLE = 11686;
constexpr uint32 DISPLAY_SLEIGH = 126530;
constexpr uint32 DISPLAY_SLEIGH_WITH_GREENCH = 9426000;
constexpr uint32 REF_PRESENT_GEAR = 9426000;

enum GameObjects : uint32
{
    GO_TREE               = 9426000,
    GO_LASSO_SACK         = 9426001,
    GO_SUSPICIOUS_PRESENT = 9426002,
};

enum Items : uint32
{
    ITEM_CANDY_CANE_LASSO          = 9426000,
    ITEM_RETURNED_PRESENT          = 9426001,
    ITEM_LITTLE_GREENCH            = 9426002,
    ITEM_RED_CHRISTMAS_VESTMENTS   = 9426003,
    ITEM_GREEN_CHRISTMAS_VESTMENTS = 9426004,
    ITEM_RUDOLTHORNS_REINS         = 173178,
};

enum Spells : uint32
{
    SPELL_LUMP_OF_COAL       = 9426000,
    SPELL_COAL_DUST          = 9426001,
    SPELL_HEART_SHRINK       = 9426002,
    SPELL_BOMB_BOT_EXPLOSION = 9426003,
    SPELL_BOMB_BOT_BEAM      = 31513,
    SPELL_FESTIVE_CHEER      = 9426004,
    SPELL_PRESENT_BOMB       = 9426005,
    SPELL_CANDY_CANE_LASSO   = 9426006,
    SPELL_GIFT_WRAP          = 9426007,
    SPELL_AVALANCHE          = 9426008,
    SPELL_BELLY_FLOP         = 9426010,
    SPELL_SNOWBALL_BARRAGE   = 9426011,
    SPELL_BLIZZARD           = 9426016,
    SPELL_BLIZZARD_ICE       = 9426017,
    SPELL_TANTRUM            = 9426013,
};

enum Actions : int32
{
    ACTION_START_FLIGHT = 1,
    ACTION_CRASH        = 2,
    ACTION_REINDEER_FREED = 3,
    ACTION_SWOOP_START  = 4,
    ACTION_SWOOP_END    = 5,
    ACTION_RESET        = 6,
    ACTION_FORCE_CRASH  = 7,
    ACTION_DESPAWN      = 8,
    ACTION_ALLOW_PULL   = 9,
    ACTION_SLEIGH_ENGAGE = 10,
    ACTION_FORCE_SURRENDER = 11,
    ACTION_FLY_AWAY     = 12,
    ACTION_STAY         = 13,
};

enum Says : uint8
{
    SAY_AGGRO     = 0,
    SAY_FLIGHT    = 1,
    SAY_CRASH     = 2,
    SAY_SURRENDER = 3,
    SAY_WINTERS_WEIGHT = 4,
};

enum Data : uint32
{
    DATA_SWOOPING = 1,
    DATA_PHASE    = 2,
    DATA_PEAK     = 3,
    DATA_MIN_PLAYERS = 4,
    DATA_PULL_ALLOWED = 5,
    DATA_WAVE = 6,
    DATA_SLEIGH_WRECK = 7,
    DATA_HEALER = 8,
};

enum Phases : uint32
{
    PHASE_PATROL = 0,
    PHASE_GROUND = 1,
    PHASE_SLEIGH = 2,
    PHASE_CRASH  = 3,
    PHASE_DONE   = 4,
};

constexpr uint32 GAME_EVENT_WINTER_VEIL = 2;
constexpr uint32 LOCKOUT_MAP = 892;

struct Settings
{
    bool enabled = false;
    uint32 baseHealth = 18001088;
    uint32 healthPerExtraPlayer = 1080065;
    uint32 minPlayers = CoAGreench::MinParticipants;
    uint32 warningMinutes = 20;
    uint32 respawnSeconds = 3600;
    float treeDistance = 50.0f;
    float arenaRadius = 85.0f;
    float clearRadius = 100.0f;
    CoAGreench::ArenaRadii radii = CoAGreench::ArenaRadiiFor(50.0f, 85.0f, 100.0f);
    bool showLockout = true;
    uint32 clearRespawnSeconds = 300;
    int64 giftPeriodSeconds = CoAGreench::GiftPeriodSeconds(2, 0);
    int32 giftAnchorYear = 2026;
    int32 giftAnchorMonth = 12;
    int32 giftAnchorDay = 15;
    uint32 arenaMap = 1;
    float arenaX = 6514.18f;
    float arenaY = -3990.95f;
    float arenaZ = 658.42f;
    float arenaO = 1.38f;
    float winterX = 6523.51f;
    float winterY = -3943.39f;
    float winterZ = 658.56f;
    float winterO = 4.47f;
};

inline uint32& MinPlayersOverride()
{
    static uint32 value = 0;
    return value;
}

inline uint32& MeleeDamagePct()
{
    static uint32 value = 100;
    return value;
}

inline uint32& SpellDamagePct()
{
    static uint32 value = 100;
    return value;
}

inline uint32& ClearRespawnSecondsOverride()
{
    static uint32 value = 0;
    return value;
}

inline bool& EnabledOverride()
{
    static bool value = false;
    return value;
}

inline uint32& RespawnSecondsOverride()
{
    static uint32 value = 0;
    return value;
}

inline std::optional<int64>& GiftPeriodOverride()
{
    static std::optional<int64> value;
    return value;
}

inline Settings LoadSettings()
{
    Settings s;
    s.enabled = EnabledOverride() || sConfigMgr->GetOption<bool>("CoA.WinterVeilGreench.Enable", false);
    s.baseHealth = std::max<uint32>(1, sConfigMgr->GetOption<uint32>("CoA.WinterVeilGreench.BaseHealth", 18001088));
    s.healthPerExtraPlayer = sConfigMgr->GetOption<uint32>("CoA.WinterVeilGreench.HealthPerExtraPlayer", 1080065);
    s.minPlayers = std::max<uint32>(1, sConfigMgr->GetOption<uint32>("CoA.WinterVeilGreench.MinPlayers", CoAGreench::MinParticipants));
    if (MinPlayersOverride())
        s.minPlayers = MinPlayersOverride();
    s.warningMinutes = sConfigMgr->GetOption<uint32>("CoA.WinterVeilGreench.WarningMinutes", 20);
    s.respawnSeconds = sConfigMgr->GetOption<uint32>("CoA.WinterVeilGreench.RespawnMinutes", 60) * 60;
    if (RespawnSecondsOverride())
        s.respawnSeconds = RespawnSecondsOverride();
    s.treeDistance = sConfigMgr->GetOption<float>("CoA.WinterVeilGreench.TreeDistance", 50.0f);
    s.arenaRadius = sConfigMgr->GetOption<float>("CoA.WinterVeilGreench.ArenaRadius", 85.0f);
    s.clearRadius = std::max(0.0f, sConfigMgr->GetOption<float>("CoA.WinterVeilGreench.ClearRadius", 100.0f));
    s.radii = CoAGreench::ArenaRadiiFor(s.treeDistance, s.arenaRadius, s.clearRadius);
    s.showLockout = sConfigMgr->GetOption<bool>("CoA.WinterVeilGreench.ShowLockout", true);
    s.clearRespawnSeconds = sConfigMgr->GetOption<uint32>("CoA.WinterVeilGreench.ClearRespawnMinutes", 5) * 60;
    if (ClearRespawnSecondsOverride())
        s.clearRespawnSeconds = ClearRespawnSecondsOverride();
    s.giftPeriodSeconds = CoAGreench::GiftPeriodSeconds(
        sConfigMgr->GetOption<uint32>("CoA.WinterVeilGreench.GiftPeriodDays", 2),
        sConfigMgr->GetOption<uint32>("CoA.WinterVeilGreench.GiftPeriodHours", 0));
    if (GiftPeriodOverride())
        s.giftPeriodSeconds = *GiftPeriodOverride();
    std::istringstream anchor(sConfigMgr->GetOption<std::string>("CoA.WinterVeilGreench.GiftPeriodStart", "2026 12 15"));
    Settings dated = s;
    if (anchor >> dated.giftAnchorYear >> dated.giftAnchorMonth >> dated.giftAnchorDay)
        s = dated;
    std::istringstream arena(sConfigMgr->GetOption<std::string>("CoA.WinterVeilGreench.Arena", "1 6514.18 -3990.95 658.42 1.38"));
    Settings parsed = s;
    if (arena >> parsed.arenaMap >> parsed.arenaX >> parsed.arenaY >> parsed.arenaZ >> parsed.arenaO)
        s = parsed;
    std::istringstream winter(sConfigMgr->GetOption<std::string>("CoA.WinterVeilGreench.GreatfatherWinter", "6523.51 -3943.39 658.56 4.47"));
    Settings placed = s;
    if (winter >> placed.winterX >> placed.winterY >> placed.winterZ >> placed.winterO)
        s = placed;
    return s;
}

class Participants
{
public:
    void OnThreat(ObjectGuid guid)
    {
        _entries.try_emplace(guid);
    }

    void OnHelp(ObjectGuid guid)
    {
        _entries[guid].helped = true;
    }

    uint32 UpdatePeak(uint32 current)
    {
        _peak = CoAGreench::ScaledUp(_peak, current);
        return _peak;
    }

    uint32 PeakCount() const { return _peak; }

    std::vector<ObjectGuid> All() const
    {
        std::vector<ObjectGuid> guids;
        guids.reserve(_entries.size());
        for (auto const& [guid, entry] : _entries)
            guids.push_back(guid);
        return guids;
    }

    bool HasHelped(ObjectGuid guid) const
    {
        auto itr = _entries.find(guid);
        return itr != _entries.end() && itr->second.helped;
    }

    void Reset()
    {
        _entries.clear();
        _peak = 0;
    }

private:
    struct Entry
    {
        bool helped = false;
    };

    std::unordered_map<ObjectGuid, Entry> _entries;
    uint32 _peak = 0;
};

struct ActiveBoss
{
    ObjectGuid guid;
    uint32 mapId = 0;
};

class ActiveBossRecord
{
public:
    ActiveBoss Get() const
    {
        std::lock_guard<std::mutex> lock(_mutex);
        return _boss;
    }

    void Set(ActiveBoss boss)
    {
        std::lock_guard<std::mutex> lock(_mutex);
        _boss = boss;
    }

    void ClearIf(ObjectGuid guid)
    {
        std::lock_guard<std::mutex> lock(_mutex);
        if (_boss.guid == guid)
            _boss = ActiveBoss();
    }

private:
    mutable std::mutex _mutex;
    ActiveBoss _boss;
};

inline ActiveBossRecord& Active()
{
    static ActiveBossRecord active;
    return active;
}

Creature* FindActiveBoss();
void RecordDefeat();
GameObjectAI* NewBossBoundAI(GameObject* go);
void GrantRewards(Creature* boss, Participants const& participants);
LootStoreItem* PickPresentItem(Player const* player, std::list<LootStoreItem*> const& entries, Loot const& loot);
}

#endif
