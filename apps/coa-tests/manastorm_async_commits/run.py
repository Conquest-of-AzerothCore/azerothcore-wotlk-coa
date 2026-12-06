import os
from pathlib import Path
import shutil
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
MODULE = ROOT / 'modules/mod-manastorm-endless/src'
COA = ROOT / 'src/server/coa'


def method(source, signature):
    start = source.index(signature)
    i = source.index('{', start) + 1
    depth = 1
    n = len(source)
    while i < n and depth:
        ch = source[i]
        if ch == '/' and i + 1 < n and source[i + 1] == '/':
            j = source.find('\n', i + 2)
            i = n if j == -1 else j + 1
            continue
        if ch == '/' and i + 1 < n and source[i + 1] == '*':
            j = source.find('*/', i + 2)
            i = n if j == -1 else j + 2
            continue
        if ch == '"' or ch == "'":
            quote = ch
            i += 1
            while i < n:
                if source[i] == '\\':
                    i += 2
                    continue
                if source[i] == quote:
                    i += 1
                    break
                i += 1
            continue
        if ch == '{':
            depth += 1
        elif ch == '}':
            depth -= 1
        i += 1
    assert depth == 0, signature
    return source[start:i]


def check_sources():
    save_h = (COA / 'AscensionAsyncCharacterSave.h').read_text(encoding='utf-8')
    compat_cpp = (COA / 'AscensionCompat.cpp').read_text(encoding='utf-8')
    rewards_h = (MODULE / 'ManastormRewards.h').read_text(encoding='utf-8')
    rewards_cpp = (MODULE / 'ManastormRewards.cpp').read_text(encoding='utf-8')
    greedy_cpp = (MODULE / 'ManastormGreedyDemon.cpp').read_text(encoding='utf-8')
    bridge_h = (MODULE / 'ManastormClientBridge.h').read_text(encoding='utf-8')
    bridge_cpp = (MODULE / 'ManastormClientBridge.cpp').read_text(encoding='utf-8')
    entry_cpp = (MODULE / 'Manastorm.cpp').read_text(encoding='utf-8')

    assert 'ManastormGreedyReward = 3' in save_h
    assert 'ObjectGuid chestGuid' in rewards_h
    assert '.m_future.get()' not in rewards_cpp
    assert '.m_future.get()' not in bridge_cpp

    greedy_fn = method(rewards_cpp, 'bool ManastormRewards::AwardCoAGreedyReward(')
    assert 'CoAAsyncSave::TryReserve(' in greedy_fn
    assert 'CoAAsyncSave::Tag::ManastormGreedyReward' in greedy_fn
    assert 'reservation.Commit(' in greedy_fn
    assert 'sMapMgr->FindMap(mapId, instanceId)' in greedy_fn
    assert 'SetLootState(GO_JUST_DEACTIVATED, onlinePlayer)' in greedy_fn
    assert 'RemoveGameObjectFlag(GO_FLAG_NOT_SELECTABLE)' in greedy_fn

    claim_fn = method(greedy_cpp, 'bool ManastormGreedyDemon::ClaimLoot(')
    assert 'gameObject->GetGUID(), quality, goldCopper, error' in claim_fn

    assert 'void ClearPendingLoadoutUpdates(ObjectGuid::LowType guid);' in bridge_h
    assert 'MAX_PENDING_LOADOUT_UPDATES = 8;' in bridge_cpp
    assert 'Generation == generation' in bridge_cpp
    assert 'QueueTransactionCallback(' in bridge_cpp

    logout_fn = method(entry_cpp, 'void OnPlayerLogout(')
    assert 'ClearPendingLoadoutUpdates(' in logout_fn

    upload_fn = ' '.join(method(compat_cpp, 'bool ApplyKnownEntriesUpload(').split())
    assert ('if (!switching && !activeSpecMissing && changes.empty() && removed.empty()) '
            '{ batch.CancelProgressionSync(); finishBatch(false); return true; }') in upload_fn


