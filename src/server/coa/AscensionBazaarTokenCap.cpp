/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "AscensionBazaarTokenCap.h"
#include "CharacterCache.h"
#include "Chat.h"
#include "ChatCommand.h"
#include "CommandScript.h"
#include "Config.h"
#include "DatabaseEnv.h"
#include "GameTime.h"
#include "Item.h"
#include "Mail.h"
#include "Player.h"
#include "StringFormat.h"
#include "WorldSession.h"
#include <algorithm>
#include <limits>
#include <mutex>
#include <unordered_map>

using namespace Acore::ChatCommands;

namespace
{
constexpr uint32 CAPPED_REMINDER_INTERVAL_SECONDS = 300;
constexpr uint32 TIRAXIS = 900007;

struct Window
{
    uint32 start = 0;
    uint32 earned = 0;
    uint32 lastNotice = 0;
};

std::mutex capLock;
std::unordered_map<uint32, Window> windows;

uint32 Now()
{
    return uint32(GameTime::GetGameTime().count());
}

uint32 WindowSeconds()
{
    return std::max<uint32>(1, sConfigMgr->GetOption<uint32>("CoA.BazaarTokens.HourlyCap.WindowSeconds", 3600));
}

std::string WindowText(uint32 windowSeconds)
{
    if (windowSeconds == 1)
        return "second";
    if (windowSeconds % 60)
        return Acore::StringFormat("{} seconds", windowSeconds);
    uint32 const minutes = windowSeconds / 60;
    if (minutes == 60)
        return "hour";
    if (minutes == 1)
        return "minute";
    if (minutes % 60)
        return Acore::StringFormat("{} minutes", minutes);
    return Acore::StringFormat("{} hours", minutes / 60);
}

CharacterDatabasePreparedStatement* SelectWindow(uint32 accountId)
{
    auto* stmt = CharacterDatabase.GetPreparedStatement(CHAR_SEL_BAZAAR_TOKEN_HOURLY_CAP);
    stmt->SetData(0, accountId);
    return stmt;
}

Window ReadWindow(PreparedQueryResult const& result)
{
    if (!result)
        return {};

    return {uint32((*result)[0].Get<uint64>()), uint32((*result)[1].Get<uint64>()), 0};
}

Window& WindowRef(uint32 accountId, std::unique_lock<std::mutex>& lock)
{
    auto itr = windows.find(accountId);
    if (itr != windows.end())
        return itr->second;

    lock.unlock();
    Window const window = ReadWindow(CharacterDatabase.Query(SelectWindow(accountId)));
    lock.lock();
    return windows.try_emplace(accountId, window).first->second;
}

void Write(CharacterDatabaseStatements statement, uint32 accountId, Window const& window)
{
    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(statement);
    stmt->SetData(0, accountId);
    stmt->SetData(1, window.start);
    stmt->SetData(2, window.earned);
    CharacterDatabase.Execute(stmt);
}

void SaveIfNewer(uint32 accountId, Window const& window)
{
    Write(CHAR_INS_BAZAAR_TOKEN_HOURLY_CAP_IF_NEWER, accountId, window);
}

void Overwrite(uint32 accountId, Window const& window)
{
    Write(CHAR_REP_BAZAAR_TOKEN_HOURLY_CAP, accountId, window);
}

bool Expired(Window const& window, uint32 now)
{
    return !window.start || now >= window.start + WindowSeconds();
}

uint32 MinutesLeft(Window const& window, uint32 now)
{
    uint32 const end = window.start + WindowSeconds();
    return end > now ? (end - now + 59) / 60 : 0;
}
}

uint32 AscensionBazaarTokenCap::GetCap()
{
    return sConfigMgr->GetOption<uint32>("CoA.BazaarTokens.HourlyCap.Amount", 0);
}

void AscensionBazaarTokenCap::WarmAccount(Player* player)
{
    WorldSession* session = player->GetSession();
    uint32 const accountId = session->GetAccountId();
    {
        std::lock_guard<std::mutex> lock(capLock);
        if (windows.contains(accountId))
            return;
    }

    session->GetQueryProcessor().AddCallback(CharacterDatabase.AsyncQuery(SelectWindow(accountId))
        .WithPreparedCallback([accountId](PreparedQueryResult result)
        {
            if (!result)
                return;

            std::lock_guard<std::mutex> lock(capLock);
            windows.try_emplace(accountId, ReadWindow(result));
        }));
}

