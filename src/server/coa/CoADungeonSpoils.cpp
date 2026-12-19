/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license: https://github.com/azerothcore/azerothcore-wotlk/blob/master/LICENSE-AGPL3
 */

#include "AscensionCacheRewards.h"
#include "AscensionSpecLoot.h"
#include "CoADungeonTuning.h"
#include "CoAEconomyLog.h"
#include "Config.h"
#include "Containers.h"
#include "Creature.h"
#include "DatabaseEnv.h"
#include "DungeonHealth.h"
#include "GlobalScript.h"
#include "Group.h"
#include "Item.h"
#include "ItemScript.h"
#include "LFGMgr.h"
#include "Log.h"
#include "LootMgr.h"
#include "Mail.h"
#include "Map.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "PlayerScript.h"
#include "QueryResult.h"
#include "UnitScript.h"
#include "WorldScript.h"
#include <algorithm>
#include <array>
#include <iterator>
#include <limits>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace
{
    constexpr uint32 MarkOfTriumph = 1414502;
    constexpr uint32 DungeonSpoils = 2021814;
    constexpr uint32 DungeonSpoilsHeroic = 1202039;
    constexpr uint32 DungeonSpoilsMythic = 1027965;
    constexpr std::array<uint32, 10> BattlegroundSpoils = { 1175636, 1175637, 1175638, 1175639, 1175640,
        1675636, 1675637, 1675638, 1675639, 1675640 };
    constexpr std::array<uint32, 4> BloodGodCaches = { 1400023, 1400039, 2400039, 2500039 };
    constexpr std::array<uint32, 2> TreasuresOfAzeroth = { 1615011, 978059 };
    constexpr uint32 TreasuresHeroicPool = 978059;
    constexpr uint32 SpoilsLevelWindow = 3;

    std::unordered_set<uint32> MarkBosses;
    std::unordered_map<uint32, uint32> MarkBossPartners;
    uint32 MarkGainRate = 1;

    void LoadMarkGainRate()
    {
        MarkGainRate = std::max<uint32>(1, sConfigMgr->GetOption<uint32>("MythicPlus.MarkOfTriumph.GainRate", 1));
    }

    bool GivesMarkOfTriumph(Map const* map)
    {
        if (!map || !map->IsNonRaidDungeon() || !DungeonHealth::IsVanillaDungeon(map->GetId()))
            return false;
        return map->GetSpawnMode() == 1 || (map->GetSpawnMode() == 2 && !DungeonTuning::IsMythicPlusRun(map));
    }

    bool PlayerCanWear(Player const* player, ItemTemplate const* item)
    {
        return player->CanUseItem(item) == EQUIP_ERR_OK &&
            (!item->GetSkill() || player->GetSkillValue(item->GetSkill()));
    }

    uint32 BestArmorClass(Player const* player)
    {
        if (player->HasSkill(SKILL_PLATE_MAIL))
            return ITEM_SUBCLASS_ARMOR_PLATE;
        if (player->HasSkill(SKILL_MAIL))
            return ITEM_SUBCLASS_ARMOR_MAIL;
        if (player->HasSkill(SKILL_LEATHER))
            return ITEM_SUBCLASS_ARMOR_LEATHER;
        return ITEM_SUBCLASS_ARMOR_CLOTH;
    }

    bool IsLowerArmorClass(ItemTemplate const* item, uint32 bestArmorClass)
    {
        return item->Class == ITEM_CLASS_ARMOR && item->InventoryType != INVTYPE_CLOAK &&
            item->SubClass >= ITEM_SUBCLASS_ARMOR_CLOTH && item->SubClass < bestArmorClass;
    }

    bool AlreadyDropped(Loot const& loot, LootStoreItem const* entry)
    {
        return std::any_of(loot.items.begin(), loot.items.end(), [entry](LootItem const& dropped)
        {
            return dropped.itemid == entry->itemid;
        });
    }

    uint32 SpoilsLevelCap(Player const* player, std::list<LootStoreItem*> const& entries)
    {
        uint32 lowestLevel = std::numeric_limits<uint32>::max();
        for (LootStoreItem const* entry : entries)
            if (ItemTemplate const* item = sObjectMgr->GetItemTemplate(entry->itemid); item && !entry->reference)
                lowestLevel = std::min(lowestLevel, item->RequiredLevel);
        return std::max<uint32>(player->GetLevel(), lowestLevel);
    }

    std::vector<LootStoreItem*> SpoilsFor(Player const* player, std::list<LootStoreItem*> const& entries,
        Loot const& loot, bool levelScaled, bool wearableOnly)
    {
        std::vector<LootStoreItem*> spoils;
        uint32 const levelCap = levelScaled ? SpoilsLevelCap(player, entries) : 0;
        uint32 bestLevel = 0;
        for (LootStoreItem* entry : entries)
        {
            ItemTemplate const* item = sObjectMgr->GetItemTemplate(entry->itemid);
            if (!item || entry->reference || AlreadyDropped(loot, entry) ||
                (levelScaled && item->RequiredLevel > levelCap) ||
                (wearableOnly && !PlayerCanWear(player, item)))
                continue;
            spoils.push_back(entry);
            bestLevel = std::max(bestLevel, item->RequiredLevel);
        }

        if (levelScaled)
            std::erase_if(spoils, [bestLevel](LootStoreItem const* entry)
            {
                return sObjectMgr->GetItemTemplate(entry->itemid)->RequiredLevel + SpoilsLevelWindow < bestLevel;
            });

        if (wearableOnly)
        {
            uint32 const bestArmorClass = BestArmorClass(player);
            std::vector<LootStoreItem*> bestArmor;
            std::copy_if(spoils.begin(), spoils.end(), std::back_inserter(bestArmor),
                [bestArmorClass](LootStoreItem const* entry)
            {
                return !IsLowerArmorClass(sObjectMgr->GetItemTemplate(entry->itemid), bestArmorClass);
            });
            if (!bestArmor.empty())
                spoils = std::move(bestArmor);
        }
        return spoils;
    }

    bool IsMainStat(uint32 stat)
    {
        return stat == ITEM_MOD_STRENGTH || stat == ITEM_MOD_AGILITY || stat == ITEM_MOD_INTELLECT;
    }

    uint32 SpecMainStat(Player const* player)
    {
        for (uint32 stat : AscensionSpecLoot::ActivePrimaryStats(player))
            if (IsMainStat(stat))
                return stat;
        return 0;
    }

    double SpoilsWeight(uint32 specMainStat, ItemTemplate const* item)
    {
        if (!specMainStat)
            return 1.0;
        int32 own = 0;
        int32 biggest = 0;
        for (auto const& [type, value] : AscensionSpecLoot::TemplateStats(item))
        {
            if (!IsMainStat(type) || value <= 0)
                continue;
            if (type == specMainStat)
                own += value;
            biggest = std::max(biggest, value);
        }
        if (!own)
            return 1.0;
        return own >= biggest ? 3.0 : 2.0;
    }

    LootStoreItem* PickSpoils(Player const* player, std::vector<LootStoreItem*> const& spoils)
    {
        std::vector<LootStoreItem*> const preferred = AscensionSpecLoot::PreferProfile(player, spoils,
            [](LootStoreItem const* entry) { return AscensionSpecLoot::ViewOf(sObjectMgr->GetItemTemplate(entry->itemid)); });
        if (!preferred.empty())
            return Acore::Containers::SelectRandomContainerElement(preferred);

        uint32 const specMainStat = SpecMainStat(player);
        return *Acore::Containers::SelectRandomWeightedContainerElement(spoils,
            [specMainStat](LootStoreItem const* entry)
        {
            return SpoilsWeight(specMainStat, sObjectMgr->GetItemTemplate(entry->itemid));
        });
    }

    bool InDungeonFinderGroup(Player const* player)
    {
        Group const* group = player->GetGroup();
        return group && group->isLFGGroup();
    }

    void GrantOrMail(Player* player, uint32 itemId, uint32 count)
    {
        ItemPosCountVec dest;
        if (player->CanStoreNewItem(NULL_BAG, NULL_SLOT, dest, itemId, count) == EQUIP_ERR_OK)
        {
            if (Item* item = player->StoreNewItem(dest, itemId, true))
            {
                player->SendNewItem(item, count, true, false);
                return;
            }
        }

        ItemTemplate const* proto = sObjectMgr->GetItemTemplate(itemId);
        if (!proto)
            return;
        uint32 const stackSize = std::max<uint32>(1, proto->GetMaxStackSize());

        CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
        while (count)
        {
            MailDraft draft("Dungeon Reward", "Your bags were full, so your dungeon reward was sent by mail.");
            for (uint32 stacks = 0; count && stacks < MAX_MAIL_ITEMS; ++stacks)
            {
                uint32 const stack = std::min(count, stackSize);
                Item* item = Item::CreateItem(itemId, stack, player);
                if (!item)
                {
                    count = 0;
                    break;
                }
                item->SaveToDB(trans);
                draft.AddItem(item);
                count -= stack;
            }
            draft.SendMailTo(trans, MailReceiver(player), MailSender(player));
        }
        CharacterDatabase.CommitTransaction(trans);
    }

    bool QueuedRandomDungeon(Player const* player)
    {
        if (!InDungeonFinderGroup(player))
            return false;
        lfg::LfgDungeonSet const& selected = sLFGMgr->GetSelectedDungeons(player->GetGUID());
        lfg::LFGDungeonData const* dungeon = selected.empty() ? nullptr : sLFGMgr->GetLFGDungeon(*selected.begin());
        return dungeon && dungeon->type == lfg::LFG_TYPE_RANDOM;
    }

    bool IsDungeonSpoils(Item const* item)
    {
        return item && item->GetTemplate()->HasFlag(ITEM_FLAG_HAS_LOOT) &&
            item->GetTemplate()->ScriptId == sObjectMgr->GetScriptId("item_coa_dungeon_spoils");
    }

    void OpenDungeonSpoils(Player* player, Item* item)
    {
        if (!player->IsAlive())
        {
            player->SendEquipError(EQUIP_ERR_YOU_ARE_DEAD, item, nullptr);
            return;
        }
        if (player->IsInCombat())
        {
            player->SendEquipError(EQUIP_ERR_NOT_IN_COMBAT, item, nullptr);
            return;
        }
        player->SendEquipError(EQUIP_ERR_NONE, item, nullptr);

        Loot loot;
        loot.containerGUID = item->GetGUID();
        loot.FillLoot(item->GetEntry(), LootTemplates_Item, player, true, true);

        std::vector<AscensionCacheRewards::Reward> rewards;
        for (uint32 slot = 0; slot < loot.GetMaxSlotInLootFor(player); ++slot)
        {
            LootItem const* reward = loot.LootItemInSlot(slot, player);
            if (!reward)
                continue;
            ItemTemplate const* proto = sObjectMgr->GetItemTemplate(reward->itemid);
            if (!proto)
                continue;
            rewards.push_back({ reward->itemid, uint16(proto->ItemLevel), 0, uint8(proto->SubClass),
                uint32(reward->count ? reward->count : 1), reward->randomPropertyId });
        }
        AscensionCacheRewards::Deliver(player, rewards, item);
    }
}