def build_cpp_fixture():
    rewards_cpp = (MODULE / 'ManastormRewards.cpp').read_text(encoding='utf-8')
    bridge_cpp = (MODULE / 'ManastormClientBridge.cpp').read_text(encoding='utf-8')

    award_fn = method(rewards_cpp, 'bool ManastormRewards::AwardCoAGreedyReward(')
    enqueue_fn = method(bridge_cpp, 'void ManastormClientBridge::EnqueueLoadoutUpdate(')
    start_fn = method(bridge_cpp, 'void ManastormClientBridge::StartNextLoadoutUpdate(')
    complete_fn = method(bridge_cpp, 'void ManastormClientBridge::OnLoadoutCommitCompleted(')
    clear_fn = method(bridge_cpp, 'void ManastormClientBridge::ClearPendingLoadoutUpdates(')
    clear_gen_fn = method(bridge_cpp, 'void ManastormClientBridge::ClearPendingLoadoutUpdatesIfGeneration(')

    parts = [
        '#include <algorithm>',
        '#include <array>',
        '#include <cassert>',
        '#include <cstddef>',
        '#include <cstdint>',
        '#include <deque>',
        '#include <functional>',
        '#include <memory>',
        '#include <mutex>',
        '#include <set>',
        '#include <string>',
        '#include <unordered_map>',
        '#include <unordered_set>',
        '#include <utility>',
        '#include <vector>',
        '',
        'using uint8 = std::uint8_t;',
        'using uint16 = std::uint16_t;',
        'using uint32 = std::uint32_t;',
        'using uint64 = std::uint64_t;',
        'using int32 = std::int32_t;',
        'using int64 = std::int64_t;',
        '',
        'constexpr char const* LOG_FILTER = "test";',
        '#define LOG_INFO(...) ((void)0)',
        '',
        'enum class HighGuid { Player = 0, GameObject = 1 };',
        'struct ObjectGuid',
        '{',
        '    using LowType = uint32;',
        '    uint64 raw = 0;',
        '    template<HighGuid H>',
        '    static ObjectGuid Create(LowType low)',
        '    {',
        '        return ObjectGuid{ (uint64(uint32(H)) << 48) | uint64(low) };',
        '    }',
        '    LowType GetCounter() const { return uint32(raw & 0xFFFFFFFFULL); }',
        '    uint64 GetRawValue() const { return raw; }',
        '    bool operator==(ObjectGuid const& o) const { return raw == o.raw; }',
        '};',
        '',
        'namespace Acore',
        '{',
        '    inline std::string StringFormat(char const*, uint32 q)',
        '    {',
        '        return "Greedy Demon: +" + std::to_string(q) + " Bazaar Tokens.";',
        '    }',
        '    inline std::string StringFormat(char const*, uint64 seed, uint32 inst, uint64 obj)',
        '    {',
        '        return std::to_string(seed) + "_" + std::to_string(inst) + "_" + std::to_string(obj);',
        '    }',
        '}',
        '',
        'enum { CHAR_INS_MANASTORM_COA_ENCOUNTER = 1, CHAR_REP_MANASTORM_LOADOUT = 2 };',
        'enum { GO_FLAG_NOT_SELECTABLE = 0x10 };',
        'enum LootState { GO_READY = 0, GO_JUST_DEACTIVATED = 2 };',
        '',
        'struct PreparedStatement',
        '{',
        '    int id = 0;',
        '    template<typename T> void SetData(uint32, T const&) {}',
        '};',
        'struct TransactionObj { void Append(PreparedStatement* s) { delete s; } };',
        'using CharacterDatabaseTransaction = std::shared_ptr<TransactionObj>;',
        'struct TransactionCallback',
        '{',
        '    std::function<void(bool)> fn;',
        '    void AfterComplete(std::function<void(bool)> cb) { fn = std::move(cb); }',
        '};',
        'struct DbMock',
        '{',
        '    std::vector<TransactionCallback> pendingCallbacks;',
        '    CharacterDatabaseTransaction BeginTransaction() { return std::make_shared<TransactionObj>(); }',
        '    PreparedStatement* GetPreparedStatement(int id) { return new PreparedStatement{ id }; }',
        '    TransactionCallback AsyncCommitTransaction(CharacterDatabaseTransaction)',
        '    {',
        '        return TransactionCallback{};',
        '    }',
        '} CharacterDatabase;',
        '',
        'namespace CoAAsyncSave',
        '{',
        '    enum class Tag : uint8',
        '    {',
        '        AetherialReliquary = 0,',
        '        Prestige = 1,',
        '        ManastormExperience = 2,',
        '        ManastormGreedyReward = 3',
        '    };',
        '    inline std::set<uint32> activePlayers;',
        '    inline std::vector<std::function<void(bool)>> pendingCommits;',
        '    struct Reservation',
        '    {',
        '        uint32 low = 0;',
        '        bool owning = false;',
        '        Reservation() = default;',
        '        Reservation(uint32 l, bool o) : low(l), owning(o) {}',
        '        ~Reservation() { if (owning) activePlayers.erase(low); }',
        '        Reservation(Reservation&& o) noexcept : low(o.low), owning(o.owning) { o.owning = false; }',
        '        explicit operator bool() const { return owning; }',
        '        void Commit(CharacterDatabaseTransaction, std::function<void(bool)> cb)',
        '        {',
        '            uint32 id = low;',
        '            owning = false;',
        '            pendingCommits.push_back([id, c = std::move(cb)](bool ok)',
        '            {',
        '                activePlayers.erase(id);',
        '                c(ok);',
        '            });',
        '        }',
        '    };',
        '    inline Reservation TryReserve(ObjectGuid g, Tag)',
        '    {',
        '        uint32 low = g.GetCounter();',
        '        if (!activePlayers.insert(low).second)',
        '            return Reservation{};',
        '        return Reservation{ low, true };',
        '    }',
        '}',
        '',
        'enum class CoAEconomyEvent { Reward = 1 };',
        'enum class CoAGrantSource { Manastorm = 1 };',
        'struct CoAEconomyLog',
        '{',
        '    static int Tag(CoAEconomyEvent, CoAGrantSource, int, int, int64) { return 0; }',
        '    static void GainedInto(CharacterDatabaseTransaction const&, uint32, int, void*, int) {}',
        '};',
        '',
        'struct WorldPacket',
        '{',
        '    uint16 opcode = 0;',
        '    std::vector<uint32> words;',
        '    WorldPacket(uint16 op, std::size_t) : opcode(op) {}',
        '    WorldPacket& operator<<(uint32 v) { words.push_back(v); return *this; }',
        '};',
        'namespace ManastormNativeOpcode',
        '{',
        '    constexpr uint16 LoadoutUpdate = 100;',
        '}',
        '',
        'struct GameObject',
        '{',
        '    ObjectGuid guid;',
        '    uint32 flags = 0;',
        '    LootState lootState = GO_READY;',
        '    void SetGameObjectFlag(uint32 f) { flags |= f; }',
        '    void RemoveGameObjectFlag(uint32 f) { flags &= ~f; }',
        '    void SetLootState(LootState s, struct Player*) { lootState = s; }',
        '};',
        '',
        'struct Map',
        '{',
        '    uint32 id = 0;',
        '    uint32 instanceId = 0;',
        '    bool scriptedPrivate = true;',
        '    std::unordered_map<uint64, GameObject*> gameObjects;',
        '    uint32 GetId() const { return id; }',
        '    uint32 GetInstanceId() const { return instanceId; }',
        '    bool IsScriptedPrivateInstance() const { return scriptedPrivate; }',
        '    GameObject* GetGameObject(ObjectGuid const& g) const',
        '    {',
        '        auto it = gameObjects.find(g.raw);',
        '        return it != gameObjects.end() ? it->second : nullptr;',
        '    }',
        '};',
        '',
        'struct MapMgr',
        '{',
        '    std::unordered_map<uint64, Map*> maps;',
        '    Map* FindMap(uint32 id, uint32 inst) const',
        '    {',
        '        auto it = maps.find((uint64(id) << 32) | inst);',
        '        return it != maps.end() ? it->second : nullptr;',
        '    }',
        '};',
        'MapMgr g_mapMgr;',
        'MapMgr* sMapMgr = &g_mapMgr;',
        '',
        'struct WorldSession {};',
        'struct Player',
        '{',
        '    ObjectGuid guid;',
        '    WorldSession* session = nullptr;',
        '    Map* map = nullptr;',
        '    bool inWorld = true;',
        '    uint32 money = 0;',
        '    std::vector<std::string> messages;',
        '    std::vector<std::pair<uint32, uint32>> loadoutUpdates;',
        '    ObjectGuid GetGUID() const { return guid; }',
        '    WorldSession* GetSession() const { return session; }',
        '    Map* FindMap() const { return map; }',
        '    bool IsInWorld() const { return inWorld; }',
        '    uint32 GetInstanceId() const { return map ? map->instanceId : 0; }',
        '    uint32 GetMoney() const { return money; }',
        '    bool ModifyMoney(int32 delta)',
        '    {',
        '        int64 next = int64(money) + int64(delta);',
        '        if (next < 0)',
        '            return false;',
        '        money = uint32(next);',
        '        return true;',
        '    }',
        '    void SaveGoldToDB(CharacterDatabaseTransaction const&) {}',
        '    void SendSystemMessage(std::string const& msg) { messages.push_back(msg); }',
        '    void SendDirectMessage(WorldPacket const* p)',
        '    {',
        '        if (p->opcode == ManastormNativeOpcode::LoadoutUpdate && p->words.size() == 2)',
        '            loadoutUpdates.emplace_back(p->words[0], p->words[1]);',
        '    }',
        '};',
        '',
        'namespace ObjectAccessor',
        '{',
        '    inline std::unordered_map<uint32, Player*> players;',
        '    inline Player* FindConnectedPlayer(ObjectGuid const& g)',
        '    {',
        '        auto it = players.find(g.GetCounter());',
        '        return it != players.end() ? it->second : nullptr;',
        '    }',
        '}',
        '',
        'struct ManastormRun',
        '{',
        '    uint64 runId = 7;',
        '    uint64 seed = 777;',
        '    uint64 GetRunId() const { return runId; }',
        '    uint64 GetSeed() const { return seed; }',
        '};',
        '',
        'namespace ManastormCoALoot { constexpr uint32 TokenItem = 9999; }',
        'struct ManastormCoATokenState {};',
        'struct ManastormRewardPublication {};',
        'struct ManastormCoATokenClaims',
        '{',
        '    inline static int keptCount = 0;',
        '    inline static int refundedCount = 0;',
        '    bool kept = false;',
        '    ~ManastormCoATokenClaims()',
        '    {',
        '        if (!kept)',
        '            ++refundedCount;',
        '    }',
        '    void Keep() { kept = true; ++keptCount; }',
        '};',
        '',
        'struct ManastormRewards',
        '{',
        '    mutable std::vector<uint32> invalidated;',
        '    mutable int publishCount = 0;',
        '    bool IsCoALootMode(uint32) const { return true; }',
        '    bool LoadCoATokenState(uint32, ManastormCoATokenState&) const { return true; }',
        '    uint32 CoAEncounterTokens(uint8, uint8) const { return 50; }',
        '    void AppendCoAAllowance(uint32, uint32 amt, CharacterDatabaseTransaction const&,',
        '        ManastormCoATokenClaims&, ManastormCoATokenState&, uint32& quantity) const { quantity = amt; }',
        '    bool PrepareItemDelivery(uint32, std::vector<std::pair<uint32, uint32>>,',
        '        CharacterDatabaseTransaction const&,',
        '        std::vector<std::shared_ptr<ManastormRewardPublication>>& pubs, std::string&, char const*) const',
        '    {',
        '        pubs.push_back(std::make_shared<ManastormRewardPublication>());',
        '        return true;',
        '    }',
        '    void InvalidateCharacterCache(uint32 g) const { invalidated.push_back(g); }',
        '    void PublishCommitted(',
        '        std::vector<std::shared_ptr<ManastormRewardPublication>>&) const',
        '    {',
        '        ++publishCount;',
        '    }',
        '    bool AwardCoAGreedyReward(Player* player, ManastormRun const& run, ObjectGuid chestGuid,',
        '        uint8 quality, uint32 gold, std::string& error) const;',
        '};',
        '',
        award_fn,
        '',
        'struct ManastormMgr',
        '{',
        '    std::vector<TransactionCallback> callbacks;',
        '    static ManastormMgr& Instance() { static ManastormMgr inst; return inst; }',
        '    void QueueTransactionCallback(TransactionCallback&& cb) { callbacks.push_back(std::move(cb)); }',
        '};',
        '',
        'constexpr std::size_t MAX_PENDING_LOADOUT_UPDATES = 8;',
        'using Slots = std::array<uint32, 4>;',
        'inline Slots g_dbSlots{};',
        'inline std::unordered_set<uint32> g_knownSpells;',
        'inline bool LoadSlots(Player*, Slots& s) { s = g_dbSlots; return true; }',
        'inline char const* ValidateSlot(Player*, Slots const& slots, uint32 slot, uint32 spell)',
        '{',
        '    if (slot >= slots.size())',
        '        return "SET_MANASTORM_LOADOUT_OUT_OF_RANGE";',
        '    if (!g_knownSpells.count(spell))',
        '        return "SET_MANASTORM_LOADOUT_NOT_KNOWN";',
        '    uint32 fam = spell / 100;',
        '    for (std::size_t i = 0; i < slots.size(); ++i)',
        '        if (slots[i] && (slots[i] / 100) == fam)',
        '            return "SET_MANASTORM_LOADOUT_ALREADY_SET";',
        '    return nullptr;',
        '}',
        '',
        'struct ManastormClientBridge',
        '{',
        '    struct PendingLoadoutUpdate { uint32 Slot = 0; uint32 Spell = 0; };',
        '    struct CharacterLoadoutQueue',
        '    {',
        '        bool InFlight = false;',
        '        uint64 Generation = 0;',
        '        std::deque<PendingLoadoutUpdate> Pending;',
        '    };',
        '    std::mutex _loadoutMutex;',
        '    uint64 _nextLoadoutGeneration = 0;',
        '    std::unordered_map<uint32, CharacterLoadoutQueue> _loadoutQueues;',
        '    std::vector<std::pair<uint32, std::string>> results;',
        '    void SendLoadoutResult(Player*, uint32 slot, char const* res) { results.emplace_back(slot, res); }',
        '    void EnqueueLoadoutUpdate(Player* player, uint32 slot, uint32 spell);',
        '    void StartNextLoadoutUpdate(ObjectGuid::LowType guid);',
        '    void OnLoadoutCommitCompleted(ObjectGuid::LowType guid, uint64 generation,',
        '        uint32 slot, uint32 spell, bool committed);',
        '    void ClearPendingLoadoutUpdates(ObjectGuid::LowType guid);',
        '    void ClearPendingLoadoutUpdatesIfGeneration(ObjectGuid::LowType guid, uint64 generation);',
        '};',
        '',
        enqueue_fn,
        start_fn,
        complete_fn,
        clear_fn,
        clear_gen_fn,
        '',
        'int main()',
        '{',
        '    WorldSession sess;',
        '    Map stageMap{ 40, 12, true, {} };',
        '    g_mapMgr.maps[(uint64(40) << 32) | 12] = &stageMap;',
        '    GameObject chest1{ ObjectGuid::Create<HighGuid::GameObject>(101), GO_FLAG_NOT_SELECTABLE, GO_READY };',
        '    GameObject chest2{ ObjectGuid::Create<HighGuid::GameObject>(102), GO_FLAG_NOT_SELECTABLE, GO_READY };',
        '    GameObject chest3{ ObjectGuid::Create<HighGuid::GameObject>(103), GO_FLAG_NOT_SELECTABLE, GO_READY };',
        '    stageMap.gameObjects[chest1.guid.raw] = &chest1;',
        '    stageMap.gameObjects[chest2.guid.raw] = &chest2;',
        '    stageMap.gameObjects[chest3.guid.raw] = &chest3;',
        '',
        '    Player p1;',
        '    p1.guid = ObjectGuid::Create<HighGuid::Player>(55);',
        '    p1.session = &sess;',
        '    p1.map = &stageMap;',
        '    p1.money = 1000;',
        '    ObjectAccessor::players[55] = &p1;',
        '    ManastormRun run;',
        '    ManastormRewards rewards;',
        '    std::string err;',
        '',
        '    assert(rewards.AwardCoAGreedyReward(&p1, run, chest1.guid, 2, 500, err));',
        '    assert(p1.money == 1500);',
        '    assert(ManastormCoATokenClaims::keptCount == 0);',
        '    assert(!rewards.AwardCoAGreedyReward(&p1, run, chest2.guid, 2, 500, err));',
        '    assert(!err.empty());',
        '    assert(p1.money == 1500);',
        '    assert(CoAAsyncSave::pendingCommits.size() == 1);',
        '    CoAAsyncSave::pendingCommits[0](true);',
        '    CoAAsyncSave::pendingCommits.clear();',
        '    assert(ManastormCoATokenClaims::keptCount == 1);',
        '    assert(rewards.publishCount == 1);',
        '    assert(rewards.invalidated.size() == 1 && rewards.invalidated[0] == 55);',
        '    assert(chest1.lootState == GO_JUST_DEACTIVATED);',
        '    assert(p1.messages.size() == 2);',
        '',
        '    p1.money = 1250;',
        '    assert(rewards.AwardCoAGreedyReward(&p1, run, chest2.guid, 2, 500, err));',
        '    assert(p1.money == 1750);',
        '    p1.money = 2000;',
        '    CoAAsyncSave::pendingCommits[0](false);',
        '    CoAAsyncSave::pendingCommits.clear();',
        '    assert(p1.money == 1500);',
        '    assert(ManastormCoATokenClaims::refundedCount == 1);',
        '    assert((chest2.flags & GO_FLAG_NOT_SELECTABLE) == 0);',
        '    assert(p1.messages.back() == "Greedy Demon reward claim failed or was already claimed.");',
        '',
        '    assert(rewards.AwardCoAGreedyReward(&p1, run, chest2.guid, 2, 500, err));',
        '    assert(p1.money == 2000);',
        '    p1.money = 200;',
        '    CoAAsyncSave::pendingCommits[0](false);',
        '    CoAAsyncSave::pendingCommits.clear();',
        '    assert(p1.money == 0);',
        '    assert(ManastormCoATokenClaims::refundedCount == 2);',
        '    assert((chest2.flags & GO_FLAG_NOT_SELECTABLE) == 0);',
        '',
        '    p1.money = 1000;',
        '    assert(rewards.AwardCoAGreedyReward(&p1, run, chest3.guid, 2, 500, err));',
        '    ObjectAccessor::players.erase(55);',
        '    CoAAsyncSave::pendingCommits[0](true);',
        '    CoAAsyncSave::pendingCommits.clear();',
        '    assert(ManastormCoATokenClaims::keptCount == 2);',
        '    assert(chest3.lootState == GO_JUST_DEACTIVATED);',
        '',
        '    ObjectAccessor::players[55] = &p1;',
        '    g_knownSpells = { 101, 102, 201 };',
        '    ManastormClientBridge bridge;',
        '    bridge.EnqueueLoadoutUpdate(&p1, 0, 101);',
        '    bridge.EnqueueLoadoutUpdate(&p1, 1, 102);',
        '    assert(ManastormMgr::Instance().callbacks.size() == 1);',
        '    g_dbSlots[0] = 101;',
        '    auto cb1 = std::move(ManastormMgr::Instance().callbacks[0]);',
        '    ManastormMgr::Instance().callbacks.clear();',
        '    cb1.fn(true);',
        '    assert(bridge.results.size() == 2);',
        '    assert(bridge.results[0].second == "SET_MANASTORM_LOADOUT_OK");',
        '    assert(bridge.results[1].second == "SET_MANASTORM_LOADOUT_ALREADY_SET");',
        '    assert(p1.loadoutUpdates.size() == 1);',
        '',
        '    g_dbSlots = {};',
        '    bridge.results.clear();',
        '    p1.loadoutUpdates.clear();',
        '    bridge.EnqueueLoadoutUpdate(&p1, 0, 101);',
        '    for (uint32 k = 0; k < 8; ++k)',
        '        bridge.EnqueueLoadoutUpdate(&p1, 0, 999);',
        '    bridge.EnqueueLoadoutUpdate(&p1, 0, 201);',
        '    assert(bridge.results.size() == 1);',
        '    assert(bridge.results[0].second == "SET_MANASTORM_LOADOUT_UNKNOWN");',
        '    auto cb2 = std::move(ManastormMgr::Instance().callbacks[0]);',
        '    ManastormMgr::Instance().callbacks.clear();',
        '    cb2.fn(true);',
        '    assert(bridge.results.size() == 10);',
        '    for (std::size_t idx = 2; idx < 10; ++idx)',
        '        assert(bridge.results[idx].second == "SET_MANASTORM_LOADOUT_NOT_KNOWN");',
        '    assert(bridge._loadoutQueues.empty());',
        '',
        '    bridge.results.clear();',
        '    p1.loadoutUpdates.clear();',
        '    bridge.EnqueueLoadoutUpdate(&p1, 0, 101);',
        '    auto staleCb = std::move(ManastormMgr::Instance().callbacks[0]);',
        '    ManastormMgr::Instance().callbacks.clear();',
        '    bridge.ClearPendingLoadoutUpdates(55);',
        '    bridge.EnqueueLoadoutUpdate(&p1, 1, 201);',
        '    staleCb.fn(true);',
        '    assert(bridge.results.empty());',
        '    assert(p1.loadoutUpdates.empty());',
        '    auto newCb = std::move(ManastormMgr::Instance().callbacks[0]);',
        '    ManastormMgr::Instance().callbacks.clear();',
        '    newCb.fn(true);',
        '    assert(bridge.results.size() == 1);',
        '    assert(bridge.results[0].first == 1);',
        '    assert(bridge.results[0].second == "SET_MANASTORM_LOADOUT_OK");',
        '    assert(p1.loadoutUpdates.size() == 1 && p1.loadoutUpdates[0].second == 201);',
        '    assert(bridge._loadoutQueues.empty());',
        '    return 0;',
        '}',
    ]
    return '\n'.join(parts) + '\n'


