/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef ASCENSION_PERIODIC_DAMAGE_MODIFIER_H
#define ASCENSION_PERIODIC_DAMAGE_MODIFIER_H

#include "Player.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include <memory>

class AscensionPeriodicDamageModifier
{
public:
    void Apply(Unit* target, AuraEffect const* directBonus)
    {
        Player* player = target->ToPlayer();
        if (!player || _modifier)
            return;

        _modifier = std::make_unique<SpellModifier>(directBonus->GetBase());
        _modifier->op = SPELLMOD_DOT;
        _modifier->type = SPELLMOD_PCT;
        _modifier->value = directBonus->GetAmount();
        _modifier->mask = directBonus->GetSpellInfo()->Effects[directBonus->GetEffIndex()].SpellClassMask;
        _modifier->spellId = directBonus->GetId();
        player->AddSpellMod(_modifier.get(), true);
    }

    void Remove(Unit* target)
    {
        if (!_modifier)
            return;

        if (Player* player = target->ToPlayer())
            player->AddSpellMod(_modifier.get(), false);
        _modifier.reset();
    }

private:
    std::unique_ptr<SpellModifier> _modifier;
};

#endif