class item_coa_dungeon_spoils final : public ItemScript
{
public:
    item_coa_dungeon_spoils() : ItemScript("item_coa_dungeon_spoils") { }

    bool OnUse(Player* player, Item* item, SpellCastTargets const&) override
    {
        if (!IsDungeonSpoils(item))
            return false;
        OpenDungeonSpoils(player, item);
        return true;
    }
};

class CoADungeonSpoilsOpen final : public PlayerScript
{
public:
    CoADungeonSpoilsOpen() : PlayerScript("CoADungeonSpoilsOpen", { PLAYERHOOK_ON_BEFORE_OPEN_ITEM }) { }

    bool OnPlayerBeforeOpenItem(Player* player, Item* item) override
    {
        if (!IsDungeonSpoils(item))
            return true;
        ObjectGuid const spoils = item->GetGUID();
        OpenDungeonSpoils(player, item);
        player->SendLootRelease(spoils);
        return false;
    }
};

class CoADungeonSpoilsLevel final : public GlobalScript
{
public:
    CoADungeonSpoilsLevel() : GlobalScript("CoADungeonSpoilsLevel", { GLOBALHOOK_ON_BEFORE_LOOT_EQUAL_CHANCED }) { }

    bool OnBeforeLootEqualChanced(Player const* player, std::list<LootStoreItem*> entries, Loot& loot,
        LootStore const& store) override
    {
        if (!player || &store != &LootTemplates_Item)
            return true;
        Item const* container = player->GetItemByGuid(loot.containerGUID);
        if (!container || !IsSpoilsBag(container->GetEntry()))
            return true;
        if (IsTreasuresOfAzeroth(container->GetEntry()) && !IsTreasuresHeroicPool(entries))
            return true;

        bool const levelScaled = container->GetEntry() == DungeonSpoils || IsBattlegroundSpoils(container->GetEntry());
        std::vector<LootStoreItem*> spoils = SpoilsFor(player, entries, loot, levelScaled, true);
        if (spoils.empty())
            spoils = SpoilsFor(player, entries, loot, levelScaled, false);
        if (!spoils.empty())
            loot.AddItem(*PickSpoils(player, spoils));
        return false;
    }

private:
    static bool IsSpoilsBag(uint32 entry)
    {
        return entry == DungeonSpoils || entry == DungeonSpoilsHeroic || entry == DungeonSpoilsMythic ||
            IsBattlegroundSpoils(entry) || std::ranges::find(BloodGodCaches, entry) != BloodGodCaches.end() ||
            IsTreasuresOfAzeroth(entry);
    }

