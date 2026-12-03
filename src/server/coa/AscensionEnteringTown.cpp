/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionAuraController.h"
#include "AscensionInvalidAttacks.h"
#include "AscensionMercenary.h"
#include "AscensionRulesets.h"
#include "AscensionTerritory.h"
#include "Chat.h"
#include "DBCStores.h"
#include "DataMap.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuras.h"
#include "SpellInfo.h"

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
constexpr char const* PvPToggledOffMessage = "PvP combat toggled off";
constexpr char const* SafeTownKey = "ascension_entering_town_safe";
constexpr char const* CurrentTownKey = "ascension_entering_town_current";

struct SafeTown final : DataMap::Base
{
    bool Safe = false;
};

struct CurrentTown final : DataMap::Base
{
    uint32 Id = 0;
};

bool InPvPRuleset(Player const* player)
{
    return player->HasAura(SPELL_HIGH_RISK) || (player->HasAura(SPELL_WAR_MODE) && !player->HasAura(SPELL_PVE));
}

bool IsSyncAura(uint32 spellId)
{
    return spellId == SPELL_CRIMINAL || spellId == SPELL_CROWS_SPITE || spellId == SPELL_HIGH_RISK
        || spellId == SPELL_WAR_MODE || spellId == SPELL_PVE;
}

bool EligibleForEnteringTown(Player const* player)
{
    return InPvPRuleset(player) && !player->HasAura(SPELL_CRIMINAL) && !player->HasAura(SPELL_CROWS_SPITE)
        && !AscensionRulesets::InTeamBattle(player) && AscensionTerritory::InSafeTown(player);
}

bool NaturalNoPvPArea(Player const* player)
{
    AreaTableEntry const* area = sAreaTableStore.LookupEntry(player->GetAreaId());
    AreaTableEntry const* zone = sAreaTableStore.LookupEntry(player->GetZoneId());
    return (area && area->IsSanctuary()) || (zone && (zone->flags & AREA_FLAG_CAPITAL));
}

void MakeSafe(Player* player)
{
    player->CustomData.GetDefault<SafeTown>(SafeTownKey)->Safe = true;
    player->RemovePlayerFlag(PLAYER_FLAGS_IN_PVP);
    player->UpdatePvP(false);
    player->pvpInfo.IsInNoPvPArea = true;
    player->UpdateFFAPvPState();
    player->ForceValuesUpdateAtIndex(UNIT_FIELD_BYTES_2);
    AscensionInvalidAttacks::Stop(player);
    ChatHandler(player->GetSession()).SendNotification(PvPToggledOffMessage);
}

void EndSafe(Player* player)
{
    SafeTown* state = player->CustomData.Get<SafeTown>(SafeTownKey);
    if (!state || !state->Safe)
        return;
    state->Safe = false;
    player->pvpInfo.IsInNoPvPArea = NaturalNoPvPArea(player);
    AscensionMercenary::RefreshFreeForAll(player);
    player->ForceValuesUpdateAtIndex(UNIT_FIELD_BYTES_2);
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
    Aura* aura = player->GetAura(SPELL_ENTERING_TOWN);
    if (!aura)
        aura = player->AddAura(SPELL_ENTERING_TOWN, player);
    if (aura)
    {
        aura->SetMaxDuration(EnteringTownDurationMs);
        aura->SetDuration(EnteringTownDurationMs);
    }
}

void KeepSafe(Player* player)
{
    SafeTown const* state = player->CustomData.Get<SafeTown>(SafeTownKey);
    if (!state || !state->Safe || player->pvpInfo.IsInNoPvPArea)
        return;
    player->pvpInfo.IsInNoPvPArea = true;
    player->UpdateFFAPvPState();
    player->ForceValuesUpdateAtIndex(UNIT_FIELD_BYTES_2);
}

uint32 TownId(Player const* player)
{
    AreaTableEntry const* zone = sAreaTableStore.LookupEntry(player->GetZoneId());
    return zone && (zone->flags & AREA_FLAG_CAPITAL) ? player->GetZoneId() : player->GetAreaId();
}

bool Arrived(Player* player)
{
    CurrentTown* current = player->CustomData.GetDefault<CurrentTown>(CurrentTownKey);
    uint32 const town = TownId(player);
    bool const arrived = current->Id != town;
    current->Id = town;
    return arrived;
}

