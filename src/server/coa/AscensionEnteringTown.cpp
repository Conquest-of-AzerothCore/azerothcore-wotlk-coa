/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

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
constexpr char const* PendingHitKey = "ascension_entering_town_pending_hit";

struct SafeTown final : DataMap::Base
{
    bool Safe = false;
};

struct CurrentTown final : DataMap::Base
{
    uint32 Id = 0;
};

struct PendingHit final : DataMap::Base
{
    bool Armed = false;
    uint32 Health = 0;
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

    EndSafe(player);
    if (arrived || (!player->HasAura(SPELL_ENTERING_TOWN) && !player->GetCombatManager().HasPvPCombat()))
        StartEnteringTown(player);
}

bool InDuelWith(Player const* player, Player const* opponent)
{
    return player->duel && player->duel->Opponent == opponent && player->duel->State == DUEL_STATE_IN_PROGRESS;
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

void FlagGroundEffectCaster(Unit const* target, Aura const* aura)
{
    Unit* caster = aura->GetType() == DYNOBJ_AURA_TYPE ? aura->GetCaster() : nullptr;
    Player* player = caster ? caster->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
    if (player && !player->IsPvP() && InPvPRuleset(player) && target->IsPvP()
        && target->GetCharmerOrOwnerPlayerOrPlayerItself()
        && caster->IsValidAttackTarget(target, aura->GetSpellInfo()))
        player->UpdatePvP(true);
}

class AscensionEnteringTownUnit final : public UnitScript
{
public:
    AscensionEnteringTownUnit() : UnitScript("AscensionEnteringTownUnit", true,
        {UNITHOOK_DEAL_DAMAGE, UNITHOOK_ON_HEALTH_CHANGED, UNITHOOK_ON_AURA_APPLY, UNITHOOK_ON_AURA_REMOVE,
            UNITHOOK_ON_UNIT_EXIT_COMBAT, UNITHOOK_CAN_UNFLAGGED_AREA_SPELL_HIT_PLAYER,
            UNITHOOK_MODIFY_PERIODIC_DAMAGE_AURAS_TICK}) { }

    bool CanUnflaggedAreaSpellHitPlayer(Unit const* attacker, Unit const* target, SpellInfo const*) override
    {
        Player const* player = attacker->GetCharmerOrOwnerPlayerOrPlayerItself();
        return player && InPvPRuleset(player) && target->IsPvP();
    }

    void ModifyPeriodicDamageAurasTick(Unit* target, Unit* attacker, uint32&, SpellInfo const* info) override
    {
        if (!attacker || !info->HasEffect(SPELL_EFFECT_PERSISTENT_AREA_AURA))
            return;
        if (Aura const* aura = target->GetAura(info->Id, attacker->GetGUID()))
            FlagGroundEffectCaster(target, aura);
    }

    uint32 DealDamage(Unit* attacker, Unit* victim, uint32 damage, DamageEffectType damageType,
        std::optional<uint32>*) override
    {
        Player* victimPlayer = victim->ToPlayer();
        if (!victimPlayer || !victimPlayer->HasAura(SPELL_ENTERING_TOWN))
            return damage;
        Player* attackerPlayer = attacker ? attacker->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
        PendingHit* pending = victimPlayer->CustomData.GetDefault<PendingHit>(PendingHitKey);
        pending->Armed = damage && damageType != SELF_DAMAGE && attackerPlayer && attackerPlayer != victimPlayer &&
            !InDuelWith(victimPlayer, attackerPlayer);
        pending->Health = victimPlayer->GetHealth();
        return damage;
    }

    void OnHealthChanged(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        Aura* aura = player ? player->GetAura(SPELL_ENTERING_TOWN) : nullptr;
        if (!aura)
            return;
        PendingHit* pending = player->CustomData.Get<PendingHit>(PendingHitKey);
        if (!pending || !pending->Armed)
            return;
        pending->Armed = false;
        if (player->GetHealth() < pending->Health)
            aura->RefreshDuration();
    }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        FlagGroundEffectCaster(unit, aura);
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
