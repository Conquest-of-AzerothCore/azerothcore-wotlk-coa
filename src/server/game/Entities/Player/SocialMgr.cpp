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

#include "SocialMgr.h"
#include "AccountMgr.h"
#include "CharacterCache.h"
#include "WorldSessionMgr.h"
#include "DatabaseEnv.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "RBAC.h"
#include "Util.h"
#include "WorldPacket.h"
#include "WorldSession.h"
#include "AccountFriends.h"
#include "AscensionPresencePrivacy.h"

PlayerSocial::PlayerSocial(): m_playerGUID() { }

uint32 PlayerSocial::GetNumberOfSocialsWithFlag(SocialFlag flag) const
{
    uint32 counter = 0;
    for (auto const& itr : m_playerSocialMap)
    {
        if ((itr.second.Flags & flag) != 0)
            ++counter;
    }
    return counter;
}

bool PlayerSocial::AddToSocialList(ObjectGuid const& friendGuid, SocialFlag flag)
{
    if (flag == SOCIAL_FLAG_FRIEND && UsesAccountFriends())
        return AccountFriends::Add(GetPlayerGUID(), friendGuid);

    // check client limits
    if (GetNumberOfSocialsWithFlag(flag) >= (((flag & SOCIAL_FLAG_FRIEND) != 0) ? SOCIALMGR_FRIEND_LIMIT : SOCIALMGR_IGNORE_LIMIT))
        return false;

    auto itr = m_playerSocialMap.find(friendGuid);
    if (itr != m_playerSocialMap.end())
    {
        itr->second.Flags |= flag;

        CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_ADD_CHARACTER_SOCIAL_FLAGS);

        stmt->SetData(0, itr->second.Flags);
        stmt->SetData(1, GetPlayerGUID().GetCounter());
        stmt->SetData(2, friendGuid.GetCounter());

        CharacterDatabase.Execute(stmt);
    }
    else
    {
        m_playerSocialMap[friendGuid].Flags |= flag;

        CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_CHARACTER_SOCIAL);

        stmt->SetData(0, GetPlayerGUID().GetCounter());
        stmt->SetData(1, friendGuid.GetCounter());
        stmt->SetData(2, flag);

        CharacterDatabase.Execute(stmt);
    }
    return true;
}

void PlayerSocial::RemoveFromSocialList(ObjectGuid const& friendGuid, SocialFlag flag)
{
    if (flag == SOCIAL_FLAG_FRIEND && UsesAccountFriends())
    {
        AccountFriends::Remove(GetPlayerGUID(), friendGuid);
        return;
    }
    auto itr = m_playerSocialMap.find(friendGuid);
    if (itr == m_playerSocialMap.end())                     // not exist
        return;

    itr->second.Flags &= ~flag;

    if (itr->second.Flags == 0)
    {
        CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_CHARACTER_SOCIAL);

        stmt->SetData(0, GetPlayerGUID().GetCounter());
        stmt->SetData(1, friendGuid.GetCounter());

        CharacterDatabase.Execute(stmt);

        m_playerSocialMap.erase(itr);
    }
    else
    {
        CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_REM_CHARACTER_SOCIAL_FLAGS);

        stmt->SetData(0, flag);
        stmt->SetData(1, GetPlayerGUID().GetCounter());
        stmt->SetData(2, friendGuid.GetCounter());

        CharacterDatabase.Execute(stmt);
    }
}

void PlayerSocial::SetFriendNote(ObjectGuid const& friendGuid, std::string note)
{
    if (UsesAccountFriends() && AccountFriends::Has(GetPlayerGUID(), friendGuid))
    {
        AccountFriends::SetNote(GetPlayerGUID(), friendGuid, note);
        return;
    }
    auto itr = m_playerSocialMap.find(friendGuid);
    if (itr == m_playerSocialMap.end())                     // not exist
        return;

    utf8truncate(note, 48);                                  // DB and client size limitation

    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_CHARACTER_SOCIAL_NOTE);

    stmt->SetData(0, note);
    stmt->SetData(1, GetPlayerGUID().GetCounter());
    stmt->SetData(2, friendGuid.GetCounter());

    CharacterDatabase.Execute(stmt);

    m_playerSocialMap[friendGuid].Note = note;
}