bool InSanctuary(Player const* player)
{
    AreaTableEntry const* area = sAreaTableStore.LookupEntry(player->GetAreaId());
    return area && area->IsSanctuary();
}

void SyncEnteringTown(Player* player)
{
    bool const arrived = Arrived(player);
    if (InSanctuary(player))
    {
        EndSafe(player);
        player->RemoveAurasDueToSpell(SPELL_ENTERING_TOWN);
        return;
    }

    if (!EligibleForEnteringTown(player))
    {
        EndSafe(player);
        player->RemoveAurasDueToSpell(SPELL_ENTERING_TOWN);
        if (InPvPRuleset(player) && (!player->IsPvP() || !player->HasPlayerFlag(PLAYER_FLAGS_IN_PVP)))
            Reflag(player);
        return;
    }

    if (!player->IsPvP())
    {
        KeepSafe(player);
        return;
    }

    if (arrived || (!player->HasAura(SPELL_ENTERING_TOWN) && !player->GetCombatManager().HasPvPCombat()))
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
    if (EligibleForEnteringTown(player) && !InSanctuary(player))
        MakeSafe(player);
}

constexpr char const* TickSourceKey = "ascension_entering_town_tick_source";

struct TickSource final : DataMap::Base
{
    ObjectGuid Guid;
};

class AscensionEnteringTownUnit final : public UnitScript
{
public:
    AscensionEnteringTownUnit() : UnitScript("AscensionEnteringTownUnit", true,
        {UNITHOOK_ON_DAMAGE, UNITHOOK_ON_PERIODIC_DAMAGE_RESULT, UNITHOOK_CAN_AURA_EFFECT_PERIODIC_TICK,
            UNITHOOK_ON_AURA_APPLY, UNITHOOK_ON_AURA_REMOVE, UNITHOOK_ON_UNIT_EXIT_COMBAT}) { }

    void OnDamage(Unit* attacker, Unit* victim, uint32& damage) override
    {
        Player* victimPlayer = victim->ToPlayer();
        Player* attackerPlayer = attacker ? attacker->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
        if (!damage || !victimPlayer || !attackerPlayer || attackerPlayer == victimPlayer)
            return;
        if (Aura* aura = victimPlayer->GetAura(SPELL_ENTERING_TOWN))
            aura->RefreshDuration();
    }

    void OnPeriodicDamageResult(Unit* target, Unit* attacker, uint32 damage, SpellInfo const* spellInfo) override
    {
        Player* victim = target->ToPlayer();
        if (attacker || !damage || !victim || !spellInfo)
            return;
        TickSource const* source = victim->CustomData.Get<TickSource>(TickSourceKey);
        Aura* enteringTown = victim->GetAura(SPELL_ENTERING_TOWN);
        if (enteringTown && source && !source->Guid.IsEmpty() && source->Guid != victim->GetGUID())
            enteringTown->RefreshDuration();
    }

    bool CanAuraEffectPeriodicTick(AuraEffect const*, AuraApplication const* aurApp, Unit const* caster) override
    {
        if (Player* victim = aurApp->GetTarget()->ToPlayer(); victim && victim->HasAura(SPELL_ENTERING_TOWN))
            victim->CustomData.GetDefault<TickSource>(TickSourceKey)->Guid =
                aurApp->IsPositive() ? ObjectGuid::Empty : AscensionAuraController::Source(aurApp->GetBase(), caster);
        return true;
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
    AscensionEnteringTownPlayer() : PlayerScript("AscensionEnteringTownPlayer",
        {PLAYERHOOK_ON_UPDATE_AREA, PLAYERHOOK_ON_PLAYER_PVP_FLAG_CHANGE}) { }

    void OnPlayerUpdateArea(Player* player, uint32, uint32) override
    {
        SyncAfterUpdate(player);
    }

    void OnPlayerPVPFlagChange(Player* player, bool state) override
    {
        if (state)
            SyncAfterUpdate(player);
    }
};
}

void AddSC_AscensionEnteringTown()
{
    new AscensionEnteringTownUnit();
    new AscensionEnteringTownPlayer();
}