uint32 AscensionBazaarTokenCap::Claim(Player* player, uint32 count)
{
    if (!player || !player->GetSession())
        return count;

    return ClaimForAccount(player->GetSession()->GetAccountId(), player, count);
}

uint32 AscensionBazaarTokenCap::ClaimForAccount(uint32 accountId, Player* player, uint32 count)
{
    uint32 const cap = GetCap();
    if (!accountId || !count || !cap)
        return count;

    if (player && !player->GetSession())
        player = nullptr;

    uint32 const now = Now();
    uint32 allowed = 0;
    uint32 minutesLeft = 0;
    bool notify = false;
    {
        std::unique_lock<std::mutex> guard(capLock);
        Window& window = WindowRef(accountId, guard);
        if (Expired(window, now))
            window = Window{ now, 0, 0 };

        allowed = window.earned < cap ? std::min(count, cap - window.earned) : 0;
        if (allowed)
        {
            window.earned += allowed;
            SaveIfNewer(accountId, window);
        }

        if (player && window.earned >= cap &&
            (allowed || now >= window.lastNotice + CAPPED_REMINDER_INTERVAL_SECONDS))
        {
            window.lastNotice = now;
            minutesLeft = MinutesLeft(window, now);
            notify = true;
        }
    }

    if (notify)
        ChatHandler(player->GetSession()).SendSysMessage(LimitMessage(cap, WindowSeconds(), minutesLeft));

    if (player && (allowed || notify))
        SendClientState(player);

    return allowed;
}

void AscensionBazaarTokenCap::Refund(uint32 accountId, uint32 count)
{
    if (!accountId || !count || !GetCap())
        return;

    std::unique_lock<std::mutex> guard(capLock);
    Window& window = WindowRef(accountId, guard);
    if (Expired(window, Now()))
        return;

    window.earned -= std::min(count, window.earned);
    Overwrite(accountId, window);
}

AscensionBazaarTokenCap::Allowance AscensionBazaarTokenCap::GetAllowance(uint32 accountId)
{
    uint32 const cap = GetCap();
    if (!cap)
        return {};

    std::unique_lock<std::mutex> guard(capLock);
    Window const& window = WindowRef(accountId, guard);
    if (Expired(window, Now()))
        return { cap, 0, 0, 0 };

    return { cap, std::min(window.earned, cap), window.start, window.start + WindowSeconds() };
}

uint32 AscensionBazaarTokenCap::LimitReward(Player* player, uint32 itemId, uint32 count)
{
    return itemId == TOKEN_ITEM ? Claim(player, count) : count;
}

uint32 AscensionBazaarTokenCap::Give(Player* player, uint32 count)
{
    if (!player || !player->GetSession() || player->GetSession()->IsBot())
        return 0;
    count = Claim(player, count);
    if (!count)
        return 0;
    ItemPosCountVec dest;
    if (player->CanStoreNewItem(NULL_BAG, NULL_SLOT, dest, TOKEN_ITEM, count) == EQUIP_ERR_OK)
    {
        if (Item* item = player->StoreNewItem(dest, TOKEN_ITEM, true))
            player->SendNewItem(item, count, true, false);
    }
    else if (Item* item = Item::CreateItem(TOKEN_ITEM, count, player))
    {
        CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
        item->SaveToDB(trans);
        MailDraft("Bazaar Tokens", "Your bags were full, so your Bazaar Tokens were sent by mail.")
            .AddItem(item)
            .SendMailTo(trans, MailReceiver(player), MailSender(MAIL_CREATURE, TIRAXIS));
        CharacterDatabase.CommitTransaction(trans);
    }
    return count;
}

std::string AscensionBazaarTokenCap::LimitMessage(uint32 cap, uint32 windowSeconds, uint32 minutesLeft)
{
    return Acore::StringFormat(
        "You have reached the limit of {} Bazaar Tokens per {}. You can earn Bazaar Tokens again in {} min.",
        cap, WindowText(windowSeconds), std::max<uint32>(1, minutesLeft));
}

