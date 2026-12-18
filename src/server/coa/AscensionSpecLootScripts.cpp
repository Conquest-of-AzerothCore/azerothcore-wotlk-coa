/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionSpecLoot.h"
#include "AscensionSpecialization.h"
#include "Chat.h"
#include "CommandScript.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "WorldScript.h"
#include <algorithm>
#include <map>
#include <vector>

using namespace Acore::ChatCommands;

namespace
{
char const* RoleName(AscensionSpecLoot::SpecRole role)
{
    switch (role)
    {
        case AscensionSpecLoot::SpecRole::Tank:
            return "Tank";
        case AscensionSpecLoot::SpecRole::Healer:
            return "Healer";
        default:
            return "Damage";
    }
}

char const* ArmorName(uint32 subClass)
{
    switch (subClass)
    {
        case ITEM_SUBCLASS_ARMOR_CLOTH:
            return "Cloth";
        case ITEM_SUBCLASS_ARMOR_LEATHER:
            return "Leather";
        case ITEM_SUBCLASS_ARMOR_MAIL:
            return "Mail";
        case ITEM_SUBCLASS_ARMOR_PLATE:
            return "Plate";
        default:
            return "any";
    }
}

class ascension_spec_loot_world : public WorldScript
{
public:
    ascension_spec_loot_world()
        : WorldScript("ascension_spec_loot_world", { WORLDHOOK_ON_STARTUP, WORLDHOOK_ON_AFTER_CONFIG_LOAD }) { }

    void OnStartup() override
    {
        AscensionSpecLoot::LoadProfiles();
    }

    void OnAfterConfigLoad(bool reload) override
    {
        if (reload)
            AscensionSpecLoot::LoadProfiles();
    }
};

class ascension_spec_loot_commands : public CommandScript
{
public:
    ascension_spec_loot_commands() : CommandScript("ascension_spec_loot_commands") { }

    ChatCommandTable GetCommands() const override
    {
        static ChatCommandTable specLootTable =
        {
            { "profile", HandleProfile, SEC_GAMEMASTER, Console::No },
            { "sim", HandleSimulate, SEC_GAMEMASTER, Console::No },
            { "reload", HandleReload, SEC_ADMINISTRATOR, Console::Yes },
        };
        static ChatCommandTable commandTable =
        {
            { "specloot", specLootTable },
        };
        return commandTable;
    }

    static Player* Target(ChatHandler* handler)
    {
        Player* target = handler->getSelectedPlayer();
        return target ? target : handler->GetSession()->GetPlayer();
    }

    static bool HandleProfile(ChatHandler* handler)
    {
        Player* player = Target(handler);
        uint32 const specId = GetAscensionActiveSpecialization(player);
        std::optional<AscensionSpecLoot::Profile> const profile = AscensionSpecLoot::ActiveProfile(player);
        if (!profile)
        {
            handler->PSendSysMessage("{}: spec {} has no loot profile, caches use the primary stats.",
                player->GetName(), specId);
            return true;
        }

        auto const& w = profile->Weights;
        handler->PSendSysMessage("{}: spec {} role {} armor {} weapon styles 0x{:02X} school {}", player->GetName(),
            specId, RoleName(profile->Role), ArmorName(profile->ArmorSubclass), profile->WeaponStyles,
            profile->UsesSpellPower() ? "Spell Power" : "Attack Power");
        handler->PSendSysMessage("Str {:.2f} Agi {:.2f} Int {:.2f} Spi {:.2f} Sta {:.2f} | SP {:.2f} AP {:.2f} RAP {:.2f}",
            w[ITEM_MOD_STRENGTH], w[ITEM_MOD_AGILITY], w[ITEM_MOD_INTELLECT], w[ITEM_MOD_SPIRIT], w[ITEM_MOD_STAMINA],
            w[ITEM_MOD_SPELL_POWER], w[ITEM_MOD_ATTACK_POWER], w[ITEM_MOD_RANGED_ATTACK_POWER]);
        handler->PSendSysMessage("Crit {:.2f} Hit {:.2f} Haste {:.2f} Exp {:.2f} ArP {:.2f} MP5 {:.2f} | Def {:.2f} "
            "Dodge {:.2f} Parry {:.2f} Block {:.2f} BlockValue {:.2f}",
            w[ITEM_MOD_CRIT_RATING], w[ITEM_MOD_HIT_RATING], w[ITEM_MOD_HASTE_RATING], w[ITEM_MOD_EXPERTISE_RATING],
            w[ITEM_MOD_ARMOR_PENETRATION_RATING], w[ITEM_MOD_MANA_REGENERATION], w[ITEM_MOD_DEFENSE_SKILL_RATING],
            w[ITEM_MOD_DODGE_RATING], w[ITEM_MOD_PARRY_RATING], w[ITEM_MOD_BLOCK_RATING], w[ITEM_MOD_BLOCK_VALUE]);
        return true;
    }

