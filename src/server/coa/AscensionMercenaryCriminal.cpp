/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionMercenary.h"
#include "AscensionRulesets.h"
#include "BattlegroundMgr.h"
#include "BattlegroundQueue.h"
#include "Chat.h"
#include "DBCStores.h"
#include "DataMap.h"
#include "Group.h"
#include "LFGMgr.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ReputationMgr.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "StringFormat.h"
#include "WorldPacket.h"
#include "WorldSession.h"
#include <array>
#include <mutex>
#include <unordered_set>
#include <vector>

namespace
{
constexpr uint32 SPELL_CRIMINAL = 9930873;
constexpr uint32 SPELL_HOMEBOUND_PORTAL = 93187;
constexpr int32 CRIMINAL_HIT_DURATION = 3 * MINUTE * IN_MILLISECONDS;
constexpr int32 CRIMINAL_KILL_DURATION = 8 * MINUTE * IN_MILLISECONDS;
constexpr char NoRetreatMessage[] = "You cannot escape while the No Retreat debuff is active!";
constexpr char const* AggressionKey = "ascension_mercenary_criminal_aggression";
constexpr char CriminalIntentIcon[] = "|TInterface\\Icons\\Achievement_Boss_EdwinVancleef:0|t";

struct Aggression final : DataMap::Base
{
    std::unordered_set<ObjectGuid> Victims;
};

Player* MercenaryStriking(Unit* attacker, Unit* victim, Player*& innocent)
{
    Player* mercenary = attacker ? attacker->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
    innocent = victim ? victim->ToPlayer() : nullptr;
    if (!mercenary || !innocent || mercenary == innocent || !AscensionMercenary::Active(mercenary) ||
        AscensionMercenary::Active(innocent) || mercenary->GetTeamId() != innocent->GetTeamId() ||
        (mercenary->duel && mercenary->duel->Opponent == innocent) || innocent->pvpInfo.IsInFFAPvPArea)
        return nullptr;
    return mercenary;
}

void MarkCriminal(Player* player, int32 duration)
{
    Aura* aura = player->GetAura(SPELL_CRIMINAL);
    if (!aura)
    {
        player->CastSpell(player, SPELL_CRIMINAL, true);
        aura = player->GetAura(SPELL_CRIMINAL);
        if (!aura)
            return;
    }
    else if (aura->GetDuration() >= duration)
        return;

    aura->SetMaxDuration(duration);
    aura->SetDuration(duration);
}

void StrikeInnocent(Unit* attacker, Unit* victim)
{
    Player* innocent = nullptr;
    Player* mercenary = MercenaryStriking(attacker, victim, innocent);
    if (!mercenary)
        return;

    Aggression* state = mercenary->CustomData.Get<Aggression>(AggressionKey);
    bool const aggressor = state && state->Victims.contains(innocent->GetGUID());
    if (!aggressor && AscensionMercenary::StruckFirst(innocent, mercenary))
        return;

    if (!aggressor)
        mercenary->CustomData.GetDefault<Aggression>(AggressionKey)->Victims.insert(innocent->GetGUID());
    MarkCriminal(mercenary, CRIMINAL_HIT_DURATION);
}

AreaTableEntry const* PlaceOf(Player const* player)
{
    if (AreaTableEntry const* area = sAreaTableStore.LookupEntry(player->GetAreaId()))
        return area;
    return sAreaTableStore.LookupEntry(player->GetZoneId());
}

void AnnounceCriminalKill(Player* criminal, Player* victim)
{
    Map* map = victim->FindMap();
    AreaTableEntry const* place = PlaceOf(victim);
    if (!map || !place)
        return;

    std::string const line = Acore::StringFormat(
        "{0} |cffd97d1a[Criminal Intent]|r {0} |cffff0000{1}|r has slain |cff15a6ca{2}|r near you at {3}!",
        CriminalIntentIcon, criminal->GetName(), victim->GetName(), place->area_name[LOCALE_enUS]);
    uint32 const zone = victim->GetZoneId();
    for (MapReference const& reference : map->GetPlayers())
        if (Player* player = reference.GetSource();
            player->IsInWorld() && player->GetZoneId() == zone && player->InSamePhase(victim))
            ChatHandler(player->GetSession()).SendSysMessage(line);
}

void KillInnocent(Unit* killer, Unit* victim)
{
    Player* innocent = nullptr;
    Player* mercenary = MercenaryStriking(killer, victim, innocent);
    if (!mercenary)
        return;

    Aggression* state = mercenary->CustomData.Get<Aggression>(AggressionKey);
    if (!state || !state->Victims.erase(innocent->GetGUID()))
        return;

    MarkCriminal(mercenary, CRIMINAL_KILL_DURATION);
    AnnounceCriminalKill(mercenary, innocent);
}

void ForgetAggressionOnceOutOfCombat(Player* player)
{
    if (!player->CustomData.Get<Aggression>(AggressionKey))
        return;

    ObjectGuid const guid = player->GetGUID();
    player->m_Events.AddEventAtOffset([guid]()
    {
        Player* player = ObjectAccessor::FindPlayer(guid);
        if (!player || player->IsInCombat())
            return;
        if (Aggression* state = player->CustomData.Get<Aggression>(AggressionKey))
            state->Victims.clear();
    }, 0ms);
}

std::vector<uint32> CapitalFactionsOf(Team team)
{
    std::vector<uint32> factions;
    for (uint32 id = 0; id < sFactionStore.GetNumRows(); ++id)
        if (FactionEntry const* faction = sFactionStore.LookupEntry(id))
            if (faction->team == uint32(team) && faction->CanHaveReputation())
                factions.push_back(faction->ID);
    return factions;
}

std::vector<uint32> const& CapitalFactions(TeamId team)
{
    static std::array<std::vector<uint32>, 2> const factions = {CapitalFactionsOf(ALLIANCE), CapitalFactionsOf(HORDE)};
    return factions[team == TEAM_ALLIANCE ? 0 : 1];
}

void SetOutlawed(Player* player, bool outlawed)
{
    for (uint32 faction : CapitalFactions(player->GetTeamId()))
        player->GetReputationMgr().ApplyForceReaction(faction, REP_HOSTILE, outlawed);
    if (!player->IsInWorld())
        return;

    player->GetReputationMgr().SendForceReactions();
    if (!outlawed)
        for (uint32 faction : CapitalFactions(player->GetTeamId()))
            if (player->GetReputationRank(faction) >= REP_FRIENDLY)
                player->StopAttackFaction(faction);
}

bool IsCriminal(Player const* player)
{
    return player && player->HasAura(SPELL_CRIMINAL);
}

bool TravelsCasterAway(Spell const* spell)
{
    if (spell->GetSpellInfo()->Id == SPELL_HOMEBOUND_PORTAL)
        return true;

    Unit const* caster = spell->GetCaster();
    for (SpellEffectInfo const& effect : spell->GetSpellInfo()->Effects)
        if (effect.Effect == SPELL_EFFECT_TELEPORT_UNITS &&
            (effect.TargetB.GetTarget() == TARGET_DEST_DB || effect.TargetB.GetTarget() == TARGET_DEST_HOME) &&
            (effect.TargetA.GetTarget() == TARGET_UNIT_CASTER || spell->m_targets.GetUnitTarget() == caster))
            return true;
    return false;
}

void RefuseRetreat(Player* player)
{
    ChatHandler(player->GetSession()).SendNotification(NoRetreatMessage);
}

bool GroupHasCriminal(Player* player)
{
    if (IsCriminal(player))
        return true;
    if (Group* group = player->GetGroup())
        for (GroupReference* member = group->GetFirstMember(); member; member = member->next())
            if (IsCriminal(member->GetSource()))
                return true;
    return false;
}

void LeaveBattlegroundQueue(Player* player, uint8 slot, BattlegroundQueueTypeId queueType)
{
    BattlegroundQueue& queue = sBattlegroundMgr->GetBattlegroundQueue(queueType);
    GroupQueueInfo info;
    bool const rematch = queue.GetPlayerGroupInfoData(player->GetGUID(), &info) && !info.ArenaType;
    queue.RemovePlayer(player->GetGUID(), true);
    player->RemoveBattlegroundQueueId(queueType);

    BattlegroundTypeId const type = BattlegroundMgr::BGTemplateId(queueType);
    Battleground* bg = sBattlegroundMgr->GetBattlegroundTemplate(type);
    if (!bg)
        return;

    WorldPacket data;
    sBattlegroundMgr->BuildBattlegroundStatusPacket(&data, bg, slot, STATUS_NONE, 0, 0, 0, TEAM_NEUTRAL);
    player->SendDirectMessage(&data);
    if (!rematch)
        return;
    if (PvPDifficultyEntry const* bracket = GetBattlegroundBracketByLevel(bg->GetMapId(), player->GetLevel()))
        sBattlegroundMgr->ScheduleQueueUpdate(0, 0, queueType, type, bracket->GetBracketId());
}

void LeaveDungeonFinder(Player* player)
{
    switch (sLFGMgr->GetState(player->GetGUID()))
    {
        case lfg::LFG_STATE_QUEUED:
        case lfg::LFG_STATE_ROLECHECK:
        case lfg::LFG_STATE_PROPOSAL:
            sLFGMgr->LeaveLfg(player->GetGUID());
            break;
        default:
            break;
    }
}

void LeaveEveryQueue(Player* player)
{
    for (uint8 slot = 0; slot < PLAYER_MAX_BATTLEGROUND_QUEUES; ++slot)
        if (BattlegroundQueueTypeId const queue = player->GetBattlegroundQueueTypeId(slot);
            queue != BATTLEGROUND_QUEUE_NONE)
            LeaveBattlegroundQueue(player, slot, queue);

    LeaveDungeonFinder(player);
}

std::mutex PendingQueueLeaversMutex;
std::vector<ObjectGuid> PendingQueueLeavers;

void LeaveEveryQueueOnWorldThread(Player* player)
{
    std::lock_guard lock(PendingQueueLeaversMutex);
    PendingQueueLeavers.push_back(player->GetGUID());
}

void LeavePendingQueues()
{
    std::vector<ObjectGuid> leavers;
    {
        std::lock_guard lock(PendingQueueLeaversMutex);
        leavers.swap(PendingQueueLeavers);
    }
    for (ObjectGuid const& guid : leavers)
        if (Player* player = ObjectAccessor::FindPlayer(guid); player && player->IsInWorld() && IsCriminal(player))
            LeaveEveryQueue(player);
}

void TurnCriminal(Player* player)
{
    SetOutlawed(player, true);
    if (!player->IsInWorld())
        return;
    if (player->GetTradeData())
        player->TradeCancel(true);
    LeaveEveryQueueOnWorldThread(player);
}

class ascension_mercenary_criminal_queue_leavers : public WorldScript
{
public:
    ascension_mercenary_criminal_queue_leavers()
        : WorldScript("ascension_mercenary_criminal_queue_leavers", {WORLDHOOK_ON_UPDATE}) { }

