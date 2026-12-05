/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "AscensionBossControlRolesPolicy.h"
#include "AscensionCompatOpcodes.h"
#include "AscensionPing.h"
#include "AscensionPingConfig.h"
#include "AscensionPingPolicy.h"
#include "AscensionSpecialization.h"
#include "CharacterCache.h"
#include "Config.h"
#include "GameTime.h"
#include "Group.h"
#include "GroupReference.h"
#include "GroupScript.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerScript.h"
#include "ScriptMgr.h"
#include "SocialMgr.h"
#include "Transport.h"
#include "WorldPacket.h"
#include "WorldScript.h"
#include "WorldSession.h"
#include <algorithm>
#include <atomic>
#include <mutex>
#include <optional>
#include <unordered_map>
#include <vector>

namespace
{
    constexpr std::size_t MaxQueuedSends = 16;
    constexpr uint8 MaxQueuedHellos = 16;
    constexpr uint8 NoOverride = 0;
    constexpr uint8 OverrideDisabled = 1;
    constexpr uint8 OverrideEnabled = 2;

    struct Settings
    {
        bool Enabled;
        uint8 Burst;
        uint32 WindowMs;
        uint32 CooldownMs;
        uint32 DurationMs;
        uint32 ActionDurationMs;
        uint32 MaxPointDistance;
    };

    constexpr Settings Defaults{ false, 2, 3000, 3000, 5000, 4000, 300 };

    struct Inbox
    {
        WorldSession const* Session = nullptr;
        uint8 Hellos = 0;
        std::optional<uint8> Restriction;
        std::vector<AscensionPing::Send> Sends;
    };

    struct Outbox
    {
        bool State = false;
        std::vector<uint64> Cancels;
    };

    std::mutex Mutex;
    std::unordered_map<uint32, Inbox> Inboxes;
    std::unordered_map<uint32, Outbox> Outboxes;
    AscensionPingPolicy::AccountOwners<WorldSession> Capable;
    std::unordered_map<ObjectGuid, uint8> Restrictions;
    std::atomic<bool> HasWork{ false };
    std::atomic<uint8> EnabledOverride{ NoOverride };

    std::mutex ThrottleMutex;
    std::unordered_map<ObjectGuid, AscensionPingPolicy::Throttle> Throttles;

    Settings ReadSettings()
    {
        uint8 const enabledOverride = EnabledOverride.load(std::memory_order_acquire);
        if (enabledOverride != NoOverride)
        {
            Settings pinned = Defaults;
            pinned.Enabled = enabledOverride == OverrideEnabled;
            return pinned;
        }

        Settings settings;
        settings.Enabled = sConfigMgr->GetOption<bool>("CoA.Ping.Enable", Defaults.Enabled);
        settings.Burst = AscensionPingPolicy::ThrottleBurst(
            sConfigMgr->GetOption<uint32>("CoA.Ping.Throttle.Burst", Defaults.Burst));
        settings.WindowMs = AscensionPingPolicy::ThrottleWindowMs(
            sConfigMgr->GetOption<uint32>("CoA.Ping.Throttle.WindowMs", Defaults.WindowMs));
        settings.CooldownMs = sConfigMgr->GetOption<uint32>("CoA.Ping.Throttle.CooldownMs", Defaults.CooldownMs);
        settings.DurationMs = sConfigMgr->GetOption<uint32>("CoA.Ping.DurationMs", Defaults.DurationMs);
        settings.ActionDurationMs = sConfigMgr->GetOption<uint32>("CoA.Ping.ActionDurationMs",
            Defaults.ActionDurationMs);
        settings.MaxPointDistance = sConfigMgr->GetOption<uint32>("CoA.Ping.MaxPointDistance",
            Defaults.MaxPointDistance);
        return settings;
    }

    uint16 Clamp16(uint32 value)
    {
        return uint16(std::min<uint32>(value, 0xFFFF));
    }

