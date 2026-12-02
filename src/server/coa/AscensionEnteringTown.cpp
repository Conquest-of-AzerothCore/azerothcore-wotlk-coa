/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionRulesets.h"
#include "AscensionTerritory.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuras.h"

namespace
{
enum EnteringTownSpells : uint32
{
    SPELL_ENTERING_TOWN = 999119,
    SPELL_CROWS_SPITE = 1005000,
    SPELL_HIGH_RISK = 1004019,
    SPELL_WAR_MODE = 1004119,
    SPELL_CRIMINAL = 9930873,
    SPELL_PVE = 9931032
};

constexpr int32 EnteringTownDurationMs = 5000;

bool InPvPRuleset(Player const* player)
{
    return player->HasAura(SPELL_HIGH_RISK) || (player->HasAura(SPELL_WAR_MODE) && !player->HasAura(SPELL_PVE));
}

bool IsSyncAura(uint32 spellId)
{
    return spellId == SPELL_CRIMINAL || spellId == SPELL_CROWS_SPITE || spellId == SPELL_HIGH_RISK
        || spellId == SPELL_WAR_MODE || spellId == SPELL_PVE;
}

bool InSafeTown(Player const* player)
{
    return InPvPRuleset(player) && !player->HasAura(SPELL_CRIMINAL) && !player->HasAura(SPELL_CROWS_SPITE)
        && !AscensionRulesets::InTeamBattle(player) && AscensionTerritory::InOwnTerritory(player);
}

void Reflag(Player* player)
{
    if (!player->HasPlayerFlag(PLAYER_FLAGS_IN_PVP))
        player->SetPlayerFlag(PLAYER_FLAGS_IN_PVP);
    if (!player->IsPvP() || player->pvpInfo.EndTimer)
        player->UpdatePvP(true, true);
}

void StartEnteringTown(Player* player)
{
    if (Aura* aura = player->AddAura(SPELL_ENTERING_TOWN, player))
    {
        aura->SetMaxDuration(EnteringTownDurationMs);
        aura->SetDuration(EnteringTownDurationMs);
    }
}

void SyncEnteringTown(Player* player)
{
    if (!InSafeTown(player))
    {
        player->RemoveAurasDueToSpell(SPELL_ENTERING_TOWN);
        if (InPvPRuleset(player) && (!player->IsPvP() || !player->HasPlayerFlag(PLAYER_FLAGS_IN_PVP)))
            Reflag(player);
        return;
    }

    if (player->IsPvP() && !player->HasAura(SPELL_ENTERING_TOWN) && !player->GetCombatManager().HasPvPCombat())
        StartEnteringTown(player);
}

void SyncAfterUpdate(Player* player)
{
    ObjectGuid const guid = player->GetGUID();
    player->m_Events.AddEventAtOffset([guid]()
    {
        if (Player* player = ObjectAccessor::FindPlayer(guid); player && player->IsInWorld())
            SyncEnteringTown(player);
    }, 0ms);
}

void LeaveTownFlag(Player* player)
{
    if (!InSafeTown(player) || player->GetCombatManager().HasPvPCombat())
        return;
    player->RemovePlayerFlag(PLAYER_FLAGS_IN_PVP);
    player->UpdatePvP(false);
}

class AscensionEnteringTownUnit final : public UnitScript
{
public:
    AscensionEnteringTownUnit() : UnitScript("AscensionEnteringTownUnit", true,
        {UNITHOOK_ON_DAMAGE, UNITHOOK_ON_AURA_APPLY, UNITHOOK_ON_AURA_REMOVE, UNITHOOK_ON_UNIT_EXIT_COMBAT}) { }

    void OnDamage(Unit* attacker, Unit* victim, uint32& damage) override
    {
        Player* victimPlayer = victim->ToPlayer();
        Player* attackerPlayer = attacker ? attacker->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
        if (!damage || !victimPlayer || !attackerPlayer || attackerPlayer == victimPlayer)
            return;
        if (Aura* aura = victimPlayer->GetAura(SPELL_ENTERING_TOWN))
            aura->RefreshDuration();
    }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        if (Player* player = unit->ToPlayer(); player && IsSyncAura(aura->GetId()))
            SyncAfterUpdate(player);
    }

    void OnAuraRemove(Unit* unit, AuraApplication* aurApp, AuraRemoveMode mode) override
    {
        Player* player = unit->ToPlayer();
        if (!player)
            return;

        uint32 const spellId = aurApp->GetBase()->GetId();
        if (spellId == SPELL_ENTERING_TOWN && mode == AURA_REMOVE_BY_EXPIRE)
            LeaveTownFlag(player);
        else if (IsSyncAura(spellId))
            SyncAfterUpdate(player);
    }

    void OnUnitExitCombat(Unit* unit) override
    {
        if (Player* player = unit->ToPlayer())
            SyncAfterUpdate(player);
    }
};

class AscensionEnteringTownPlayer final : public PlayerScript
{
public:
    AscensionEnteringTownPlayer() : PlayerScript("AscensionEnteringTownPlayer", {PLAYERHOOK_ON_UPDATE_AREA}) { }

    void OnPlayerUpdateArea(Player* player, uint32, uint32) override
    {
        SyncAfterUpdate(player);
    }
};
}

void AddSC_AscensionEnteringTown()
{
    new AscensionEnteringTownUnit();
    new AscensionEnteringTownPlayer();
}
