#include "RealIdFriends.h"
#include "AscensionPresencePrivacy.h"
#include "AsyncCallbackProcessor.h"
#include "DatabaseEnv.h"
#include "GameTime.h"
#include "Log.h"
#include "Player.h"
#include "QueryCallback.h"
#include "RBAC.h"
#include "RealIdCore.h"
#include "ScriptMgr.h"
#include "SharedDefines.h"
#include "Util.h"
#include "World.h"
#include "WorldPacket.h"
#include "WorldSession.h"
#include "WorldSessionMgr.h"
#include <algorithm>
#include <map>
#include <optional>

namespace
{
    constexpr uint32 GmSilenceAura = 1852;

    struct RealIdFriendship
    {
        uint32 other;
        bool isAccountLo;
        std::string note;
        std::string friendOfflineName;
    };

    struct RealIdInvite
    {
        uint32 sender;
        std::string senderChar, note;
        uint32 created;
    };

    struct RealIdAccount
    {
        std::map<uint32, RealIdFriendship> friends;
        std::map<uint32, RealIdInvite> invites;
        bool announcedSupport = false;
    };

    std::map<uint32, RealIdAccount> Online;
    RealId::PresenceTracker Tracker;
    RealId::InviteThrottle Throttle;
    QueryCallbackProcessor Lookups;

    uint32 Now()
    {
        return uint32(GameTime::GetGameTime().count());
    }

    uint32 InviteCutoff()
    {
        uint32 const now = Now();
        return now > RealId::InviteExpirySeconds ? now - RealId::InviteExpirySeconds : 0;
    }

