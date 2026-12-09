from pathlib import Path
import os
import re
import shutil
import sqlite3
import subprocess
import tempfile
import uuid

ROOT = Path(__file__).resolve().parents[3]
HERE = Path(__file__).resolve().parent
MODULE = ROOT / 'modules/mod-manastorm-endless/src'


def method(source, signature):
    start = source.index(signature)
    end = source.index('{', start) + 1
    depth = 1
    while depth:
        depth += (source[end] == '{') - (source[end] == '}')
        end += 1
    return source[start:end]


def check_release_stages(compiler):
    with tempfile.TemporaryDirectory(prefix='manastorm-stage-') as directory:
        out = Path(directory)
        (out / 'Define.h').write_text('#pragma once\n#include <cstdint>\nusing uint32 = std::uint32_t;\n')
        cpp = out / 'stage_checks.cpp'
        exe = out / ('stage_checks.exe' if os.name == 'nt' else 'stage_checks')
        cpp.write_text('''#include "ManastormReleaseStage.h"
#include <cassert>

int main()
{
    static_assert(ManastormReleaseStage::RequiredStage(1278050) == 0);
    static_assert(ManastormReleaseStage::RequiredStage(1278051) == RaidRelease::StageHeroicDungeons);
    static_assert(ManastormReleaseStage::RequiredStage(1278054) == RaidRelease::StageMythicDungeons);
    static_assert(ManastormReleaseStage::RequiredStage(1278052) == RaidRelease::StageZulGurub);
    static_assert(ManastormReleaseStage::RequiredStage(1278053) == RaidRelease::StageZulGurub);
    static_assert(ManastormReleaseStage::RequiredStage(1278055) == RaidRelease::StageZulGurub);
    static_assert(ManastormReleaseStage::RequiredStage(1278057) == RaidRelease::StageZulGurub);
    static_assert(ManastormReleaseStage::RequiredStage(1278056) == RaidRelease::StageMoltenCore);
    static_assert(ManastormReleaseStage::RequiredStage(1278058) == RaidRelease::StageMoltenCore);
    static_assert(ManastormReleaseStage::RequiredStage(1278059) == RaidRelease::StageMoltenCore);
    static_assert(ManastormReleaseStage::RequiredStage(1278060) == RaidRelease::StageMoltenCore);
    static_assert(ManastormReleaseStage::RequiredStage(1278062) == RaidRelease::StageMoltenCore);
    static_assert(ManastormReleaseStage::RequiredStage(1278061) == RaidRelease::StageOnyxiasLair);
    static_assert(ManastormReleaseStage::RequiredStage(1278063) == RaidRelease::StageOnyxiasLair);
    static_assert(ManastormReleaseStage::RequiredStage(1278064) == RaidRelease::StageOnyxiasLair);
    static_assert(ManastormReleaseStage::RequiredStage(1278065) == RaidRelease::StageOnyxiasLair);
    static_assert(ManastormReleaseStage::RequiredStage(1278067) == RaidRelease::StageOnyxiasLair);
    static_assert(ManastormReleaseStage::RequiredStage(1278066) == RaidRelease::StageBlackwingLair);
    static_assert(ManastormReleaseStage::RequiredStage(1278068) == RaidRelease::StageBlackwingLair);
    static_assert(ManastormReleaseStage::RequiredStage(1278069) == RaidRelease::StageBlackwingLair);
    static_assert(ManastormReleaseStage::RequiredStage(1278071) == RaidRelease::StageBlackwingLair);
    static_assert(ManastormReleaseStage::RequiredStage(1278070) == RaidRelease::StageAhnQiraj);
    static_assert(ManastormReleaseStage::RequiredStage(1278072) == RaidRelease::StageAhnQiraj);
    static_assert(ManastormReleaseStage::RequiredStage(1278073) == RaidRelease::StageAhnQiraj);
    static_assert(ManastormReleaseStage::RequiredStage(1278074) == RaidRelease::StageAhnQiraj);
    static_assert(ManastormReleaseStage::RequiredStage(1278075) == RaidRelease::StageAhnQiraj);
    static_assert(ManastormReleaseStage::RequiredStage(1278076) == RaidRelease::StageAhnQiraj);
    static_assert(ManastormReleaseStage::RequiredStage(1278077) == RaidRelease::StageAhnQiraj);
    static_assert(ManastormReleaseStage::RequiredStage(1278078) == RaidRelease::StageAhnQiraj);
    static_assert(ManastormReleaseStage::RequiredStage(1278080) == RaidRelease::StageAhnQiraj);
    static_assert(ManastormReleaseStage::RequiredStage(1278079) == RaidRelease::StageNaxxramas);
    static_assert(ManastormReleaseStage::RequiredStage(1278081) == RaidRelease::StageNaxxramas);
    static_assert(ManastormReleaseStage::RequiredStage(1278082) == RaidRelease::StageNaxxramas);
    static_assert(ManastormReleaseStage::RequiredStage(1278083) == RaidRelease::StageNaxxramas);
    static_assert(ManastormReleaseStage::RequiredStage(1278084) == RaidRelease::StageNaxxramas);

    assert(!ManastormReleaseStage::IsClassicItemAllowedForStage(17076, "", 2, 13, 4, 60, 72, RaidRelease::StageHeroicDungeons));
    assert(!ManastormReleaseStage::IsClassicItemAllowedForStage(999999, "", 4, 5, 4, 60, 68, RaidRelease::StageHeroicDungeons));
    assert(ManastormReleaseStage::IsClassicItemAllowedForStage(999999, "@Heroic Dungeon@", 4, 5, 3, 60, 61, RaidRelease::StageHeroicDungeons));
    assert(ManastormReleaseStage::IsClassicItemAllowedForStage(17076, "", 2, 13, 4, 60, 72, RaidRelease::StageMoltenCore));
    assert(ManastormReleaseStage::IsClassicItemAllowedForStage(11885, "", 12, 0, 1, 0, 60, 0));
    assert(!ManastormReleaseStage::IsClassicItemAllowedForStage(323198, "@Heroic@", 4, 28, 4, 60, 61, 0));
    assert(ManastormReleaseStage::IsClassicItemAllowedForStage(323198, "@Heroic@", 4, 28, 4, 60, 61, RaidRelease::StageHeroicDungeons));
    for (uint32 stage = 0; stage < RaidRelease::AllReleased; ++stage)
        assert(!ManastormReleaseStage::IsClassicItemAllowedForStage(39393, "", 4, 5, 4, 80, 200, stage));
    assert(ManastormReleaseStage::IsClassicItemAllowedForStage(39393, "", 4, 5, 4, 80, 200, RaidRelease::AllReleased));
    for (uint32 id : {217204u, 318564u, 1317204u})
    {
        assert(!ManastormReleaseStage::IsClassicItemAllowedForStage(id, "", 15, 0, 5, 60, 80, RaidRelease::StageZulGurub));
        assert(ManastormReleaseStage::IsClassicItemAllowedForStage(id, "", 15, 0, 5, 60, 80, RaidRelease::StageMoltenCore));
    }
    return 0;
}
''')
        inc = [str(out), str(MODULE), str(ROOT / 'src/server/coa')]
        flags = (['/nologo', '/std:c++20', '/EHsc'] + ['/I' + i for i in inc] + [str(cpp), '/Fe' + str(exe)]
                 if Path(compiler).stem.lower() == 'cl'
                 else ['-std=c++20', '-Wall', '-Wextra', '-Werror'] + ['-I' + i for i in inc] + [str(cpp), '-o', str(exe)])
        subprocess.run([compiler, *flags], cwd=out, check=True, timeout=120)
        subprocess.run([str(exe)], cwd=out, check=True, timeout=30)


