/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "AccountMgr.h"
#include "BanMgr.h"
#include "CharacterCache.h"
#include "Chat.h"
#include "CommandScript.h"
#include "Config.h"
#include "DatabaseEnv.h"
#include "GameTime.h"
#include "HwidTrailer.h"
#include "Language.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "RBAC.h"
#include "World.h"
#include "WorldSession.h"
#include "WorldSessionMgr.h"
#include <limits>
#include <optional>
#include <set>

/// Ban function modes
enum BanMode
{
    BAN_ACCOUNT,
    BAN_CHARACTER,
    BAN_IP,
    BAN_HWID
};

#if AC_COMPILER == AC_COMPILER_GNU
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#endif

using namespace Acore::ChatCommands;

class ban_commandscript : public CommandScript
{
public:
    ban_commandscript() : CommandScript("ban_commandscript") { }

    ChatCommandTable GetCommands() const override
    {
        static ChatCommandTable unbanCommandTable =
        {
            { "account",       HandleUnBanAccountCommand,       rbac::RBAC_PERM_COMMAND_UNBAN_ACCOUNT, Console::Yes },
            { "character",     HandleUnBanCharacterCommand,     rbac::RBAC_PERM_COMMAND_UNBAN_CHARACTER, Console::Yes },
            { "playeraccount", HandleUnBanAccountByCharCommand, rbac::RBAC_PERM_COMMAND_UNBAN_PLAYERACCOUNT, Console::Yes },
            { "ip",            HandleUnBanIPCommand,            rbac::RBAC_PERM_COMMAND_UNBAN_IP, Console::Yes },
            { "hwid",          HandleUnBanHwidCommand,          rbac::RBAC_PERM_COMMAND_UNBAN_HWID, Console::Yes }
        };

        static ChatCommandTable banlistCommandTable =
        {
            { "account",      HandleBanListAccountCommand,   rbac::RBAC_PERM_COMMAND_BANLIST_ACCOUNT, Console::Yes },
            { "character",    HandleBanListCharacterCommand, rbac::RBAC_PERM_COMMAND_BANLIST_CHARACTER, Console::Yes },
            { "ip",           HandleBanListIPCommand,        rbac::RBAC_PERM_COMMAND_BANLIST_IP, Console::Yes }
        };

        static ChatCommandTable baninfoCommandTable =
        {
            { "account",      HandleBanInfoAccountCommand,   rbac::RBAC_PERM_COMMAND_BANINFO_ACCOUNT, Console::Yes },
            { "character",    HandleBanInfoCharacterCommand, rbac::RBAC_PERM_COMMAND_BANINFO_CHARACTER, Console::Yes },
            { "ip",           HandleBanInfoIPCommand,        rbac::RBAC_PERM_COMMAND_BANINFO_IP, Console::Yes }
        };

        static ChatCommandTable banCommandTable =
        {
            { "account",      HandleBanAccountCommand,       rbac::RBAC_PERM_COMMAND_BAN_ACCOUNT, Console::Yes },
            { "character",    HandleBanCharacterCommand,     rbac::RBAC_PERM_COMMAND_BAN_CHARACTER, Console::Yes },
            { "playeraccount",HandleBanAccountByCharCommand, rbac::RBAC_PERM_COMMAND_BAN_PLAYERACCOUNT, Console::Yes },
            { "ip",           HandleBanIPCommand,            rbac::RBAC_PERM_COMMAND_BAN_IP, Console::Yes },
            { "hwid",         HandleBanHwidCommand,          rbac::RBAC_PERM_COMMAND_BAN_HWID, Console::Yes }
        };

        static ChatCommandTable commandTable =
        {
            { "ban",     banCommandTable },
            { "baninfo", baninfoCommandTable },
            { "banlist", banlistCommandTable },
            { "unban",   unbanCommandTable }
        };

        return commandTable;
    }

    static std::string ExtractBanTarget(char* args, char*& rest, bool characterName, bool* quoted = nullptr)
    {
        char* first = strtok(args, " ");
        rest = first ? strtok(nullptr, "") : nullptr;
        if (!first)
            return "";

        std::string target = first;
        if (!characterName)
            return target;

        std::string_view tail(rest ? rest : "");
        tail.remove_prefix(std::min(tail.find_first_not_of(' '), tail.size()));
        if (!joinQuotedPlayerName(target, tail))
            return target;

        if (quoted)
            *quoted = true;

        rest = tail.empty() ? nullptr : const_cast<char*>(tail.data());
        return target;
    }

    static bool HandleBanAccountCommand(ChatHandler* handler, char const* args)
    {
        return HandleBanHelper(BAN_ACCOUNT, args, handler);
    }

    static bool HandleBanCharacterCommand(ChatHandler* handler, char const* args)
    {
        if (!*args)
            return false;

        char* rest = nullptr;
        std::string name = ExtractBanTarget((char*)args, rest, true);
        if (name.empty())
            return false;

        char* durationStr = rest ? strtok(rest, " ") : nullptr;
        if (!durationStr || !atoi(durationStr))
            return false;

        char* reasonStr = strtok(nullptr, "");
        if (!reasonStr)
            return false;

        if (!normalizePlayerName(name))
        {
            handler->SendErrorMessage(LANG_PLAYER_NOT_FOUND);
            return false;
        }

        switch (sBan->BanCharacter(name, durationStr, reasonStr, handler->GetSession() ? handler->GetSession()->GetPlayerName() : ""))
        {
            case BAN_SUCCESS:
                if (atoi(durationStr) > 0)
                {
                    if (!sWorld->getBoolConfig(CONFIG_SHOW_BAN_IN_WORLD))
                        handler->PSendSysMessage(LANG_BAN_YOUBANNED, name, secsToTimeString(TimeStringToSecs(durationStr), true), reasonStr);
                }
                else
                {
                    if (!sWorld->getBoolConfig(CONFIG_SHOW_BAN_IN_WORLD))
                        handler->PSendSysMessage(LANG_BAN_YOUPERMBANNED, name, reasonStr);
                }
                break;
            case BAN_NOTFOUND:
                {
                    handler->SendErrorMessage(LANG_BAN_NOTFOUND, "character", name);
                    return false;
                }
            default:
                break;
        }

        return true;
    }

