/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionAssistTarget.h"
#include "AscensionAuraController.h"
#include "AscensionInvalidAttacks.h"
#include "AscensionRulesets.h"
#include "AscensionTerritory.h"
#include "Battlefield.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"

namespace
{
using AscensionTerritory::InEnemyTerritory;

enum PveProtectionSpells : uint32
{
    SPELL_HIGH_RISK = 1004019,
    SPELL_WAR_MODE = 1004119,
    SPELL_MERCENARY = 9930874,
    SPELL_PVE = 9931032
};

bool IsStateAura(uint32 spellId)
{
    return spellId == SPELL_HIGH_RISK || spellId == SPELL_WAR_MODE || spellId == SPELL_MERCENARY
        || spellId == SPELL_PVE;
}

constexpr Milliseconds TeamBattleSettleDelay = 1s;

constexpr char const* PveAssistRefusedMessage =
    "You can't heal or buff War Mode or High-Risk players in the open world while in PvE Mode.";

bool IsPveProtected(Player const* player)
{
    return player->HasAura(SPELL_PVE) && !player->pvpInfo.IsInFFAPvPArea && !InEnemyTerritory(player)
        && !AscensionRulesets::InTeamBattle(player);
}

Player const* OwnerPlayer(Unit const* unit)
{
    return unit ? unit->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
}

bool ControlledByCreature(Player const* player)
{
    return player->IsCharmed() && !player->GetCharmerGUID().IsPlayer();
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
    if (!attackerPlayer || !targetPlayer || attackerPlayer == targetPlayer || Dueling(attackerPlayer, targetPlayer)
        || ControlledByCreature(attackerPlayer) || ControlledByCreature(targetPlayer))
        return false;
    return IsPveProtected(attackerPlayer) || IsPveProtected(targetPlayer);
}

bool SourceProtected(ObjectGuid const& source)
{
    auto const state = AscensionAuraController::Current(source);
    return state && state->PveProtected;
}

bool HostileTickBlocked(AuraApplication const* aurApp, Unit const* caster)
{
    Unit const* target = aurApp->GetTarget();
    if (caster)
        return PvPBlocked(caster, target);

    Player const* targetPlayer = OwnerPlayer(target);
    ObjectGuid const source = AscensionAuraController::Source(aurApp->GetBase(), caster);
    if (!targetPlayer || source.IsEmpty() || source == targetPlayer->GetGUID() || ControlledByCreature(targetPlayer))
        return false;
    return IsPveProtected(targetPlayer) || SourceProtected(source);
}

bool HelpfulTickBlocked(AuraApplication const* aurApp, Unit const* caster)
{
    Unit const* target = aurApp->GetTarget();
    if (caster)
        return AssistBlocked(caster, target);

    Player const* targetPlayer = OwnerPlayer(target);
    ObjectGuid const source = AscensionAuraController::Source(aurApp->GetBase(), caster);
    if (!targetPlayer || source.IsEmpty() || source == targetPlayer->GetGUID())
        return false;
    Map const* map = target->FindMap();
    return map && !map->Instanceable() && SourceProtected(source) && InPvPRuleset(targetPlayer);
}

bool PeriodicTickBlocked(AuraApplication const* aurApp, Unit const* caster)
{
    return aurApp->IsPositive() ? HelpfulTickBlocked(aurApp, caster) : HostileTickBlocked(aurApp, caster);
}

bool HostileSpellBlocked(Spell const* spell)
{
    Unit* caster = spell->GetCaster();
    Unit* target = spell->m_targets.GetUnitTarget();
    return target && target != caster && !spell->GetSpellInfo()->HasEffect(SPELL_EFFECT_DUEL)
        && !caster->IsFriendlyTo(target) && PvPBlocked(caster, target);
}

void SyncTerritoryPvP(Player* player)
{
    AscensionAuraController::Publish(player, IsPveProtected(player));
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
    if (IsPveProtected(player) && !ControlledByCreature(player))
        AscensionInvalidAttacks::Stop(player);
}

void SyncTerritoryPvPAfterUpdate(Player* player, Milliseconds delay = 0ms)
{
    ObjectGuid const guid = player->GetGUID();
    player->m_Events.AddEventAtOffset([guid]()
    {
        if (Player* player = ObjectAccessor::FindPlayer(guid); player && player->IsInWorld())
            SyncTerritoryPvP(player);
    }, delay);
}

class AscensionPveProtectionUnit final : public UnitScript
{
public:
    AscensionPveProtectionUnit() : UnitScript("AscensionPveProtectionUnit", true,
        {UNITHOOK_CAN_UNIT_ATTACK, UNITHOOK_CAN_UNIT_ASSIST, UNITHOOK_CAN_AURA_EFFECT_PERIODIC_TICK,
            UNITHOOK_ON_AURA_APPLY, UNITHOOK_ON_AURA_REMOVE, UNITHOOK_DEAL_DAMAGE}) { }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        if (Player* player = unit->ToPlayer(); player && IsStateAura(aura->GetId()))
            SyncTerritoryPvPAfterUpdate(player);
    }

    void OnAuraRemove(Unit* unit, AuraApplication* aurApp, AuraRemoveMode) override
    {
        if (Player* player = unit->ToPlayer(); player && IsStateAura(aurApp->GetBase()->GetId()))
            SyncTerritoryPvPAfterUpdate(player);
    }

    bool CanUnitAssist(Unit const* assister, Unit const* target, SpellInfo const*) override
    {
        return !AssistBlocked(assister, target);
    }

    bool CanUnitAttack(Unit const* attacker, Unit const* target, SpellInfo const*) override
    {
        return !PvPBlocked(attacker, target);
    }

    bool CanAuraEffectPeriodicTick(AuraEffect const*, AuraApplication const* aurApp, Unit const* caster) override
    {
        return !PeriodicTickBlocked(aurApp, caster);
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
        if (result != SPELL_CAST_OK)
            return;
        if (HostileSpellBlocked(spell))
            result = SPELL_FAILED_BAD_TARGETS;
        else if (Unit* target = AscensionAssistTarget::Of(spell); target && AssistBlocked(spell->GetCaster(), target))
            AscensionAssistTarget::Refuse(spell, result, PveAssistRefusedMessage);
    }
};

class AscensionPveProtectionBattlefield final : public BattlefieldScript
{
public:
    AscensionPveProtectionBattlefield() : BattlefieldScript("AscensionPveProtectionBattlefield",
        {BATTLEFIELDHOOK_ON_PLAYER_JOIN_WAR, BATTLEFIELDHOOK_ON_PLAYER_LEAVE_WAR, BATTLEFIELDHOOK_ON_WAR_END}) { }

    void OnBattlefieldPlayerJoinWar(Battlefield*, Player* player) override
    {
        SyncTerritoryPvPAfterUpdate(player, TeamBattleSettleDelay);
    }

    void OnBattlefieldPlayerLeaveWar(Battlefield*, Player* player) override
    {
        SyncTerritoryPvPAfterUpdate(player, TeamBattleSettleDelay);
    }

    void OnBattlefieldWarEnd(Battlefield* battlefield, bool) override
    {
        for (TeamId team : {TEAM_ALLIANCE, TEAM_HORDE})
            for (ObjectGuid const& guid : battlefield->GetPlayersInWarSet(team))
                if (Player* player = ObjectAccessor::FindPlayer(guid))
                    SyncTerritoryPvPAfterUpdate(player, TeamBattleSettleDelay);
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
    new AscensionPveProtectionBattlefield();
}
