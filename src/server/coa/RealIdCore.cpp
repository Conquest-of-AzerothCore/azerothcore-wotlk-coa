#include "RealIdCore.h"
#include "AscensionPresencePrivacyPolicy.h"

namespace RealId
{
    namespace
    {
        void PutU8(Bytes& out, std::uint8_t v) { out.push_back(v); }

        void PutU32(Bytes& out, std::uint32_t v)
        {
            for (int i = 0; i < 4; ++i)
                out.push_back(std::uint8_t(v >> (i * 8)));
        }

        void PutU64(Bytes& out, std::uint64_t v)
        {
            for (int i = 0; i < 8; ++i)
                out.push_back(std::uint8_t(v >> (i * 8)));
        }

        void PutString(Bytes& out, std::string const& s)
        {
            PutU32(out, std::uint32_t(s.size()));
            out.insert(out.end(), s.begin(), s.end());
        }

        void PutRecord(Bytes& out, FriendRecord const& r)
        {
            PutU32(out, r.presenceId);
            PutString(out, r.displayName);
            PutString(out, r.note);
            PutU8(out, r.online ? 1 : 0);
            if (!r.online)
                return;
            PutU64(out, r.guid);
            PutString(out, r.charName);
            PutU8(out, r.cls);
            PutU8(out, r.race);
            PutU8(out, r.level);
            PutU32(out, r.zone);
            PutU8(out, r.flags);
            PutU8(out, r.team);
        }

        void PutInvite(Bytes& out, InviteRecord const& i)
        {
            PutU32(out, i.inviteId);
            PutString(out, i.displayName);
            PutString(out, i.note);
            PutU32(out, i.sentTime);
        }
    }

    bool Visible(Viewer const& viewer, Presence const& target)
    {
        if (target.gm)
            return false;
        if (viewer.gm)
            return true;
        return !PresencePrivacy::RealIdHidden(viewer.team == target.team, target.highRisk, target.mercenary);
    }

    bool UpdateOfflineName(Presence const& leaving, Viewer const* onlineFriend)
    {
        if (onlineFriend)
            return Visible(*onlineFriend, leaving);
        return !leaving.gm && !leaving.mercenary && !leaving.highRisk;
    }

    std::optional<Result> WhisperBlock(bool senderCanSpeak, Presence const& sender, Viewer const& senderView,
                                       Presence const* receiver, Viewer const& receiverView)
    {
        if (!senderCanSpeak)
            return MUTED;
        if (!receiver || !Visible(senderView, *receiver))
            return WHISPER_OFFLINE;
        if (!Visible(receiverView, sender))
            return WHISPER_SENDER_HIDDEN;
        return std::nullopt;
    }

    FriendRecord BuildRecord(std::uint32_t presenceId, std::string const& note, std::string const& offlineName,
                             Presence const* target, Viewer const& viewer)
    {
        FriendRecord r{presenceId, offlineName, note, false, 0, {}, 0, 0, 0, 0, 0, 0};
        if (!target || !Visible(viewer, *target))
            return r;
        r.displayName = target->name;
        r.online = true;
        r.guid = target->guid;
        r.charName = target->name;
        r.cls = target->cls;
        r.race = target->race;
        r.level = target->level;
        r.zone = target->zone;
        r.flags = target->flags;
        r.team = target->team;
        return r;
    }

    Bytes EncodeFeature(bool enabled, std::uint32_t ownAccountId)
    {
        Bytes b;
        PutU8(b, enabled ? 1 : 0);
        PutU32(b, ownAccountId);
        return b;
    }

    Bytes EncodeList(std::vector<FriendRecord> const& friends, std::vector<InviteRecord> const& invites)
    {
        Bytes b;
        PutU32(b, std::uint32_t(friends.size()));
        for (auto const& r : friends)
            PutRecord(b, r);
        PutU32(b, std::uint32_t(invites.size()));
        for (auto const& i : invites)
            PutInvite(b, i);
        return b;
    }

    Bytes EncodeFriendUpdate(FriendRecord const& r)
    {
        Bytes b;
        PutRecord(b, r);
        return b;
    }

    Bytes EncodeU32(std::uint32_t v)
    {
        Bytes b;
        PutU32(b, v);
        return b;
    }

    Bytes EncodeInviteAdded(InviteRecord const& i)
    {
        Bytes b;
        PutInvite(b, i);
        return b;
    }

    Bytes EncodeWhisper(std::uint32_t presenceId, bool outgoingInform, std::string const& text)
    {
        Bytes b;
        PutU32(b, presenceId);
        PutU8(b, outgoingInform ? 1 : 0);
        PutString(b, text);
        return b;
    }

    Bytes EncodeResult(Result r)
    {
        return Bytes{std::uint8_t(r)};
    }

    std::optional<Bytes> PresenceTracker::Diff(std::uint32_t viewerAccount, FriendRecord const& current)
    {
        auto const key = std::make_pair(viewerAccount, current.presenceId);
        auto it = _sent.find(key);
        if (it != _sent.end() && it->second == current)
            return std::nullopt;
        _sent.insert_or_assign(key, current);
        return EncodeFriendUpdate(current);
    }

    void PresenceTracker::Seed(std::uint32_t viewerAccount, FriendRecord const& sent)
    {
        _sent.insert_or_assign(std::make_pair(viewerAccount, sent.presenceId), sent);
    }

    void PresenceTracker::ForgetViewer(std::uint32_t viewerAccount)
    {
        _sent.erase(_sent.lower_bound({viewerAccount, 0}), _sent.upper_bound({viewerAccount, UINT32_MAX}));
    }

    void PresenceTracker::ForgetFriend(std::uint32_t viewerAccount, std::uint32_t presenceId)
    {
        _sent.erase({viewerAccount, presenceId});
    }

    std::optional<InviteTarget> ParseTarget(std::string const& raw)
    {
        auto const first = raw.find_first_not_of(' ');
        if (first == std::string::npos)
            return std::nullopt;
        std::string const t = raw.substr(first, raw.find_last_not_of(' ') - first + 1);

        if (t.find('@') != std::string::npos)
            return InviteTarget{true, t, 0};

        if (t.size() > 10)
            return std::nullopt;
        std::uint64_t value = 0;
        for (char c : t)
        {
            if (c < '0' || c > '9')
                return std::nullopt;
            value = value * 10 + std::uint64_t(c - '0');
        }
        if (value == 0 || value > UINT32_MAX)
            return std::nullopt;
        return InviteTarget{false, {}, static_cast<std::uint32_t>(value)};
    }

    bool InviteThrottle::Allow(std::uint32_t account, std::uint32_t now)
    {
        auto& sent = m_sent[account];
        while (!sent.empty() && sent.front() + 3600 <= now)
            sent.pop_front();
        if (sent.size() >= InvitesPerHour)
            return false;
        sent.push_back(now);
        return true;
    }

    Result SenderResult(std::optional<InviteTarget> const& target, bool throttleAllowed, std::uint32_t senderFriendCount)
    {
        if (!target)
            return INVALID_TARGET;
        if (!throttleAllowed)
            return THROTTLED;
        if (senderFriendCount >= FriendLimit)
            return FRIEND_LIMIT;
        return INVITE_SENT;
    }
}