    static bool HandleBanAccountByCharCommand(ChatHandler* handler, char const* args)
    {
        return HandleBanHelper(BAN_CHARACTER, args, handler);
    }

    static bool HandleBanIPCommand(ChatHandler* handler, char const* args)
    {
        return HandleBanHelper(BAN_IP, args, handler);
    }

    static bool HandleBanHwidCommand(ChatHandler* handler, char const* args)
    {
        return HandleBanHelper(BAN_HWID, args, handler);
    }

    static uint32 ResolveHwidBanTarget(ChatHandler* handler, std::string const& target, bool characterOnly,
        std::string& accountName)
    {
        uint32 namedAccountId = 0;
        accountName = target;
        if (!characterOnly && Utf8ToUpperOnlyLatin(accountName))
            namedAccountId = AccountMgr::GetId(accountName);

        std::string characterName = target;
        uint32 const characterAccountId =
            normalizePlayerName(characterName) ? sCharacterCache->GetCharacterAccountIdByName(characterName) : 0;

        std::optional<uint32> const accountId =
            Acore::Hwid::ChooseBanTargetAccount(namedAccountId, characterAccountId);
        if (!accountId)
        {
            handler->SendErrorMessage("'{}' is an account and also a character of another account; nothing was done. "
                "Quote the name for the character's account; for the account, quote one of its characters.", target);
            return 0;
        }

        if (!*accountId || !AccountMgr::GetName(*accountId, accountName))
        {
            handler->SendErrorMessage(LANG_BAN_NOTFOUND, "account or character", target);
            return 0;
        }

        return *accountId;
    }

    static std::vector<Acore::Hwid::Component> LoadLatestHardwareIds(uint32 accountId)
    {
        LoginDatabasePreparedStatement* stmt = LoginDatabase.GetPreparedStatement(LOGIN_SEL_ACCOUNT_HWID_LATEST);
        uint64 const now = uint64(GameTime::GetGameTime().count());
        uint64 const lookback = std::min<uint64>(uint64(sConfigMgr->GetOption<uint32>("HWID.BanLookbackDays", 30)) * DAY, now);
        stmt->SetData(0, accountId);
        stmt->SetData(1, uint32(now - lookback));

        std::vector<Acore::Hwid::Component> components;
        if (PreparedQueryResult result = LoginDatabase.Query(stmt))
        {
            do
            {
                Field* fields = result->Fetch();
                components.push_back({ fields[0].Get<uint8>(), fields[1].Get<Binary, Acore::Hwid::HashSize>() });
            } while (result->NextRow());
        }

        return components;
    }

    static std::optional<Acore::Hwid::HashAccountCounts> LoadHashAccountCounts(
        std::vector<Acore::Hwid::Component> const& components)
    {
        std::array<uint8, Acore::Hwid::HashSize> const unusedSlot{};
        LoginDatabasePreparedStatement* stmt = LoginDatabase.GetPreparedStatement(LOGIN_SEL_HWID_ACCOUNT_COUNTS);
        for (uint8 slot = 0; slot < Acore::Hwid::MaxComponents; ++slot)
            stmt->SetData(slot, slot < components.size() ? components[slot].hash : unusedSlot);

        PreparedQueryResult result = LoginDatabase.Query(stmt);
        if (!result)
            return std::nullopt;

        Acore::Hwid::HashAccountCounts counts;
        do
        {
            Field* fields = result->Fetch();
            counts[fields[0].Get<Binary, Acore::Hwid::HashSize>()] = fields[1].Get<uint64>();
        } while (result->NextRow());

        for (Acore::Hwid::Component const& component : components)
            if (!counts.contains(component.hash))
                return std::nullopt;

        return counts;
    }

    // Same rule as the realm connect re-check in WorldSocket::HandleHwidSession.
    static bool IsSessionHardwareBanned(std::vector<Acore::Hwid::Component> const& components, uint32 threshold,
        uint32 commonHashLimit)
    {
        if (components.empty())
            return false;

        std::array<uint8, Acore::Hwid::HashSize> const unusedSlot{};
        LoginDatabasePreparedStatement* stmt = LoginDatabase.GetPreparedStatement(LOGIN_SEL_HWID_BANNED_MATCH);
        for (uint8 slot = 0; slot < Acore::Hwid::MaxComponents; ++slot)
            stmt->SetData(slot, slot < components.size() ? components[slot].hash : unusedSlot);

        std::set<std::array<uint8, Acore::Hwid::HashSize>> bannedHashes;
        if (PreparedQueryResult matchResult = LoginDatabase.Query(stmt))
        {
            do
            {
                Field* fields = matchResult->Fetch();
                if (!fields[0].IsNull() && Acore::Hwid::CountsAsMatch(fields[7].Get<uint64>(), commonHashLimit))
                    bannedHashes.insert(fields[1].Get<Binary, Acore::Hwid::HashSize>());
            } while (matchResult->NextRow());
        }

        Acore::Hwid::Trailer const trailer{ Acore::Hwid::TrailerVersion, 0, components };
        auto const isBannedHash = [&](Acore::Hwid::Component const& component)
        {
            return bannedHashes.contains(component.hash);
        };
        return Acore::Hwid::IsBanned(trailer, isBannedHash, threshold);
    }

