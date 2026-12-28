#ifndef COA_REAL_ID_CORE_H
#define COA_REAL_ID_CORE_H

#include <cstddef>
#include <cstdint>
#include <deque>
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace RealId
{
    enum Opcode : std::uint16_t
    {
        CMSG_HELLO = 0x5EA, CMSG_INVITE = 0x5EB, CMSG_INVITE_RESPOND = 0x5EC, CMSG_REMOVE = 0x5ED,
        CMSG_SET_NOTE = 0x5EE, CMSG_WHISPER = 0x5EF, SMSG_FEATURE = 0x5F0, SMSG_LIST = 0x5F1,
        SMSG_FRIEND_UPDATE = 0x5D6, SMSG_FRIEND_REMOVED = 0x5D7, SMSG_INVITE_ADDED = 0x5D8,
        SMSG_INVITE_REMOVED = 0x5D9, SMSG_WHISPER = 0x5CF, SMSG_RESULT = 0x5D0
    };

    enum Result : std::uint8_t
    {
        INVITE_SENT = 0, INVALID_TARGET = 1, THROTTLED = 2, FRIEND_LIMIT = 3,
        WHISPER_OFFLINE = 4, WHISPER_SENDER_HIDDEN = 5, MUTED = 6, FILTERED = 7
    };

    constexpr std::uint32_t FriendLimit = 100, InvitesPerHour = 10, PendingIncomingLimit = 50,
        InviteExpirySeconds = 30 * 24 * 3600, NoteMaxChars = 127, WhisperMaxChars = 255;
    constexpr std::uint32_t RequestBurst = 16, RequestRefillPerSecond = 4;
    constexpr std::uint64_t HelloCooldownMs = 5000;

    std::string TruncateUtf8(std::string const& text, std::size_t maxChars);

    enum PresenceFlags : std::uint8_t { PRESENCE_AFK = 1, PRESENCE_DND = 2 };

    struct Presence
    {
        std::uint64_t guid; std::string name; std::uint8_t cls, race, level; std::uint32_t zone; std::uint8_t flags;
        std::uint8_t team; bool highRisk, mercenary, gm;
        bool operator==(Presence const&) const = default;
    };

    struct Viewer { std::uint8_t team; bool gm; };

    struct FriendRecord
    {
        std::uint32_t presenceId; std::string displayName, note; bool online; std::uint64_t guid;
        std::string charName; std::uint8_t cls, race, level; std::uint32_t zone; std::uint8_t flags, team;
        bool operator==(FriendRecord const&) const = default;
    };

    struct InviteRecord { std::uint32_t inviteId; std::string displayName, note; std::uint32_t sentTime; };

    bool Visible(Viewer const& viewer, Presence const& target);
    bool UpdateOfflineName(Presence const& leaving, Viewer const* onlineFriend);
    bool LearnsName(FriendRecord const& shown, std::string const& offlineName);
    FriendRecord BuildRecord(std::uint32_t presenceId, std::string const& note, std::string const& offlineName,
                             Presence const* target, Viewer const& viewer);

    std::optional<Result> WhisperBlock(bool senderCanSpeak, Presence const& sender, Viewer const& senderView,
                                       Presence const* receiver, Viewer const& receiverView);

    using Bytes = std::vector<std::uint8_t>;
    Bytes EncodeFeature(bool enabled, std::uint32_t ownAccountId);
    Bytes EncodeList(std::vector<FriendRecord> const&, std::vector<InviteRecord> const&);
    Bytes EncodeFriendUpdate(FriendRecord const&);
    Bytes EncodeU32(std::uint32_t);
    Bytes EncodeInviteAdded(InviteRecord const&);
    Bytes EncodeWhisper(std::uint32_t presenceId, bool outgoingInform, std::string const& text);
    Bytes EncodeResult(Result);

    class PresenceTracker
    {
    public:
        std::optional<Bytes> Diff(std::uint32_t viewerAccount, FriendRecord const& current);
        void Seed(std::uint32_t viewerAccount, FriendRecord const& sent);
        void ForgetViewer(std::uint32_t viewerAccount);
        void ForgetFriend(std::uint32_t viewerAccount, std::uint32_t presenceId);

    private:
        std::map<std::pair<std::uint32_t, std::uint32_t>, FriendRecord> _sent;
    };

    struct InviteTarget { bool byEmail; std::string email; std::uint32_t accountId; };
    std::optional<InviteTarget> ParseTarget(std::string const& raw);

    class InviteThrottle
    {
    public:
        bool Allow(std::uint32_t account, std::uint32_t now);

    private:
        std::map<std::uint32_t, std::deque<std::uint32_t>> m_sent;
    };

    class RequestLimiter
    {
    public:
        bool Allow(std::uint32_t account, std::uint64_t nowMs);
        void Prune(std::uint64_t nowMs);
        std::size_t Tracked() const { return m_buckets.size(); }

    private:
        struct Bucket { std::uint64_t milliTokens, lastMs; };
        std::map<std::uint32_t, Bucket> m_buckets;
    };

    class HelloCooldown
    {
    public:
        bool Allow(std::uint32_t account, std::uint64_t nowMs);
        void Prune(std::uint64_t nowMs);
        std::size_t Tracked() const { return m_last.size(); }

    private:
        std::map<std::uint32_t, std::uint64_t> m_last;
    };

    bool InviteNoteAllowed(bool muted, bool trialRestricted, std::uint32_t level, std::uint32_t whisperLevelReq);
    bool NoteTextAllowed(std::string const& note);

    Result SenderResult(std::optional<InviteTarget> const& target, bool throttleAllowed, std::uint32_t senderFriendCount);
}

#endif