    void OnUpdate(uint32) override { LeavePendingQueues(); }
};

class ascension_mercenary_criminal_acts : public UnitScript
{
public:
    ascension_mercenary_criminal_acts()
        : UnitScript("ascension_mercenary_criminal_acts", true,
                     {UNITHOOK_ON_DAMAGE, UNITHOOK_ON_AURA_APPLY, UNITHOOK_ON_UNIT_DEATH,
                      UNITHOOK_ON_UNIT_EXIT_COMBAT}) { }

    void OnDamage(Unit* attacker, Unit* victim, uint32&) override { StrikeInnocent(attacker, victim); }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        if (!unit->IsPlayer() || aura->GetSpellInfo()->IsPositive())
            return;
        if (Unit* caster = aura->GetCaster(); caster != unit)
            StrikeInnocent(caster, unit);
    }

    void OnUnitDeath(Unit* unit, Unit* killer) override
    {
        KillInnocent(killer, unit);
        if (unit->IsPlayer())
            unit->RemoveAurasDueToSpell(SPELL_CRIMINAL);
    }

    void OnUnitExitCombat(Unit* unit) override
    {
        if (Player* player = unit->ToPlayer())
            ForgetAggressionOnceOutOfCombat(player);
    }
};

class ascension_mercenary_criminal_outlaw : public UnitScript
{
public:
    ascension_mercenary_criminal_outlaw()
        : UnitScript("ascension_mercenary_criminal_outlaw", true, {UNITHOOK_ON_AURA_APPLY, UNITHOOK_ON_AURA_REMOVE}) { }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        if (Player* player = unit->ToPlayer(); player && aura->GetId() == SPELL_CRIMINAL)
            TurnCriminal(player);
    }

    void OnAuraRemove(Unit* unit, AuraApplication* application, AuraRemoveMode) override
    {
        if (Player* player = unit->ToPlayer(); player && application->GetBase()->GetId() == SPELL_CRIMINAL)
            SetOutlawed(player, false);
    }
};