void PlayerSocial::SendSocialList(Player* player, uint32 flags, ObjectGuid excluded)
{
    if (!player)
        return;

    std::unique_lock lock(AccountFriends::GetMutex(), std::defer_lock);
    if (UsesAccountFriends())
    {
        lock.lock();
        ProjectAccountFriends(player, excluded);
    }

    uint32 friendsCount = 0;
    uint32 ignoredCount = 0;
    uint32 totalCount = 0;

    WorldPacket data(SMSG_CONTACT_LIST, (4 + 4 + m_playerSocialMap.size() * 25)); // just can guess size
    data << uint32(flags);                                                        // 0x1 = Friendlist update. 0x2 = Ignorelist update. 0x4 = Mutelist update.
    std::size_t countPos = data.wpos();
    data << uint32(0);                                                           // contacts count placeholder

    for (auto& itr : m_playerSocialMap)
    {
        FriendInfo& friendInfo = itr.second;
        uint8 contactFlags = friendInfo.Flags;
        if (!(contactFlags & flags))
            continue;

        // Check client limit for friends list
        if (contactFlags & SOCIAL_FLAG_FRIEND)
            if (++friendsCount > SOCIALMGR_FRIEND_LIMIT)
                continue;

        // Check client limit for ignore list
        if (contactFlags & SOCIAL_FLAG_IGNORED)
            if (++ignoredCount > SOCIALMGR_IGNORE_LIMIT)
                continue;

        ++totalCount;

        sSocialMgr->GetFriendInfo(player, itr.first, friendInfo);
        if (itr.first == excluded)
            friendInfo.Status = FRIEND_STATUS_OFFLINE;

        data << itr.first;                                    // player guid
        data << uint32(contactFlags);                         // player flag (0x1 = Friend, 0x2 = Ignored, 0x4 = Muted)
        data << friendInfo.Note;                              // string note
        if (contactFlags & SOCIAL_FLAG_FRIEND)                // if IsFriend()
        {
            data << uint8(friendInfo.Status);                 // online/offline/etc?
            if (friendInfo.Status)                            // if online
            {
                data << uint32(friendInfo.Area);              // player area
                data << uint32(friendInfo.Level);             // player level
                data << uint32(friendInfo.Class);             // player class
            }
        }
    }

    data.put<uint32>(countPos, totalCount);
    player->SendDirectMessage(&data);
    if (UsesAccountFriends())
        AccountFriends::SendMetadata(player, m_playerSocialMap);
    LOG_DEBUG("network", "WORLD: Sent SMSG_CONTACT_LIST");
}

bool PlayerSocial::_checkContact(ObjectGuid const& guid, SocialFlag flags) const
{
    auto const& itr = m_playerSocialMap.find(guid);
    if (itr != m_playerSocialMap.end())
        return (itr->second.Flags & flags) != 0;

    return false;
}

bool PlayerSocial::HasFriend(ObjectGuid const& friend_guid) const
{
    if (UsesAccountFriends())
        return AccountFriends::Has(GetPlayerGUID(), friend_guid);
    return _checkContact(friend_guid, SOCIAL_FLAG_FRIEND);
}

bool PlayerSocial::HasIgnore(ObjectGuid const& ignore_guid) const
{
    return _checkContact(ignore_guid, SOCIAL_FLAG_IGNORED);
}

SocialMgr::SocialMgr()
{
}

SocialMgr::~SocialMgr()
{
}

SocialMgr* SocialMgr::instance()
{
    static SocialMgr instance;
    return &instance;
}

bool SocialMgr::ShowsOnline(Player* player, Player* pFriend)
{
    if (!player || !pFriend || pFriend->GetSession()->IsGMAccount())
        return false;

    AccountTypes gmLevelInWhoList = AccountTypes(sWorld->getIntConfig(CONFIG_GM_LEVEL_IN_WHO_LIST));

    // PLAYER see his team only and PLAYER can't see MODERATOR, GAME MASTER, ADMINISTRATOR characters
    // MODERATOR, GAME MASTER, ADMINISTRATOR can see all
    if (!player->GetSession()->HasPermission(rbac::RBAC_PERM_WHO_SEE_ALL_SEC_LEVELS) &&
        pFriend->GetSession()->GetSecurity() > gmLevelInWhoList)
        return false;

    if (pFriend->GetTeamId() != player->GetTeamId() && !sWorld->getBoolConfig(CONFIG_ALLOW_TWO_SIDE_WHO_LIST) &&
        !player->GetSession()->HasPermission(rbac::RBAC_PERM_TWO_SIDE_WHO_LIST))
        return false;

    return pFriend->IsVisibleGloballyFor(player);
}