    void PublishLocked()
    {
        HasWork.store(!Inboxes.empty() || !Outboxes.empty(), std::memory_order_release);
    }

    std::vector<ObjectGuid> MembersOf(Group const* group)
    {
        std::vector<ObjectGuid> members;
        for (Group::MemberSlot const& slot : group->GetMemberSlots())
            members.push_back(slot.guid);

        return members;
    }

    std::vector<uint32> AccountsOf(std::vector<ObjectGuid> const& members, ObjectGuid excluded)
    {
        std::vector<uint32> accounts;
        for (ObjectGuid const& member : members)
            if (member != excluded)
                if (uint32 const account = sCharacterCache->GetCharacterAccountIdByGuid(member))
                    accounts.push_back(account);

        return accounts;
    }

    void RefreshState(std::vector<ObjectGuid> const& members)
    {
        std::vector<uint32> const accounts = AccountsOf(members, ObjectGuid::Empty);
        std::lock_guard<std::mutex> lock(Mutex);
        for (uint32 const account : accounts)
            if (Capable.Has(account))
                Outboxes[account].State = true;

        PublishLocked();
    }

    void RefreshAllStates()
    {
        std::lock_guard<std::mutex> lock(Mutex);
        Capable.ForEachAccount([](uint32 account) { Outboxes[account].State = true; });

        PublishLocked();
    }

    void CancelFor(std::vector<ObjectGuid> const& members, ObjectGuid sender)
    {
        std::vector<uint32> const accounts = AccountsOf(members, sender);
        std::lock_guard<std::mutex> lock(Mutex);
        for (uint32 const account : accounts)
            if (Capable.Has(account))
                Outboxes[account].Cancels.push_back(sender.GetRawValue());

        PublishLocked();
    }

    void Forget(uint32 accountId)
    {
        std::lock_guard<std::mutex> lock(Mutex);
        Inboxes.erase(accountId);
        Outboxes.erase(accountId);
        Capable.Clear(accountId);
        PublishLocked();
    }

    void ForgetSession(WorldSession const* session)
    {
        uint32 const accountId = session->GetAccountId();
        std::lock_guard<std::mutex> lock(Mutex);
        if (auto const found = Inboxes.find(accountId); found != Inboxes.end() && found->second.Session == session)
            Inboxes.erase(found);

        if (Capable.Release(accountId, session))
            Outboxes.erase(accountId);

        PublishLocked();
    }

    void ForgetThrottle(ObjectGuid guid)
    {
        std::lock_guard<std::mutex> lock(ThrottleMutex);
        Throttles.erase(guid);
    }

    template<typename Fill>
    void Queue(WorldSession* session, Fill&& fill)
    {
        if (!session->GetPlayer())
            return;

        std::lock_guard<std::mutex> lock(Mutex);
        Inbox& inbox = Inboxes[session->GetAccountId()];
        if (inbox.Session != session)
            inbox = Inbox{ session };

        fill(inbox);
        PublishLocked();
    }

    bool HandleHello(WorldSession* session, WorldPacket const& packet)
    {
        if (session && AscensionPing::ParseHello(packet))
            Queue(session, [](Inbox& inbox)
            {
                if (inbox.Hellos < MaxQueuedHellos)
                    ++inbox.Hellos;
            });

        return true;
    }

    bool HandleSend(WorldSession* session, WorldPacket const& packet)
    {
        if (!session)
            return true;

        if (std::optional<AscensionPing::Send> send = AscensionPing::ParseSend(packet))
            Queue(session, [&send](Inbox& inbox)
            {
                if (inbox.Sends.size() < MaxQueuedSends)
                    inbox.Sends.push_back(*send);
            });

        return true;
    }

    bool HandleSetRestrict(WorldSession* session, WorldPacket const& packet)
    {
        if (!session)
            return true;

        if (std::optional<uint8> const restriction = AscensionPing::ParseSetRestrict(packet))
            Queue(session, [restriction](Inbox& inbox) { inbox.Restriction = restriction; });

        return true;
    }