class ascension_mercenary_criminal_no_retreat_spells : public AllSpellScript
{
public:
    ascension_mercenary_criminal_no_retreat_spells()
        : AllSpellScript("ascension_mercenary_criminal_no_retreat_spells", {ALLSPELLHOOK_ON_SPELL_CHECK_CAST}) { }

    void OnSpellCheckCast(Spell* spell, bool strict, SpellCastResult& result) override
    {
        Player* player = spell->GetCaster()->ToPlayer();
        if (result != SPELL_CAST_OK || !IsCriminal(player) || !TravelsCasterAway(spell))
            return;

        result = SPELL_FAILED_DONT_REPORT;
        if (strict)
            RefuseRetreat(player);
    }
};

class ascension_mercenary_criminal_no_retreat : public PlayerScript
{
public:
    ascension_mercenary_criminal_no_retreat()
        : PlayerScript("ascension_mercenary_criminal_no_retreat", {PLAYERHOOK_CAN_LFG_TELEPORT}) { }

    bool OnPlayerCanLfgTeleport(Player* player) override { return !IsCriminal(player); }
};

class ascension_mercenary_criminal_no_summons : public ServerScript
{
public:
    ascension_mercenary_criminal_no_summons()
        : ServerScript("ascension_mercenary_criminal_no_summons", {SERVERHOOK_CAN_PACKET_RECEIVE}) { }

