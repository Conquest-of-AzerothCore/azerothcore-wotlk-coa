/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionMercenary.h"
#include "AscensionAssistTarget.h"
#include "AscensionRulesets.h"
#include "Battlefield.h"
#include "DBCStores.h"
#include "DataMap.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "WorldSession.h"
#include <unordered_set>

namespace
{
enum MercenarySpells : uint32
{
    SPELL_HIGH_RISK = 1004019,
    SPELL_WAR_MODE = 1004119,
    SPELL_PVE = 9931032,
    SPELL_MERCENARY = 9930874,
    SPELL_CRIMINAL = 9930873,
    SPELL_FOR_THE_HORDE = 101100,
    SPELL_FOR_THE_ALLIANCE = 101101
};

constexpr uint8 MERCENARY_MIN_LEVEL = 20;
constexpr uint32 MERCENARY_FACTION_TEMPLATE = 1163;
constexpr Milliseconds TEAM_BATTLE_RECHECK_DELAY = 1s;
constexpr char const* MercenaryAssistRefusedMessage = "Mercenaries can only be healed or buffed by other Mercenaries.";
thread_local Player const* standingDown = nullptr;

bool IsPvPRuleset(Unit const* unit)
{
    return unit->HasAura(SPELL_HIGH_RISK) || (unit->HasAura(SPELL_WAR_MODE) && !unit->HasAura(SPELL_PVE));
}

using AscensionRulesets::InTeamBattle;

bool InDungeon(Player const* player)
{
    Map const* map = player->FindMap();
    return map && map->Instanceable() && !map->IsBattlegroundOrArena();
}

bool StandsDown(Player const* player)
{
    return InTeamBattle(player) || InDungeon(player);
}

bool ActiveMercenary(Player const* player)
{
    return player->HasAura(SPELL_MERCENARY) && !StandsDown(player);
}

class spell_ascension_mercenary : public SpellScript
{
    PrepareSpellScript(spell_ascension_mercenary);

    bool Load() override { return GetCaster()->ToPlayer() != nullptr; }

    SpellCastResult CheckCast()
    {
        Player* player = GetCaster()->ToPlayer();
        if (!player || player->GetLevel() < MERCENARY_MIN_LEVEL)
            return SPELL_FAILED_LEVEL_REQUIREMENT;

        return IsPvPRuleset(player) && !StandsDown(player) ? SPELL_CAST_OK : SPELL_FAILED_NOT_HERE;
    }

