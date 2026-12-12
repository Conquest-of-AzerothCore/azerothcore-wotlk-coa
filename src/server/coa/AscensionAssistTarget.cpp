/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionAssistTarget.h"
#include "Chat.h"
#include "Corpse.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Spell.h"
#include "SpellInfo.h"

namespace
{
constexpr uint32 AllyTargetMask = TARGET_FLAG_UNIT_ALLY | TARGET_FLAG_UNIT_RAID | TARGET_FLAG_UNIT_PARTY
    | TARGET_FLAG_CORPSE_ALLY;

Unit* ExplicitTarget(Spell const* spell)
{
    if (Unit* target = spell->m_targets.GetUnitTarget())
        return target;
    if (Corpse* corpse = spell->m_targets.GetCorpseTarget())
        return ObjectAccessor::FindPlayer(corpse->GetOwnerGUID());
    return nullptr;
}
}

Unit* AscensionAssistTarget::Of(Spell const* spell)
{
    SpellInfo const* spellInfo = spell->GetSpellInfo();
    Unit* target = ExplicitTarget(spell);
    if (!target || spellInfo->HasEffect(SPELL_EFFECT_DUEL))
        return nullptr;

    bool const helpful = spellInfo->IsPositive() || spellInfo->HasEffect(SPELL_EFFECT_DISPEL);
    if (!helpful)
        return nullptr;

    if (spellInfo->IsPositive() && (spellInfo->GetExplicitTargetMask() & AllyTargetMask))
        return target;
    return spell->GetCaster()->IsFriendlyTo(target) ? target : nullptr;
}

void AscensionAssistTarget::Refuse(Spell const* spell, SpellCastResult& result, char const* message)
{
    Player* player = spell->GetCaster()->ToPlayer();
    if (!player)
    {
        result = SPELL_FAILED_BAD_TARGETS;
        return;
    }
    result = SPELL_FAILED_DONT_REPORT;
    if (!spell->IsTriggered())
        ChatHandler(player->GetSession()).SendNotification(message);
}