    static std::set<uint32> LoadAccountsWithHashes(std::vector<Acore::Hwid::Component> const& components)
    {
        std::array<uint8, Acore::Hwid::HashSize> const unusedSlot{};
        LoginDatabasePreparedStatement* stmt = LoginDatabase.GetPreparedStatement(LOGIN_SEL_HWID_ACCOUNTS_WITH_HASHES);
        for (uint8 slot = 0; slot < Acore::Hwid::MaxComponents; ++slot)
            stmt->SetData(slot, slot < components.size() ? components[slot].hash : unusedSlot);

        std::set<uint32> accountIds;
        if (PreparedQueryResult result = LoginDatabase.Query(stmt))
        {
            do
            {
                accountIds.insert(result->Fetch()[0].Get<uint32>());
            } while (result->NextRow());
        }

        return accountIds;
    }

    static bool KickHardwareBannedSession(WorldSession* session, WorldSession const* issuer, uint32 threshold,
        uint32 commonHashLimit)
    {
        if (!session || session == issuer)
            return false;

        if (!IsSessionHardwareBanned(session->GetHardwareIds(), threshold, commonHashLimit))
            return false;

        session->KickPlayer("Ban HWID");
        return true;
    }

    // Login records every session hash in account_hwid, so only accounts holding a newly banned hash can change state.
    static uint32 KickHardwareBannedSessions(uint32 targetAccountId,
        std::vector<Acore::Hwid::Component> const& bannedNow, WorldSession const* issuer)
    {
        uint32 const threshold =
            Acore::Hwid::EffectiveMatchThreshold(sConfigMgr->GetOption<int32>("HWID.MatchThreshold", 2));
        uint32 const commonHashLimit = sConfigMgr->GetOption<uint32>("HWID.CommonHashLimit", 0);

        std::set<uint32> candidates = LoadAccountsWithHashes(bannedNow);
        candidates.insert(targetAccountId);

        uint32 kicked = 0;
        for (uint32 accountId : candidates)
        {
            WorldSession* session = sWorldSessionMgr->FindSession(accountId);
            WorldSession* offlineSession = sWorldSessionMgr->FindOfflineSession(accountId);
            if (KickHardwareBannedSession(session, issuer, threshold, commonHashLimit))
                ++kicked;
            if (KickHardwareBannedSession(offlineSession, issuer, threshold, commonHashLimit))
                ++kicked;
        }

        return kicked;
    }

    static bool BanHardwareIds(ChatHandler* handler, std::string const& target, bool characterOnly,
        std::string const& duration, std::string const& reason, std::string const& author)
    {
        std::string accountName;
        uint32 const accountId = ResolveHwidBanTarget(handler, target, characterOnly, accountName);
        if (!accountId)
            return false;

        uint32 const durationSecs = TimeStringToSecs(duration);
        bool const permanent = durationSecs == 0 && atoi(duration.c_str()) < 0;
        if (durationSecs == 0 && !permanent)
        {
            handler->SendErrorMessage("Invalid ban duration '{}'; nothing was banned.", duration);
            return false;
        }

        std::vector<Acore::Hwid::Component> const latest = LoadLatestHardwareIds(accountId);
        if (latest.empty())
        {
            handler->SendErrorMessage("No hardware IDs recorded for {}.", accountName);
            return false;
        }

        uint32 const commonHashLimit = sConfigMgr->GetOption<uint32>("HWID.CommonHashLimit", 0);
        std::vector<Acore::Hwid::Component> bannable = latest;
        if (commonHashLimit)
        {
            std::optional<Acore::Hwid::HashAccountCounts> const counts = LoadHashAccountCounts(latest);
            if (!counts)
            {
                handler->SendErrorMessage("Could not read the account counts of the hardware IDs of {}; "
                    "nothing was banned.", accountName);
                return false;
            }

            bannable = Acore::Hwid::WithoutCommonHashes(latest, *counts, commonHashLimit);
        }

        std::size_t const skipped = latest.size() - bannable.size();
        if (bannable.empty())
        {
            handler->SendErrorMessage("All {} hardware IDs of {} are on more than {} accounts; nothing was banned.",
                skipped, accountName, commonHashLimit);
            return false;
        }

        uint32 const bandate = uint32(GameTime::GetGameTime().count());
        uint32 const unbandate = permanent ? bandate
            : uint32(std::min<uint64>(uint64(bandate) + durationSecs, std::numeric_limits<uint32>::max()));
        LoginDatabaseTransaction trans = LoginDatabase.BeginTransaction();
        for (Acore::Hwid::Component const& component : bannable)
        {
            LoginDatabasePreparedStatement* stmt = LoginDatabase.GetPreparedStatement(LOGIN_INS_HWID_BANNED);
            stmt->SetData(0, component.kind);
            stmt->SetData(1, component.hash);
            stmt->SetData(2, accountId);
            stmt->SetData(3, bandate);
            stmt->SetData(4, unbandate);
            stmt->SetData(5, author);
            stmt->SetData(6, reason);
            trans->Append(stmt);
        }
        LoginDatabase.DirectCommitTransaction(trans);

        LoginDatabasePreparedStatement* confirmStmt =
            LoginDatabase.GetPreparedStatement(LOGIN_SEL_HWID_BANNED_ISSUED_COUNT);
        confirmStmt->SetData(0, accountId);
        confirmStmt->SetData(1, bandate);
        PreparedQueryResult confirmResult = LoginDatabase.Query(confirmStmt);
        if (!confirmResult || (*confirmResult)[0].Get<uint64>() < bannable.size())
        {
            handler->SendErrorMessage("The hardware ID ban of {} could not be stored; nothing was applied.",
                accountName);
            return false;
        }

        uint32 const kicked = KickHardwareBannedSessions(accountId, bannable, handler->GetSession());
        std::string const term = !permanent ? "for " + secsToTimeString(durationSecs, true) : "permanently";
        handler->PSendSysMessage("{} hardware IDs of account {} banned {}, reason: {}. {} common hardware IDs skipped, "
            "{} sessions kicked.", bannable.size(), accountName, term, reason, skipped, kicked);

        if (sWorld->getBoolConfig(CONFIG_SHOW_BAN_IN_WORLD))
            ChatHandler(nullptr).SendWorldText("Server: {} has banned the hardware IDs of account {} {}, reason: {}",
                author, accountName, term, reason);

        return true;
    }

