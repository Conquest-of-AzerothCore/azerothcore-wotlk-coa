/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionAuraController.h"
#include "AscensionRulesetAuras.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuras.h"
#include <mutex>
#include <shared_mutex>
#include <unordered_map>

namespace
{
enum AuraControllerSpells : uint32
{
    SPELL_MERCENARY = 9930874,
    SPELL_PVE = 9931032
};

constexpr uint32 ControllerGuidKey = 0xC0A0F001;

std::shared_mutex StatesLock;
std::unordered_map<ObjectGuid, AscensionAuraController::PlayerState> States;

ObjectGuid ControllerOf(Unit const* unit)
{
    Player const* player = unit ? unit->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
    return player ? player->GetGUID() : ObjectGuid::Empty;
}

bool SameState(AscensionAuraController::PlayerState const& first, AscensionAuraController::PlayerState const& second)
{
    return first.Team == second.Team && first.Pve == second.Pve && first.Mercenary == second.Mercenary
        && first.PveProtected == second.PveProtected;
}

class AscensionAuraControllerUnit final : public UnitScript
{
public:
    AscensionAuraControllerUnit() : UnitScript("AscensionAuraControllerUnit", true, {UNITHOOK_ON_AURA_APPLY}) { }

    void OnAuraApply(Unit*, Aura* aura) override
    {
        if (aura->GetCasterGUID().IsPlayer())
            return;
        if (ObjectGuid const controller = ControllerOf(aura->GetCaster()); !controller.IsEmpty())
            aura->SetScriptValue(ControllerGuidKey, controller.GetRawValue());
    }
};
}

ObjectGuid AscensionAuraController::Source(Aura const* aura, Unit const* caster)
{
    if (caster)
        return ControllerOf(caster);
    if (uint64 const recorded = aura->GetScriptValue(ControllerGuidKey))
        return ObjectGuid(recorded);
    ObjectGuid const casterGuid = aura->GetCasterGUID();
    return casterGuid.IsPlayer() ? casterGuid : ObjectGuid::Empty;
}

std::optional<AscensionAuraController::PlayerState> AscensionAuraController::Current(ObjectGuid const& player)
{
    std::shared_lock lock(StatesLock);
    auto const state = States.find(player);
    if (state == States.end())
        return std::nullopt;
    return state->second;
}

void AscensionAuraController::Publish(Player const* player, bool pveProtected)
{
    PlayerState state;
    state.Team = player->GetTeamId(true);
    state.Pve = player->HasAura(SPELL_PVE);
    state.Mercenary = player->HasAura(SPELL_MERCENARY);
    state.PveProtected = pveProtected;
    {
        std::shared_lock lock(StatesLock);
        auto const known = States.find(player->GetGUID());
        if (known != States.end() && SameState(known->second, state))
            return;
    }
    {
        std::unique_lock lock(StatesLock);
        States[player->GetGUID()] = state;
    }
    AscensionRulesetAuras::Bump();
}

void AddSC_AscensionAuraController()
{
    new AscensionAuraControllerUnit();
}