    uint8 RestrictionOf(Group const* group)
    {
        if (!group)
            return uint8(AscensionPing::RestrictTo::None);

        std::lock_guard<std::mutex> lock(Mutex);
        auto const found = Restrictions.find(group->GetGUID());
        return found == Restrictions.end() ? uint8(AscensionPing::RestrictTo::None) : found->second;
    }

    void SendState(Player* player, Settings const& settings)
    {
        AscensionPing::State const state{ settings.Enabled, RestrictionOf(player->GetGroup()), settings.Burst,
            Clamp16(settings.WindowMs), Clamp16(settings.CooldownMs), Clamp16(settings.MaxPointDistance) };
        WorldPacket const packet = AscensionPing::BuildState(state);
        player->SendDirectMessage(&packet);
    }

    void Reject(Player* player, uint32 pinId, AscensionPing::Result result)
    {
        WorldPacket const packet = AscensionPing::BuildResult(pinId, result);
        player->SendDirectMessage(&packet);
    }

    void SetRestriction(Player* player, uint8 restriction)
    {
        Group* group = player->GetGroup();
        if (!group || !group->IsLeader(player->GetGUID()))
            return;

        bool changed = false;
        {
            std::lock_guard<std::mutex> lock(Mutex);
            auto const found = Restrictions.find(group->GetGUID());
            uint8 const current = found == Restrictions.end() ? uint8(AscensionPing::RestrictTo::None) : found->second;
            changed = current != restriction;
            if (restriction == uint8(AscensionPing::RestrictTo::None))
                Restrictions.erase(group->GetGUID());
            else
                Restrictions[group->GetGUID()] = restriction;
        }

        if (changed)
            RefreshState(MembersOf(group));
    }

    bool InPingArea(Player* player, AscensionPing::PointPayload const& point, uint32 maxDistance)
    {
        if (point.MapId != player->GetMapId())
            return false;

        if (point.Transport)
        {
            Transport* transport = ObjectAccessor::GetTransport(*player, ObjectGuid(point.Transport));
            if (!transport)
                return false;

            float worldX = point.X;
            float worldY = point.Y;
            float worldZ = point.Z;
            transport->CalculatePassengerPosition(worldX, worldY, worldZ);
            return AscensionPingPolicy::TransportPointWithinRange(player->GetPositionX(), player->GetPositionY(),
                player->GetPositionZ(), worldX, worldY, worldZ, point.X, point.Y, point.Z, float(maxDistance));
        }

        return AscensionPingPolicy::WithinRange(player->GetPositionX(), player->GetPositionY(),
            player->GetPositionZ(), point.X, point.Y, point.Z, float(maxDistance));
    }

    std::vector<Player*> Receivers(Player* sender, Group* group)
    {
        std::vector<Player*> candidates;
        for (GroupReference* reference = group->GetFirstMember(); reference; reference = reference->next())
        {
            Player* member = reference->GetSource();
            if (!member || member == sender || !member->IsInWorld() || member->GetMap() != sender->GetMap()
                || !member->GetSession())
                continue;

            if (PlayerSocial* social = member->GetSocial(); social && social->HasIgnore(sender->GetGUID()))
                continue;

            candidates.push_back(member);
        }

        std::lock_guard<std::mutex> lock(Mutex);
        std::erase_if(candidates, [](Player* member)
        {
            WorldSession const* session = member->GetSession();
            return !Capable.Owns(session->GetAccountId(), session);
        });
        return candidates;
    }

