/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionRulesets.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellInfo.h"

namespace
{
enum CrossFactionAssistSpells : uint32
{
    SPELL_MERCENARY = 9930874,
    SPELL_PVE = 9931032
};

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

bool IsAssistSpell(SpellInfo const* spellInfo)
{
    return spellInfo->IsPositive() && (spellInfo->GetExplicitTargetMask()
        & (TARGET_FLAG_UNIT_ALLY | TARGET_FLAG_UNIT_RAID | TARGET_FLAG_UNIT_PARTY | TARGET_FLAG_CORPSE_ALLY));
}

class AscensionCrossFactionAssistUnit final : public UnitScript
{
public:
    AscensionCrossFactionAssistUnit()
        : UnitScript("AscensionCrossFactionAssistUnit", true, {UNITHOOK_CAN_UNIT_ASSIST}) { }

    bool CanUnitAssist(Unit const* assister, Unit const* target, SpellInfo const*) override
    {
        return !CrossFactionAssistBlocked(assister, target);
    }
};

class AscensionCrossFactionAssistSpells final : public AllSpellScript
{
public:
    AscensionCrossFactionAssistSpells()
        : AllSpellScript("AscensionCrossFactionAssistSpells", {ALLSPELLHOOK_ON_SPELL_CHECK_CAST}) { }

    void OnSpellCheckCast(Spell* spell, bool, SpellCastResult& result) override
    {
        Unit* target = spell->m_targets.GetUnitTarget();
        if (result == SPELL_CAST_OK && target && IsAssistSpell(spell->GetSpellInfo())
            && CrossFactionAssistBlocked(spell->GetCaster(), target))
            result = SPELL_FAILED_BAD_TARGETS;
    }
};
}

void AddSC_AscensionCrossFactionAssist()
{
    new AscensionCrossFactionAssistUnit();
    new AscensionCrossFactionAssistSpells();
}