    std::map<uint32, RealIdFriendship> LoadFriends(uint32 account)
    {
        std::map<uint32, RealIdFriendship> friends;
        CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_SEL_REALID_FRIENDS);
        stmt->SetData(0, account);
        stmt->SetData(1, account);
        if (PreparedQueryResult result = CharacterDatabase.Query(stmt))
        {
            do
            {
                Field* fields = result->Fetch();
                bool const lo = fields[1].Get<uint32>() == account;
                friends[fields[0].Get<uint32>()] = RealIdFriendship{fields[lo ? 2 : 1].Get<uint32>(), lo,
                    fields[lo ? 3 : 4].Get<std::string>(), fields[lo ? 6 : 5].Get<std::string>()};
            } while (result->NextRow());
        }
        return friends;
    }

    std::map<uint32, RealIdInvite> LoadInvites(uint32 account)
    {
        std::map<uint32, RealIdInvite> invites;
        CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_SEL_REALID_INVITES);
        stmt->SetData(0, account);
        stmt->SetData(1, InviteCutoff());
        if (PreparedQueryResult result = CharacterDatabase.Query(stmt))
        {
            do
            {
                Field* fields = result->Fetch();
                invites[fields[0].Get<uint32>()] = RealIdInvite{fields[1].Get<uint32>(), fields[2].Get<std::string>(),
                    fields[3].Get<std::string>(), fields[4].Get<uint32>()};
            } while (result->NextRow());
        }
        return invites;
    }

    RealIdAccount* Cached(uint32 account)
    {
        auto it = Online.find(account);
        return it == Online.end() ? nullptr : &it->second;
    }

    RealIdAccount& Mine(uint32 account)
    {
        if (RealIdAccount* data = Cached(account))
            return *data;
        RealIdAccount& data = Online[account];
        data.friends = LoadFriends(account);
        data.invites = LoadInvites(account);
        return data;
    }

    Player* PlayerOf(uint32 account)
    {
        WorldSession* session = sWorldSessionMgr->FindSession(account);
        return session ? session->GetPlayer() : nullptr;
    }

    Player* Listener(uint32 account)
    {
        RealIdAccount const* data = Cached(account);
        return data && data->announcedSupport ? PlayerOf(account) : nullptr;
    }

    RealId::Presence Snapshot(Player* player)
    {
        uint8 const flags = uint8((player->isAFK() ? RealId::PRESENCE_AFK : 0) |
            (player->isDND() ? RealId::PRESENCE_DND : 0));
        return RealId::Presence{player->GetGUID().GetRawValue(), player->GetName(), player->getClass(),
            player->getRace(), player->GetLevel(), player->GetZoneId(), flags, uint8(player->GetTeamId()),
            PresencePrivacy::InHighRisk(player), PresencePrivacy::InMercenary(player),
            player->GetSession()->IsGMAccount()};
    }

    bool Muted(Player* player)
    {
        if (!player->CanSpeak() || player->HasAura(GmSilenceAura))
            return true;
        if (!sWorld->getBoolConfig(CONFIG_CHAT_MUTE_FIRST_LOGIN)
            || player->GetSession()->HasPermission(rbac::RBAC_PERM_SKIP_CHECK_CHAT_CHANNEL_REQ))
            return false;
        return player->GetTotalPlayedTime() < sWorld->getIntConfig(CONFIG_CHAT_TIME_MUTE_FIRST_LOGIN) * MINUTE;
    }

    RealId::Viewer ViewerOf(Player* player)
    {
        return RealId::Viewer{uint8(player->GetTeamId()), player->GetSession()->IsGMAccount()};
    }

    std::optional<RealId::Presence> TargetPresence(uint32 account)
    {
        if (!Cached(account))
            return std::nullopt;
        Player* player = PlayerOf(account);
        if (!player)
            return std::nullopt;
        return Snapshot(player);
    }

    void Send(Player* to, uint16 opcode, RealId::Bytes const& payload)
    {
        WorldPacket packet(opcode, payload.size());
        if (!payload.empty())
            packet.append(payload.data(), payload.size());
        to->SendDirectMessage(&packet);
    }

    void SendResult(Player* to, RealId::Result result)
    {
        Send(to, RealId::SMSG_RESULT, RealId::EncodeResult(result));
    }

    void DropReverseInvite(uint32 from, uint32 to)
    {
        RealIdAccount* data = Cached(to);
        if (!data)
            return;
        for (auto it = data->invites.begin(); it != data->invites.end();)
        {
            if (it->second.sender != from)
            {
                ++it;
                continue;
            }
            if (Player* receiver = Listener(to))
                Send(receiver, RealId::SMSG_INVITE_REMOVED, RealId::EncodeU32(it->first));
            it = data->invites.erase(it);
        }
    }

    bool InvitePending(uint32 inviteId, uint32 receiver)
    {
        CharacterDatabasePreparedStatement* stmt =
            CharacterDatabase.GetPreparedStatement(CHAR_SEL_REALID_INVITE_EXISTS);
        stmt->SetData(0, inviteId);
        stmt->SetData(1, receiver);
        return bool(CharacterDatabase.Query(stmt));
    }

    bool CanBefriend(uint32 account, RealIdAccount const& me, uint32 sender)
    {
        if (sender == account || me.friends.size() >= RealId::FriendLimit)
            return false;
        if (std::any_of(me.friends.begin(), me.friends.end(), [&](auto const& f) { return f.second.other == sender; }))
            return false;
        RealIdAccount const* senderData = Cached(sender);
        std::size_t const senderCount = senderData ? senderData->friends.size() : LoadFriends(sender).size();
        return senderCount < RealId::FriendLimit;
    }

    uint32 FriendshipId(uint32 a, uint32 b)
    {
        CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_SEL_REALID_FRIEND_ID);
        stmt->SetData(0, std::min(a, b));
        stmt->SetData(1, std::max(a, b));
        PreparedQueryResult result = CharacterDatabase.Query(stmt);
        return result ? result->Fetch()[0].Get<uint32>() : 0;
    }

    void RememberSeenName(RealIdFriendship& friendship, uint32 presenceId, RealId::FriendRecord const& shown)
    {
        if (!RealId::LearnsName(shown, friendship.friendOfflineName))
            return;
        friendship.friendOfflineName = shown.charName;
        CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(
            friendship.isAccountLo ? CHAR_UPD_REALID_CHAR_HI : CHAR_UPD_REALID_CHAR_LO);
        stmt->SetData(0, shown.charName);
        stmt->SetData(1, presenceId);
        CharacterDatabase.Execute(stmt);
    }

    bool NoteTextAccepted(std::string const& note)
    {
        return RealId::NoteTextAllowed(note)
            && !(sWorld->getBoolConfig(CONFIG_CHAT_FILTER_WHISPER) && Player::IsChatFiltered(note));
    }

    enum class Acceptance { Befriended, Consumed, Failed };

    Acceptance Befriend(Player* player, uint32 account, RealIdAccount& me, uint32 inviteId,
                        RealIdInvite const& invite)
    {
        uint32 const sender = invite.sender;
        std::string const myName = player->GetName();
        bool const iAmLo = account < sender;
        CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
        CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_REALID_FRIEND);
        stmt->SetData(0, iAmLo ? account : sender);
        stmt->SetData(1, iAmLo ? sender : account);
        stmt->SetData(2, iAmLo ? myName : invite.senderChar);
        stmt->SetData(3, iAmLo ? invite.senderChar : myName);
        stmt->SetData(4, Now());
        trans->Append(stmt);
        stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_REALID_INVITE);
        stmt->SetData(0, inviteId);
        trans->Append(stmt);
        stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_REALID_INVITE_PAIR);
        stmt->SetData(0, account);
        stmt->SetData(1, sender);
        trans->Append(stmt);
        CharacterDatabase.DirectCommitTransaction(trans);
        bool const committed = !InvitePending(inviteId, account);
        uint32 const presenceId = FriendshipId(account, sender);
        if (!committed)
            return presenceId ? Acceptance::Consumed : Acceptance::Failed;
        if (!presenceId)
            return Acceptance::Consumed;

        me.friends[presenceId] = RealIdFriendship{sender, iAmLo, {}, invite.senderChar};
        if (RealIdAccount* senderData = Cached(sender))
            senderData->friends[presenceId] = RealIdFriendship{account, !iAmLo, {}, myName};
        DropReverseInvite(account, sender);
        LOG_INFO("server.realid", "Real ID: account {} accepted the invite of account {} (friendship {}).", account,
            sender, presenceId);
        return Acceptance::Befriended;
    }
}

