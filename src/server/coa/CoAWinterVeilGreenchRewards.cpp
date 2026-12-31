/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "CoAWinterVeilGreench.h"
#include "AscensionSpecLoot.h"
#include "AscensionVanityOwnership.h"
#include "CoAEconomyLog.h"
#include "CoAGreenchRules.h"
#include "Creature.h"
#include "DatabaseEnv.h"
#include "GameTime.h"
#include "Item.h"
#include "Log.h"
#include "LootMgr.h"
#include "Mail.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "Timer.h"
#include "WorldPacket.h"
#include "WorldSession.h"
#include <algorithm>
#include <ctime>
#include <optional>

using namespace Greench;

namespace
{
constexpr uint32 ITEM_BAZAAR_TOKEN = 975001;
constexpr uint32 ITEM_MARK_OF_TRIUMPH = 1414502;
constexpr uint32 GIFT_TOKENS = 500;
constexpr uint32 GIFT_MARKS = 100;

std::int64_t LocalDayNumber(int year, int month, int day)
{
    std::tm tm{};
    tm.tm_year = year - 1900;
    tm.tm_mon = month - 1;
    tm.tm_mday = day;
    tm.tm_hour = 12;
    tm.tm_isdst = -1;
    return std::int64_t(std::mktime(&tm)) / 86400;
}

std::int64_t SecondsSinceGiftAnchor(Settings const& settings)
{
    std::time_t const now = GameTime::GetGameTime().count();
    std::tm local{};
    localtime_r(&now, &local);
    std::int64_t const today = LocalDayNumber(local.tm_year + 1900, local.tm_mon + 1, local.tm_mday);
    std::int64_t const days =
        today - LocalDayNumber(settings.giftAnchorYear, settings.giftAnchorMonth, settings.giftAnchorDay);
    return days * DAY + local.tm_hour * HOUR + local.tm_min * MINUTE + local.tm_sec;
}

bool HasClaimed(Player* player, std::int64_t period)
{
    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_SEL_COA_GREENCH_GIFT);
    stmt->SetData(0, player->GetGUID().GetCounter());
    if (PreparedQueryResult result = CharacterDatabase.Query(stmt))
        return (*result)[0].Get<int64>() == period;
    return false;
}

void GiveOrMail(Player* player, uint32 itemId, uint32 count, CharacterDatabaseTransaction trans)
{
    ItemPosCountVec dest;
    if (player->CanStoreNewItem(NULL_BAG, NULL_SLOT, dest, itemId, count) == EQUIP_ERR_OK)
    {
        if (Item* item = player->StoreNewItem(dest, itemId, true))
            player->SendNewItem(item, count, true, false);
        return;
    }

    if (Item* item = Item::CreateItem(itemId, count, player))
    {
        item->SaveToDB(trans);
        MailDraft("Greench's Returned Present", "Your bags were full, so Greatfather Winter sent your gift by mail.")
            .AddItem(item)
            .SendMailTo(trans, MailReceiver(player), MailSender(MAIL_CREATURE, NPC_GREATFATHER_WINTER));
    }
}
}

void Greench::GrantRewards(Creature* boss, Participants const& participants)
{
    Settings const settings = LoadSettings();
    std::optional<std::int64_t> const period =
        CoAGreench::GiftPeriod(SecondsSinceGiftAnchor(settings), settings.giftPeriodSeconds);
    uint32 given = 0;
    for (ObjectGuid const& guid : participants.All())
    {
        Player* player = ObjectAccessor::GetPlayer(*boss, guid);
        if (!player)
            continue;

        if (!CoAGreench::IsEligible(player->GetLevel(), participants.HasHelped(guid), player->GetZoneId()))
            continue;
        if (period && HasClaimed(player, *period))
            continue;

        CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
        if (period)
        {
            CharacterDatabasePreparedStatement* claim = CharacterDatabase.GetPreparedStatement(CHAR_REP_COA_GREENCH_GIFT);
            claim->SetData(0, player->GetGUID().GetCounter());
            claim->SetData(1, *period);
            trans->Append(claim);
        }
        GiveOrMail(player, ITEM_RETURNED_PRESENT, 1, trans);
        GiveOrMail(player, ITEM_BAZAAR_TOKEN, GIFT_TOKENS, trans);
        GiveOrMail(player, ITEM_MARK_OF_TRIUMPH, GIFT_MARKS, trans);
        player->SaveInventoryAndGoldToDB(trans);
        CharacterDatabase.CommitTransaction(trans);
        CoAEconomyLog::AddTokensEarned(player, int32(GIFT_TOKENS), CoATokenSource::Other);
        ++given;
    }

    LOG_INFO("scripts", "The Abominable Greench {} surrendered: {} participants, {} gifts.", boss->GetGUID().ToString(),
        participants.All().size(), given);
}

