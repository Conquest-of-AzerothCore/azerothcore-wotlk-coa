#include "BattlegroundABWinter.h"
#include "BattlegroundMgr.h"
#include "GameGraveyard.h"
#include "Log.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "WorldStatePackets.h"
#include <utility>
#include <vector>

namespace
{
    constexpr std::array<uint32, 2> ExitTriggers = {3948, 3949};

    Battleground* CloneTemplate(Battleground* bg)
    {
        return new BattlegroundABWinter(*static_cast<BattlegroundABWinter*>(bg));
    }

    void FillWorldStates(Battleground* bg, WorldPackets::WorldState::InitWorldStates& packet)
    {
        if (bg && bg->GetCreditTypeID() == BATTLEGROUND_AB)
            bg->FillInitialWorldStates(packet);
    }
}

void BattlegroundABWinter::Register()
{
    if (sBattlegroundMgr->RegisterCustomBattlegroundType(BATTLEGROUND_AB_WINTER, new BattlegroundABWinter,
        &CloneTemplate) == BATTLEGROUND_QUEUE_NONE)
    {
        LOG_ERROR("bg.battleground", "No free battleground queue for Arathi Basin (Winter), it is not registered.");
        return;
    }

    Player::bgZoneIdToFillWorldStates.try_emplace(AREA_AB_WINTER_UNLISTED, &FillWorldStates);
}

GraveyardStruct const* BattlegroundABWinter::GetClosestGraveyard(Player* player)
{
    GraveyardStruct const* nearest = sGraveyard->GetGraveyard(
        BG_AB_WINTER_GRAVEYARD_IDS[static_cast<uint8>(BG_AB_SPIRIT_ALIANCE) + player->GetTeamId()]);
    if (!nearest)
        return nullptr;

    float const x = player->GetPositionX();
    float const y = player->GetPositionY();
    float minDist = (nearest->x - x) * (nearest->x - x) + (nearest->y - y) * (nearest->y - y);

    for (uint8 node = BG_AB_NODE_STABLES; node < BG_AB_DYNAMIC_NODES_COUNT; ++node)
    {
        if (GetCapturePointInfo(node)._ownerTeamId != player->GetTeamId())
            continue;

        GraveyardStruct const* entry = sGraveyard->GetGraveyard(BG_AB_WINTER_GRAVEYARD_IDS[node]);
        if (!entry)
            continue;

        float const dist = (entry->x - x) * (entry->x - x) + (entry->y - y) * (entry->y - y);
        if (dist < minDist)
        {
            minDist = dist;
            nearest = entry;
        }
    }

    return nearest;
}

void BattlegroundABWinter::UpdateEveryTick()
{
    bool const inProgress = GetStatus() == STATUS_IN_PROGRESS;
    std::vector<std::pair<Player*, uint32>> entered;
    std::unordered_map<ObjectGuid, uint32> inside;
    for (uint32 triggerId : ExitTriggers)
    {
        AreaTrigger const* stock = sObjectMgr->GetAreaTrigger(triggerId);
        if (!stock)
            continue;

        AreaTrigger exit = *stock;
        exit.map = GetMapId();

        for (auto const& [guid, player] : GetPlayers())
        {
            if (!player || !player->IsInAreaTriggerRadius(&exit))
                continue;

            inside[guid] = triggerId;
            auto const previous = _inExit.find(guid);
            if (inProgress && (previous == _inExit.end() || previous->second != triggerId))
                entered.emplace_back(player, triggerId);
        }
    }

    _inExit = std::move(inside);
    for (auto const& [player, triggerId] : entered)
        HandleAreaTrigger(player, triggerId);
}