bool RealIdFriends::Enabled()
{
    return sWorld->getBoolConfig(CONFIG_REALID_FRIENDS);
}

void RealIdFriends::OnHello(Player* player)
{
    if (!Enabled())
    {
        Send(player, RealId::SMSG_FEATURE, RealId::EncodeFeature(false, 0));
        return;
    }

    uint32 const account = player->GetSession()->GetAccountId();
    RealIdAccount& me = Mine(account);
    me.announcedSupport = true;
    Send(player, RealId::SMSG_FEATURE, RealId::EncodeFeature(true, account));

    RealId::Viewer const viewer = ViewerOf(player);
    std::vector<RealId::FriendRecord> records;
    for (auto& [presenceId, friendship] : me.friends)
    {
        std::optional<RealId::Presence> target = TargetPresence(friendship.other);
        records.push_back(RealId::BuildRecord(presenceId, friendship.note, friendship.friendOfflineName,
            target ? &*target : nullptr, viewer));
        RememberSeenName(friendship, presenceId, records.back());
    }
    std::vector<RealId::InviteRecord> invites;
    uint32 const cutoff = InviteCutoff();
    for (auto const& [inviteId, invite] : me.invites)
        if (invite.created > cutoff)
            invites.push_back(RealId::InviteRecord{inviteId, invite.senderChar, invite.note, invite.created});
    Send(player, RealId::SMSG_LIST, RealId::EncodeList(records, invites));

    Tracker.ForgetViewer(account);
    for (RealId::FriendRecord const& record : records)
        Tracker.Seed(account, record);
}

void RealIdFriends::OnLogin(Player* player)
{
    if (!Enabled())
        return;
    uint32 const account = player->GetSession()->GetAccountId();
    Online.erase(account);
    Tracker.ForgetViewer(account);
    Mine(account);
}