    static bool IsTreasuresOfAzeroth(uint32 entry)
    {
        return std::ranges::find(TreasuresOfAzeroth, entry) != TreasuresOfAzeroth.end();
    }

    static bool IsTreasuresHeroicPool(std::list<LootStoreItem*> const& entries)
    {
        LootTemplate const* pool = LootTemplates_Reference.GetLootFor(TreasuresHeroicPool);
        if (!pool || entries.empty())
            return false;
        std::vector<LootStoreItem const*> poolItems;
        pool->CollectItems(poolItems);
        return std::ranges::find(poolItems, entries.front()) != poolItems.end();
    }

    static bool IsBattlegroundSpoils(uint32 entry)
    {
        return std::ranges::find(BattlegroundSpoils, entry) != BattlegroundSpoils.end();
    }
};

class CoADungeonFinalBossReward final : public GlobalScript
{
public:
    CoADungeonFinalBossReward()
        : GlobalScript("CoADungeonFinalBossReward", { GLOBALHOOK_ON_AFTER_UPDATE_ENCOUNTER_STATE }) { }

    void OnAfterUpdateEncounterState(Map* map, EncounterCreditType, uint32, Unit*, Difficulty,
        std::list<DungeonEncounter const*> const*, uint32 dungeonCompleted, bool) override
    {
        if (!dungeonCompleted || !map || !map->IsNonRaidDungeon() || !DungeonHealth::IsVanillaDungeon(map->GetId()))
            return;
        uint32 const reward = FinalBossReward(map);
        if (!reward)
            return;
        bool const mythicSpoils = map->GetSpawnMode() == 2;
        map->DoForAllPlayers([reward, mythicSpoils](Player* player)
        {
            CoAEconomyLog::GainScope scope(player, CoAEconomyLog::Tag(CoAEconomyEvent::Reward, CoAGrantSource::DungeonBoss));
            if (reward != DungeonSpoils || !InDungeonFinderGroup(player))
                GrantOrMail(player, reward, reward == MarkOfTriumph ? MarkGainRate : 1);
            if (mythicSpoils && !QueuedRandomDungeon(player))
                GrantOrMail(player, DungeonSpoilsMythic, 1);
        });
    }

private:
    static uint32 FinalBossReward(Map const* map)
    {
        if (map->GetSpawnMode() == 0)
            return DungeonSpoils;
        return GivesMarkOfTriumph(map) ? MarkOfTriumph : 0;
    }
};