    static bool HandleBanHelper(BanMode mode, char const* args, ChatHandler* handler)
    {
        if (!*args)
            return false;

        char* rest = nullptr;
        bool quotedTarget = false;
        std::string nameOrIP =
            ExtractBanTarget((char*)args, rest, mode == BAN_CHARACTER || mode == BAN_HWID, &quotedTarget);
        if (nameOrIP.empty())
            return false;

        char* durationStr = rest ? strtok(rest, " ") : nullptr;
        if (!durationStr || !atoi(durationStr))
            return false;

        char* reasonStr = strtok(nullptr, "");
        if (!reasonStr)
            return false;

        switch (mode)
        {
            case BAN_ACCOUNT:
                if (!Utf8ToUpperOnlyLatin(nameOrIP))
                {
                    handler->SendErrorMessage(LANG_ACCOUNT_NOT_EXIST, nameOrIP);
                    return false;
                }
                break;
            case BAN_CHARACTER:
                if (!normalizePlayerName(nameOrIP))
                {
                    handler->SendErrorMessage(LANG_PLAYER_NOT_FOUND);
                    return false;
                }
                break;
            case BAN_IP:
                if (!IsIPAddress(nameOrIP.c_str()))
                    return false;
                break;
            case BAN_HWID:
                break;
        }

        BanReturn banReturn;

        switch (mode)
        {
            case BAN_ACCOUNT:
                banReturn = sBan->BanAccount(nameOrIP, durationStr, reasonStr, handler->GetSession() ? handler->GetSession()->GetPlayerName() : "Console");
                break;
            case BAN_CHARACTER:
                banReturn = sBan->BanAccountByPlayerName(nameOrIP, durationStr, reasonStr, handler->GetSession() ? handler->GetSession()->GetPlayerName() : "Console");
                break;
            case BAN_HWID:
                return BanHardwareIds(handler, nameOrIP, quotedTarget, durationStr, reasonStr,
                    handler->GetSession() ? handler->GetSession()->GetPlayerName() : "Console");
            case BAN_IP:
            default:
                banReturn = sBan->BanIP(nameOrIP, durationStr, reasonStr, handler->GetSession() ? handler->GetSession()->GetPlayerName() : "Console");
                break;
        }

        switch (banReturn)
        {
            case BAN_SUCCESS:
                if (atoi(durationStr) > 0)
                {
                    if (!sWorld->getBoolConfig(CONFIG_SHOW_BAN_IN_WORLD))
                        handler->PSendSysMessage(LANG_BAN_YOUBANNED, nameOrIP, secsToTimeString(TimeStringToSecs(durationStr), true), reasonStr);
                }
                else
                {
                    if (!sWorld->getBoolConfig(CONFIG_SHOW_BAN_IN_WORLD))
                        handler->PSendSysMessage(LANG_BAN_YOUPERMBANNED, nameOrIP, reasonStr);
                }
                break;
            case BAN_SYNTAX_ERROR:
                return false;
            case BAN_NOTFOUND:
                switch (mode)
                {
                    default:
                        handler->SendErrorMessage(LANG_BAN_NOTFOUND, "account", nameOrIP);
                        break;
                    case BAN_CHARACTER:
                        handler->SendErrorMessage(LANG_BAN_NOTFOUND, "character", nameOrIP);
                        break;
                    case BAN_IP:
                        handler->SendErrorMessage(LANG_BAN_NOTFOUND, "ip", nameOrIP);
                        break;
                }
                return false;
            case BAN_LONGER_EXISTS:
                handler->PSendSysMessage("Unsuccessful! A longer ban is already present on this account!");
                break;
            default:
                break;
        }

        return true;
    }

    static bool HandleBanInfoAccountCommand(ChatHandler* handler, char const* args)
    {
        if (!*args)
            return false;

        char* nameStr = strtok((char*)args, "");
        if (!nameStr)
            return false;

        std::string accountName = nameStr;
        if (!Utf8ToUpperOnlyLatin(accountName))
        {
            handler->SendErrorMessage(LANG_ACCOUNT_NOT_EXIST, accountName);
            return false;
        }

        uint32 accountId = AccountMgr::GetId(accountName);
        if (!accountId)
        {
            handler->PSendSysMessage(LANG_ACCOUNT_NOT_EXIST, accountName);
            return true;
        }

        return HandleBanInfoHelper(accountId, accountName.c_str(), handler);
    }