def compile_and_run(source):
    explicit_cxx = os.environ.get('CXX')
    if explicit_cxx:
        compiler = shutil.which(explicit_cxx)
        assert compiler, f'Configured CXX compiler not found: {explicit_cxx}'
    else:
        compiler = shutil.which('cl.exe' if os.name == 'nt' else 'c++')
        if not compiler and os.name != 'nt':
            compiler = shutil.which('clang++') or shutil.which('g++')
    assert compiler, 'A C++20 compiler is required.'
    compiler = os.path.abspath(compiler)
    with tempfile.TemporaryDirectory(prefix='manastorm-async-commits-') as directory:
        out = Path(directory)
        cpp = out / 'fixture.cpp'
        exe = out / ('fixture.exe' if os.name == 'nt' else 'fixture')
        cpp.write_text(source, encoding='utf-8', newline='\n')
        flags = (
            ['/nologo', '/std:c++20', '/EHsc', '/utf-8', str(cpp), '/Fe' + str(exe)]
            if Path(compiler).stem.lower() == 'cl'
            else ['-std=c++20', '-Wall', '-Wextra', '-Werror', str(cpp), '-o', str(exe)]
        )
        subprocess.run([compiler, *flags], cwd=out, check=True, timeout=120)
        subprocess.run([str(exe)], cwd=out, check=True, timeout=30)


def main():
    check_sources()
    compile_and_run(build_cpp_fixture())
    print('PASS: manastorm_async_commits source invariants and C++20 unit tests')


if __name__ == '__main__':
    main()
