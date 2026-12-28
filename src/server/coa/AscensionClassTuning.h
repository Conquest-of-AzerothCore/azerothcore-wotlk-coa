/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef ASCENSION_CLASS_TUNING_H
#define ASCENSION_CLASS_TUNING_H

#include "AscensionBattlegroundBracketsPolicy.h"
#include "AscensionClassTuningData.h"
#include "Player.h"
#include "SpellAuras.h"
#include "SpellInfo.h"

namespace AscensionClassTuning
{
inline bool IsPvpTuningSpell(uint32 spellId)
{
    return spellId >= Entries.front().SpellId + PvpSpellOffset && spellId <= Entries.back().SpellId + PvpSpellOffset;
}

inline AscensionBattlegroundBracketsPolicy::TuningEffectScope ScopeOf(SpellEffectInfo const& effect)
{
    using Scope = AscensionBattlegroundBracketsPolicy::TuningEffectScope;
    if (!effect.IsAura())
        return Scope::Other;

    switch (effect.ApplyAuraName)
    {
        case SPELL_AURA_ASCENSION_MOD_PVP_DAMAGE_DONE_PCT:
            return Scope::DamageToPlayers;
        case SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN:
            return effect.MiscValueB != 2 ? Scope::DamageTaken : Scope::Other;
        case SPELL_AURA_MOD_HEALING_DONE_PERCENT:
            return Scope::HealingDone;
        default:
            return Scope::Other;
    }
}

inline void DisablePvpHealingTuning(SpellInfo* info)
{
    if (!info || !IsPvpTuningSpell(info->Id))
        return;

    for (SpellEffectInfo& effect : info->Effects)
        if (effect.IsAura(SPELL_AURA_MOD_HEALING_DONE_PERCENT))
            effect.ApplyAuraName = SPELL_AURA_DUMMY;
}

inline void Synchronize(Player* player, uint32 specId, bool refreshAmounts)
{
    if (!player || !player->IsAlive() || !player->FindMap())
        return;

    for (Entry const& entry : Entries)
        for (uint32 spellId : { entry.SpellId, entry.SpellId + PvpSpellOffset })
        {
            if (entry.ClassId != player->getClass() || (entry.SpecId && entry.SpecId != specId))
            {
                player->RemoveAurasDueToSpell(spellId);
                continue;
            }

            if (Aura* aura = player->GetAura(spellId))
            {
                if (refreshAmounts)
                    aura->RecalculateAmountOfEffects();
            }
            else
                player->AddAura(spellId, player);
        }

    for (Entry const& entry : SummonEntries)
    {
        if (entry.ClassId != player->getClass() || (entry.SpecId && entry.SpecId != specId))
        {
            player->RemoveAurasDueToSpell(entry.SpellId);
            continue;
        }

        if (Aura* aura = player->GetAura(entry.SpellId))
        {
            if (refreshAmounts)
                aura->RecalculateAmountOfEffects();
        }
        else
            player->AddAura(entry.SpellId, player);
    }
}
}

#endif