    void Relay(Player* player, Settings const& settings, AscensionPing::Send send)
    {
        if (!settings.Enabled)
            return Reject(player, send.PinId, AscensionPing::Result::FailedDisabledBySettings);

        Group* group = player->GetGroup();
        ObjectGuid const guid = player->GetGUID();
        AscensionPingPolicy::Sender const sender{ player->CanSpeak(), group != nullptr,
            group && group->IsLeader(guid), group && group->IsAssistant(guid),
            BossControlRoles::TanksOrHeals(GetAscensionActiveSpecialization(player)) };
        AscensionPing::Result const permission = AscensionPingPolicy::Permission(sender, RestrictionOf(group));
        if (permission != AscensionPing::Result::Success)
            return Reject(player, send.PinId, permission);

        bool allowed = false;
        {
            std::lock_guard<std::mutex> lock(ThrottleMutex);
            allowed = Throttles[guid].Allow(uint64(GameTime::GetGameTimeMS().count()), settings.Burst,
                settings.WindowMs, settings.CooldownMs);
        }
        if (!allowed)
            return Reject(player, send.PinId, AscensionPing::Result::FailedSpamming);

        uint32 durationMs = settings.DurationMs;
        std::optional<AscensionPing::PointPayload> unitPosition;
        if (auto* unit = std::get_if<AscensionPing::UnitPayload>(&send.Payload))
        {
            Unit* target = ObjectAccessor::GetUnit(*player, ObjectGuid(unit->Target));
            if (!target || !player->HaveAtClient(target))
                return Reject(player, send.PinId, AscensionPing::Result::FailedGeneric);

            unit->Health = AscensionPingPolicy::Clamp01(unit->Health);
            unit->Mana = AscensionPingPolicy::Clamp01(unit->Mana);
            unitPosition = AscensionPing::PointPayload{ target->GetMapId(), target->GetPositionX(),
                target->GetPositionY(), target->GetPositionZ(), 0 };
        }
        else if (auto const* point = std::get_if<AscensionPing::PointPayload>(&send.Payload))
        {
            if (!InPingArea(player, *point, settings.MaxPointDistance))
                return Reject(player, send.PinId, AscensionPing::Result::FailedOutOfPingArea);
        }
        else
            durationMs = settings.ActionDurationMs;

        WorldPacket const packet = AscensionPing::BuildReceive(guid.GetRawValue(), send, durationMs, unitPosition);
        for (Player* receiver : Receivers(player, group))
            receiver->SendDirectMessage(&packet);
    }

    class AscensionPingPlayer final : public PlayerScript
    {
    public:
        AscensionPingPlayer()
            : PlayerScript("ascension_ping",
                {PLAYERHOOK_ON_LOGIN, PLAYERHOOK_ON_LOGOUT, PLAYERHOOK_ON_UPDATE, PLAYERHOOK_ON_MAP_CHANGED})
        {
        }

        void OnPlayerLogin(Player* player) override
        {
            ForgetThrottle(player->GetGUID());
            if (WorldSession* session = player->GetSession())
                Forget(session->GetAccountId());
        }

        void OnPlayerLogout(Player* player) override
        {
            if (Group* group = player->GetGroup())
                CancelFor(MembersOf(group), player->GetGUID());

            ForgetThrottle(player->GetGUID());
            if (WorldSession* session = player->GetSession())
                ForgetSession(session);
        }

        void OnPlayerMapChanged(Player* player) override
        {
            if (Group* group = player->GetGroup())
                CancelFor(MembersOf(group), player->GetGUID());
        }

