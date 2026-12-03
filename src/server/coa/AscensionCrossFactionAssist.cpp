/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionAssistTarget.h"
#include "AscensionAuraController.h"
#include "AscensionRulesets.h"
#include "Group.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellInfo.h"

namespace
{
enum CrossFactionAssistSpells : uint32
{
    SPELL_MERCENARY = 9930874,
    SPELL_PVE = 9931032
};

constexpr char const* CrossFactionAssistRefusedMessage =
    "You can only heal or buff players of the other faction if you are both in PvE Mode, "
    "or both Mercenaries in the same group.";

bool Both(Player const* first, Player const* second, uint32 spellId)
{
    return first->HasAura(spellId) && second->HasAura(spellId);
}

Player const* OwnerPlayer(Unit const* unit)
{
    return unit ? unit->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
}

bool CrossFactionAssistBlocked(Unit const* assister, Unit const* target)
{
    Player const* assisterPlayer = OwnerPlayer(assister);
    Player const* targetPlayer = OwnerPlayer(target);
    if (!assisterPlayer || !targetPlayer || assisterPlayer->GetTeamId(true) == targetPlayer->GetTeamId(true))
        return false;

    Map const* map = assisterPlayer->FindMap();
    return map && !map->Instanceable() && !AscensionRulesets::InTeamBattle(assisterPlayer)
        && !Both(assisterPlayer, targetPlayer, SPELL_PVE)
        && !(Both(assisterPlayer, targetPlayer, SPELL_MERCENARY) && assisterPlayer->IsInSameRaidWith(targetPlayer));
}

bool AbsentCasterTickBlocked(AuraApplication const* aurApp)
{
    Player* targetPlayer = aurApp->GetTarget()->GetCharmerOrOwnerPlayerOrPlayerItself();
    ObjectGuid const source = AscensionAuraController::Source(aurApp->GetBase(), nullptr);
    auto const controller = source.IsEmpty() ? std::nullopt : AscensionAuraController::Current(source);
    if (!targetPlayer || !controller || controller->Team == targetPlayer->GetTeamId(true))
        return false;

    Map const* map = targetPlayer->FindMap();
    Group const* group = targetPlayer->GetGroup();
    return map && !map->Instanceable() && !AscensionRulesets::InTeamBattle(targetPlayer)
        && !(controller->Pve && targetPlayer->HasAura(SPELL_PVE))
        && !(controller->Mercenary && targetPlayer->HasAura(SPELL_MERCENARY) && group && group->IsMember(source));
}

bool HelpfulTickBlocked(AuraApplication const* aurApp, Unit const* caster)
{
    if (!aurApp->IsPositive())
        return false;
    return caster ? CrossFactionAssistBlocked(caster, aurApp->GetTarget()) : AbsentCasterTickBlocked(aurApp);
}

class AscensionCrossFactionAssistUnit final : public UnitScript
{
public:
    AscensionCrossFactionAssistUnit()
        : UnitScript("AscensionCrossFactionAssistUnit", true,
            {UNITHOOK_CAN_UNIT_ASSIST, UNITHOOK_CAN_AURA_EFFECT_PERIODIC_TICK}) { }

    bool CanUnitAssist(Unit const* assister, Unit const* target, SpellInfo const*) override
    {
        return !CrossFactionAssistBlocked(assister, target);
    }

    bool CanAuraEffectPeriodicTick(AuraEffect const*, AuraApplication const* aurApp, Unit const* caster) override
    {
        return !HelpfulTickBlocked(aurApp, caster);
    }
};

class AscensionCrossFactionAssistSpells final : public AllSpellScript
{
public:
    AscensionCrossFactionAssistSpells()
        : AllSpellScript("AscensionCrossFactionAssistSpells", {ALLSPELLHOOK_ON_SPELL_CHECK_CAST}) { }

    void OnSpellCheckCast(Spell* spell, bool, SpellCastResult& result) override
    {
        Unit* target = AscensionAssistTarget::Of(spell);
        if (result == SPELL_CAST_OK && target && CrossFactionAssistBlocked(spell->GetCaster(), target))
            AscensionAssistTarget::Refuse(spell, result, CrossFactionAssistRefusedMessage);
    }
};
}

void AddSC_AscensionCrossFactionAssist()
{
    new AscensionCrossFactionAssistUnit();
    new AscensionCrossFactionAssistSpells();
}