void SocialMgr::GetFriendInfo(Player* player, ObjectGuid const& friendGUID, FriendInfo& friendInfo)
{
    if (!player)
        return;

    friendInfo.Status = FRIEND_STATUS_OFFLINE;
    friendInfo.Area = 0;
    friendInfo.Level = 0;
    friendInfo.Class = 0;

    Player* pFriend = ObjectAccessor::FindConnectedPlayer(friendGUID);
    if (!pFriend || pFriend->GetSession()->IsGMAccount())
        return;

    auto const& itr = player->GetSocial()->m_playerSocialMap.find(friendGUID);
    if (itr != player->GetSocial()->m_playerSocialMap.end())
        friendInfo.Note = itr->second.Note;

    if (ShowsOnline(player, pFriend) && PresencePrivacy::CanSee(player, pFriend))
    {
        friendInfo.Status = FRIEND_STATUS_ONLINE;
        if (pFriend->isAFK())
            friendInfo.Status = FRIEND_STATUS_AFK;
        if (pFriend->isDND())
            friendInfo.Status = FRIEND_STATUS_DND;
        if (player->GetSession()->GetRecruiterId() == pFriend->GetSession()->GetAccountId() ||
            pFriend->GetSession()->GetRecruiterId() == player->GetSession()->GetAccountId())
            friendInfo.Status = FriendStatus(friendInfo.Status | FRIEND_STATUS_RAF);
        friendInfo.Area = pFriend->GetZoneId();
        friendInfo.Level = pFriend->GetLevel();
        friendInfo.Class = pFriend->getClass();
    }
}

bool SocialMgr::PresenceVisibleTo(Player* lister, Player* player)
{
    return lister && player && lister->GetSocial() && lister->GetSocial()->HasFriend(player->GetGUID()) &&
        ShowsOnline(lister, player) && PresencePrivacy::CanSee(lister, player);
}

void SocialMgr::SendPresenceNotice(Player* lister, Player* player, bool visible)
{
    if (lister->GetSocial()->UsesAccountFriends())
        lister->GetSocial()->SendSocialList(lister, SOCIAL_FLAG_ALL);

    FriendInfo info;
    GetFriendInfo(lister, player->GetGUID(), info);
    WorldPacket data(SMSG_FRIEND_STATUS, 22);
    data << uint8(visible ? FRIEND_ONLINE : FRIEND_OFFLINE);
    data << player->GetGUID();
    if (visible)
        data << uint8(info.Status) << uint32(info.Area) << uint32(info.Level) << uint32(info.Class);
    lister->SendDirectMessage(&data);
}

void SocialMgr::RefreshPresenceFor(Player* lister, Player* player, bool wasVisible)
{
    if (lister && player && PresenceVisibleTo(lister, player) != wasVisible)
        SendPresenceNotice(lister, player, !wasVisible);
}

void SocialMgr::SendPresenceChange(Player* player, bool wasHighRisk, bool wasMercenary)
{
    if (!player)
        return;

    for (auto& [guid, social] : m_socialMap)
    {
        if (!social.HasFriend(player->GetGUID()))
            continue;

        Player* lister = ObjectAccessor::FindPlayer(guid);
        if (!ShowsOnline(lister, player))
            continue;

        bool const visible = PresencePrivacy::CanSee(lister, player);
        if (visible != PresencePrivacy::CanSee(lister, player, wasHighRisk, wasMercenary))
            SendPresenceNotice(lister, player, visible);
    }
}

void SocialMgr::MakeFriendStatusPacket(FriendsResult result, ObjectGuid const& guid, WorldPacket* data)
{
    data->Initialize(SMSG_FRIEND_STATUS, 9);
    *data << uint8(result);
    *data << guid;
}