void RealIdFriends::OnLogout(Player* player)
{
    if (!Enabled())
        return;
    uint32 const account = player->GetSession()->GetAccountId();
    RealIdAccount* me = Cached(account);
    if (me && !me->friends.empty())
    {
        RealId::Presence const leaving = Snapshot(player);
        for (auto const& [presenceId, friendship] : me->friends)
        {
            RealIdAccount* other = Cached(friendship.other);
            Player* otherPlayer = other ? PlayerOf(friendship.other) : nullptr;
            std::optional<RealId::Viewer> const otherView =
                otherPlayer ? std::optional<RealId::Viewer>(ViewerOf(otherPlayer)) : std::nullopt;
            if (!RealId::UpdateOfflineName(leaving, otherView ? &*otherView : nullptr))
                continue;

            CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(
                friendship.isAccountLo ? CHAR_UPD_REALID_CHAR_LO : CHAR_UPD_REALID_CHAR_HI);
            stmt->SetData(0, leaving.name);
            stmt->SetData(1, presenceId);
            CharacterDatabase.Execute(stmt);

            if (!other)
                continue;
            auto side = other->friends.find(presenceId);
            if (side != other->friends.end())
                side->second.friendOfflineName = leaving.name;
        }
    }
    Tracker.ForgetViewer(account);
    Online.erase(account);
}

void RealIdFriends::PollPresence()
{
    Lookups.ProcessReadyCallbacks();
    if (!Enabled())
        return;

    std::map<uint32, std::optional<RealId::Presence>> presences;
    for (auto& [viewer, data] : Online)
    {
        if (!data.announcedSupport)
            continue;
        Player* viewerPlayer = PlayerOf(viewer);
        if (!viewerPlayer)
            continue;
        RealId::Viewer const view = ViewerOf(viewerPlayer);
        for (auto& [presenceId, friendship] : data.friends)
        {
            auto known = presences.find(friendship.other);
            if (known == presences.end())
                known = presences.emplace(friendship.other, TargetPresence(friendship.other)).first;
            std::optional<RealId::Presence> const& target = known->second;
            RealId::FriendRecord const record = RealId::BuildRecord(presenceId, friendship.note,
                friendship.friendOfflineName, target ? &*target : nullptr, view);
            RememberSeenName(friendship, presenceId, record);
            if (std::optional<RealId::Bytes> bytes = Tracker.Diff(viewer, record))
                Send(viewerPlayer, RealId::SMSG_FRIEND_UPDATE, *bytes);
        }
    }
}

void RealIdFriends::HandleInvite(Player* player, std::string target, std::string note)
{
    if (!Enabled())
        return;
    uint32 const account = player->GetSession()->GetAccountId();
    RealIdAccount const& me = Mine(account);
    bool const trialRestricted = sWorld->getBoolConfig(CONFIG_TRIAL_RESTRICTION_CHAT)
        && player->GetSession()->IsTrialAccount();
    note = RealId::InviteNoteAllowed(Muted(player), trialRestricted, player->GetLevel(),
        sWorld->getIntConfig(CONFIG_CHAT_WHISPER_LEVEL_REQ)) ? RealId::TruncateUtf8(note, RealId::NoteMaxChars) : "";
    if (!NoteTextAccepted(note))
        note.clear();

    std::optional<RealId::InviteTarget> parsed = RealId::ParseTarget(target);
    bool const allowed = parsed && Throttle.Allow(account, Now());
    RealId::Result const result = RealId::SenderResult(parsed, allowed, uint32(me.friends.size()));
    SendResult(player, result);
    if (result != RealId::INVITE_SENT)
        return;

    LoginDatabasePreparedStatement* stmt;
    if (parsed->byEmail)
    {
        std::string email = parsed->email;
        if (!Utf8ToUpperOnlyLatin(email))
            return;
        stmt = LoginDatabase.GetPreparedStatement(LOGIN_SEL_REALID_BY_EMAIL);
        stmt->SetData(0, email);
    }
    else
    {
        stmt = LoginDatabase.GetPreparedStatement(LOGIN_SEL_REALID_BY_ID);
        stmt->SetData(0, parsed->accountId);
    }

    Lookups.AddCallback(LoginDatabase.AsyncQuery(stmt).WithPreparedCallback(
        [account, senderChar = player->GetName(), note](PreparedQueryResult rows)
        {
            std::vector<uint32> accounts;
            if (rows)
            {
                do
                    accounts.push_back(rows->Fetch()[0].Get<uint32>());
                while (rows->NextRow());
            }
            RealIdFriends::ResolveInvite(account, senderChar, note, std::move(accounts));
        }));
}