    void Register() override { OnCheckCast += SpellCheckCastFn(spell_ascension_mercenary::CheckCast); }
};

void SetMercenaryFaction(Player* player, uint32 factionTemplate)
{
    player->SetFaction(factionTemplate);
    for (Unit* controlled : player->m_Controlled)
        if (controlled->GetOwnerGUID() == player->GetGUID())
            controlled->SetFaction(factionTemplate);
}

uint32 RaceFaction(Player const* player)
{
    ChrRacesEntry const* race = sChrRacesStore.LookupEntry(player->getRace(true));
    return race ? race->FactionID : 0;
}

ReputationRank RaceReactionTo(Player const* player, Unit const* target)
{
    FactionTemplateEntry const* own = sFactionTemplateStore.LookupEntry(RaceFaction(player));
    FactionTemplateEntry const* other = target->GetFactionTemplateEntry();
    if (!own || !other)
        return REP_NEUTRAL;
    if (FactionEntry const* faction = sFactionStore.LookupEntry(other->faction))
        if (faction->CanHaveReputation())
            return player->GetReputationRank(faction->ID);
    if (own->IsFriendlyTo(*other))
        return REP_FRIENDLY;
    if (own->IsHostileTo(*other))
        return REP_HOSTILE;
    return REP_NEUTRAL;
}

bool InMercenaryWar(Player const* player)
{
    return ActiveMercenary(player) || IsPvPRuleset(player);
}

constexpr char const* RetaliationKey = "ascension_mercenary_retaliation";

struct Retaliation final : DataMap::Base
{
    std::unordered_set<ObjectGuid> Mercenaries;
};

bool GroupedWithMercenaryViewer(Player const* player, Player const* viewer)
{
    return player && viewer && player != viewer && ActiveMercenary(viewer) && player->IsInRaidWith(viewer);
}

bool ShowsHostileTo(Player const* player, Player const* viewer)
{
    if (!player || !viewer || player == viewer || ActiveMercenary(player) || !IsPvPRuleset(player) ||
        !ActiveMercenary(viewer))
        return false;
    Retaliation const* state = player->CustomData.Get<Retaliation>(RetaliationKey);
    return state && state->Mercenaries.contains(viewer->GetGUID());
}

void ResendFaction(Player* player)
{
    player->ForceValuesUpdateAtIndex(UNIT_FIELD_FACTIONTEMPLATE);
    for (Unit* controlled : player->m_Controlled)
        if (controlled->GetOwnerGUID() == player->GetGUID())
            controlled->ForceValuesUpdateAtIndex(UNIT_FIELD_FACTIONTEMPLATE);
}

void ExposeToMercenary(Unit* attacker, Unit* victim)
{
    Player* player = attacker ? attacker->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
    Player* mercenary = victim ? victim->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
    if (!player || !mercenary || player == mercenary || !ActiveMercenary(mercenary) || ActiveMercenary(player) ||
        !IsPvPRuleset(player) || !player->IsInCombat())
        return;

    if (player->CustomData.GetDefault<Retaliation>(RetaliationKey)->Mercenaries.insert(mercenary->GetGUID()).second)
        ResendFaction(player);
}

bool ShowsFreeForAllTo(Player const* player, Player const* viewer)
{
    if (!player || !viewer || player->HasAura(SPELL_MERCENARY) || !IsPvPRuleset(player) || !player->Unit::IsPvP() ||
        player->IsGameMaster() || InTeamBattle(player) || player->IsInSanctuary() || viewer->IsInSanctuary())
        return false;
    return ActiveMercenary(viewer);
}

bool SeesOwnFreeForAll(Unit const* unit, Player const* viewer)
{
    return unit == viewer && ActiveMercenary(viewer) && !viewer->IsGameMaster() && !viewer->IsInSanctuary();
}

void RefreshRulesetPlayersFor(Player* mercenary)
{
    if (Map* map = mercenary->FindMap())
        map->DoForAllPlayers([mercenary](Player* player)
        {
            if (player != mercenary && IsPvPRuleset(player))
                player->ForceValuesUpdateAtIndex(UNIT_FIELD_BYTES_2);
        });
}

void ResendMercenariesTo(Player* viewer)
{
    if (!viewer->IsInWorld())
        return;

    if (Map* map = viewer->FindMap())
        map->DoForAllPlayers([viewer](Player* mercenary)
        {
            if (mercenary == viewer || !ActiveMercenary(mercenary))
                return;
            ResendFaction(mercenary);
            mercenary->ForceValuesUpdateAtIndex(UNIT_FIELD_BYTES_2);
        });
}

void SetMercenaryFreeForAll(Player* player)
{
    if (player->pvpInfo.IsInNoPvPArea || player->IsGameMaster() || player->IsFFAPvP())
        return;

    player->SetByteFlag(UNIT_FIELD_BYTES_2, 1, UNIT_BYTE2_FLAG_FFA_PVP);
    for (Unit* controlled : player->m_Controlled)
        if (controlled->GetOwnerGUID() == player->GetGUID())
            controlled->SetByteFlag(UNIT_FIELD_BYTES_2, 1, UNIT_BYTE2_FLAG_FFA_PVP);
}

void TakeUpMercenaryState(Player* player)
{
    SetMercenaryFaction(player, MERCENARY_FACTION_TEMPLATE);
    SetMercenaryFreeForAll(player);
    player->ForceValuesUpdateAtIndex(UNIT_FIELD_BYTES_2);
    RefreshRulesetPlayersFor(player);
    ResendMercenariesTo(player);
}

void ReleaseMercenaryFaction(Player* player)
{
    if (player->GetFaction() != MERCENARY_FACTION_TEMPLATE)
        return;

    player->SetFactionForRace(player->getRace());
    if (player->GetFaction() == MERCENARY_FACTION_TEMPLATE)
        if (ChrRacesEntry const* race =
                sChrRacesStore.LookupEntry(player->GetTeamId() == TEAM_ALLIANCE ? RACE_HUMAN : RACE_ORC))
            player->SetFaction(race->FactionID);
    SetMercenaryFaction(player, player->GetFaction());
}

void StandDown(Player* player)
{
    ReleaseMercenaryFaction(player);
    standingDown = player;
    player->UpdateFFAPvPState(true);
    standingDown = nullptr;
    player->ForceValuesUpdateAtIndex(UNIT_FIELD_FACTIONTEMPLATE);
    for (Unit* controlled : player->m_Controlled)
        if (controlled->GetOwnerGUID() == player->GetGUID())
            controlled->ForceValuesUpdateAtIndex(UNIT_FIELD_FACTIONTEMPLATE);
    RefreshRulesetPlayersFor(player);
    ResendMercenariesTo(player);
}

void SyncMercenaryState(Player* player)
{
    if (!player->HasAura(SPELL_MERCENARY))
        return;
    if (StandsDown(player))
        StandDown(player);
    else
        TakeUpMercenaryState(player);
}

void RecheckAfterTeamBattleChange(Player* player)
{
    if (player->GetSession()->PlayerLogout())
        return;

    ObjectGuid const guid = player->GetGUID();
    player->m_Events.AddEventAtOffset([guid]()
    {
        Player* player = ObjectAccessor::FindPlayer(guid);
        if (player && player->IsInWorld())
            SyncMercenaryState(player);
    }, TEAM_BATTLE_RECHECK_DELAY);
}

void RestoreFreeForAllOnceAreaSettles(Player* player)
{
    ObjectGuid const guid = player->GetGUID();
    bool const wasInSanctuary = player->IsInSanctuary();
    player->m_Events.AddEventAtOffset([guid, wasInSanctuary]()
    {
        Player* player = ObjectAccessor::FindPlayer(guid);
        if (!player || !player->IsInWorld() || !ActiveMercenary(player))
            return;
        if (player->pvpInfo.IsInNoPvPArea)
            player->UpdateFFAPvPState();
        else
            SetMercenaryFreeForAll(player);
        if (player->IsInSanctuary() != wasInSanctuary)
            RefreshRulesetPlayersFor(player);
    }, 0ms);
}

void ResendFreeForAllOnceNoPvPAreaChanges(Player* player)
{
    ObjectGuid const guid = player->GetGUID();
    bool const wasInNoPvPArea = player->pvpInfo.IsInNoPvPArea;
    player->m_Events.AddEventAtOffset([guid, wasInNoPvPArea]()
    {
        Player* player = ObjectAccessor::FindPlayer(guid);
        if (player && player->IsInWorld() && player->pvpInfo.IsInNoPvPArea != wasInNoPvPArea &&
            IsPvPRuleset(player) && !player->HasAura(SPELL_MERCENARY))
            player->ForceValuesUpdateAtIndex(UNIT_FIELD_BYTES_2);
    }, 0ms);
}

class spell_ascension_mercenary_aura : public AuraScript
{
    PrepareAuraScript(spell_ascension_mercenary_aura);

