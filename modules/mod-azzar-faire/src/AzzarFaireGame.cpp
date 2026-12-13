#include "AzzarFaireGame.h"
#include "GameTime.h"
#include "Group.h"
#include "Player.h"
#include <algorithm>
#include <array>
#include <mutex>
#include <unordered_map>

namespace
{
    std::array<AzzarFaire::SessionFactory, 7> Factories = {};
    std::mutex StartsLock;
    std::vector<AzzarFaire::PendingStart> Starts;
    std::mutex StartSpotsLock;
    std::unordered_map<ObjectGuid, Position> StartSpots;

    void RememberStartSpot(Player* player)
    {
        if (player->GetMapId() != AzzarFaire::FaireMapId)
            return;

        std::lock_guard<std::mutex> guard(StartSpotsLock);
        StartSpots[player->GetGUID()] = player->GetPosition();
    }

    Position StartSpotOf(Player* player)
    {
        std::lock_guard<std::mutex> guard(StartSpotsLock);
        auto const found = StartSpots.find(player->GetGUID());
        return found == StartSpots.end() ? AzzarFaire::FaireHome : found->second;
    }

    uint32 Now()
    {
        return uint32(GameTime::GetGameTimeMS().count());
    }

    void DropExpired(uint32 now)
    {
        std::erase_if(Starts, [now](AzzarFaire::PendingStart const& start) { return now - start.createdMs > start.timeoutMs; });
    }

    bool Includes(AzzarFaire::PendingStart const& start, ObjectGuid player)
    {
        return std::ranges::any_of(start.members, [player](auto const& member) { return member.first == player; });
    }

    std::vector<Player*> CollectMembers(Player* starter, AzzarFaire::StartOptions const& options)
    {
        std::vector<Player*> members = { starter };
        Group* group = starter->GetGroup();
        if (!group)
            return members;

        for (GroupReference* reference = group->GetFirstMember(); reference; reference = reference->next())
        {
            Player* member = reference->GetSource();
            if (members.size() >= options.maxPlayers)
                break;
            if (!member || member == starter || !member->IsInWorld() || !member->IsAlive())
                continue;
            if (member->GetMapId() != starter->GetMapId() || !member->IsWithinDistInMap(starter, options.joinRange))
                continue;
            members.push_back(member);
        }
        return members;
    }
}

namespace AzzarFaire
{
    void RegisterGame(Game game, SessionFactory factory)
    {
        Factories[std::size_t(game)] = factory;
    }

    std::unique_ptr<GameSession> CreateSession(InstanceMap* map, PendingStart start)
    {
        SessionFactory const factory = Factories[std::size_t(start.game)];
        return factory ? factory(map, std::move(start)) : nullptr;
    }

    bool HasPendingStart(ObjectGuid player)
    {
        std::lock_guard<std::mutex> guard(StartsLock);
        DropExpired(Now());
        return std::ranges::any_of(Starts, [player](PendingStart const& start) { return Includes(start, player); });
    }

    bool RegisterStart(Player* starter, StartOptions const& options)
    {
        std::vector<Player*> const members = CollectMembers(starter, options);
        PendingStart start;
        start.game = options.game;
        start.mapId = options.mapId;
        start.starter = starter->GetGUID();
        start.createdMs = Now();
        start.timeoutMs = options.timeoutMs;
        for (Player* member : members)
            start.members.emplace_back(member->GetGUID(), member->GetName());

        {
            std::lock_guard<std::mutex> guard(StartsLock);
            DropExpired(start.createdMs);
            for (Player* member : members)
                if (std::ranges::any_of(Starts, [member](PendingStart const& other) { return Includes(other, member->GetGUID()); }))
                    return false;
            Starts.push_back(start);
        }

        for (Player* member : members)
            RememberStartSpot(member);

        for (uint8 slot = 1; slot <= members.size(); ++slot)
        {
            Position const spot = options.arrival(slot);
            members[slot - 1]->TeleportTo(options.mapId, spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(),
                spot.GetOrientation());
        }
        return true;
    }

    std::optional<PendingStart> ClaimStartFor(ObjectGuid player, uint32 mapId)
    {
        std::lock_guard<std::mutex> guard(StartsLock);
        DropExpired(Now());
        auto const found = std::ranges::find_if(Starts, [player, mapId](PendingStart const& start)
        {
            return start.mapId == mapId && Includes(start, player);
        });
        if (found == Starts.end())
            return std::nullopt;

        PendingStart claimed = *found;
        Starts.erase(found);
        return claimed;
    }

    void GiveItem(Player* player, uint32 itemId, uint32 count)
    {
        if (!player->AddItem(itemId, count))
            player->SendItemRetrievalMail(itemId, count);
    }

    void SendHome(Player* player)
    {
        Position const spot = StartSpotOf(player);
        player->TeleportTo(FaireMapId, spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(),
            spot.GetOrientation());
    }
}