        void OnPlayerUpdate(Player* player, uint32) override
        {
            if (!HasWork.load(std::memory_order_acquire))
                return;

            WorldSession* session = player->GetSession();
            if (!session || !player->IsInWorld())
                return;

            uint32 const accountId = session->GetAccountId();
            std::optional<Inbox> inbox;
            std::optional<Outbox> outbox;
            bool capable = false;
            {
                std::lock_guard<std::mutex> lock(Mutex);
                auto const ownInbox = Inboxes.find(accountId);
                if (ownInbox != Inboxes.end() && ownInbox->second.Session == session)
                {
                    inbox = std::move(ownInbox->second);
                    Inboxes.erase(ownInbox);
                }

                if (inbox && inbox->Hellos)
                    Capable.Grant(accountId, session);

                capable = Capable.Owns(accountId, session);
                if (auto const found = Outboxes.find(accountId); capable && found != Outboxes.end())
                {
                    outbox = std::move(found->second);
                    Outboxes.erase(found);
                }

                PublishLocked();
            }

            if (!capable || (!inbox && !outbox))
                return;

            Settings const settings = ReadSettings();
            if (outbox)
                for (uint64 const sender : outbox->Cancels)
                {
                    WorldPacket const packet = AscensionPing::BuildCancel(sender, 0);
                    player->SendDirectMessage(&packet);
                }

            uint8 const stateReplies = std::max<uint8>(inbox ? inbox->Hellos : 0, outbox && outbox->State ? 1 : 0);
            for (uint8 reply = 0; reply < stateReplies; ++reply)
                SendState(player, settings);

            if (!inbox)
                return;

            if (inbox->Restriction)
                SetRestriction(player, *inbox->Restriction);

            for (AscensionPing::Send const& send : inbox->Sends)
                Relay(player, settings, send);
        }
    };

    class AscensionPingGroup final : public GroupScript
    {
    public:
        AscensionPingGroup()
            : GroupScript("ascension_ping_group", {GROUPHOOK_ON_ADD_MEMBER, GROUPHOOK_ON_REMOVE_MEMBER,
                GROUPHOOK_ON_CHANGE_LEADER, GROUPHOOK_ON_DISBAND, GROUPHOOK_ON_CREATE})
        {
        }

        void OnCreate(Group*, Player* leader) override
        {
            if (leader)
                RefreshState({ leader->GetGUID() });
        }

        void OnAddMember(Group*, ObjectGuid guid) override
        {
            RefreshState({ guid });
        }

        void OnRemoveMember(Group* group, ObjectGuid guid, RemoveMethod, ObjectGuid, char const*) override
        {
            RefreshState({ guid });
            CancelFor(MembersOf(group), guid);
        }

        void OnChangeLeader(Group* group, ObjectGuid, ObjectGuid) override
        {
            RefreshState(MembersOf(group));
        }

        void OnDisband(Group* group) override
        {
            std::vector<ObjectGuid> const members = MembersOf(group);
            {
                std::lock_guard<std::mutex> lock(Mutex);
                Restrictions.erase(group->GetGUID());
            }

            RefreshState(members);
            for (ObjectGuid const& member : members)
                CancelFor(members, member);
        }
    };

    class AscensionPingWorld final : public WorldScript
    {
    public:
        AscensionPingWorld() : WorldScript("ascension_ping_world", {WORLDHOOK_ON_AFTER_CONFIG_LOAD})
        {
        }

        void OnAfterConfigLoad(bool reload) override
        {
            if (reload)
                RefreshAllStates();
        }
    };
}

AscensionPingConfig::TestOverride::TestOverride(bool enabled)
{
    SetEnabled(enabled);
}

AscensionPingConfig::TestOverride::~TestOverride()
{
    EnabledOverride.store(NoOverride, std::memory_order_release);
    RefreshAllStates();
}

void AscensionPingConfig::TestOverride::SetEnabled(bool enabled)
{
    EnabledOverride.store(enabled ? OverrideEnabled : OverrideDisabled, std::memory_order_release);
    RefreshAllStates();
}

void AddSC_AscensionPing()
{
    AscensionCompatOpcodes::Claim(AscensionPing::HelloOpcode, &HandleHello);
    AscensionCompatOpcodes::Claim(AscensionPing::SendOpcode, &HandleSend);
    AscensionCompatOpcodes::Claim(AscensionPing::SetRestrictOpcode, &HandleSetRestrict);
    new AscensionPingPlayer();
    new AscensionPingGroup();
    new AscensionPingWorld();
}