    void HandleApply(AuraEffect const*, AuraEffectHandleModes)
    {
        if (Player* player = GetTarget()->ToPlayer(); player && !StandsDown(player))
            TakeUpMercenaryState(player);
    }

    void HandleRemove(AuraEffect const*, AuraEffectHandleModes)
    {
        if (Player* player = GetTarget()->ToPlayer())
        {
            ReleaseMercenaryFaction(player);
            player->UpdateFFAPvPState(true);
            RefreshRulesetPlayersFor(player);
            ResendMercenariesTo(player);
        }
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_ascension_mercenary_aura::HandleApply, EFFECT_0,
                                              SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_ascension_mercenary_aura::HandleRemove, EFFECT_0,
                                                SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

class spell_ascension_mercenary_loyalty : public SpellScript
{
    PrepareSpellScript(spell_ascension_mercenary_loyalty);

    bool Load() override { return GetCaster()->ToPlayer() != nullptr; }

    SpellCastResult CheckCast()
    {
        Player* player = GetCaster()->ToPlayer();
        if (!player)
            return SPELL_FAILED_NOT_HERE;
        if (player->HasAura(SPELL_CRIMINAL))
            return SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
        return player->HasPlayerFlag(PLAYER_FLAGS_RESTING) ? SPELL_CAST_OK : SPELL_FAILED_NOT_HERE;
    }

    void RemoveMercenary(SpellEffIndex)
    {
        GetCaster()->RemoveAurasDueToSpell(SPELL_MERCENARY);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_ascension_mercenary_loyalty::CheckCast);
        OnEffectHitTarget += SpellEffectFn(spell_ascension_mercenary_loyalty::RemoveMercenary, EFFECT_0,
                                           SPELL_EFFECT_APPLY_AURA);
    }
};

class ascension_mercenary_reaction : public UnitScript
{
public:
    ascension_mercenary_reaction() : UnitScript("ascension_mercenary_reaction", true, {UNITHOOK_IF_NORMAL_REACTION}) { }