def check_runtime_guards(compiler):
    rewards = (MODULE / 'ManastormRewards.cpp').read_text()
    greedy = (MODULE / 'ManastormGreedyDemon.cpp').read_text()
    cache_loot = (MODULE / 'ManastormCacheLoot.cpp').read_text()

    extracted = '\n\n'.join([
        method(rewards, 'void ManastormRewards::LoadReleasedItemLevelCaps()'),
        method(rewards, 'uint32 ManastormRewards::GetReleasedItemLevelCap() const'),
        method(greedy, 'std::size_t QualityPoolIndex(uint8 quality)'),
        method(greedy, 'bool IsCandidateAllowedForReleaseStage(uint32 itemEntry, uint32 releasedStage)'),
        method(greedy, 'uint32 ManastormGreedyDemon::SelectLootItem('),
        method(cache_loot, 'bool IsItemAllowedForManastormStage(ItemTemplate const* proto, uint32 releasedStage)'),
        method(cache_loot, 'bool IsStageTrackedManastormCache(uint32 itemEntry)'),
        method(cache_loot, 'bool IsManastormCacheLockedByReleaseStage(uint32 cacheItemEntry)'),
        method(cache_loot, 'bool WasItemCountedInUnlooted(LootItem const& entry, ItemTemplate const* proto, Loot const& loot, Player* lootOwner)'),
        method(cache_loot, 'void SanitizeStoredManastormCacheLoot(Player* player, Item* item)'),
        method(cache_loot, 'class manastorm_release_loot_guard final : public MiscScript') + ';',
    ])

    with tempfile.TemporaryDirectory(prefix='manastorm-guards-') as directory:
        out = Path(directory)
        (out / 'Define.h').write_text('#pragma once\n#include <cstdint>\nusing uint8 = std::uint8_t;\nusing uint16 = std::uint16_t;\nusing uint32 = std::uint32_t;\nusing uint64 = std::uint64_t;\n')
        cpp = out / 'guard_checks.cpp'
        exe = out / ('guard_checks.exe' if os.name == 'nt' else 'guard_checks')
        harness_src = '''#include "ManastormReleaseStage.h"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <limits>
#include <list>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

#define LOG_WARN(...) do {} while (0)
#define LOG_INFO(...) do {} while (0)
static constexpr char const* LOG_FILTER = "manastorm";
static constexpr uint32 ITEM_FLAG_MULTI_DROP = 0x2000;
static constexpr uint8 GREEDY_ITEM_QUALITY_UNCOMMON = 2;
static constexpr uint8 GREEDY_ITEM_QUALITY_RARE = 3;
static constexpr uint8 GREEDY_ITEM_QUALITY_EPIC = 4;

static uint32 g_raidReleaseStage = 0;
static bool g_enabled = true;
static bool g_followReleaseStage = true;

namespace RaidRelease
{
    uint32 ReleasedStage() { return g_raidReleaseStage; }
}

namespace ManastormModuleConfig
{
    bool Enabled() { return g_enabled; }
    bool FollowReleaseStage() { return g_followReleaseStage; }
    uint32 ReleaseStage()
    {
        if (!g_followReleaseStage)
            return ManastormReleaseStage::AllReleased;
        return std::min<uint32>(g_raidReleaseStage, ManastormReleaseStage::AllReleased);
    }
}

namespace ManastormTrackBits
{
    static constexpr uint8 Normal = 1;
    static constexpr uint8 Endgame = 2;
}

struct ObjectGuid
{
    uint64 value = 0;
    bool operator==(ObjectGuid const& other) const { return value == other.value; }
};

struct ItemTemplate
{
    uint32 ItemId = 0;
    std::string Description;
    uint32 Class = 0;
    uint32 InventoryType = 0;
    uint32 Quality = 0;
    uint32 RequiredLevel = 0;
    uint32 ItemLevel = 0;
    uint32 Flags = 0;
    std::string Name1;
    bool HasFlag(uint32 flag) const { return (Flags & flag) != 0; }
};

struct ObjectMgr
{
    std::unordered_map<uint32, ItemTemplate> items;
    ItemTemplate const* GetItemTemplate(uint32 entry) const
    {
        auto it = items.find(entry);
        return it == items.end() ? nullptr : &it->second;
    }
};
static ObjectMgr objectMgrInstance;
static ObjectMgr* sObjectMgr = &objectMgrInstance;

struct Field
{
    uint32 v = 0;
    template <typename T>
    T Get() const { return static_cast<T>(v); }
};

struct Result
{
    std::vector<std::array<Field, 2>> rows;
    std::size_t index = 0;
    Field* Fetch() { return rows[index].data(); }
    bool NextRow() { return ++index < rows.size(); }
};
using QueryResult = std::shared_ptr<Result>;

struct Database
{
    std::vector<std::array<Field, 2>> nextRows;
    QueryResult Query(char const*, std::string const&)
    {
        if (nextRows.empty())
            return nullptr;
        auto res = std::make_shared<Result>();
        res->rows = nextRows;
        return res;
    }
};
static Database WorldDatabase;

struct CacheBracket
{
    uint8 Track = 0;
    uint32 CacheItemEntry = 0;
};

struct ManastormRewards
{
    bool _loaded = true;
    std::vector<CacheBracket> _cacheBrackets;
    std::array<uint32, ManastormReleaseStage::AllReleased + 1> _releasedItemLevelCaps{};
    static ManastormRewards& Instance()
    {
        static ManastormRewards inst;
        return inst;
    }
    bool IsCacheItemEntry(uint32 entry) const
    {
        for (CacheBracket const& b : _cacheBrackets)
            if (b.CacheItemEntry == entry)
                return true;
        return false;
    }
    void LoadReleasedItemLevelCaps();
    uint32 GetReleasedItemLevelCap() const;
};

struct ManastormGreedyLootCandidate
{
    uint32 ItemEntry = 0;
    uint8 Quality = 0;
    uint8 MinPlayerLevel = 1;
    uint8 MaxPlayerLevel = 80;
    uint32 Weight = 1;
    uint32 ItemLevel = 0;
};

struct ManastormGreedyDemon
{
    std::array<std::vector<ManastormGreedyLootCandidate>, 3> _lootPools;
    uint32 SelectLootItem(uint8 quality, uint8 playerLevel) const;
};

static uint32 urand(uint32 minVal, uint32) { return minVal; }

struct LootStore
{
    std::string name;
    std::string const& GetName() const { return name; }
};
struct LootTemplate {};
static LootStore LootTemplates_Creature{"creature"};
static LootStore LootTemplates_Gameobject{"gameobject"};
static LootStore LootTemplates_Item{"item"};
static LootStore LootTemplates_Pickpocketing{"pickpocketing"};

struct Map
{
    bool scriptedPrivate = false;
    bool IsScriptedPrivateInstance() const { return scriptedPrivate; }
};

struct Player;
struct Group;

struct LootItem
{
    uint32 itemid = 0;
    uint8 itemIndex = 0;
    bool is_looted = false;
    bool needs_quest = false;
    bool freeforall = false;
    std::list<int> conditions;
    bool allowed = true;
    uint32 count = 1;
    bool is_counted = false;
    bool AllowedForPlayer(Player const*, ObjectGuid) const { return allowed; }
};

struct Loot
{
    std::vector<LootItem> items;
    ObjectGuid containerGUID;
    ObjectGuid sourceWorldObjectGUID;
    uint32 unlootedCount = 0;
};

struct Item
{
    uint32 entry = 0;
    ObjectGuid guid{};
    bool m_lootGenerated = false;
    Loot loot{};
    uint32 GetEntry() const { return entry; }
    ObjectGuid GetGUID() const { return guid; }
};

struct LootItemStorage
{
    std::unordered_map<uint64, std::vector<LootItem>> stored;
    std::vector<uint32> removedItemIds;
    bool LoadStoredLoot(Item* item, Player*)
    {
        if (!item || item->loot.containerGUID.value != item->guid.value)
            return false;
        auto it = stored.find(item->guid.value);
        if (it == stored.end())
            return false;
        item->loot.items = it->second;
        item->loot.unlootedCount = static_cast<uint32>(item->loot.items.size());
        item->m_lootGenerated = true;
        return true;
    }
    void RemoveStoredLootItem(ObjectGuid containerGUID, uint32 itemid, uint32 count, Loot*, uint32 itemIndex)
    {
        removedItemIds.push_back(itemid);
        auto it = stored.find(containerGUID.value);
        if (it == stored.end())
            return;
        auto& vec = it->second;
        for (auto vit = vec.begin(); vit != vec.end(); ++vit)
        {
            if (vit->itemid == itemid && vit->count == count && vit->itemIndex == itemIndex)
            {
                vec.erase(vit);
                break;
            }
        }
    }
};
static LootItemStorage lootItemStorageInstance;
static LootItemStorage* sLootItemStorage = &lootItemStorageInstance;

struct GroupReference
{
    Player* source = nullptr;
    GroupReference* nextRef = nullptr;
    Player* GetSource() const { return source; }
    GroupReference* next() const { return nextRef; }
};

struct Group
{
    GroupReference* head = nullptr;
    GroupReference* GetFirstMember() const { return head; }
};

struct Player
{
    Map* map = nullptr;
    Group* group = nullptr;
    std::unordered_map<uint64, Item> bagItems;
    Map const* FindMap() const { return map; }
    Group* GetGroup() const { return group; }
    Item const* GetItemByGuid(ObjectGuid guid) const
    {
        auto it = bagItems.find(guid.value);
        return it == bagItems.end() ? nullptr : &it->second;
    }
};

enum { MISCHOOK_ON_AFTER_LOOT_TEMPLATE_PROCESS };
struct MiscScript
{
    MiscScript(char const*, std::initializer_list<int>) {}
    virtual ~MiscScript() = default;
    virtual void OnAfterLootTemplateProcess(Loot*, LootTemplate const*, LootStore const&, Player*, bool, bool, uint16) {}
};

''' + extracted + '''

int main()
{
    ManastormRewards& rewards = ManastormRewards::Instance();
    rewards._loaded = true;
    rewards._cacheBrackets = {
        { ManastormTrackBits::Normal, 97877 },
        { ManastormTrackBits::Endgame, 1278050 },
        { ManastormTrackBits::Endgame, 1278051 },
        { ManastormTrackBits::Endgame, 1278056 },
        { ManastormTrackBits::Endgame, 1278079 }
    };

    WorldDatabase.nextRows.clear();
    rewards.LoadReleasedItemLevelCaps();
    for (uint32 stage = 0; stage <= ManastormReleaseStage::AllReleased; ++stage)
        assert(rewards._releasedItemLevelCaps[stage] == RaidRelease::MaxClassicLootItemLevel(stage));

    WorldDatabase.nextRows = {
        { { Field{1278050}, Field{99} } },
        { { Field{1278051}, Field{61} } },
        { { Field{1278056}, Field{120} } }
    };
    rewards.LoadReleasedItemLevelCaps();
    assert(rewards._releasedItemLevelCaps[0] == 65);
    assert(rewards._releasedItemLevelCaps[RaidRelease::StageHeroicDungeons] == 65);
    assert(rewards._releasedItemLevelCaps[RaidRelease::StageMoltenCore] == 83);
    assert(rewards._releasedItemLevelCaps[RaidRelease::StageNaxxramas] == 120);

    WorldDatabase.nextRows = {
        { { Field{1278050}, Field{59} } },
        { { Field{1278051}, Field{61} } }
    };
    rewards.LoadReleasedItemLevelCaps();
    assert(rewards._releasedItemLevelCaps[0] == 59);
    assert(rewards._releasedItemLevelCaps[RaidRelease::StageHeroicDungeons] == 61);
    assert(rewards._releasedItemLevelCaps[RaidRelease::StageMoltenCore] == 61);

    g_followReleaseStage = true;
    g_raidReleaseStage = 0;
    assert(rewards.GetReleasedItemLevelCap() == 59);
    g_followReleaseStage = false;
    assert(rewards.GetReleasedItemLevelCap() == std::numeric_limits<uint32>::max());
    g_followReleaseStage = true;

    sObjectMgr->items[323198] = { 323198, "@Heroic@", 4, 28, 4, 60, 61, 0, "Idol of Brutality" };
    sObjectMgr->items[17076] = { 17076, "@Molten Core@", 2, 13, 4, 60, 72, 0, "Bonereaver's Edge" };
    sObjectMgr->items[600001] = { 600001, "", 4, 5, 4, 60, 58, 0, "Stage 0 Chest" };

    ManastormGreedyDemon demon;
    demon._lootPools[QualityPoolIndex(GREEDY_ITEM_QUALITY_EPIC)] = {
        { 323198, GREEDY_ITEM_QUALITY_EPIC, 60, 80, 100, 61 },
        { 17076, GREEDY_ITEM_QUALITY_EPIC, 60, 80, 100, 72 },
        { 600001, GREEDY_ITEM_QUALITY_EPIC, 60, 80, 100, 58 }
    };

    WorldDatabase.nextRows = {
        { { Field{1278050}, Field{85} } }
    };
    rewards.LoadReleasedItemLevelCaps();
    g_raidReleaseStage = 0;
    assert(demon.SelectLootItem(GREEDY_ITEM_QUALITY_EPIC, 60) == 600001);

    demon._lootPools[QualityPoolIndex(GREEDY_ITEM_QUALITY_EPIC)].pop_back();
    assert(demon.SelectLootItem(GREEDY_ITEM_QUALITY_EPIC, 60) == 0);

    g_raidReleaseStage = RaidRelease::StageHeroicDungeons;
    assert(demon.SelectLootItem(GREEDY_ITEM_QUALITY_EPIC, 60) == 323198);

    g_raidReleaseStage = RaidRelease::StageMoltenCore;
    demon._lootPools[QualityPoolIndex(GREEDY_ITEM_QUALITY_EPIC)].erase(demon._lootPools[QualityPoolIndex(GREEDY_ITEM_QUALITY_EPIC)].begin());
    assert(demon.SelectLootItem(GREEDY_ITEM_QUALITY_EPIC, 60) == 17076);

    sObjectMgr->items[11885] = { 11885, "", 12, 0, 1, 0, 60, 0, "Shadowforge Torch" };
    sObjectMgr->items[39393] = { 39393, "", 4, 5, 4, 80, 200, 0, "WotLK Chest" };
    sObjectMgr->items[18563] = { 18563, "", 15, 0, 5, 60, 80, 0, "Bindings" };
    sObjectMgr->items[600002] = { 600002, "", 4, 5, 4, 60, 70, ITEM_FLAG_MULTI_DROP, "MultiLocked" };

    manastorm_release_loot_guard guard;
    Map privateMap{true};
    Map normalMap{false};
    Player owner;
    owner.map = &normalMap;
    owner.bagItems[42] = Item{1278050, ObjectGuid{42}};
    owner.bagItems[43] = Item{777777, ObjectGuid{43}};
    owner.bagItems[44] = Item{1278056, ObjectGuid{44}};
    owner.bagItems[45] = Item{1278051, ObjectGuid{45}};

    g_raidReleaseStage = 0;
    g_followReleaseStage = true;

    Loot worldBossLoot;
    worldBossLoot.items = { { 17076, 0, false, false, false, {}, true } };
    worldBossLoot.unlootedCount = 1;
    guard.OnAfterLootTemplateProcess(&worldBossLoot, nullptr, LootTemplates_Creature, &owner, false, false, 1);
    assert(worldBossLoot.items.size() == 1 && worldBossLoot.unlootedCount == 1);

    owner.map = &privateMap;
    Loot privateLoot;
    privateLoot.items = {
        { 11885, 0, false, true, false, {}, true },
        { 17076, 1, false, false, false, {}, true },
        { 39393, 2, false, false, true, {}, true },
        { 600002, 3, false, false, false, {}, true },
        { 18563, 4, true, false, false, {}, true },
        { 600001, 5, false, false, false, {}, true }
    };
    privateLoot.unlootedCount = 4;
    guard.OnAfterLootTemplateProcess(&privateLoot, nullptr, LootTemplates_Creature, &owner, false, false, 1);
    assert(privateLoot.items.size() == 2);
    assert(privateLoot.items[0].itemid == 11885 && privateLoot.items[0].itemIndex == 0);
    assert(privateLoot.items[1].itemid == 600001 && privateLoot.items[1].itemIndex == 1);
    assert(privateLoot.unlootedCount == 3);

    Loot itemCacheLoot;
    itemCacheLoot.containerGUID = ObjectGuid{42};
    itemCacheLoot.items = { { 17076, 0, false, false, false, {}, true } };
    itemCacheLoot.unlootedCount = 1;
    guard.OnAfterLootTemplateProcess(&itemCacheLoot, nullptr, LootTemplates_Item, &owner, true, false, 1);
    assert(itemCacheLoot.items.empty() && itemCacheLoot.unlootedCount == 0);

    Loot nonManastormContainerLoot;
    nonManastormContainerLoot.containerGUID = ObjectGuid{43};
    nonManastormContainerLoot.items = { { 17076, 0, false, false, false, {}, true } };
    nonManastormContainerLoot.unlootedCount = 1;
    guard.OnAfterLootTemplateProcess(&nonManastormContainerLoot, nullptr, LootTemplates_Item, &owner, true, false, 1);
    assert(nonManastormContainerLoot.items.size() == 1 && nonManastormContainerLoot.unlootedCount == 1);

    g_followReleaseStage = false;
    Loot unfollowedCacheLoot;
    unfollowedCacheLoot.containerGUID = ObjectGuid{42};
    unfollowedCacheLoot.items = { { 17076, 0, false, false, false, {}, true } };
    unfollowedCacheLoot.unlootedCount = 1;
    guard.OnAfterLootTemplateProcess(&unfollowedCacheLoot, nullptr, LootTemplates_Item, &owner, true, false, 1);
    assert(unfollowedCacheLoot.items.size() == 1 && unfollowedCacheLoot.unlootedCount == 1);

    // Disabled cache bracket: stage-table lookup still locks and filters cache 1278056.
    rewards._cacheBrackets.clear();
    g_followReleaseStage = true;
    g_raidReleaseStage = RaidRelease::StageHeroicDungeons;
    assert(IsManastormCacheLockedByReleaseStage(1278056));
    assert(!IsManastormCacheLockedByReleaseStage(1278051));

    Loot disabledBracketCacheLoot;
    disabledBracketCacheLoot.containerGUID = ObjectGuid{44};
    disabledBracketCacheLoot.items = { { 17076, 0, false, false, false, {}, true } };
    disabledBracketCacheLoot.unlootedCount = 1;
    guard.OnAfterLootTemplateProcess(&disabledBracketCacheLoot, nullptr, LootTemplates_Item, &owner, true, false, 1);
    assert(disabledBracketCacheLoot.items.empty() && disabledBracketCacheLoot.unlootedCount == 0);

    // Saved cache loot loaded on reopen without FillLoot removes disallowed items without rerolling eligible slots.
    sLootItemStorage->stored[45] = {
        { 17076, 0, false, false, false, {}, true, 1, false },
        { 323198, 1, false, false, false, {}, true, 1, false }
    };
    Item& reopenedCache = owner.bagItems[45];
    assert(!reopenedCache.m_lootGenerated);
    SanitizeStoredManastormCacheLoot(&owner, &reopenedCache);
    assert(reopenedCache.m_lootGenerated);
    assert(reopenedCache.loot.items.size() == 2);
    assert(reopenedCache.loot.items[0].is_looted);
    assert(!reopenedCache.loot.items[1].is_looted && reopenedCache.loot.items[1].itemid == 323198 &&
        reopenedCache.loot.items[1].itemIndex == 1);
    assert(reopenedCache.loot.unlootedCount == 1);
    assert(sLootItemStorage->removedItemIds.size() == 1 && sLootItemStorage->removedItemIds[0] == 17076);
    assert(sLootItemStorage->stored[45].size() == 1 && sLootItemStorage->stored[45][0].itemid == 323198);

    return 0;
}
'''
        cpp.write_text(harness_src)
        inc = [str(out), str(MODULE), str(ROOT / 'src/server/coa')]
        flags = (['/nologo', '/std:c++20', '/EHsc'] + ['/I' + i for i in inc] + [str(cpp), '/Fe' + str(exe)]
                 if Path(compiler).stem.lower() == 'cl'
                 else ['-std=c++20'] + ['-I' + i for i in inc] + [str(cpp), '-o', str(exe)])
        subprocess.run([compiler, *flags], cwd=out, check=True, timeout=120)
        subprocess.run([str(exe)], cwd=out, check=True, timeout=30)


