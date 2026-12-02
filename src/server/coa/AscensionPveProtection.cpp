/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionRulesets.h"
#include "DBCStores.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellInfo.h"

namespace
{
enum PveProtectionSpells : uint32
{
    SPELL_HIGH_RISK = 1004019,
    SPELL_WAR_MODE = 1004119,
    SPELL_PVE = 9931032
};

bool InEnemyTerritory(Player const* player)
{
    AreaTableEntry const* zone = sAreaTableStore.LookupEntry(player->GetZoneId());
    if (!zone)
        return false;

    uint32 const enemyTeam = player->GetTeamId(true) == TEAM_ALLIANCE ? AREATEAM_HORDE : AREATEAM_ALLY;
    if (zone->team != enemyTeam)
        return false;

    if (zone->flags & AREA_FLAG_CAPITAL)
        return true;

    AreaTableEntry const* area = sAreaTableStore.LookupEntry(player->GetAreaId());
    return area && area->zone && (area->flags & AREA_FLAG_TOWN);
}

bool IsPveProtected(Player const* player)
{
    return player->HasAura(SPELL_PVE) && !player->pvpInfo.IsInFFAPvPArea && !InEnemyTerritory(player)
        && !AscensionRulesets::InTeamBattle(player);
}

Player const* OwnerPlayer(Unit const* unit)
{
    return unit ? unit->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
}

bool InPvPRuleset(Player const* player)
{
    return player->HasAura(SPELL_HIGH_RISK) || (player->HasAura(SPELL_WAR_MODE) && !player->HasAura(SPELL_PVE));
}

bool AssistBlocked(Unit const* assister, Unit const* target)
{
    Player const* assisterPlayer = OwnerPlayer(assister);
    Player const* targetPlayer = OwnerPlayer(target);
    if (!assisterPlayer || !targetPlayer || assisterPlayer == targetPlayer)
        return false;

    Map const* map = assisterPlayer->FindMap();
    return map && !map->Instanceable() && IsPveProtected(assisterPlayer) && InPvPRuleset(targetPlayer);
}

bool Dueling(Player const* first, Player const* second)
{
    return first->duel && first->duel->Opponent == second && first->duel->State == DUEL_STATE_IN_PROGRESS;
}

void SyncTerritoryPvP(Player* player)
{
    if (!player->HasAura(SPELL_PVE) || AscensionRulesets::InTeamBattle(player))
        return;

    bool const enemyTerritory = InEnemyTerritory(player);
    player->pvpInfo.IsHostile = enemyTerritory || player->pvpInfo.IsInHostileArea || player->HasPvPForcingQuest();
    if (enemyTerritory)
    {
        if (!player->IsPvP() || player->pvpInfo.EndTimer)
            player->UpdatePvP(true, true);
        return;
    }

    if (!player->pvpInfo.IsHostile && player->IsPvP() && !player->HasPlayerFlag(PLAYER_FLAGS_IN_PVP))
        player->UpdatePvP(false);
}

void SyncTerritoryPvPAfterUpdate(Player* player)
{
    ObjectGuid const guid = player->GetGUID();
    player->m_Events.AddEventAtOffset([guid]()
    {
        if (Player* player = ObjectAccessor::FindPlayer(guid); player && player->IsInWorld())
            SyncTerritoryPvP(player);
    }, 0ms);
}

class AscensionPveProtectionUnit final : public UnitScript
{
public:
    AscensionPveProtectionUnit() : UnitScript("AscensionPveProtectionUnit", true,
        {UNITHOOK_CAN_UNIT_ATTACK, UNITHOOK_CAN_UNIT_ASSIST}) { }

    bool CanUnitAssist(Unit const* assister, Unit const* target, SpellInfo const*) override
    {
        return !AssistBlocked(assister, target);
    }

    bool CanUnitAttack(Unit const* attacker, Unit const* target, SpellInfo const*) override
    {
        Player const* attackerPlayer = OwnerPlayer(attacker);
        Player const* targetPlayer = OwnerPlayer(target);
        if (!attackerPlayer || !targetPlayer || attackerPlayer == targetPlayer || Dueling(attackerPlayer, targetPlayer))
            return true;
        return !IsPveProtected(attackerPlayer) && !IsPveProtected(targetPlayer);
    }
};

class AscensionPveProtectionSpells final : public AllSpellScript
{
public:
    AscensionPveProtectionSpells()
        : AllSpellScript("AscensionPveProtectionSpells", {ALLSPELLHOOK_ON_SPELL_CHECK_CAST}) { }

    void OnSpellCheckCast(Spell* spell, bool, SpellCastResult& result) override
    {
        Unit* target = spell->m_targets.GetUnitTarget();
        if (result == SPELL_CAST_OK && target && spell->GetSpellInfo()->IsPositive()
            && AssistBlocked(spell->GetCaster(), target))
            result = SPELL_FAILED_BAD_TARGETS;
    }
};

class AscensionPveProtectionPlayer final : public PlayerScript
{
public:
    AscensionPveProtectionPlayer() : PlayerScript("AscensionPveProtectionPlayer",
        {PLAYERHOOK_CAN_BE_PVP_FLAGGED, PLAYERHOOK_ON_UPDATE_AREA}) { }

    void OnPlayerUpdateArea(Player* player, uint32, uint32) override
    {
        SyncTerritoryPvPAfterUpdate(player);
    }

    bool OnPlayerCanBePvPFlagged(Player* player) override
    {
        return !IsPveProtected(player);
    }
};
}

void AddSC_AscensionPveProtection()
{
    new AscensionPveProtectionUnit();
    new AscensionPveProtectionSpells();
    new AscensionPveProtectionPlayer();
}
