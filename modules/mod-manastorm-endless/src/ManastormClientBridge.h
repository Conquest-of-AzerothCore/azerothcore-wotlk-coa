#ifndef MANASTORM_CLIENT_BRIDGE_H
#define MANASTORM_CLIENT_BRIDGE_H

#include "Define.h"
#include "ObjectGuid.h"

#include <deque>
#include <mutex>
#include <unordered_map>

class Player;
class ManastormRun;
class WorldPacket;
class WorldSession;
class Group;

class ManastormClientBridge
{
public:
    static ManastormClientBridge& Instance();

    // Return true when a native request was consumed by the module.
    bool HandleIncoming(
        WorldSession* session,
        WorldPacket const& packet);

    void SendState(
        Player* player,
        ManastormRun const* run) const;

    void SendProgression(
        Player* player) const;

    void Login(Player* player) const;
    void SendConfig(Player* player) const;
    void SendGroupProgression(Group* group) const;
    void SendLoadout(Player* player) const;

    void SendStageCompleted(
        Player* player,
        uint32 depth) const;

    void BroadcastStageCompleted(
        ManastormRun const& run) const;

    void SendChaoticLink(
        Player* player,
        uint32 stacks) const;

    void ClearPendingLoadoutUpdates(ObjectGuid::LowType guid);

private:
    struct PendingLoadoutUpdate
    {
        uint32 Slot = 0;
        uint32 Spell = 0;
    };

    struct CharacterLoadoutQueue
    {
        bool InFlight = false;
        uint64 Generation = 0;
        uint64 InFlightGeneration = 0;
        std::deque<PendingLoadoutUpdate> Pending;
    };

    ManastormClientBridge() = default;

    bool HasPendingLoadoutUpdates(Player* player);
    void EnqueueLoadoutUpdate(Player* player, uint32 slot, uint32 spell);
    void StartNextLoadoutUpdate(ObjectGuid::LowType guid);
    void OnLoadoutCommitCompleted(ObjectGuid::LowType guid, uint64 generation,
        uint32 slot, uint32 spell, bool committed);
    auto ClearPendingLoadoutUpdatesIfGeneration(ObjectGuid::LowType guid, uint64 generation)
        -> std::deque<PendingLoadoutUpdate>;

    void SendEnterResult(
        Player* player,
        char const* result) const;

    void SendLeaveResult(
        Player* player,
        char const* result) const;

    void SendLoadoutResult(
        Player* player,
        uint32 zeroBasedSlot,
        char const* result) const;

    void SendFailed(
        Player* player) const;

    std::mutex _loadoutMutex;
    uint64 _nextLoadoutGeneration = 0;
    std::unordered_map<ObjectGuid::LowType, CharacterLoadoutQueue> _loadoutQueues;
};

void AddSC_manastorm_native_bridge();

#endif