void SocialMgr::SendFriendStatus(Player* player, FriendsResult result, ObjectGuid const& friendGuid, bool broadcast)
{
    FriendInfo fi;
    GetFriendInfo(player, friendGuid, fi);

    WorldPacket data(SMSG_FRIEND_STATUS, 9);
    data << uint8(result);
    data << friendGuid;
    switch (result)
    {
        case FRIEND_ADDED_OFFLINE:
        case FRIEND_ADDED_ONLINE:
            data << fi.Note;
            break;
        default:
            break;
    }

    switch (result)
    {
        case FRIEND_ADDED_ONLINE:
        case FRIEND_ONLINE:
            data << uint8(fi.Status);
            data << uint32(fi.Area);
            data << uint32(fi.Level);
            data << uint32(fi.Class);
            break;
        default:
            break;
    }

    if (broadcast && player->GetSocial()->UsesAccountFriends())
    {
        ObjectGuid excluded = result == FRIEND_OFFLINE ? player->GetGUID() : ObjectGuid::Empty;
        for (auto& [guid, social] : m_socialMap)
            if (social.HasFriend(player->GetGUID()))
                if (Player* observer = ObjectAccessor::FindPlayer(guid))
                {
                    auto previous = social.m_playerSocialMap.find(player->GetGUID());
                    bool wasOnline = previous != social.m_playerSocialMap.end() &&
                        previous->second.Status != FRIEND_STATUS_OFFLINE;
                    FriendInfo current;
                    GetFriendInfo(observer, player->GetGUID(), current);
                    social.SendSocialList(observer, SOCIAL_FLAG_ALL, excluded);
                    if ((result == FRIEND_OFFLINE && wasOnline) ||
                        (result == FRIEND_ONLINE && current.Status != FRIEND_STATUS_OFFLINE))
                        observer->SendDirectMessage(&data);
                }
    }
    else if (broadcast)
        BroadcastToFriendListers(player, &data);
    else
        player->SendDirectMessage(&data);
}

void SocialMgr::BroadcastToFriendListers(Player* player, WorldPacket* packet)
{
    if (!player)
        return;

    TeamId teamId = player->GetTeamId();
    AccountTypes gmLevelInWhoList = AccountTypes(sWorld->getIntConfig(CONFIG_GM_LEVEL_IN_WHO_LIST));

    for (auto const& itr : m_socialMap)
    {
        auto const& itr2 = itr.second.m_playerSocialMap.find(player->GetGUID());
        if (itr2 != itr.second.m_playerSocialMap.end() && (itr2->second.Flags & SOCIAL_FLAG_FRIEND))
        {
            Player* pFriend = ObjectAccessor::FindPlayer(itr.first);
            if (!pFriend)
                continue;

            WorldSession* session = pFriend->GetSession();
            // PLAYER see his team only and PLAYER can't see MODERATOR, GAME MASTER, ADMINISTRATOR characters
            // MODERATOR, GAME MASTER, ADMINISTRATOR can see all
            if (!session->HasPermission(rbac::RBAC_PERM_WHO_SEE_ALL_SEC_LEVELS) && player->GetSession()->GetSecurity() > gmLevelInWhoList)
                continue;

            if (pFriend->GetTeamId() != teamId && !sWorld->getBoolConfig(CONFIG_ALLOW_TWO_SIDE_WHO_LIST) &&
                !session->HasPermission(rbac::RBAC_PERM_TWO_SIDE_WHO_LIST))
                continue;

            if (player->IsVisibleGloballyFor(pFriend) && PresencePrivacy::CanSee(pFriend, player))
                pFriend->SendDirectMessage(packet);
        }
    }
}

PlayerSocial* SocialMgr::LoadFromDB(PreparedQueryResult result, ObjectGuid const& guid)
{
    PlayerSocial* social = &m_socialMap[guid];
    social->SetPlayerGUID(guid);

    if (!result)
        return social;

    do
    {
        Field* fields = result->Fetch();

        auto friendGuid = ObjectGuid::Create<HighGuid::Player>(fields[0].Get<uint32>());
        auto flags = fields[1].Get<uint8>();
        auto note = fields[2].Get<std::string>();

        social->m_playerSocialMap[friendGuid] = FriendInfo(flags, note);
    } while (result->NextRow());

    return social;
}
