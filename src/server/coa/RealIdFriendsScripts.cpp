/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionCompatOpcodes.h"
#include "ByteBuffer.h"
#include "GameTime.h"
#include "Log.h"
#include "Player.h"
#include "RealIdCore.h"
#include "RealIdFriends.h"
#include "ScriptMgr.h"
#include "WorldPacket.h"
#include "WorldSession.h"
#include "WorldSessionMgr.h"

#include <atomic>
#include <chrono>
#include <deque>
#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace
{
    constexpr std::uint32_t MaxWireString = 1024;
    constexpr std::size_t MaxPendingRequests = 4096;
    constexpr std::uint32_t HelloRetryMs = 30000;
    constexpr std::uint32_t PollIntervalMs = 1000;
    constexpr std::size_t WhispersPerWindow = 5;
    constexpr std::uint64_t WhisperWindowMs = 10000;

    struct Request
    {
        std::uint32_t account = 0;
        WorldSession const* session = nullptr;
        std::uint16_t opcode = 0;
        std::uint32_t id = 0;
        bool accept = false;
        std::string first;
        std::string second;
        std::uint32_t helloWaitedMs = 0;
    };

    std::atomic<bool> FeatureEnabled = false;

    std::mutex PendingMutex;
    std::vector<Request> Pending;
    RealId::RequestLimiter RequestLimits;
    std::unordered_set<WorldSession const*> HelloSessions;
    RealId::HelloCooldown HelloLimits;

    std::deque<Request> DeferredHellos;
    std::unordered_map<std::uint32_t, std::deque<std::uint64_t>> RecentWhispers;
    std::uint32_t PollTimer = 0;

    std::uint64_t SteadyMs()
    {
        return std::uint64_t(std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now().time_since_epoch()).count());
    }

    bool ReadString(WorldPacket& packet, std::string& text)
    {
        std::uint32_t const length = packet.read<std::uint32_t>();
        if (length > MaxWireString || length > packet.size() - packet.rpos())
            return false;
        text.assign(reinterpret_cast<char const*>(packet.contents() + packet.rpos()), length);
        packet.read_skip(length);
        return true;
    }

    bool Parse(WorldPacket& packet, Request& request)
    {
        switch (request.opcode)
        {
            case RealId::CMSG_HELLO:
                return true;
            case RealId::CMSG_INVITE:
                return ReadString(packet, request.first) && ReadString(packet, request.second);
            case RealId::CMSG_INVITE_RESPOND:
                request.id = packet.read<std::uint32_t>();
                request.accept = packet.read<std::uint8_t>() != 0;
                return true;
            case RealId::CMSG_REMOVE:
                request.id = packet.read<std::uint32_t>();
                return true;
            case RealId::CMSG_SET_NOTE:
            case RealId::CMSG_WHISPER:
                request.id = packet.read<std::uint32_t>();
                return ReadString(packet, request.first);
            default:
                return false;
        }
    }

    bool Receive(WorldSession* session, WorldPacket const& received)
    {
        if (!session || session->IsBot())
            return true;

        std::uint16_t const opcode = std::uint16_t(received.GetOpcode());
        if (opcode != RealId::CMSG_HELLO && !FeatureEnabled.load(std::memory_order_relaxed))
            return true;

        Request request;
        request.account = session->GetAccountId();
        request.session = session;
        request.opcode = opcode;
        try
        {
            WorldPacket packet(received);
            packet.rpos(0);
            if (!Parse(packet, request))
                return true;
        }
        catch (ByteBufferException const&)
        {
            return true;
        }

        std::lock_guard lock(PendingMutex);
        if (Pending.size() >= MaxPendingRequests)
            return true;
        if (opcode == RealId::CMSG_HELLO)
        {
            if (HelloSessions.count(session) || !HelloLimits.Allow(request.account, SteadyMs()))
                return true;
            HelloSessions.insert(session);
        }
        else if (!RequestLimits.Allow(request.account, SteadyMs()))
            return true;
        Pending.push_back(std::move(request));
        return true;
    }

    void PruneLimits()
    {
        std::lock_guard lock(PendingMutex);
        std::uint64_t const now = SteadyMs();
        RequestLimits.Prune(now);
        HelloLimits.Prune(now);
    }

    void ForgetHello(WorldSession const* session)
    {
        std::lock_guard lock(PendingMutex);
        HelloSessions.erase(session);
    }

    bool AllowWhisper(std::uint32_t account)
    {
        std::uint64_t const now = GameTime::GetGameTimeMS().count();
        std::deque<std::uint64_t>& recent = RecentWhispers[account];
        while (!recent.empty() && now - recent.front() >= WhisperWindowMs)
            recent.pop_front();
        if (recent.size() >= WhispersPerWindow)
            return false;
        recent.push_back(now);
        return true;
    }

    void PruneWhispers()
    {
        std::uint64_t const now = GameTime::GetGameTimeMS().count();
        for (auto it = RecentWhispers.begin(); it != RecentWhispers.end();)
        {
            if (it->second.empty() || now - it->second.back() >= WhisperWindowMs)
                it = RecentWhispers.erase(it);
            else
                ++it;
        }
    }

    Player* InWorldPlayer(Request const& request)
    {
        WorldSession* session = sWorldSessionMgr->FindSession(request.account);
        if (!session || session != request.session || session->PlayerLoading() || session->PlayerLogout())
            return nullptr;
        Player* player = session->GetPlayer();
        return player && player->IsInWorld() ? player : nullptr;
    }

    void Apply(Player* player, Request& request)
    {
        switch (request.opcode)
        {
            case RealId::CMSG_HELLO:
                RealIdFriends::OnHello(player);
                break;
            case RealId::CMSG_INVITE:
                RealIdFriends::HandleInvite(player, std::move(request.first), std::move(request.second));
                break;
            case RealId::CMSG_INVITE_RESPOND:
                RealIdFriends::HandleRespond(player, request.id, request.accept);
                break;
            case RealId::CMSG_REMOVE:
                RealIdFriends::HandleRemove(player, request.id);
                break;
            case RealId::CMSG_SET_NOTE:
                RealIdFriends::HandleSetNote(player, request.id, std::move(request.first));
                break;
            case RealId::CMSG_WHISPER:
                if (AllowWhisper(request.account))
                    RealIdFriends::HandleWhisper(player, request.id, std::move(request.first));
                else
                    RealIdFriends::WhisperThrottled(player);
                break;
            default:
                break;
        }
    }

    void RetryDeferredHellos(std::uint32_t diff)
    {
        std::size_t const count = DeferredHellos.size();
        for (std::size_t i = 0; i < count; ++i)
        {
            Request request = std::move(DeferredHellos.front());
            DeferredHellos.pop_front();
            if (Player* player = InWorldPlayer(request))
            {
                ForgetHello(request.session);
                Apply(player, request);
                continue;
            }
            request.helloWaitedMs += diff;
            if (request.helloWaitedMs < HelloRetryMs
                && sWorldSessionMgr->FindSession(request.account) == request.session)
                DeferredHellos.push_back(std::move(request));
            else
                ForgetHello(request.session);
        }
    }

    void Drain()
    {
        std::vector<Request> requests;
        {
            std::lock_guard lock(PendingMutex);
            requests.swap(Pending);
        }

        for (Request& request : requests)
        {
            bool const hello = request.opcode == RealId::CMSG_HELLO;
            if (Player* player = InWorldPlayer(request))
            {
                if (hello)
                    ForgetHello(request.session);
                Apply(player, request);
            }
            else if (hello)
                DeferredHellos.push_back(std::move(request));
        }
    }

    class RealIdFriendsWorld final : public WorldScript
    {
    public:
        RealIdFriendsWorld() : WorldScript("realid_friends_world", {WORLDHOOK_ON_UPDATE, WORLDHOOK_ON_STARTUP}) { }

        void OnStartup() override
        {
            FeatureEnabled = RealIdFriends::Enabled();
            LOG_INFO("server.realid", "Real ID friends are {} (Social.RealIdFriends).",
                FeatureEnabled ? "enabled" : "disabled");
            if (FeatureEnabled)
                RealIdFriends::PurgeExpiredInvites();
        }

        void OnUpdate(uint32 diff) override
        {
            RetryDeferredHellos(diff);
            Drain();

            PollTimer += diff;
            if (PollTimer < PollIntervalMs)
                return;
            PollTimer = 0;
            PruneWhispers();
            PruneLimits();
            RealIdFriends::PollPresence();
        }
    };

    class RealIdFriendsPlayer final : public PlayerScript
    {
    public:
        RealIdFriendsPlayer() : PlayerScript("realid_friends_player", {PLAYERHOOK_ON_LOGIN, PLAYERHOOK_ON_LOGOUT}) { }

        void OnPlayerLogin(Player* player) override { RealIdFriends::OnLogin(player); }

        void OnPlayerLogout(Player* player) override { RealIdFriends::OnLogout(player); }
    };
}

void AddSC_RealIdFriends()
{
    for (std::uint16_t const opcode : {RealId::CMSG_HELLO, RealId::CMSG_INVITE, RealId::CMSG_INVITE_RESPOND,
             RealId::CMSG_REMOVE, RealId::CMSG_SET_NOTE, RealId::CMSG_WHISPER})
        AscensionCompatOpcodes::Claim(opcode, &Receive);
    new RealIdFriendsWorld();
    new RealIdFriendsPlayer();
}
