/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionInvalidAttacks.h"
#include "Player.h"
#include <vector>

namespace
{
void StopFor(Unit* unit)
{
    if (Unit* victim = unit->GetVictim(); victim && !unit->IsValidAttackTarget(victim))
        unit->AttackStop();

    std::vector<Unit*> invalid;
    for (Unit* attacker : unit->getAttackers())
        if (!attacker->IsValidAttackTarget(unit))
            invalid.push_back(attacker);
    for (Unit* attacker : invalid)
        attacker->AttackStop();
}
}

void AscensionInvalidAttacks::Stop(Player* player)
{
    std::vector<Unit*> units { player };
    units.insert(units.end(), player->m_Controlled.begin(), player->m_Controlled.end());
    for (Unit* unit : units)
        StopFor(unit);
}
