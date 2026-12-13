/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionTrainerProficiency.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "TrainerProficiencyFilter.h"
#include <array>

namespace
{
constexpr std::array<uint32, 2> WithheldProfessionSkills = { SKILL_JEWELCRAFTING, SKILL_INSCRIPTION };

bool TeachesSkill(uint32 spellId, uint32 skillId, bool followLearnedSpells)
{
    if (IsPartOfSkillLine(skillId, spellId))
        return true;

    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
    if (!spellInfo)
        return false;

    for (SpellEffectInfo const& effect : spellInfo->GetEffects())
    {
        if ((effect.Effect == SPELL_EFFECT_SKILL || effect.Effect == SPELL_EFFECT_SKILL_STEP) &&
            uint32(effect.MiscValue) == skillId)
            return true;

        if (followLearnedSpells && effect.Effect == SPELL_EFFECT_LEARN_SPELL && effect.TriggerSpell &&
            TeachesSkill(effect.TriggerSpell, skillId, false))
            return true;
    }

    return false;
}
}

namespace AscensionTrainerProficiency
{
bool WithholdsProfession(Player const* player, uint32 skillId)
{
    return player && IsAscensionCustomClassId(player->getClass()) &&
        std::find(WithheldProfessionSkills.begin(), WithheldProfessionSkills.end(), skillId) !=
            WithheldProfessionSkills.end() &&
        !player->HasSkill(skillId);
}

bool WithholdsProfessionSpell(Player const* player, uint32 spellId)
{
    if (!player || !IsAscensionCustomClassId(player->getClass()))
        return false;

    return std::any_of(WithheldProfessionSkills.begin(), WithheldProfessionSkills.end(),
        [player, spellId](uint32 skillId)
        {
            return WithholdsProfession(player, skillId) && TeachesSkill(spellId, skillId, true);
        });
}
}

void AddSC_AscensionTrainerProficiency()
{
    TrainerProficiencyFilter::Owner.store(&AscensionTrainerProficiency::RefusesRow, std::memory_order_relaxed);
}
