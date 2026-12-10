/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionRulesetAuras.h"
#include "AscensionAuraController.h"
#include "DataMap.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include <atomic>
#include <string>
#include <utility>
#include <vector>

namespace
{
std::vector<AscensionRulesetAuras::HelpfulRule> HelpfulRules;
std::atomic<uint64> Generation{0};
std::string const SeenGenerationKey = "ascension_ruleset_auras_seen";

struct SeenGeneration final : DataMap::Base
{
    uint64 Value = 0;
};

bool Periodic(Aura const* aura)
{
    for (uint8 effIndex = 0; effIndex < MAX_SPELL_EFFECTS; ++effIndex)
        if (AuraEffect const* effect = aura->GetEffect(effIndex); effect && effect->IsPeriodic())
            return true;
    return false;
}

bool Forbidden(AuraApplication const* aurApp, Unit const* caster)
{
    for (AscensionRulesetAuras::HelpfulRule rule : HelpfulRules)
        if (rule(aurApp, caster))
            return true;
    return false;
}

void ReconcileUnit(Unit* unit, Player const* owner)
{
    std::vector<std::pair<uint32, ObjectGuid>> forbidden;
    for (auto const& [spellId, aurApp] : unit->GetAppliedAuras())
    {
        Aura const* aura = aurApp->GetBase();
        if (!aurApp->IsPositive() || !Periodic(aura))
            continue;

        Unit const* caster = aura->GetCaster();
        ObjectGuid const source = AscensionAuraController::Source(aura, caster);
        if (source.IsPlayer() && source != owner->GetGUID() && Forbidden(aurApp, caster))
            forbidden.emplace_back(spellId, aura->GetCasterGUID());
    }

    for (auto const& [spellId, casterGuid] : forbidden)
        unit->RemoveAura(spellId, casterGuid, 0, AURA_REMOVE_BY_DEFAULT);
}

class AscensionRulesetAurasPlayer final : public PlayerScript
{
public:
    AscensionRulesetAurasPlayer()
        : PlayerScript("AscensionRulesetAurasPlayer", {PLAYERHOOK_ON_UPDATE, PLAYERHOOK_ON_LOGIN}) { }

    void OnPlayerUpdate(Player* player, uint32) override
    {
        SeenGeneration const* seen = player->CustomData.Get<SeenGeneration>(SeenGenerationKey);
        if (!seen || seen->Value != Generation.load(std::memory_order_acquire))
            AscensionRulesetAuras::Reconcile(player);
    }

    void OnPlayerLogin(Player* player) override
    {
        AscensionRulesetAuras::Reconcile(player);
    }
};

class AscensionRulesetAurasGroup final : public GroupScript
{
public:
    AscensionRulesetAurasGroup()
        : GroupScript("AscensionRulesetAurasGroup", {GROUPHOOK_ON_REMOVE_MEMBER, GROUPHOOK_ON_DISBAND}) { }

    void OnRemoveMember(Group*, ObjectGuid, RemoveMethod, ObjectGuid, char const*) override
    {
        AscensionRulesetAuras::Bump();
    }

    void OnDisband(Group*) override
    {
        AscensionRulesetAuras::Bump();
    }
};
}

void AscensionRulesetAuras::RegisterHelpfulRule(HelpfulRule rule)
{
    HelpfulRules.push_back(rule);
}

void AscensionRulesetAuras::Reconcile(Player* player)
{
    if (!player->IsInWorld())
        return;

    player->CustomData.GetDefault<SeenGeneration>(SeenGenerationKey)->Value =
        Generation.load(std::memory_order_acquire);

    ReconcileUnit(player, player);
    std::vector<Unit*> const controlled(player->m_Controlled.begin(), player->m_Controlled.end());
    for (Unit* unit : controlled)
        if (unit->IsInWorld() && unit->GetMap() == player->GetMap())
            ReconcileUnit(unit, player);
}

void AscensionRulesetAuras::Bump()
{
    Generation.fetch_add(1, std::memory_order_acq_rel);
}

void AddSC_AscensionRulesetAuras()
{
    new AscensionRulesetAurasPlayer();
    new AscensionRulesetAurasGroup();
}
