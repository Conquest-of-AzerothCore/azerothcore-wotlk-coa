/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionAuraController.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuras.h"

namespace
{
enum AuraControllerSpells : uint32
{
    SPELL_MERCENARY = 9930874,
    SPELL_PVE = 9931032
};

enum AuraControllerKeys : uint32
{
    ControllerGuidKey = 0xC0A0F001,
    ControllerStateKey = 0xC0A0F002
};

enum ControllerState : uint64
{
    STATE_RECORDED = 0x1,
    STATE_PVE = 0x2,
    STATE_MERCENARY = 0x4,
    STATE_HORDE = 0x8
};

void Record(Aura* aura)
{
    Unit* caster = aura->GetCaster();
    Player* player = caster ? caster->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
    if (!player)
        return;

    uint64 state = STATE_RECORDED;
    if (player->HasAura(SPELL_PVE))
        state |= STATE_PVE;
    if (player->HasAura(SPELL_MERCENARY))
        state |= STATE_MERCENARY;
    if (player->GetTeamId(true) == TEAM_HORDE)
        state |= STATE_HORDE;
    aura->SetScriptValue(ControllerGuidKey, player->GetGUID().GetRawValue());
    aura->SetScriptValue(ControllerStateKey, state);
}

class AscensionAuraControllerUnit final : public UnitScript
{
public:
    AscensionAuraControllerUnit() : UnitScript("AscensionAuraControllerUnit", true, {UNITHOOK_ON_AURA_APPLY}) { }

    void OnAuraApply(Unit*, Aura* aura) override
    {
        Record(aura);
    }
};
}

std::optional<AscensionAuraController::Controller> AscensionAuraController::Recorded(Aura const* aura)
{
    uint64 const state = aura->GetScriptValue(ControllerStateKey);
    if (!(state & STATE_RECORDED))
        return std::nullopt;

    Controller controller;
    controller.Guid = ObjectGuid(aura->GetScriptValue(ControllerGuidKey));
    controller.Team = state & STATE_HORDE ? TEAM_HORDE : TEAM_ALLIANCE;
    controller.Pve = state & STATE_PVE;
    controller.Mercenary = state & STATE_MERCENARY;
    return controller;
}

void AddSC_AscensionAuraController()
{
    new AscensionAuraControllerUnit();
}
