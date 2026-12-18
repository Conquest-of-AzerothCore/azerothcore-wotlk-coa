/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionCompatOpcodes.h"
#include "ByteBuffer.h"
#include "Player.h"
#include "RealIdCore.h"
#include "RealIdFriends.h"
#include "ScriptMgr.h"
#include "WorldPacket.h"
#include "WorldSession.h"
#include "WorldSessionMgr.h"

#include <deque>
#include <mutex>
#include <string>
#include <vector>

namespace
{
    constexpr std::uint32_t MaxWireString = 1024;
    constexpr std::size_t MaxPendingRequests = 4096;
    constexpr std::uint32_t HelloRetryMs = 30000;
    constexpr std::uint32_t PollIntervalMs = 1000;

    struct Request
    {
        std::uint32_t account = 0;
        std::uint16_t opcode = 0;
        std::uint32_t id = 0;
        bool accept = false;
        std::string first;
        std::string second;
        std::uint32_t helloWaitedMs = 0;
    };

    std::mutex PendingMutex;
    std::vector<Request> Pending;
    std::deque<Request> DeferredHellos;
    std::uint32_t PollTimer = 0;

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
        if (opcode != RealId::CMSG_HELLO && !RealIdFriends::Enabled())
            return true;

        Request request;
        request.account = session->GetAccountId();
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
        if (Pending.size() < MaxPendingRequests)
            Pending.push_back(std::move(request));
        return true;
    }

    Player* InWorldPlayer(std::uint32_t account)
    {
        WorldSession* session = sWorldSessionMgr->FindSession(account);
        if (!session || session->PlayerLoading() || session->PlayerLogout())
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
                RealIdFriends::HandleWhisper(player, request.id, std::move(request.first));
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
            if (Player* player = InWorldPlayer(request.account))
            {
                Apply(player, request);
                continue;
            }
            request.helloWaitedMs += diff;
            if (request.helloWaitedMs < HelloRetryMs && sWorldSessionMgr->FindSession(request.account))
                DeferredHellos.push_back(std::move(request));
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
            if (Player* player = InWorldPlayer(request.account))
                Apply(player, request);
            else if (request.opcode == RealId::CMSG_HELLO && DeferredHellos.size() < MaxPendingRequests)
                DeferredHellos.push_back(std::move(request));
        }
    }

    class RealIdFriendsWorld final : public WorldScript
    {
    public:
        RealIdFriendsWorld() : WorldScript("realid_friends_world", {WORLDHOOK_ON_UPDATE, WORLDHOOK_ON_STARTUP}) { }

        void OnStartup() override
        {
            if (RealIdFriends::Enabled())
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
