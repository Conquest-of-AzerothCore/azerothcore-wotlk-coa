/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "Creature.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "UnitScript.h"
#include <algorithm>

namespace
{
constexpr uint32 NpcLordRoccor = 9025;
constexpr int32 ShockCastTime = 2000;
constexpr int32 SwingPause = 2000;

bool IsRoccorShock(Unit const* caster, SpellInfo const* spellInfo)
{
    if (!caster || !spellInfo || caster->GetEntry() != NpcLordRoccor || !caster->IsCreature())
        return false;
    switch (spellInfo->Id)
    {
        case 13728:
        case 13729:
        case 155797:
        case 383148:
            return true;
        default:
            return false;
    }
}
}

class CoARoccorShockCastTime final : public UnitScript
{
public:
    CoARoccorShockCastTime() : UnitScript("CoARoccorShockCastTime", true, { UNITHOOK_MODIFY_SPELL_CAST_TIME }) { }

    void ModifySpellCastTime(Unit* caster, SpellInfo const* spellInfo, int32& castTime) override
    {
        if (IsRoccorShock(caster, spellInfo))
            castTime = std::max(castTime, ShockCastTime);
    }
};

class CoARoccorShockSwingPause final : public AllSpellScript
{
public:
    CoARoccorShockSwingPause() : AllSpellScript("CoARoccorShockSwingPause", { ALLSPELLHOOK_ON_CAST }) { }

    void OnSpellCast(Spell* spell, Unit* caster, SpellInfo const* spellInfo, bool) override
    {
        if (!spell || spell->IsTriggered() || !IsRoccorShock(caster, spellInfo))
            return;
        caster->setAttackTimer(BASE_ATTACK, std::max(caster->getAttackTimer(BASE_ATTACK), SwingPause));
        if (caster->haveOffhandWeapon())
            caster->setAttackTimer(OFF_ATTACK, std::max(caster->getAttackTimer(OFF_ATTACK), SwingPause));
    }
};

void AddSC_CoABlackrockDepthsRoccor()
{
    new CoARoccorShockCastTime();
    new CoARoccorShockSwingPause();
}