    static bool HandleBanInfoHelper(uint32 accountId, char const* accountName, ChatHandler* handler)
    {
        QueryResult result = LoginDatabase.Query("SELECT FROM_UNIXTIME(bandate, '%Y-%m-%d..%H:%i:%s') as bandate, unbandate-bandate, active, unbandate, banreason, bannedby FROM account_banned WHERE id = '{}' ORDER BY bandate ASC", accountId);
        if (!result)
        {
            handler->PSendSysMessage(LANG_BANINFO_NOACCOUNTBAN, accountName);
            return true;
        }

        handler->PSendSysMessage(LANG_BANINFO_BANHISTORY, accountName);
        do
        {
            Field* fields = result->Fetch();

            time_t unbanDate = time_t(fields[3].Get<uint32>());
            bool active = false;
            if (fields[2].Get<bool>() && (fields[1].Get<uint64>() == uint64(0) || unbanDate >= GameTime::GetGameTime().count()))
                active = true;
            bool permanent = (fields[1].Get<uint64>() == uint64(0));
            std::string banTime = permanent ? handler->GetAcoreString(LANG_BANINFO_INFINITE) : secsToTimeString(fields[1].Get<uint64>(), true);
            handler->PSendSysMessage(LANG_BANINFO_HISTORYENTRY,
                fields[0].Get<std::string>(), banTime, active ? handler->GetAcoreString(LANG_YES) : handler->GetAcoreString(LANG_NO), fields[4].Get<std::string>(), fields[5].Get<std::string>());
        } while (result->NextRow());

        return true;
    }

    static bool HandleBanInfoCharacterCommand(ChatHandler* handler, char const* args)
    {
        if (!*args)
            return false;

        char* rest = nullptr;
        std::string name = ExtractBanTarget((char*)args, rest, true);
        if (!normalizePlayerName(name))
        {
            handler->PSendSysMessage(LANG_BANINFO_NOCHARACTER);
            return false;
        }

        Player* target = ObjectAccessor::FindPlayerByName(name, false);
        ObjectGuid targetGuid;

        if (!target)
        {
            targetGuid = sCharacterCache->GetCharacterGuidByName(name);
            if (!targetGuid)
            {
                handler->PSendSysMessage(LANG_BANINFO_NOCHARACTER);
                return false;
            }
        }
        else
            targetGuid = target->GetGUID();

        CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_SEL_BANINFO);
        stmt->SetData(0, targetGuid.GetCounter());

        PreparedQueryResult result = CharacterDatabase.Query(stmt);
        if (!result)
        {
            handler->PSendSysMessage(LANG_CHAR_NOT_BANNED, name);
            return true;
        }

        handler->PSendSysMessage(LANG_BANINFO_BANHISTORY, name);
        do
        {
            Field* fields = result->Fetch();
            time_t unbanDate = time_t(fields[3].Get<uint32>());
            bool active = false;
            if (fields[2].Get<uint8>() && (!fields[1].Get<uint32>() || unbanDate >= GameTime::GetGameTime().count()))
                active = true;
            bool permanent = (fields[1].Get<uint32>() == uint32(0));
            std::string banTime = permanent ? handler->GetAcoreString(LANG_BANINFO_INFINITE) : secsToTimeString(fields[1].Get<uint64>(), true);
            handler->PSendSysMessage(LANG_BANINFO_HISTORYENTRY,
                fields[0].Get<std::string>(), banTime, active ? handler->GetAcoreString(LANG_YES) : handler->GetAcoreString(LANG_NO), fields[4].Get<std::string>(), fields[5].Get<std::string>());
        } while (result->NextRow());