    static bool HandleSimulate(ChatHandler* handler, Optional<uint32> draws)
    {
        Player* player = Target(handler);
        uint32 const count = std::clamp<uint32>(draws.value_or(200), 1, 5000);
        uint32 const level = player->GetLevel();

        std::vector<ItemTemplate const*> pool;
        for (auto const& [entry, item] : *sObjectMgr->GetItemTemplateStore())
        {
            if ((item.Class != ITEM_CLASS_ARMOR && item.Class != ITEM_CLASS_WEAPON) || item.Quality < ITEM_QUALITY_RARE ||
                item.Quality > ITEM_QUALITY_EPIC || item.RequiredLevel > level || item.RequiredLevel + 5 < level ||
                !item.StatsCount || player->CanUseItem(&item) != EQUIP_ERR_OK ||
                (item.GetSkill() && !player->GetSkillValue(item.GetSkill())))
                continue;
            pool.push_back(&item);
        }
        if (pool.empty())
        {
            handler->SendSysMessage("No rare or epic gear in the level window.");
            return true;
        }

        uint32 spellPower = 0;
        uint32 tank = 0;
        uint32 healer = 0;
        std::map<std::string, uint32> kinds;
        std::map<uint32, uint32> picked;
        for (uint32 draw = 0; draw < count; ++draw)
        {
            std::vector<ItemTemplate const*> const choices = AscensionSpecLoot::PreferSpecialization(player, pool,
                [](ItemTemplate const* item) { return item; });
            ItemTemplate const* item = choices[urand(0, uint32(choices.size() - 1))];
            AscensionSpecLoot::StatList const stats = AscensionSpecLoot::TemplateStats(item);
            spellPower += AscensionSpecLoot::HasSpellPower(stats);
            tank += AscensionSpecLoot::HasTankStats(stats);
            healer += AscensionSpecLoot::HasHealerStats(stats);
            ++picked[item->ItemId];
            if (item->Class == ITEM_CLASS_WEAPON)
                ++kinds["weapon"];
            else if (item->SubClass >= ITEM_SUBCLASS_ARMOR_CLOTH && item->SubClass <= ITEM_SUBCLASS_ARMOR_PLATE &&
                item->InventoryType != INVTYPE_CLOAK)
                ++kinds[ArmorName(item->SubClass)];
            else
                ++kinds["other"];
        }

        auto percent = [count](uint32 value) { return 100.0f * float(value) / float(count); };
        handler->PSendSysMessage("{} draws from {} rare/epic items (level {}-{}): Spell Power {:.0f}%, tank stats {:.0f}%, "
            "Spirit/MP5 {:.0f}%", count, pool.size(), level > 5 ? level - 5 : 0, level, percent(spellPower),
            percent(tank), percent(healer));
        std::string kindLine;
        for (auto const& [kind, amount] : kinds)
            kindLine += Acore::StringFormat("{} {:.0f}%  ", kind, percent(amount));
        handler->SendSysMessage(kindLine);

        std::vector<std::pair<uint32, uint32>> top(picked.begin(), picked.end());
        std::sort(top.begin(), top.end(), [](auto const& a, auto const& b) { return a.second > b.second; });
        for (std::size_t index = 0; index < std::min<std::size_t>(top.size(), 8); ++index)
            if (ItemTemplate const* item = sObjectMgr->GetItemTemplate(top[index].first))
                handler->PSendSysMessage("  {}x |cffffffff|Hitem:{}:0:0:0:0:0:0:0:0|h[{}]|h|r", top[index].second,
                    item->ItemId, item->Name1);
        return true;
    }

    static bool HandleReload(ChatHandler* handler)
    {
        AscensionSpecLoot::LoadProfiles();
        handler->SendSysMessage("Specialization loot profiles reloaded.");
        return true;
    }
};
}

void AddSC_AscensionSpecLoot()
{
    new ascension_spec_loot_world();
    new ascension_spec_loot_commands();
}
