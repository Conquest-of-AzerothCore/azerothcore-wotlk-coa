/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AllGameObjectScript.h"
#include "AscensionRulesets.h"
#include "Chat.h"
#include "GameObject.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuras.h"

namespace
{
using AscensionRulesets::Ruleset;

enum SilithystSpells : uint32
{
    SPELL_SILITHYST = 29519,
    SPELL_PVE = 9931032
};

enum SilithystObjects : uint32
{
    GO_SILITHYST_MOUND = 181597,
    GO_SILITHYST_GEYSER = 181598
};

constexpr char const* CollectRefusedMessage = "Only War Mode and High-Risk players can collect Silithyst.";
constexpr char const* DroppedMessage = "You dropped the Silithyst: carrying it requires War Mode or High-Risk.";

bool InPvPRuleset(Player* player)
{
    return AscensionRulesets::Has(player, Ruleset::HighRisk)
        || (AscensionRulesets::Has(player, Ruleset::WarMode) && !AscensionRulesets::Has(player, Ruleset::PvE));
}

class AscensionSilithystObjects final : public AllGameObjectScript
{
public:
    AscensionSilithystObjects() : AllGameObjectScript("AscensionSilithystObjects") { }

    bool CanGameObjectGossipHello(Player* player, GameObject* object) override
    {
        uint32 const entry = object->GetEntry();
        if ((entry != GO_SILITHYST_MOUND && entry != GO_SILITHYST_GEYSER) || InPvPRuleset(player))
            return false;

        ChatHandler(player->GetSession()).SendNotification(CollectRefusedMessage);
        return true;
    }
};

class AscensionSilithystCarrier final : public UnitScript
{
public:
    AscensionSilithystCarrier() : UnitScript("AscensionSilithystCarrier", true, {UNITHOOK_ON_AURA_APPLY}) { }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        if (aura->GetId() != SPELL_PVE || !unit->HasAura(SPELL_SILITHYST))
            return;

        Player* player = unit->ToPlayer();
        if (!player || InPvPRuleset(player))
            return;

        player->RemoveAurasDueToSpell(SPELL_SILITHYST);
        ChatHandler(player->GetSession()).SendNotification(DroppedMessage);
    }
};
}

void AddSC_AscensionSilithyst()
{
    new AscensionSilithystObjects();
    new AscensionSilithystCarrier();
}
