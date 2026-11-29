/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef ASCENSION_CLASS_TUNING_H
#define ASCENSION_CLASS_TUNING_H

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
}
}

#endif