void RealIdFriends::ResolveInvite(uint32 senderAccount, std::string senderChar, std::string note,
                                  std::vector<uint32> accounts)
{
    if (!Enabled())
        return;
    note = RealId::TruncateUtf8(note, RealId::NoteMaxChars);

    std::size_t invited = 0;
    for (uint32 const receiver : accounts)
    {
        if (!receiver || receiver == senderAccount)
            continue;
        RealIdAccount* online = Cached(receiver);
        std::map<uint32, RealIdFriendship> loaded;
        if (!online)
            loaded = LoadFriends(receiver);
        auto const& friends = online ? online->friends : loaded;
        if (friends.size() >= RealId::FriendLimit)
            continue;
        if (std::any_of(friends.begin(), friends.end(), [&](auto const& f) { return f.second.other == senderAccount; }))
            continue;
        if (online && std::any_of(online->invites.begin(), online->invites.end(), [&](auto const& i)
                { return i.second.sender == senderAccount && i.second.created > InviteCutoff(); }))
            continue;

        CharacterDatabasePreparedStatement* count =
            CharacterDatabase.GetPreparedStatement(CHAR_SEL_REALID_PENDING_INVITE_COUNT);
        count->SetData(0, receiver);
        count->SetData(1, InviteCutoff());
        PreparedQueryResult pending = CharacterDatabase.Query(count);
        if (!pending || pending->Fetch()[0].Get<uint64>() >= RealId::PendingIncomingLimit)
            continue;

        CharacterDatabasePreparedStatement* expired =
            CharacterDatabase.GetPreparedStatement(CHAR_DEL_REALID_EXPIRED_INVITE_PAIR);
        expired->SetData(0, senderAccount);
        expired->SetData(1, receiver);
        expired->SetData(2, InviteCutoff());
        CharacterDatabase.DirectExecute(expired);

        CharacterDatabasePreparedStatement* insert = CharacterDatabase.GetPreparedStatement(CHAR_INS_REALID_INVITE);
        insert->SetData(0, senderAccount);
        insert->SetData(1, receiver);
        insert->SetData(2, senderChar);
        insert->SetData(3, note);
        insert->SetData(4, Now());
        CharacterDatabase.DirectExecute(insert);
        ++invited;

        if (!online)
            continue;
        for (auto const& [inviteId, invite] : LoadInvites(receiver))
        {
            if (invite.sender != senderAccount || online->invites.count(inviteId))
                continue;
            online->invites[inviteId] = invite;
            if (Player* receiverPlayer = Listener(receiver))
                Send(receiverPlayer, RealId::SMSG_INVITE_ADDED, RealId::EncodeInviteAdded(
                    RealId::InviteRecord{inviteId, invite.senderChar, invite.note, invite.created}));
        }
    }
    LOG_INFO("server.realid", "Real ID: invite from account {} resolved to {} account(s), {} invited.", senderAccount,
        accounts.size(), invited);
}

void RealIdFriends::HandleRespond(Player* player, uint32 inviteId, bool accept)
{
    if (!Enabled())
        return;
    uint32 const account = player->GetSession()->GetAccountId();
    RealIdAccount& me = Mine(account);
    auto it = me.invites.find(inviteId);
    if (it == me.invites.end())
        return;
    if (accept && me.friends.size() >= RealId::FriendLimit)
    {
        SendResult(player, RealId::FRIEND_LIMIT);
        return;
    }
    RealIdInvite const invite = it->second;

    Acceptance const acceptance = accept && InvitePending(inviteId, account) && invite.created > InviteCutoff()
        && CanBefriend(account, me, invite.sender) ? Befriend(player, account, me, inviteId, invite)
        : Acceptance::Consumed;
    if (acceptance == Acceptance::Failed)
    {
        LOG_ERROR("server.realid", "Real ID: account {} could not accept the invite of account {}.", account,
            invite.sender);
        return;
    }
    if (acceptance == Acceptance::Consumed)
    {
        CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_REALID_INVITE);
        stmt->SetData(0, inviteId);
        CharacterDatabase.DirectExecute(stmt);
        if (!accept)
            LOG_INFO("server.realid", "Real ID: account {} declined the invite of account {}.", account, invite.sender);
    }
    me.invites.erase(inviteId);
    Send(player, RealId::SMSG_INVITE_REMOVED, RealId::EncodeU32(inviteId));
}

