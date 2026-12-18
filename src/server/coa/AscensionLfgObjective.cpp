/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionLfgObjective.h"
#include "GlobalScript.h"
#include "Group.h"
#include "LFGMgr.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Opcodes.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "WorldPacket.h"
#include "WorldSession.h"
#include <algorithm>

namespace
{
constexpr uint16 SMSG_LFG_UPDATE_CUSTOM = 0x066D;
constexpr Milliseconds LfgObjectiveSettleDelay = 3s;

uint32 CurrentLfgObjectiveDungeon(Player const* player)
{
    Map const* map = player->FindMap();
    Group const* group = player->GetGroup();
    if (!map || !group || !group->isLFGGroup() ||
        !sLFGMgr->inLfgDungeonMap(group->GetGUID(), map->GetId(), map->GetDifficulty()))
        return 0;

    return sLFGMgr->GetDungeon(group->GetGUID());
}

void SendObjectiveDungeon(Player* player, uint32 dungeonId)
{
    WorldSession* session = player ? player->GetSession() : nullptr;
    if (!session)
        return;

    WorldPacket packet(SMSG_LFG_UPDATE_CUSTOM, 4);
    packet << uint32(dungeonId);
    session->SendPacket(&packet);
}

void ReannounceObjectiveDungeon(Player* player)
{
    uint32 const dungeonId = CurrentLfgObjectiveDungeon(player);
    if (dungeonId)
        SendObjectiveDungeon(player, 0);

    SendObjectiveDungeon(player, dungeonId);
}

class lfg_objective_dungeon : public PlayerScript
{
public:
    lfg_objective_dungeon() : PlayerScript("lfg_objective_dungeon", {PLAYERHOOK_ON_MAP_CHANGED}) { }

    void OnPlayerMapChanged(Player* player) override
    {
        SendAscensionLfgObjectiveDungeon(player);
    }
};

bool HasOwnFinalEncounter(std::list<DungeonEncounter const*> const* encounters, uint32 dungeonId)
{
    return encounters && std::any_of(encounters->begin(), encounters->end(),
        [dungeonId](DungeonEncounter const* encounter) { return encounter->lastEncounterDungeon == dungeonId; });
}

bool IsCreditedFinalEncounter(std::list<DungeonEncounter const*> const* encounters, uint32 dungeonId,
    EncounterCreditType type, uint32 creditEntry)
{
    return encounters && std::any_of(encounters->begin(), encounters->end(),
        [dungeonId, type, creditEntry](DungeonEncounter const* encounter)
        {
            return encounter->lastEncounterDungeon == dungeonId && encounter->creditType == type &&
                encounter->creditEntry == creditEntry;
        });
}

bool RewardedByDungeonFinder(Player* player, uint32 dungeonId)
{
    lfg::LfgDungeonSet const& selected = sLFGMgr->GetSelectedDungeons(player->GetGUID());
    lfg::LFGDungeonData const* chosen = selected.empty() ? nullptr : sLFGMgr->GetLFGDungeon(*selected.begin());
    if (!chosen || (chosen->type != lfg::LFG_TYPE_RANDOM && !chosen->seasonal))
        chosen = sLFGMgr->GetClassicRandomFallback(dungeonId);
    if (!chosen || (chosen->type != lfg::LFG_TYPE_RANDOM && !chosen->seasonal))
        return false;
    if (player->HasPlayerFlag(PLAYER_FLAGS_NO_PLAY_TIME))
        return false;

    lfg::LfgReward const* reward = sLFGMgr->GetRandomDungeonReward(chosen->id, player->GetLevel());
    if (!reward)
        return false;
    Quest const* first = sObjectMgr->GetQuestTemplate(reward->firstQuest);
    if (!first)
        return false;
    return player->CanRewardQuest(first, false) || sObjectMgr->GetQuestTemplate(reward->otherQuest);
}

void SendUnrewardedCompletion(Map* map, ObjectGuid groupGuid, uint32 dungeonId)
{
    lfg::LFGDungeonData const* dungeon = sLFGMgr->GetLFGDungeon(dungeonId);
    if (!dungeon || sLFGMgr->GetState(groupGuid) == lfg::LFG_STATE_FINISHED_DUNGEON)
        return;

    map->DoForAllPlayers([dungeon, groupGuid, dungeonId](Player* player)
    {
        Group const* group = player->GetGroup();
        if (!group || group->GetGUID() != groupGuid ||
            sLFGMgr->GetState(player->GetGUID()) == lfg::LFG_STATE_FINISHED_DUNGEON ||
            RewardedByDungeonFinder(player, dungeonId))
            return;

        WorldPacket data(SMSG_LFG_PLAYER_REWARD, 4 + 4 + 1 + 4 + 4 + 4 + 4 + 4 + 1);
        data << uint32(dungeon->Entry());
        data << uint32(dungeon->Entry());
        data << uint8(0);
        data << uint32(1);
        data << uint32(0);
        data << uint32(0);
        data << uint32(0);
        data << uint32(0);
        data << uint8(0);
        player->SendDirectMessage(&data);
    });
}

class lfg_final_boss_reward : public GlobalScript
{
public:
    lfg_final_boss_reward() : GlobalScript("lfg_final_boss_reward", {GLOBALHOOK_ON_AFTER_UPDATE_ENCOUNTER_STATE}) { }