    bool CanPacketReceive(WorldSession* session, WorldPacket const& packet) override
    {
        if (packet.GetOpcode() != CMSG_SUMMON_RESPONSE || packet.size() < sizeof(uint64) + sizeof(uint8) || !session)
            return true;

        Player* player = session->GetPlayer();
        if (!packet.read<uint8>(sizeof(uint64)) || !IsCriminal(player))
            return true;

        RefuseRetreat(player);
        return false;
    }
};

class ascension_mercenary_criminal_outcast : public PlayerScript
{
public:
    ascension_mercenary_criminal_outcast()
        : PlayerScript("ascension_mercenary_criminal_outcast",
                       {PLAYERHOOK_CAN_INIT_TRADE, PLAYERHOOK_CAN_JOIN_IN_BATTLEGROUND_QUEUE,
                        PLAYERHOOK_CAN_JOIN_IN_ARENA_QUEUE, PLAYERHOOK_CAN_JOIN_LFG}) { }

    bool OnPlayerCanInitTrade(Player* player, Player* target) override
    {
        return !IsCriminal(player) && !IsCriminal(target);
    }

    bool OnPlayerCanJoinInBattlegroundQueue(Player* player, ObjectGuid, BattlegroundTypeId, uint8 joinAsGroup,
                                            GroupJoinBattlegroundResult& err) override
    {
        return Admit(player, joinAsGroup, err);
    }

    bool OnPlayerCanJoinInArenaQueue(Player* player, ObjectGuid, uint8, BattlegroundTypeId, uint8 asGroup, uint8,
                                     GroupJoinBattlegroundResult& err) override
    {
        return Admit(player, asGroup, err);
    }

    bool OnPlayerCanJoinLfg(Player* player, uint8, std::set<uint32>&, std::string const&) override
    {
        return !GroupHasCriminal(player);
    }

private:
    static bool Admit(Player* player, uint8 asGroup, GroupJoinBattlegroundResult& err)
    {
        if (asGroup ? !GroupHasCriminal(player) : !IsCriminal(player))
            return true;
        err = ERR_GROUP_JOIN_BATTLEGROUND_FAIL;
        return false;
    }
};
}

void AddSC_AscensionMercenaryCriminal()
{
    AscensionRulesets::RegisterGuard([](Player* player, AscensionRulesets::Ruleset)
    {
        return !player->HasAura(SPELL_CRIMINAL);
    });
    new ascension_mercenary_criminal_queue_leavers();
    new ascension_mercenary_criminal_acts();
    new ascension_mercenary_criminal_outlaw();
    new ascension_mercenary_criminal_no_retreat_spells();
    new ascension_mercenary_criminal_no_retreat();
    new ascension_mercenary_criminal_no_summons();
    new ascension_mercenary_criminal_outcast();
}
