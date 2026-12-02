/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionAssistTarget.h"
#include "AscensionRulesets.h"
#include "AscensionTerritory.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellInfo.h"
#include <vector>

namespace
{
using AscensionTerritory::InEnemyTerritory;

enum PveProtectionSpells : uint32
{
    SPELL_HIGH_RISK = 1004019,
    SPELL_WAR_MODE = 1004119,
    SPELL_PVE = 9931032
};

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

bool PvPBlocked(Unit const* attacker, Unit const* target)
{
    Player const* attackerPlayer = OwnerPlayer(attacker);
    Player const* targetPlayer = OwnerPlayer(target);
    if (!attackerPlayer || !targetPlayer || attackerPlayer == targetPlayer || Dueling(attackerPlayer, targetPlayer))
        return false;
    return IsPveProtected(attackerPlayer) || IsPveProtected(targetPlayer);
}

void StopPlayerAttacks(Player* player)
{
    if (Unit* victim = player->GetVictim(); victim && PvPBlocked(player, victim))
        player->AttackStop();

    std::vector<Unit*> blocked;
    for (Unit* attacker : player->getAttackers())
        if (PvPBlocked(attacker, player))
            blocked.push_back(attacker);
    for (Unit* attacker : blocked)
        attacker->AttackStop();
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
    if (IsPveProtected(player))
        StopPlayerAttacks(player);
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
        return !PvPBlocked(attacker, target);
    }

    uint32 DealDamage(Unit* attacker, Unit* victim, uint32 damage, DamageEffectType damageType,
        std::optional<uint32>*) override
    {
        return damageType != SELF_DAMAGE && PvPBlocked(attacker, victim) ? 0 : damage;
    }
};

class AscensionPveProtectionSpells final : public AllSpellScript
{
public:
    AscensionPveProtectionSpells()
        : AllSpellScript("AscensionPveProtectionSpells", {ALLSPELLHOOK_ON_SPELL_CHECK_CAST}) { }

    void OnSpellCheckCast(Spell* spell, bool, SpellCastResult& result) override
    {
        Unit* target = AscensionAssistTarget::Of(spell);
        if (result == SPELL_CAST_OK && target && AssistBlocked(spell->GetCaster(), target))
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