LootStoreItem* Greench::PickPresentItem(Player const* player, std::list<LootStoreItem*> const& entries, Loot const& loot)
{
    std::vector<LootStoreItem*> usable;
    for (LootStoreItem* entry : entries)
    {
        ItemTemplate const* item = sObjectMgr->GetItemTemplate(entry->itemid);
        if (!item || entry->reference || (item->Class != ITEM_CLASS_WEAPON && item->Class != ITEM_CLASS_ARMOR) ||
            player->CanUseItem(item) != EQUIP_ERR_OK || (item->GetSkill() && !player->GetSkillValue(item->GetSkill())) ||
            (item->Class == ITEM_CLASS_ARMOR && !AscensionSpecLoot::HasWearableStats(item)))
            continue;
        usable.push_back(entry);
    }

    usable = CoAGreench::WithoutTaken(usable, [&loot](LootStoreItem const* entry)
    {
        return std::any_of(loot.items.begin(), loot.items.end(),
            [entry](LootItem const& taken) { return taken.itemid == entry->itemid; });
    });

    AscensionSpecLoot::PrimaryStats const stats = AscensionSpecLoot::ActivePrimaryStats(player);
    bool const tank = CoAGreench::IsTankSpec(stats);
    auto const hasTankStats = [](LootStoreItem const* entry)
    {
        return CoAGreench::HasTankStats(AscensionSpecLoot::TemplateStats(sObjectMgr->GetItemTemplate(entry->itemid)));
    };
    if (!tank)
        usable = CoAGreench::FilterForRole(false, usable, hasTankStats);
    if (usable.empty())
        return nullptr;

    usable = AscensionSpecLoot::PreferFit(usable, [&stats](LootStoreItem const* entry)
    {
        return AscensionSpecLoot::ItemFit(stats, sObjectMgr->GetItemTemplate(entry->itemid));
    });
    if (tank)
        usable = CoAGreench::FilterForRole(true, usable, hasTankStats);
    return usable[urand(0, uint32(usable.size() - 1))];
}

namespace
{
bool KnowsTaughtSpell(Player const* player, uint32 itemId)
{
    ItemTemplate const* proto = sObjectMgr->GetItemTemplate(itemId);
    if (!proto)
        return false;
    for (auto const& spell : proto->Spells)
        if (spell.SpellTrigger == ITEM_SPELLTRIGGER_LEARN_SPELL_ID && spell.SpellId > 0 &&
            player->HasSpell(uint32(spell.SpellId)))
            return true;
    return false;
}

class greench_present_loot : public GlobalScript
{
public:
    greench_present_loot() : GlobalScript("greench_present_loot",
        { GLOBALHOOK_ON_BEFORE_LOOT_EQUAL_CHANCED, GLOBALHOOK_ON_AFTER_REF_COUNT, GLOBALHOOK_ON_ITEM_ROLL }) { }

    bool OnItemRoll(Player const* player, LootStoreItem const* item, float& chance, Loot& loot,
        LootStore const& store) override
    {
        if (!player || !item || item->reference || &store != &LootTemplates_Item)
            return true;
        Item const* container = player->GetItemByGuid(loot.containerGUID);
        if (!container || container->GetEntry() != ITEM_RETURNED_PRESENT)
            return true;
        if (KnowsTaughtSpell(player, item->itemid) || AscensionVanityOwnership::OwnsItem(player, item->itemid))
            chance = 0.0f;
        return true;
    }