class CoADungeonBossMarkLoad final : public WorldScript
{
public:
    CoADungeonBossMarkLoad()
        : WorldScript("CoADungeonBossMarkLoad", { WORLDHOOK_ON_STARTUP, WORLDHOOK_ON_AFTER_CONFIG_LOAD }) { }

    void OnAfterConfigLoad(bool) override
    {
        LoadMarkGainRate();
    }

    void OnStartup() override
    {
        LoadMarkGainRate();
        MarkBosses.clear();
        if (QueryResult result = WorldDatabase.Query("SELECT entry FROM coa_dungeon_mark_bosses"))
        {
            do
            {
                MarkBosses.insert(result->Fetch()[0].Get<uint32>());
            } while (result->NextRow());
        }
        LOG_INFO("server.loading", ">> Loaded {} CoA dungeon bosses that give a Mark of Triumph on Heroic and Mythic", MarkBosses.size());
        MarkBossPartners.clear();
        if (QueryResult result = WorldDatabase.Query("SELECT entry, partner FROM coa_dungeon_mark_boss_pairs"))
        {
            do
            {
                Field* fields = result->Fetch();
                MarkBossPartners[fields[0].Get<uint32>()] = fields[1].Get<uint32>();
            } while (result->NextRow());
        }
    }
};

class CoADungeonBossMark final : public UnitScript
{
public:
    CoADungeonBossMark() : UnitScript("CoADungeonBossMark", true, { UNITHOOK_ON_UNIT_DEATH }) { }

    void OnUnitDeath(Unit* unit, Unit*) override
    {
        Creature const* boss = unit ? unit->ToCreature() : nullptr;
        if (!boss || !MarkBosses.count(boss->GetEntry()) || !GivesMarkOfTriumph(boss->GetMap()))
            return;
        if (PartnerStillAlive(boss))
            return;
        boss->GetMap()->DoForAllPlayers([](Player* player)
        {
            CoAEconomyLog::GainScope scope(player, CoAEconomyLog::Tag(CoAEconomyEvent::Reward, CoAGrantSource::DungeonBoss));
            GrantOrMail(player, MarkOfTriumph, MarkGainRate);
        });
    }

private:
    static bool PartnerStillAlive(Creature const* boss)
    {
        auto const partner = MarkBossPartners.find(boss->GetEntry());
        return partner != MarkBossPartners.end() && boss->FindNearestCreature(partner->second, 200.0f, true);
    }
};

void AddSC_CoADungeonSpoils()
{
    new item_coa_dungeon_spoils();
    new CoADungeonSpoilsOpen();
    new CoADungeonSpoilsLevel();
    new CoADungeonFinalBossReward();
    new CoADungeonBossMarkLoad();
    new CoADungeonBossMark();
}
