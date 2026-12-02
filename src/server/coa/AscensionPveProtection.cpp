/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionRulesets.h"
#include "DBCStores.h"
#include "Player.h"
#include "ScriptMgr.h"

namespace
{
enum PveProtectionSpells : uint32
{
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

bool Dueling(Player const* first, Player const* second)
{
    return first->duel && first->duel->Opponent == second && first->duel->State == DUEL_STATE_IN_PROGRESS;
}

class AscensionPveProtectionUnit final : public UnitScript
{
public:
    AscensionPveProtectionUnit() : UnitScript("AscensionPveProtectionUnit", true, {UNITHOOK_CAN_UNIT_ATTACK}) { }

    bool CanUnitAttack(Unit const* attacker, Unit const* target, SpellInfo const*) override
    {
        Player const* attackerPlayer = OwnerPlayer(attacker);
        Player const* targetPlayer = OwnerPlayer(target);
        if (!attackerPlayer || !targetPlayer || attackerPlayer == targetPlayer || Dueling(attackerPlayer, targetPlayer))
            return true;
        return !IsPveProtected(attackerPlayer) && !IsPveProtected(targetPlayer);
    }
};

class AscensionPveProtectionPlayer final : public PlayerScript
{
public:
    AscensionPveProtectionPlayer() : PlayerScript("AscensionPveProtectionPlayer", {PLAYERHOOK_CAN_BE_PVP_FLAGGED}) { }

    bool OnPlayerCanBePvPFlagged(Player* player) override
    {
        return !IsPveProtected(player);
    }
};
}

void AddSC_AscensionPveProtection()
{
    new AscensionPveProtectionUnit();
    new AscensionPveProtectionPlayer();
}