void RealIdFriends::HandleRemove(Player* player, uint32 presenceId)
{
    if (!Enabled())
        return;
    uint32 const account = player->GetSession()->GetAccountId();
    RealIdAccount& me = Mine(account);
    auto it = me.friends.find(presenceId);
    if (it == me.friends.end())
        return;
    uint32 const other = it->second.other;
    me.friends.erase(it);

    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_REALID_FRIEND);
    stmt->SetData(0, presenceId);
    CharacterDatabase.DirectExecute(stmt);

    if (RealIdAccount* otherData = Cached(other))
        otherData->friends.erase(presenceId);
    RealId::Bytes const removed = RealId::EncodeU32(presenceId);
    Send(player, RealId::SMSG_FRIEND_REMOVED, removed);
    if (Player* otherPlayer = Listener(other))
        Send(otherPlayer, RealId::SMSG_FRIEND_REMOVED, removed);
    Tracker.ForgetFriend(account, presenceId);
    Tracker.ForgetFriend(other, presenceId);
    LOG_INFO("server.realid", "Real ID: account {} removed friendship {} with account {}.", account, presenceId, other);
}

void RealIdFriends::HandleSetNote(Player* player, uint32 presenceId, std::string note)
{
    if (!Enabled())
        return;
    uint32 const account = player->GetSession()->GetAccountId();
    RealIdAccount& me = Mine(account);
    auto it = me.friends.find(presenceId);
    if (it == me.friends.end())
        return;
    note = RealId::TruncateUtf8(note, RealId::NoteMaxChars);
    it->second.note = note;

    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(
        it->second.isAccountLo ? CHAR_UPD_REALID_NOTE_LO : CHAR_UPD_REALID_NOTE_HI);
    stmt->SetData(0, note);
    stmt->SetData(1, presenceId);
    CharacterDatabase.Execute(stmt);
}

void RealIdFriends::HandleWhisper(Player* player, uint32 presenceId, std::string text)
{
    if (!Enabled())
        return;
    uint32 const account = player->GetSession()->GetAccountId();
    RealIdAccount const& me = Mine(account);
    auto it = me.friends.find(presenceId);
    if (it == me.friends.end())
        return;

    text = RealId::TruncateUtf8(text, RealId::WhisperMaxChars);
    if (text.empty() || text.find("|0") != std::string::npos)
        return;
    if (!player->GetSession()->ValidateChatMessage(text))
        return;

    uint32 const other = it->second.other;
    Player* receiver = Listener(other);
    std::optional<RealId::Presence> target = receiver ? TargetPresence(other) : std::nullopt;
    if (!target)
        receiver = nullptr;
    RealId::Viewer const receiverView = receiver ? ViewerOf(receiver) : RealId::Viewer{0, false};

    if (std::optional<RealId::Result> blocked = RealId::WhisperBlock(!Muted(player), Snapshot(player), ViewerOf(player),
            target ? &*target : nullptr, receiverView))
    {
        SendResult(player, *blocked);
        return;
    }

    if (!sScriptMgr->OnPlayerCanUseChat(player, CHAT_MSG_WHISPER, LANG_UNIVERSAL, text, receiver))
        return;
    if (sWorld->getBoolConfig(CONFIG_CHAT_FILTER_WHISPER) && Player::IsChatFiltered(text))
    {
        SendResult(player, RealId::FILTERED);
        return;
    }
    Send(receiver, RealId::SMSG_WHISPER, RealId::EncodeWhisper(presenceId, false, text));
    sScriptMgr->OnPlayerAfterChat(player, CHAT_MSG_WHISPER, LANG_UNIVERSAL, text, receiver);
    Send(player, RealId::SMSG_WHISPER, RealId::EncodeWhisper(presenceId, true, text));
}

void RealIdFriends::WhisperThrottled(Player* player)
{
    if (Enabled())
        SendResult(player, RealId::THROTTLED);
}

void RealIdFriends::PurgeExpiredInvites()
{
    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_REALID_EXPIRED_INVITES);
    stmt->SetData(0, InviteCutoff());
    CharacterDatabase.Execute(stmt);
}
