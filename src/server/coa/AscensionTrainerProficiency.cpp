/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionTrainerProficiency.h"
#include "ScriptMgr.h"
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
            WithheldProfessionSkills.end();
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

bool WithholdsRecipeItem(Player const* player, ItemTemplate const* item)
{
    return item && item->Class == ITEM_CLASS_RECIPE && WithholdsProfession(player, item->RequiredSkill);
}
}

namespace
{
class AscensionWithheldRecipeItems final : public PlayerScript
{
public:
    AscensionWithheldRecipeItems() : PlayerScript("AscensionWithheldRecipeItems", { PLAYERHOOK_CAN_USE_ITEM }) { }

    bool OnPlayerCanUseItem(Player* player, ItemTemplate const* item, InventoryResult& result) override
    {
        if (!AscensionTrainerProficiency::WithholdsRecipeItem(player, item))
            return true;

        result = EQUIP_ERR_YOU_CAN_NEVER_USE_THAT_ITEM;
        return false;
    }
};
}

void AddSC_AscensionTrainerProficiency()
{
    TrainerProficiencyFilter::Owner.store(&AscensionTrainerProficiency::RefusesRow, std::memory_order_relaxed);
    new AscensionWithheldRecipeItems();
}