        return true;
    }

    static bool HandleBanInfoIPCommand(ChatHandler* handler, char const* args)
    {
        if (!*args)
            return false;

        char* ipStr = strtok((char*)args, "");
        if (!ipStr)
            return false;

        if (!IsIPAddress(ipStr))
            return false;

        std::string IP = ipStr;

        LoginDatabase.EscapeString(IP);
        QueryResult result = LoginDatabase.Query("\
            SELECT \
                ip, FROM_UNIXTIME(bandate, '%Y-%m-%d %H:%i:%s'), FROM_UNIXTIME(unbandate, '%Y-%m-%d %H:%i:%s'), \
                IF (unbandate > UNIX_TIMESTAMP(), unbandate - UNIX_TIMESTAMP(), 0) AS timeRemaining, \
                banreason, bannedby, unbandate - bandate = 0 AS permanent \
            FROM ip_banned \
            WHERE ip = '{}' \
        ", IP);
        if (!result)
        {
            handler->PSendSysMessage(LANG_BANINFO_NOIP);
            return true;
        }

        Field* fields = result->Fetch();
        bool permanent = fields[6].Get<uint64>() == 1;
        handler->PSendSysMessage(LANG_BANINFO_IPENTRY,
            fields[0].Get<std::string>(), fields[1].Get<std::string>(), permanent ? handler->GetAcoreString(LANG_BANINFO_NEVER) : fields[2].Get<std::string>(),
            permanent ? handler->GetAcoreString(LANG_BANINFO_INFINITE) : secsToTimeString(fields[3].Get<uint64>(), true), fields[4].Get<std::string>(), fields[5].Get<std::string>());

        return true;
    }

    static bool HandleBanListAccountCommand(ChatHandler* handler, char const* args)
    {
        LoginDatabasePreparedStatement* stmt = LoginDatabase.GetPreparedStatement(LOGIN_DEL_EXPIRED_IP_BANS);
        LoginDatabase.Execute(stmt);

        char* filterStr = strtok((char*)args, " ");
        std::string filter = filterStr ? filterStr : "";

        PreparedQueryResult result;

        if (filter.empty())
        {
            LoginDatabasePreparedStatement* stmt2 = LoginDatabase.GetPreparedStatement(LOGIN_SEL_ACCOUNT_BANNED_ALL);
            result = LoginDatabase.Query(stmt2);
        }
        else
        {
            LoginDatabasePreparedStatement* stmt2 = LoginDatabase.GetPreparedStatement(LOGIN_SEL_ACCOUNT_BANNED_BY_USERNAME);
            stmt2->SetData(0, filter);
            result = LoginDatabase.Query(stmt2);
        }

        if (!result)
        {
            handler->PSendSysMessage(LANG_BANLIST_NOACCOUNT);
            return true;
        }

        return HandleBanListHelper(result, handler);
    }

    static bool HandleBanListHelper(PreparedQueryResult result, ChatHandler* handler)
    {
        handler->PSendSysMessage(LANG_BANLIST_MATCHINGACCOUNT);

        // Chat short output
        if (handler->GetSession())
        {
            do
            {
                Field* fields = result->Fetch();
                uint32 accountid = fields[0].Get<uint32>();

                QueryResult banResult = LoginDatabase.Query("SELECT account.username FROM account, account_banned WHERE account_banned.id='{}' AND account_banned.id=account.id", accountid);
                if (banResult)
                {
                    Field* fields2 = banResult->Fetch();
                    handler->PSendSysMessage("{}", fields2[0].Get<std::string>());
                }
            } while (result->NextRow());
        }
        // Console wide output
        else
        {
            handler->SendSysMessage(LANG_BANLIST_ACCOUNTS);
            handler->SendSysMessage(" ===============================================================================");
            handler->SendSysMessage(LANG_BANLIST_ACCOUNTS_HEADER);
            do
            {
                handler->SendSysMessage("-------------------------------------------------------------------------------");
                Field* fields = result->Fetch();
                uint32 accountId = fields[0].Get<uint32>();

                std::string accountName;

                // "account" case, name can be get in same query
                if (result->GetFieldCount() > 1)
                    accountName = fields[1].Get<std::string>();
                // "character" case, name need extract from another DB
                else
                    AccountMgr::GetName(accountId, accountName);

                // No SQL injection. id is uint32.
                QueryResult banInfo = LoginDatabase.Query("SELECT bandate, unbandate, bannedby, banreason FROM account_banned WHERE id = {} ORDER BY unbandate", accountId);
                if (banInfo)
                {
                    Field* fields2 = banInfo->Fetch();
                    do
                    {
                        tm tmBan = Acore::Time::TimeBreakdown(fields2[0].Get<uint32>());

                        if (fields2[0].Get<uint32>() == fields2[1].Get<uint32>())
                        {
                            handler->PSendSysMessage("|{:<15.15}|{:02}-{:02}-{:02} {:02}:{:02}|   permanent  |{:<15.15}|{:<15.15}|",
                                                     accountName, tmBan.tm_year % 100, tmBan.tm_mon + 1, tmBan.tm_mday, tmBan.tm_hour, tmBan.tm_min,
                                                     fields2[2].Get<std::string>(), fields2[3].Get<std::string>());
                        }
                        else
                        {
                            tm tmUnban = Acore::Time::TimeBreakdown(fields2[1].Get<uint32>());
                            handler->PSendSysMessage("|{:<15.15}|{:02}-{:02}-{:02} {:02}:{:02}|{:02}-{:02}-{:02} {:02}:{:02}|{:<15.15}|{:<15.15}|",
                                                     accountName, tmBan.tm_year % 100, tmBan.tm_mon + 1, tmBan.tm_mday, tmBan.tm_hour, tmBan.tm_min,
                                                     tmUnban.tm_year % 100, tmUnban.tm_mon + 1, tmUnban.tm_mday, tmUnban.tm_hour, tmUnban.tm_min,
                                                     fields2[2].Get<std::string>(), fields2[3].Get<std::string>());
                        }
                    } while (banInfo->NextRow());
                }
            } while (result->NextRow());

            handler->SendSysMessage(" ===============================================================================");
        }

        return true;
    }

    static bool HandleBanListCharacterCommand(ChatHandler* handler, char const* args)
    {
        if (!*args)
            return false;

        char* filterStr = strtok((char*)args, " ");
        if (!filterStr)
            return false;

        std::string filter(filterStr);
        CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_SEL_GUID_BY_NAME_FILTER);
        stmt->SetData(0, filter);
        PreparedQueryResult result = CharacterDatabase.Query(stmt);
        if (!result)
        {
            handler->PSendSysMessage(LANG_BANLIST_NOCHARACTER);
            return true;
        }

        handler->PSendSysMessage(LANG_BANLIST_MATCHINGCHARACTER);

        // Chat short output
        if (handler->GetSession())
        {
            do
            {
                Field* fields = result->Fetch();
                CharacterDatabasePreparedStatement* stmt2 = CharacterDatabase.GetPreparedStatement(CHAR_SEL_BANNED_NAME);
                stmt2->SetData(0, fields[0].Get<uint32>());

                PreparedQueryResult banResult = CharacterDatabase.Query(stmt2);
                if (banResult)
                    handler->PSendSysMessage("{}", (*banResult)[0].Get<std::string>());
            } while (result->NextRow());
        }
        // Console wide output
        else
        {
            handler->SendSysMessage(LANG_BANLIST_CHARACTERS);
            handler->SendSysMessage(" =============================================================================== ");
            handler->SendSysMessage(LANG_BANLIST_CHARACTERS_HEADER);
            do
            {
                handler->SendSysMessage("-------------------------------------------------------------------------------");

                Field* fields = result->Fetch();

                std::string char_name = fields[1].Get<std::string>();

                CharacterDatabasePreparedStatement* stmt2 = CharacterDatabase.GetPreparedStatement(CHAR_SEL_BANINFO_LIST);
                stmt2->SetData(0, fields[0].Get<uint32>());

                PreparedQueryResult banInfo = CharacterDatabase.Query(stmt2);
                if (banInfo)
                {
                    Field* banFields = banInfo->Fetch();
                    do
                    {
                        tm tmBan = Acore::Time::TimeBreakdown(banFields[0].Get<uint32>());

                        if (banFields[0].Get<uint32>() == banFields[1].Get<uint32>())
                        {
                            handler->PSendSysMessage("|{:<15.15}|{:02}-{:02}-{:02} {:02}:{:02}|   permanent  |{:<15.15}|{:<15.15}|",
                                                     char_name, tmBan.tm_year % 100, tmBan.tm_mon + 1, tmBan.tm_mday, tmBan.tm_hour, tmBan.tm_min,
                                                     banFields[2].Get<std::string>(), banFields[3].Get<std::string>());
                        }
                        else
                        {
                            tm tmUnban = Acore::Time::TimeBreakdown(banFields[1].Get<uint32>());
                            handler->PSendSysMessage("|{:<15.15}|{:02}-{:02}-{:02} {:02}:{:02}|{:02}-{:02}-{:02} {:02}:{:02}|{:<15.15}|{:<15.15}|",
                                                     char_name, tmBan.tm_year % 100, tmBan.tm_mon + 1, tmBan.tm_mday, tmBan.tm_hour, tmBan.tm_min,
                                                     tmUnban.tm_year % 100, tmUnban.tm_mon + 1, tmUnban.tm_mday, tmUnban.tm_hour, tmUnban.tm_min,
                                                     banFields[2].Get<std::string>(), banFields[3].Get<std::string>());
                        }
                    } while (banInfo->NextRow());
                }
            } while (result->NextRow());
            handler->SendSysMessage(" =============================================================================== ");
        }

        return true;
    }

    static bool HandleBanListIPCommand(ChatHandler* handler, char const* args)
    {
        LoginDatabasePreparedStatement* stmt = LoginDatabase.GetPreparedStatement(LOGIN_DEL_EXPIRED_IP_BANS);
        LoginDatabase.Execute(stmt);

        char* filterStr = strtok((char*)args, " ");
        std::string filter = filterStr ? filterStr : "";
        LoginDatabase.EscapeString(filter);

        PreparedQueryResult result;

        if (filter.empty())
        {
            LoginDatabasePreparedStatement* stmt2 = LoginDatabase.GetPreparedStatement(LOGIN_SEL_IP_BANNED_ALL);
            result = LoginDatabase.Query(stmt2);
        }
        else
        {
            LoginDatabasePreparedStatement* stmt2 = LoginDatabase.GetPreparedStatement(LOGIN_SEL_IP_BANNED_BY_IP);
            stmt2->SetData(0, filter);
            result = LoginDatabase.Query(stmt2);
        }

        if (!result)
        {
            handler->PSendSysMessage(LANG_BANLIST_NOIP);
            return true;
        }

        handler->PSendSysMessage(LANG_BANLIST_MATCHINGIP);
        // Chat short output
        if (handler->GetSession())
        {
            do
            {
                Field* fields = result->Fetch();
                handler->PSendSysMessage("{}", fields[0].Get<std::string>());
            } while (result->NextRow());
        }
        // Console wide output
        else
        {
            handler->SendSysMessage(LANG_BANLIST_IPS);
            handler->SendSysMessage(" ===============================================================================");
            handler->SendSysMessage(LANG_BANLIST_IPS_HEADER);
            do
            {
                handler->SendSysMessage("-------------------------------------------------------------------------------");
                Field* fields = result->Fetch();
                tm tmBan = Acore::Time::TimeBreakdown(fields[1].Get<uint32>());
                if (fields[1].Get<uint32>() == fields[2].Get<uint32>())
                {
                    handler->PSendSysMessage("{:<15.15}|{:02}-{:02}-{:02} {:02}:{:02}|   permanent  |{:<15.15}|{:<15.15}|",
                                             fields[0].Get<std::string>(), tmBan.tm_year % 100, tmBan.tm_mon + 1, tmBan.tm_mday, tmBan.tm_hour, tmBan.tm_min,
                                             fields[3].Get<std::string>(), fields[4].Get<std::string>());
                }
                else
                {
                    tm tmUnban = Acore::Time::TimeBreakdown(fields[2].Get<uint32>());
                    handler->PSendSysMessage("|{:<15.15}|{:02}-{:02}-{:02} {:02}:{:02}|{:02}-{:02}-{:02} {:02}:{:02}|{:<15.15}|{:<15.15}|",
                                             fields[0].Get<std::string>(), tmBan.tm_year % 100, tmBan.tm_mon + 1, tmBan.tm_mday, tmBan.tm_hour, tmBan.tm_min,
                                             tmUnban.tm_year % 100, tmUnban.tm_mon + 1, tmUnban.tm_mday, tmUnban.tm_hour, tmUnban.tm_min,
                                             fields[3].Get<std::string>(), fields[4].Get<std::string>());
                }
            } while (result->NextRow());

            handler->SendSysMessage(" ===============================================================================");
        }

        return true;
    }

    static bool HandleUnBanAccountCommand(ChatHandler* handler, char const* args)
    {
        return HandleUnBanHelper(BAN_ACCOUNT, args, handler);
    }

    static bool HandleUnBanCharacterCommand(ChatHandler* handler, char const* args)
    {
        if (!*args)
            return false;

        char* rest = nullptr;
        std::string CharacterName = ExtractBanTarget((char*)args, rest, true);
        if (CharacterName.empty())
            return false;

        if (!normalizePlayerName(CharacterName))
        {
            handler->SendErrorMessage(LANG_PLAYER_NOT_FOUND);
            return false;
        }

        if (!sBan->RemoveBanCharacter(CharacterName))
        {
            handler->SendErrorMessage(LANG_PLAYER_NOT_FOUND);
            return false;
        }

        return true;
    }

    static bool HandleUnBanAccountByCharCommand(ChatHandler* handler, char const* args)
    {
        return HandleUnBanHelper(BAN_CHARACTER, args, handler);
    }

    static bool HandleUnBanIPCommand(ChatHandler* handler, char const* args)
    {
        return HandleUnBanHelper(BAN_IP, args, handler);
    }

    static bool HandleUnBanHwidCommand(ChatHandler* handler, char const* args)
    {
        return HandleUnBanHelper(BAN_HWID, args, handler);
    }

    static bool UnbanHardwareIds(ChatHandler* handler, std::string const& target, bool characterOnly)
    {
        std::string accountName;
        uint32 const accountId = ResolveHwidBanTarget(handler, target, characterOnly, accountName);
        if (!accountId)
            return false;

        LoginDatabasePreparedStatement* countStmt =
            LoginDatabase.GetPreparedStatement(LOGIN_SEL_HWID_BANNED_ACTIVE_COUNT);
        countStmt->SetData(0, accountId);
        PreparedQueryResult countResult = LoginDatabase.Query(countStmt);
        if (!countResult)
        {
            handler->SendErrorMessage("Could not read the hardware ID bans of {}.", accountName);
            return false;
        }

        uint64 const activeBans = (*countResult)[0].Get<uint64>();
        if (!activeBans)
        {
            handler->PSendSysMessage("No active hardware ID bans were issued against {}.", accountName);
            return true;
        }

        LoginDatabasePreparedStatement* stmt = LoginDatabase.GetPreparedStatement(LOGIN_UPD_HWID_UNBAN);
        stmt->SetData(0, accountId);
        LoginDatabase.DirectExecute(stmt);

        LoginDatabasePreparedStatement* verifyStmt =
            LoginDatabase.GetPreparedStatement(LOGIN_SEL_HWID_BANNED_ACTIVE_COUNT);
        verifyStmt->SetData(0, accountId);
        PreparedQueryResult verifyResult = LoginDatabase.Query(verifyStmt);
        if (!verifyResult || (*verifyResult)[0].Get<uint64>() > 0)
        {
            handler->SendErrorMessage("The hardware ID bans of {} could not be lifted.", accountName);
            return false;
        }

        handler->PSendSysMessage("Unbanned {} hardware IDs banned against {}.", activeBans, accountName);
        return true;
    }

    static bool HandleUnBanHelper(BanMode mode, char const* args, ChatHandler* handler)
    {
        if (!*args)
            return false;

        char* rest = nullptr;
        bool quotedTarget = false;
        std::string nameOrIP =
            ExtractBanTarget((char*)args, rest, mode == BAN_CHARACTER || mode == BAN_HWID, &quotedTarget);
        if (nameOrIP.empty())
            return false;

        switch (mode)
        {
            case BAN_ACCOUNT:
                if (!Utf8ToUpperOnlyLatin(nameOrIP))
                {
                    handler->SendErrorMessage(LANG_ACCOUNT_NOT_EXIST, nameOrIP);
                    return false;
                }
                break;
            case BAN_CHARACTER:
                if (!normalizePlayerName(nameOrIP))
                {
                    handler->SendErrorMessage(LANG_PLAYER_NOT_FOUND);
                    return false;
                }
                break;
            case BAN_IP:
                if (!IsIPAddress(nameOrIP.c_str()))
                    return false;
                break;
            case BAN_HWID:
                return UnbanHardwareIds(handler, nameOrIP, quotedTarget);
        }

        switch (mode)
        {
            case BAN_ACCOUNT:
                if (sBan->RemoveBanAccount(nameOrIP))
                    handler->PSendSysMessage(LANG_UNBAN_UNBANNED, nameOrIP);
                else
                    handler->PSendSysMessage(LANG_UNBAN_ERROR, nameOrIP);
                break;
            case BAN_CHARACTER:
                if (sBan->RemoveBanAccountByPlayerName(nameOrIP))
                    handler->PSendSysMessage(LANG_UNBAN_UNBANNED, nameOrIP);
                else
                    handler->PSendSysMessage(LANG_UNBAN_ERROR, nameOrIP);
                break;
            case BAN_IP:
                if (sBan->RemoveBanIP(nameOrIP))
                    handler->PSendSysMessage(LANG_UNBAN_UNBANNED, nameOrIP);
                else
                    handler->PSendSysMessage(LANG_UNBAN_ERROR, nameOrIP);
                break;
            default:
                break;
        }

        return true;
    }
};

void AddSC_ban_commandscript()
{
    new ban_commandscript();
}