    bool IfNormalReaction(Unit const* unit, Unit const* target, ReputationRank& reaction) override
    {
        if (!unit || !target)
            return true;

        Player const* first = unit->GetCharmerOrOwnerPlayerOrPlayerItself();
        Player const* second = target->GetCharmerOrOwnerPlayerOrPlayerItself();
        if (first && !second && ActiveMercenary(first))
        {
            reaction = RaceReactionTo(first, target);
            return false;
        }
        if (second && !first && ActiveMercenary(second))
        {
            reaction = RaceReactionTo(second, unit);
            return false;
        }
        if (!first || !second || first == second)
            return true;

        bool const firstMercenary = ActiveMercenary(first);
        bool const secondMercenary = ActiveMercenary(second);
        if (!firstMercenary && !secondMercenary)
            return true;

        if ((firstMercenary && InMercenaryWar(second)) || (secondMercenary && InMercenaryWar(first)))
            reaction = REP_HOSTILE;
        else
            reaction = firstMercenary ? RaceReactionTo(first, target) : RaceReactionTo(second, unit);
        return false;
    }
};

class ascension_mercenary_view : public UnitScript
{
public:
    ascension_mercenary_view() : UnitScript("ascension_mercenary_view", true, {UNITHOOK_ON_PATCH_VALUES_UPDATE}) { }

    void OnPatchValuesUpdate(Unit const* unit, ByteBuffer& data, BuildValuesCachePosPointers& pos, Player* target) override
    {
        if (!unit || !target)
            return;

        Player const* owner = unit->GetCharmerOrOwnerPlayerOrPlayerItself();
        bool const allied = GroupedWithMercenaryViewer(owner, target);
        if (pos.UnitFieldFactionTemplatePos >= 0)
        {
            if (allied)
                data.put(pos.UnitFieldFactionTemplatePos, RaceFaction(target));
            else if (owner && ActiveMercenary(owner) && (owner == target || !InMercenaryWar(target)))
                data.put(pos.UnitFieldFactionTemplatePos, RaceFaction(owner));
            else if (ShowsHostileTo(owner, target))
                data.put(pos.UnitFieldFactionTemplatePos, MERCENARY_FACTION_TEMPLATE);
        }
        if (pos.UnitFieldBytes2Pos < 0)
            return;
        uint32 const bytes = data.read<uint32>(pos.UnitFieldBytes2Pos);
        uint32 const freeForAll = uint32(UNIT_BYTE2_FLAG_FFA_PVP) << 8;
        if (allied)
            data.put(pos.UnitFieldBytes2Pos, bytes & ~freeForAll);
        else if (ShowsFreeForAllTo(unit->ToPlayer(), target) || SeesOwnFreeForAll(unit, target))
            data.put(pos.UnitFieldBytes2Pos, bytes | freeForAll);
    }
};

class ascension_mercenary_retaliation : public UnitScript
{
public:
    ascension_mercenary_retaliation()
        : UnitScript("ascension_mercenary_retaliation", true,
                     {UNITHOOK_ON_DAMAGE, UNITHOOK_ON_AURA_APPLY, UNITHOOK_ON_UNIT_EXIT_COMBAT}) { }

    void OnDamage(Unit* attacker, Unit* victim, uint32&) override { ExposeToMercenary(attacker, victim); }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        if (!aura->GetSpellInfo()->IsPositive())
            ExposeToMercenary(aura->GetCaster(), unit);
    }

    void OnUnitExitCombat(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        Retaliation* state = player ? player->CustomData.Get<Retaliation>(RetaliationKey) : nullptr;
        if (!state || state->Mercenaries.empty())
            return;
        state->Mercenaries.clear();
        ResendFaction(player);
    }
};

class ascension_mercenary_assist : public AllSpellScript
{
public:
    ascension_mercenary_assist() : AllSpellScript("ascension_mercenary_assist", {ALLSPELLHOOK_ON_SPELL_CHECK_CAST}) { }

    void OnSpellCheckCast(Spell* spell, bool, SpellCastResult& result) override
    {
        if (result != SPELL_CAST_OK)
            return;
        Unit* caster = spell->GetCaster();
        Unit* target = AscensionAssistTarget::Of(spell);
        Player const* casterPlayer = caster->GetAffectingPlayer();
        Player const* targetPlayer = target ? target->GetAffectingPlayer() : nullptr;
        if (!casterPlayer || !targetPlayer || casterPlayer == targetPlayer || !ActiveMercenary(targetPlayer) ||
            ActiveMercenary(casterPlayer) || !target->IsFFAPvP() || caster->IsFFAPvP())
            return;
        AscensionAssistTarget::Refuse(spell, result, MercenaryAssistRefusedMessage);
    }
};

class ascension_mercenary_player : public PlayerScript
{
public:
    ascension_mercenary_player()
        : PlayerScript("ascension_mercenary_player", {PLAYERHOOK_ON_LOGIN, PLAYERHOOK_ON_LEVEL_CHANGED,
                                                      PLAYERHOOK_ON_FFA_PVP_STATE_UPDATE, PLAYERHOOK_ON_MAP_CHANGED,
                                                      PLAYERHOOK_ON_UPDATE_AREA})
    {
    }