def main():
    rewards = (MODULE / 'ManastormRewards.cpp').read_text()
    sources = [(MODULE / 'ManastormClientBridge.cpp', ['char const* ValidateEnter(']),
               (MODULE / 'ManastormRewards.cpp', ['bool ManastormRewards::LoadWeeklyCacheAllowance(',
                'bool ManastormRewards::BuildWeeklyCacheAllowance(',
                'bool ManastormRewards::PrepareNormalCacheReward(',
                'std::vector<ManastormRewardVisibilityRecord>\nManastormRewards::BuildVisibilityRecords('])]
    methods = '\n'.join(method(path.read_text(), signature) for path, signatures in sources for signature in signatures)
    header = (MODULE / 'ManastormRewards.h').read_text()
    allowance = method(header, 'struct ManastormWeeklyCacheAllowance') + ';'
    allowance += method(header, 'struct ManastormRewardVisibilityRecord') + ';'
    compiler = shutil.which(os.environ.get('CXX', 'cl' if os.name == 'nt' else 'c++'))
    assert compiler, 'Enable the C++20 compiler environment.'
    with tempfile.TemporaryDirectory(prefix='manastorm-release-') as directory:
        out = Path(directory)
        cpp = out / 'actual.cpp'
        exe = out / ('checks.exe' if os.name == 'nt' else 'checks')
        cpp.write_text((HERE / 'harness.cpp').read_text().replace('// ACTUAL_METHODS', methods).replace('struct ManastormWeeklyCacheAllowance;', allowance))
        flags = (['/nologo', '/std:c++20', '/EHsc', str(cpp), '/Fe' + str(exe)] if Path(compiler).stem.lower() == 'cl'
                 else ['-std=c++20', str(cpp), '-o', str(exe)])
        subprocess.run([compiler, *flags], cwd=out, check=True, timeout=120)
        subprocess.run([str(exe)], cwd=out, check=True, timeout=30)
    check_release_stages(compiler)
    check_runtime_guards(compiler)
    migrations = [ROOT / 'data/sql/updates/pending_db_characters' / name for name in
                  ['rev_1792493075163811100.sql', 'rev_1792515600000000000.sql']]
    migration = '\n'.join(path.read_text() for path in migrations)
    migration = re.sub(r'ENGINE=InnoDB DEFAULT CHARSET=utf8mb4', '', migration)
    production = (ROOT / 'src/server/database/Database/Implementation/CharacterDatabase.cpp').read_text()
    def sql(name):
        match = re.search(r'PrepareStatement\(' + name + r',\s*"([^"\n]+)"', production)
        assert match, name
        return match.group(1)
    reserve_mysql = sql('CHAR_INS_MANASTORM_WEEKLY_CACHE')
    reserve = reserve_mysql.replace('ON DUPLICATE KEY UPDATE reset_at = IF(reset_at = ? AND caches_received = ?, VALUES(reset_at), 0), caches_received = VALUES(caches_received)',
        'ON CONFLICT(guid) DO UPDATE SET reset_at = CASE WHEN reset_at = ? AND caches_received = ? THEN excluded.reset_at ELSE 0 END, caches_received = excluded.caches_received')
    assert reserve != reserve_mysql
    receipt = sql('CHAR_INS_MANASTORM_STAGE_RECEIPT')
    count = sql('CHAR_SEL_MANASTORM_WEEKLY_CACHE')
    with tempfile.TemporaryDirectory(prefix='manastorm-ledger-') as directory:
        ledger = Path(directory) / 'characters.db'
        db = sqlite3.connect(ledger)
        db.executescript(migration)
        db.executescript(migration)
        db.execute('CREATE TABLE delivered (item_id INTEGER)')
        db.execute('CREATE TABLE character_manastorm_completed_depth (guid INTEGER, mode INTEGER, track INTEGER, depth INTEGER)')
        db.execute('INSERT INTO character_manastorm_completed_depth VALUES (1,1,1,100)')
        db.commit()
        progression = (ROOT / 'modules/mod-manastorm-endless/src/ManastormProgression.cpp').read_text()
        depth_query = re.search(r'"(SELECT `mode`, `track`, `depth` "\s*"FROM `character_manastorm_completed_depth` "[^;]*?)",\s*characterGuid\)', progression)
        assert depth_query, 'completed-depth list query'
        depth_sql = ''.join(re.findall(r'"([^"]*)"', '"' + depth_query.group(1) + '"')).replace('{}', '?')
        assert db.execute(depth_sql, (2,)).fetchall() == [(0, 0, 0)]
        assert db.execute(depth_sql, (1,)).fetchall() == [(0, 0, 0), (1, 1, 100)]
        load_lists = method(progression, 'bool ManastormProgression::LoadCompletedDepthLists(')
        assert 'generation = sCompletedDepthGeneration;' in load_lists
        store = load_lists[load_lists.index('if (read && ObjectAccessor::FindConnectedPlayer('):]
        assert store.index('sCompletedDepthGeneration == generation') < store.index('try_emplace')
        for name in ('void AddCachedCompletedDepth(', 'void ManastormProgression::ForgetCompletedDepthLists('):
            assert '++sCompletedDepthGeneration;' in method(progression, name)
        after_commit = progression[progression.index('pendingCommit->coaTokenClaims.Keep();'):
                                   progression.index('AddCachedCompletedDepth(guid, pendingCommit->completedDepthIndex')]
        assert after_commit.index('if (saved == pendingCommit->savedRewardStates.end())') < \
            after_commit.index('InvalidateCharacterCache(guid)') < after_commit.index('StoreCommittedRewardState(')
        store_state = method(rewards, 'void ManastormRewards::StoreCommittedRewardState(')
        assert store_state.index('if (!online)') < store_state.index('_characterCaches.erase(itr);') < \
            store_state.index('CoATokenState.reset()')
        stage_reads = (MODULE / 'ManastormStageReads.cpp').read_text()
        assert 'MAX(depth) AS max_depth, MAX(depth = {}) AS depth_completed' in stage_reads
        load_reads = method(stage_reads, 'bool ManastormStageReads::Load(')
        assert 'Get<uint32>' not in load_reads and 'Get<uint8>' not in load_reads and 'Get<uint16>' not in load_reads
        assert load_reads.count('CAST(0 AS UNSIGNED)') == 4
        assert 'if (!offline.empty() && !ForEachRow(' in load_reads and 'JoinIds(offline)' in load_reads
        gamemode = load_reads[load_reads.index('if (!unresolvedGameMode.empty())'):
                              load_reads.index('bool const anyNormalLoot')]
        assert 'JoinIds(unresolvedGameMode)' in gamemode and 'return false' not in gamemode
        assert 'WeeklyCacheLockoutEnabled() && anyNormalLoot &&' in load_reads
        clear = sql('CHAR_SEL_MANASTORM_FIRST_CLEAR')
        assert db.execute(clear, (1,1,1,100)).fetchone()[0] == 1
        assert db.execute(clear, (1,2,1,100)).fetchone()[0] == 0
        assert db.execute(clear, (1,1,2,100)).fetchone()[0] == 0
        for number in range(1, 6):
            with db:
                db.execute(receipt, (1, 100, 1, number))
                db.execute(reserve, (1, 2000, number, 2000 if number > 1 else 0, number - 1))
                db.execute('INSERT INTO delivered VALUES (1278050)')
        assert db.execute(count, (1,)).fetchone() == (2000, 5)
        assert db.execute(count, (2,)).fetchone() == (0, 0)
        assert db.execute('SELECT COUNT(*) FROM manastorm_weekly_cache_lockout').fetchone()[0] == 1
        try:
            with db:
                db.execute('INSERT INTO delivered VALUES (1278050)')
                db.execute(receipt, (1, 100, 1, 5))
            raise AssertionError('Duplicate stage was accepted')
        except sqlite3.IntegrityError:
            pass
        try:
            with db:
                db.execute(receipt, (1, 100, 1, 6))
                db.execute(reserve, (1, 2000, 5, 2000, 4))
            raise AssertionError('Stale concurrent counter was accepted')
        except sqlite3.IntegrityError:
            pass
        assert db.execute('SELECT COUNT(*) FROM delivered').fetchone()[0] == 5
        assert db.execute('SELECT COUNT(*) FROM character_manastorm_stage_receipt').fetchone()[0] == 5
        with db:
            db.execute(receipt, (1, 100, 1, 6))
            db.execute('INSERT INTO delivered VALUES (1478052)')
        assert db.execute(count, (1,)).fetchone() == (2000, 5)
        with db:
            db.execute(reserve, (1, 3000, 1, 2000, 5))
        assert db.execute(count, (1,)).fetchone() == (3000, 1)
        try:
            with db:
                db.execute(reserve, (1, 3000, 1, 2000, 5))
            raise AssertionError('Concurrent reset doubled the new allowance')
        except sqlite3.IntegrityError:
            pass
        db.close()
        reopened = sqlite3.connect(ledger)
        reopened.executescript(migration)
        assert reopened.execute(count, (1,)).fetchone() == (3000, 1)
        assert reopened.execute('SELECT COUNT(*) FROM delivered').fetchone()[0] == 6
        reopened.close()
    print('PASS: production counter SQL replay, character isolation, expiry, duplicate-stage/concurrent counter rollback, bonus exemption and reopen persistence.')
    mysql_config = os.environ.get('MANASTORM_TEST_MYSQL_CONFIG')
    if mysql_config:
        mysql = os.environ['MANASTORM_TEST_MYSQL']
        def bind(query, values):
            for value in values:
                query = query.replace('?', str(int(value)), 1)
            assert '?' not in query
            return query + ';'
        temporary_schema = '\n'.join(path.read_text() for path in migrations).replace(
            'CREATE TABLE IF NOT EXISTS', 'CREATE TEMPORARY TABLE')
        statements = [temporary_schema,
            'CREATE TEMPORARY TABLE manastorm_test_delivery (item_id INT);',
            "SET SESSION sql_mode = '';",
            bind(reserve_mysql, (1,2000,1,0,0)),
            'START TRANSACTION;',
            bind(receipt, (1,100,1,1)),
            'INSERT INTO manastorm_test_delivery VALUES (1278050);',
            bind(reserve_mysql, (1,2000,2,2000,0)),
            'ROLLBACK;',
            "SELECT CONCAT('ROLLBACK:', COUNT(*)) FROM manastorm_test_delivery;",
            "SELECT CONCAT('RECEIPTS:', COUNT(*)) FROM character_manastorm_stage_receipt;",
            bind(reserve_mysql, (1,2000,2,2000,1)),
            bind(reserve_mysql, (1,3000,1,2000,2)),
            'START TRANSACTION;',
            bind(reserve_mysql, (1,3000,1,2000,2)),
            'ROLLBACK;',
            "SELECT CONCAT('COUNTER:',reset_at,':',caches_received) FROM manastorm_weekly_cache_lockout WHERE guid=1;",
            bind(reserve_mysql, (2,3000,255,0,0)),
            "SELECT CONCAT('MAX:',caches_received) FROM manastorm_weekly_cache_lockout WHERE guid=2;"]
        fixture_sql = '\n'.join(statements)
        suffix = uuid.uuid4().hex
        for table in ['manastorm_weekly_cache_lockout', 'character_manastorm_stage_receipt',
                      'character_manastorm_weekly_cache', 'manastorm_test_delivery']:
            fixture_sql = fixture_sql.replace(table, 'tmp_ms_' + suffix + '_' + str(len(table)))
        result = subprocess.run([mysql, '--defaults-file=' + mysql_config,
            '--database=' + os.environ['MANASTORM_TEST_MYSQL_DATABASE'], '--batch', '--force'],
            input=fixture_sql, text=True, capture_output=True, timeout=30)
        errors = [line for line in result.stderr.splitlines() if 'ERROR' in line]
        assert len(errors) == 2 and all('3819' in line for line in errors), result.stderr
        for expected in ['ROLLBACK:0','RECEIPTS:0','COUNTER:3000:1','MAX:255']:
            assert expected in result.stdout, result.stdout
        print('PASS: MySQL temporary-table counter updates, CHECK rejection without strict mode, transaction rollback, expiry and TINYINT maximum. No persistent tables changed.')



if __name__ == '__main__':
    main()
