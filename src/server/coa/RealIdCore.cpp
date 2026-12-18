#include "RealIdCore.h"
#include "AscensionPresencePrivacyPolicy.h"
#include <algorithm>
#include <limits>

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

    bool LearnsName(FriendRecord const& shown, std::string const& offlineName)
    {
        return shown.online && shown.charName != offlineName;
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
        std::uint32_t const last = std::numeric_limits<std::uint32_t>::max();
        _sent.erase(_sent.lower_bound({viewerAccount, 0}), _sent.upper_bound({viewerAccount, last}));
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
        if (value == 0 || value > std::numeric_limits<std::uint32_t>::max())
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

    std::string TruncateUtf8(std::string const& text, std::size_t maxChars)
    {
        std::string out;
        std::size_t chars = 0, i = 0;
        while (i < text.size() && chars < maxChars)
        {
            auto const lead = static_cast<std::uint8_t>(text[i]);
            std::size_t length = 0;
            std::uint32_t code = 0;
            if (lead < 0x80)
                length = 1, code = lead;
            else if (lead >= 0xC2 && lead <= 0xDF)
                length = 2, code = lead & 0x1Fu;
            else if (lead >= 0xE0 && lead <= 0xEF)
                length = 3, code = lead & 0x0Fu;
            else if (lead >= 0xF0 && lead <= 0xF4)
                length = 4, code = lead & 0x07u;

            bool valid = length != 0 && i + length <= text.size();
            for (std::size_t k = 1; valid && k < length; ++k)
            {
                auto const next = static_cast<std::uint8_t>(text[i + k]);
                valid = (next & 0xC0) == 0x80;
                code = (code << 6) | (next & 0x3Fu);
            }
            if (valid && length == 3)
                valid = code >= 0x800 && (code < 0xD800 || code > 0xDFFF);
            if (valid && length == 4)
                valid = code >= 0x10000 && code <= 0x10FFFF;

            if (!valid)
            {
                ++i;
                continue;
            }
            out.append(text, i, length);
            i += length;
            ++chars;
        }
        return out;
    }

    bool RequestLimiter::Allow(std::uint32_t account, std::uint64_t nowMs)
    {
        constexpr std::uint64_t full = std::uint64_t(RequestBurst) * 1000;
        auto [it, added] = m_buckets.try_emplace(account, Bucket{full, nowMs});
        Bucket& bucket = it->second;
        if (!added && nowMs > bucket.lastMs)
        {
            std::uint64_t const elapsed = std::min<std::uint64_t>(nowMs - bucket.lastMs, full);
            bucket.milliTokens = std::min(full, bucket.milliTokens + elapsed * RequestRefillPerSecond);
            bucket.lastMs = nowMs;
        }
        if (bucket.milliTokens < 1000)
            return false;
        bucket.milliTokens -= 1000;
        return true;
    }

    void RequestLimiter::Prune(std::uint64_t nowMs)
    {
        constexpr std::uint64_t full = std::uint64_t(RequestBurst) * 1000;
        for (auto it = m_buckets.begin(); it != m_buckets.end();)
        {
            std::uint64_t const elapsed = nowMs > it->second.lastMs ? nowMs - it->second.lastMs : 0;
            if (it->second.milliTokens + std::min(elapsed, full) * RequestRefillPerSecond >= full)
                it = m_buckets.erase(it);
            else
                ++it;
        }
    }

    bool HelloCooldown::Allow(std::uint32_t account, std::uint64_t nowMs)
    {
        auto [it, added] = m_last.try_emplace(account, nowMs);
        if (added)
            return true;
        if (nowMs < it->second + HelloCooldownMs)
            return false;
        it->second = nowMs;
        return true;
    }

    void HelloCooldown::Prune(std::uint64_t nowMs)
    {
        for (auto it = m_last.begin(); it != m_last.end();)
        {
            if (nowMs >= it->second + HelloCooldownMs)
                it = m_last.erase(it);
            else
                ++it;
        }
    }

    bool InviteNoteAllowed(bool muted, bool trialRestricted, std::uint32_t level, std::uint32_t whisperLevelReq)
    {
        return !muted && !trialRestricted && level >= whisperLevelReq;
    }

    bool NoteTextAllowed(std::string const& note)
    {
        return std::none_of(note.begin(), note.end(), [](char c)
            {
                auto const byte = static_cast<std::uint8_t>(c);
                return byte < 0x20 || byte == 0x7F || c == '|';
            });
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