std::string AscensionBazaarTokenCap::Describe(uint32 accountId)
{
    uint32 const cap = GetCap();
    if (!cap)
        return "Bazaar Tokens have no hourly limit.";

    uint32 const now = Now();
    std::unique_lock<std::mutex> guard(capLock);
    Window const& window = WindowRef(accountId, guard);
    if (Expired(window, now))
        return Acore::StringFormat("Bazaar Tokens per {}: 0 of {}. The time starts with the next token earned.",
            WindowText(WindowSeconds()), cap);

    return Acore::StringFormat("Bazaar Tokens per {}: {} of {}. The time ends in {} min.",
        WindowText(WindowSeconds()), std::min(window.earned, cap), cap, std::max<uint32>(1, MinutesLeft(window, now)));
}

void AscensionBazaarTokenCap::Set(uint32 accountId, uint32 earned, uint32 secondsAgo)
{
    uint32 const now = Now();
    std::unique_lock<std::mutex> guard(capLock);
    Window& window = WindowRef(accountId, guard);
    window = Window{ now - std::min(secondsAgo, now), earned, 0 };
    Overwrite(accountId, window);
}

bool AscensionBazaarTokenCap::GetOpenWindow(uint32 accountId, uint32& remaining, uint32& secondsLeft)
{
    uint32 const cap = GetCap();
    if (!cap)
        return false;

    uint32 const now = Now();
    std::unique_lock<std::mutex> guard(capLock);
    Window const& window = WindowRef(accountId, guard);
    if (Expired(window, now))
        return false;

    remaining = cap - std::min(window.earned, cap);
    secondsLeft = window.start + WindowSeconds() - now;
    return true;
}

class AscensionBazaarTokenCapCommands final : public CommandScript
{
public:
    AscensionBazaarTokenCapCommands() : CommandScript("AscensionBazaarTokenCapCommands") { }

    ChatCommandTable GetCommands() const override
    {
        static ChatCommandTable capTable =
        {
            { "", HandleStatus, SEC_PLAYER, Console::No },
            { "set", HandleSet, SEC_GAMEMASTER, Console::Yes },
            { "reset", HandleReset, SEC_GAMEMASTER, Console::Yes },
        };
        static ChatCommandTable commandTable =
        {
            { "tokencap", capTable },
        };
        return commandTable;
    }

    static bool HandleStatus(ChatHandler* handler)
    {
        handler->SendSysMessage(AscensionBazaarTokenCap::Describe(handler->GetSession()->GetAccountId()));
        return true;
    }

    static bool HandleSet(ChatHandler* handler, Optional<PlayerIdentifier> target, uint32 earned,
        Optional<uint32> minutesAgo)
    {
        return Change(handler, target, earned, minutesAgo.value_or(0) * 60);
    }

    static bool HandleReset(ChatHandler* handler, Optional<PlayerIdentifier> target)
    {
        return Change(handler, target, 0, std::numeric_limits<uint32>::max());
    }

private:
    static bool Change(ChatHandler* handler, Optional<PlayerIdentifier> target, uint32 earned, uint32 secondsAgo)
    {
        if (!target)
            target = PlayerIdentifier::FromTargetOrSelf(handler);
        if (!target)
        {
            handler->SendErrorMessage(LANG_PLAYER_NOT_FOUND);
            return false;
        }

        uint32 const accountId = target->IsConnected()
            ? target->GetConnectedPlayer()->GetSession()->GetAccountId()
            : sCharacterCache->GetCharacterAccountIdByGuid(target->GetGUID());
        if (!accountId)
        {
            handler->SendErrorMessage(LANG_PLAYER_NOT_FOUND);
            return false;
        }

        AscensionBazaarTokenCap::Set(accountId, earned, secondsAgo);
        if (target->IsConnected())
            AscensionBazaarTokenCap::SendClientState(target->GetConnectedPlayer());
        handler->PSendSysMessage("{} (account {}): {}", target->GetName(), accountId,
            AscensionBazaarTokenCap::Describe(accountId));
        return true;
    }
};

void AddSC_AscensionBazaarTokenCap()
{
    new AscensionBazaarTokenCapCommands();
}