    void OnAfterRefCount(Player const* player, LootStoreItem* item, Loot& loot, bool, uint16, uint32& maxcount,
        LootStore const& store) override
    {
        if (!player || !item || &store != &LootTemplates_Item || item->reference != int32(REF_PRESENT_GEAR))
            return;
        Item const* container = player->GetItemByGuid(loot.containerGUID);
        if (container && container->GetEntry() == ITEM_RETURNED_PRESENT)
            maxcount = item->maxcount;
    }

    bool OnBeforeLootEqualChanced(Player const* player, std::list<LootStoreItem*> entries, Loot& loot,
        LootStore const& store) override
    {
        if (!player || &store != &LootTemplates_Item)
            return true;
        Item const* container = player->GetItemByGuid(loot.containerGUID);
        if (!container || container->GetEntry() != ITEM_RETURNED_PRESENT)
            return true;

        if (LootStoreItem* chosen = PickPresentItem(player, entries, loot))
            loot.AddItem(*chosen);
        return false;
    }
};
}

class greench_gift_delete : public PlayerScript
{
public:
    greench_gift_delete() : PlayerScript("greench_gift_delete", { PLAYERHOOK_ON_DELETE_FROM_DB }) { }

    void OnPlayerDeleteFromDB(CharacterDatabaseTransaction trans, uint32 guid) override
    {
        CharacterDatabasePreparedStatement* statement = CharacterDatabase.GetPreparedStatement(CHAR_DEL_COA_GREENCH_GIFT);
        statement->SetData(0, guid);
        trans->Append(statement);
    }
};

class greench_present_level : public PlayerScript
{
public:
    greench_present_level() : PlayerScript("greench_present_level", { PLAYERHOOK_ON_BEFORE_OPEN_ITEM }) { }

    bool OnPlayerBeforeOpenItem(Player* player, Item* item) override
    {
        ItemTemplate const* proto = item->GetTemplate();
        if (item->GetEntry() != ITEM_RETURNED_PRESENT || player->GetLevel() >= proto->RequiredLevel)
            return true;
        player->SendEquipError(EQUIP_ERR_CANT_EQUIP_LEVEL_I, item, nullptr, proto->ItemId);
        player->SendLootRelease(item->GetGUID());
        return false;
    }
};

class greench_raid_lockout : public ServerScript
{
public:
    greench_raid_lockout() : ServerScript("greench_raid_lockout", { SERVERHOOK_CAN_PACKET_SEND }) { }

    bool CanPacketSend(WorldSession* session, WorldPacket const& packet) override
    {
        if (packet.GetOpcode() != SMSG_RAID_INSTANCE_INFO || !packet.size())
            return true;
        Player* player = session ? session->GetPlayer() : nullptr;
        Settings const settings = LoadSettings();
        if (!player || !settings.showLockout)
            return true;

        std::int64_t const elapsed = SecondsSinceGiftAnchor(settings);
        std::optional<std::int64_t> const period = CoAGreench::GiftPeriod(elapsed, settings.giftPeriodSeconds);
        if (!period || !HasClaimed(player, *period))
            return true;

        std::vector<uint8> contents(packet.contents(), packet.contents() + packet.size());
        std::int64_t const left = CoAGreench::GiftSecondsLeft(elapsed, settings.giftPeriodSeconds);
        ObjectGuid const lock = ObjectGuid::Create<HighGuid::Instance>(LOCKOUT_MAP);
        if (!CoAGreench::AppendRaidLock(contents, LOCKOUT_MAP, lock.GetRawValue(), uint32(std::max<std::int64_t>(0, left))))
            return true;

        WorldPacket data(SMSG_RAID_INSTANCE_INFO, contents.size());
        data.append(contents.data(), contents.size());
        session->SendPacket(&data);
        return false;
    }
};

void AddSC_CoAWinterVeilGreenchRewards()
{
    new greench_present_loot();
    new greench_gift_delete();
    new greench_present_level();
    new greench_raid_lockout();
}