    void OnPlayerUpdateArea(Player* player, uint32, uint32) override
    {
        if (player->HasAura(SPELL_MERCENARY))
            RestoreFreeForAllOnceAreaSettles(player);
        else if (IsPvPRuleset(player))
            ResendFreeForAllOnceNoPvPAreaChanges(player);
    }

    void OnPlayerLogin(Player* player) override { LearnSpells(player); }

    void OnPlayerLevelChanged(Player* player, uint8) override { LearnSpells(player); }

    void OnPlayerMapChanged(Player* player) override { SyncMercenaryState(player); }

    void OnPlayerFfaPvpStateUpdate(Player* player, bool result) override
    {
        if (!result && player && player != standingDown && ActiveMercenary(player))
            SetMercenaryFreeForAll(player);
    }

private:
    static void LearnSpells(Player* player)
    {
        if (!player || player->GetLevel() < MERCENARY_MIN_LEVEL)
            return;

        uint32 const loyalty = player->GetTeamId() == TEAM_ALLIANCE ? SPELL_FOR_THE_ALLIANCE : SPELL_FOR_THE_HORDE;
        for (uint32 id : {uint32(SPELL_MERCENARY), loyalty})
            if (!player->HasSpell(id))
                player->learnSpell(id, false);
    }
};

class ascension_mercenary_battlefield : public BattlefieldScript
{
public:
    ascension_mercenary_battlefield()
        : BattlefieldScript("ascension_mercenary_battlefield", {BATTLEFIELDHOOK_ON_PLAYER_JOIN_WAR,
                                                                BATTLEFIELDHOOK_ON_PLAYER_LEAVE_WAR,
                                                                BATTLEFIELDHOOK_ON_WAR_END}) { }

    void OnBattlefieldPlayerJoinWar(Battlefield*, Player* player) override
    {
        if (player->HasAura(SPELL_MERCENARY))
            StandDown(player);
        RecheckAfterTeamBattleChange(player);
    }

    void OnBattlefieldPlayerLeaveWar(Battlefield*, Player* player) override { RecheckAfterTeamBattleChange(player); }

    void OnBattlefieldWarEnd(Battlefield* battlefield, bool) override
    {
        for (TeamId team : {TEAM_ALLIANCE, TEAM_HORDE})
            for (ObjectGuid const& guid : battlefield->GetPlayersInWarSet(team))
                if (Player* player = ObjectAccessor::FindPlayer(guid))
                    RecheckAfterTeamBattleChange(player);
    }
};

class ascension_mercenary_arena_metadata : public GlobalScript
{
public:
    ascension_mercenary_arena_metadata()
        : GlobalScript("ascension_mercenary_arena_metadata", {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR}) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (info->Id == SPELL_MERCENARY)
            info->AttributesEx4 |= SPELL_ATTR4_ALLOW_ENETRING_ARENA;
    }
};
}

bool AscensionMercenary::Active(Player const* player)
{
    return ActiveMercenary(player);
}

void AscensionMercenary::RefreshFreeForAll(Player* player)
{
    if (ActiveMercenary(player))
        SetMercenaryFreeForAll(player);
}

bool AscensionMercenary::StruckFirst(Player const* attacker, Player const* mercenary)
{
    Retaliation const* state = attacker->CustomData.Get<Retaliation>(RetaliationKey);
    return state && state->Mercenaries.contains(mercenary->GetGUID());
}

void AddSC_AscensionMercenary()
{
    RegisterSpellAndAuraScriptPair(spell_ascension_mercenary, spell_ascension_mercenary_aura);
    RegisterSpellScript(spell_ascension_mercenary_loyalty);
    new ascension_mercenary_reaction();
    new ascension_mercenary_view();
    new ascension_mercenary_retaliation();
    new ascension_mercenary_assist();
    new ascension_mercenary_player();
    new ascension_mercenary_battlefield();
    new ascension_mercenary_arena_metadata();
}
