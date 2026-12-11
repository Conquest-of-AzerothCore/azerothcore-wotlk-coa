#include "AzzarFaireDuckHuntStarts.h"
#include "AzzarFaireDuckHuntRules.h"
#include "GameTime.h"
#include "Group.h"
#include "Player.h"
#include <algorithm>
#include <mutex>

namespace
{
    std::mutex StartsLock;
    std::vector<AzzarFaire::DuckHunt::PendingStart> Starts;

    void DropExpired(uint32 now)
    {
        std::erase_if(Starts, [now](AzzarFaire::DuckHunt::PendingStart const& start)
        {
            return now - start.createdMs > AzzarFaire::DuckHunt::PendingTimeoutMs;
        });
    }

    bool Includes(AzzarFaire::DuckHunt::PendingStart const& start, ObjectGuid player)
    {
        return std::ranges::any_of(start.members, [player](auto const& member) { return member.first == player; });
    }

    std::vector<Player*> CollectMembers(Player* starter)
    {
        std::vector<Player*> members = { starter };
        Group* group = starter->GetGroup();
        if (!group)
            return members;

        for (GroupReference* reference = group->GetFirstMember(); reference; reference = reference->next())
        {
            Player* member = reference->GetSource();
            if (members.size() >= AzzarFaire::DuckHunt::MaxPlayers)
                break;
            if (!member || member == starter || !member->IsInWorld() || !member->IsAlive())
                continue;
            if (member->GetMapId() != starter->GetMapId() || !member->IsWithinDistInMap(starter, AzzarFaire::DuckHunt::JoinRange))
                continue;
            members.push_back(member);
        }
        return members;
    }
}

namespace AzzarFaire::DuckHunt
{
    bool HasPendingStart(ObjectGuid player)
    {
        std::lock_guard<std::mutex> guard(StartsLock);
        DropExpired(uint32(GameTime::GetGameTimeMS().count()));
        return std::ranges::any_of(Starts, [player](PendingStart const& start) { return Includes(start, player); });
    }

    bool RegisterStart(Player* starter)
    {
        std::vector<Player*> const members = CollectMembers(starter);
        PendingStart start;
        start.starter = starter->GetGUID();
        start.createdMs = uint32(GameTime::GetGameTimeMS().count());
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

        for (uint8 slot = 1; slot <= members.size(); ++slot)
        {
            float const angle = CannonAngle(slot);
            Point const spot = Polar(CannonRadius - 2.5f, angle, Centre.z + 0.3f);
            members[slot - 1]->TeleportTo(MapId, spot.x, spot.y, spot.z, angle);
        }
        return true;
    }

    std::optional<PendingStart> ClaimStartFor(ObjectGuid player)
    {
        std::lock_guard<std::mutex> guard(StartsLock);
        DropExpired(uint32(GameTime::GetGameTimeMS().count()));
        auto const found = std::ranges::find_if(Starts, [player](PendingStart const& start) { return Includes(start, player); });
        if (found == Starts.end())
            return std::nullopt;

        PendingStart claimed = *found;
        Starts.erase(found);
        return claimed;
    }
}
