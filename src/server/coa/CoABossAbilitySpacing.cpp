/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license: https://github.com/azerothcore/azerothcore-wotlk/blob/master/LICENSE-AGPL3
 */

#include "AllSpellScript.h"
#include "Creature.h"
#include "DataMap.h"
#include "GameTime.h"
#include "Spell.h"
#include "SpellInfo.h"
#include <algorithm>
#include <array>
#include <initializer_list>

namespace
{
    constexpr Milliseconds AbilityGap = 3500ms;
    constexpr char const* StateKey = "coa_boss_ability_spacing";

    struct SpacedBoss
    {
        uint32 entry;
        std::initializer_list<uint32> spells;
    };

    std::array<SpacedBoss, 7> const SpacedBosses =
    { {
        { 11467, { 2100169, 975011 } },
        { 11501, { 15708, 2100005, 975011 } },
        { 14321, { 2100195, 975011, 15580, 2100005, 2100004 } },
        { 14322, { 975011, 15577 } },
        { 14323, { 2100004, 975011, 2100188, 15580 } },
        { 14325, { 22858, 975011, 2100004, 22859, 2100268, 2100002 } },
        { 14326, { 2100002, 2100268, 975011, 2100004, 15580 } },
    } };

    struct SpacingState : public DataMap::Base
    {
        Milliseconds lastAt = Milliseconds::zero();
    };

    Creature* SpacedCaster(Unit* caster, uint32 spellId)
    {
        Creature* creature = caster ? caster->ToCreature() : nullptr;
        if (!creature || creature->IsCharmedOwnedByPlayerOrPlayer())
            return nullptr;
        for (SpacedBoss const& boss : SpacedBosses)
            if (boss.entry == creature->GetEntry())
                return std::find(boss.spells.begin(), boss.spells.end(), spellId) != boss.spells.end()
                    ? creature : nullptr;
        return nullptr;
    }
}

class CoABossAbilitySpacing final : public AllSpellScript
{
public:
    CoABossAbilitySpacing() : AllSpellScript("CoABossAbilitySpacing",
        { ALLSPELLHOOK_CAN_PREPARE, ALLSPELLHOOK_ON_CAST }) { }

    bool CanPrepare(Spell* spell, SpellCastTargets const*, AuraEffect const*) override
    {
        Creature* boss = SpacedCaster(spell->GetCaster(), spell->GetSpellInfo()->Id);
        if (!boss)
            return true;
        SpacingState* state = boss->CustomData.GetDefault<SpacingState>(StateKey);
        return state->lastAt == Milliseconds::zero() || GameTime::GetGameTimeMS() - state->lastAt >= AbilityGap;
    }

    void OnSpellCast(Spell*, Unit* caster, SpellInfo const* spellInfo, bool) override
    {
        if (!spellInfo)
            return;
        if (Creature* boss = SpacedCaster(caster, spellInfo->Id))
            boss->CustomData.GetDefault<SpacingState>(StateKey)->lastAt = GameTime::GetGameTimeMS();
    }
};

void AddSC_CoABossAbilitySpacing()
{
    new CoABossAbilitySpacing();
}