    void OnAfterUpdateEncounterState(Map* map, EncounterCreditType type, uint32 creditEntry, Unit*, Difficulty,
        std::list<DungeonEncounter const*> const* encounters, uint32 dungeonCompleted, bool) override
    {
        if (!map || !dungeonCompleted)
            return;

        lfg::LFGDungeonData const* completed = sLFGMgr->GetLFGDungeon(dungeonCompleted);
        if (!completed || completed->map != map->GetId())
            return;

        Map::PlayerList const& players = map->GetPlayers();
        for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
        {
            Player* player = itr->GetSource();
            Group* group = player ? player->GetGroup() : nullptr;
            if (!group || !group->isLFGGroup())
                continue;

            uint32 const queued = sLFGMgr->GetDungeon(group->GetGUID());
            if (queued == dungeonCompleted)
            {
                SendUnrewardedCompletion(map, group->GetGUID(), queued);
                return;
            }

            if (FinishesAscensionLfgDungeon(encounters, queued, dungeonCompleted, type, creditEntry))
            {
                lfg::LFGDungeonData const* selected = sLFGMgr->GetLFGDungeon(queued);
                if (selected && selected->map == completed->map)
                {
                    SendUnrewardedCompletion(map, group->GetGUID(), queued);
                    sLFGMgr->FinishDungeon(group->GetGUID(), queued, map);
                }
            }
            return;
        }
    }
};
}

bool FinishesAscensionLfgDungeon(std::list<DungeonEncounter const*> const* encounters, uint32 queued, uint32 completed,
    EncounterCreditType type, uint32 creditEntry)
{
    return queued && completed && (queued == completed ||
        IsCreditedFinalEncounter(encounters, queued, type, creditEntry) || !HasOwnFinalEncounter(encounters, queued));
}

void SendAscensionLfgObjectiveDungeon(Player* player)
{
    if (player)
        SendObjectiveDungeon(player, CurrentLfgObjectiveDungeon(player));
}

void RefreshAscensionLfgObjectiveDungeon(Player* player)
{
    if (!player)
        return;

    ReannounceObjectiveDungeon(player);
    if (!CurrentLfgObjectiveDungeon(player))
        return;

    player->m_Events.AddEventAtOffset([guid = player->GetGUID()]()
    {
        Player* player = ObjectAccessor::FindPlayer(guid);
        if (player && player->IsInWorld())
            ReannounceObjectiveDungeon(player);
    }, LfgObjectiveSettleDelay);
}

void AddSC_AscensionLfgObjective()
{
    new lfg_objective_dungeon();
    new lfg_final_boss_reward();
}
