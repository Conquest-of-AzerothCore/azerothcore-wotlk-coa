/*
 * Zul'Gurub flex loot: the seven bosses that share the Zandalar set pool keep
 * their loot tables as the 10-14 player baseline and add extra Zandalar pieces
 * for larger raids (coa_zg_flex_item_count), drawn without repeats from the
 * pieces of the map's raid difficulty (coa_zg_flex_item_pool). The boss is
 * matched on its base entry, as in FlexLoot.cpp, and the difficulty comes from
 * the map's spawn mode.
 */

#include "Creature.h"
#include "DatabaseEnv.h"
#include "Field.h"
#include "Log.h"
#include "LootMgr.h"
#include "Map.h"
#include "Player.h"
#include "QueryResult.h"
#include "Random.h"
#include "ScriptMgr.h"

#include "FlexHealth.h"
#include "ZulGurubFlexLoot.h"

#include <map>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace
{
    std::unordered_set<uint32> g_zgFlexBosses;
    std::unordered_map<uint8, std::vector<uint32>> g_zgFlexPoolByDifficulty;
    std::map<uint32, uint32> g_zgFlexExtraByMinPlayers;

    void LoadZulGurubFlexLoot()
    {
        g_zgFlexBosses.clear();
        g_zgFlexPoolByDifficulty.clear();
        g_zgFlexExtraByMinPlayers.clear();

        if (QueryResult result = WorldDatabase.Query("SELECT CreatureEntry FROM coa_zg_flex_loot_boss"))
        {
            do
            {
                g_zgFlexBosses.insert(result->Fetch()[0].Get<uint32>());
            } while (result->NextRow());
        }

        if (QueryResult result = WorldDatabase.Query("SELECT RaidDifficulty, ItemEntry FROM coa_zg_flex_item_pool"))
        {
            do
            {
                Field* f = result->Fetch();
                g_zgFlexPoolByDifficulty[f[0].Get<uint8>()].push_back(f[1].Get<uint32>());
            } while (result->NextRow());
        }

        if (QueryResult result = WorldDatabase.Query("SELECT MinPlayers, ExtraItems FROM coa_zg_flex_item_count"))
        {
            do
            {
                Field* f = result->Fetch();
                g_zgFlexExtraByMinPlayers[f[0].Get<uint8>()] = f[1].Get<uint8>();
            } while (result->NextRow());
        }

        LOG_INFO("server.loading", ">> Loaded {} Zul'Gurub flex loot bosses", uint32(g_zgFlexBosses.size()));
    }

    class coa_zg_flex_loot : public MiscScript
    {
    public:
        coa_zg_flex_loot() : MiscScript("coa_zg_flex_loot", { MISCHOOK_ON_AFTER_LOOT_TEMPLATE_PROCESS }) { }

        void OnAfterLootTemplateProcess(Loot* loot, LootTemplate const* /*tab*/, LootStore const& store,
            Player* lootOwner, bool /*personal*/, bool /*noEmptyError*/, uint16 lootMode) override
        {
            Map* map = lootOwner ? lootOwner->FindMap() : nullptr;
            if (!loot || !map || &store != &LootTemplates_Creature || !lootMode ||
                map->IsScriptedPrivateInstance())
                return;

            Creature const* creature = map->GetCreature(loot->sourceWorldObjectGUID);
            if (!creature || !g_zgFlexBosses.contains(creature->GetEntry() % 100000))
                return;

            uint32 const draws = coa_zg_flex::ExtraDraws(g_zgFlexExtraByMinPlayers, coa_flex::CountPlayers(map));
            if (!draws || loot->items.size() >= MAX_NR_LOOT_ITEMS)
                return;

            auto poolIt = g_zgFlexPoolByDifficulty.find(uint8(map->GetSpawnMode()));
            if (poolIt == g_zgFlexPoolByDifficulty.end())
                return;

            std::vector<uint32> alreadyInLoot;
            for (LootItem const& item : loot->items)
                alreadyInLoot.push_back(item.itemid);

            for (uint32 itemId : coa_zg_flex::DrawPieces(poolIt->second, alreadyInLoot, draws,
                     MAX_NR_LOOT_ITEMS - loot->items.size(), [](uint32 size) { return urand(0, size - 1); }))
                loot->AddItem(LootStoreItem(itemId, 0, 100.0f, false, LOOT_MODE_DEFAULT, 0, 1, 1));
        }
    };

    class coa_zg_flex_loot_loader : public WorldScript
    {
    public:
        coa_zg_flex_loot_loader() : WorldScript("coa_zg_flex_loot_loader") { }

        void OnAfterConfigLoad(bool /*reload*/) override
        {
            LoadZulGurubFlexLoot();
        }
    };
}

void AddCoaZulGurubFlexLootScripts()
{
    new coa_zg_flex_loot();
    new coa_zg_flex_loot_loader();
}
