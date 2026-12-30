/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "CoAFierceBlow.h"
#include "Creature.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "UnitScript.h"
#include <algorithm>
#include <cmath>

namespace
{
constexpr uint32 NpcGrumpus = 499455;
constexpr double MaxWeaponDamageFactor = 1.5;
constexpr double AttackPowerPerDamage = 14.0;

double AverageHit(CreatureTemplate const* info, uint8 level)
{
    CreatureBaseStats const* stats = sObjectMgr->GetCreatureBaseStats(level, info->unit_class);
    return stats->GenerateBaseDamage(info) * (1.0 + MaxWeaponDamageFactor) / 2.0 +
        stats->AttackPower / AttackPowerPerDamage * info->BaseVariance;
}

double TargetLevelFactor(Unit const* target, Unit const* attacker)
{
    if (!target || !attacker || attacker->GetEntry() != NpcGrumpus)
        return 1.0;
    Creature const* grumpus = attacker->ToCreature();
    Player const* player = target->GetCharmerOrOwnerPlayerOrPlayerItself();
    if (!grumpus || !player)
        return 1.0;
    CreatureTemplate const* info = grumpus->GetCreatureTemplate();
    double const ownHit = AverageHit(info, grumpus->GetLevel());
    double const playerHit = AverageHit(info, player->GetLevel());
    return ownHit > 0.0 && playerHit > 0.0 ? playerHit / ownHit : 1.0;
}

class CoAGrumpusTargetLevelDamage final : public UnitScript
{
public:
    CoAGrumpusTargetLevelDamage() : UnitScript("CoAGrumpusTargetLevelDamage", true,
        { UNITHOOK_MODIFY_MELEE_DAMAGE_RANGE, UNITHOOK_MODIFY_SPELL_DAMAGE_TAKEN })
    {
    }

    void ModifyMeleeDamageRange(Unit* target, Unit* attacker, float& minDamage, float& maxDamage) override
    {
        double const factor = TargetLevelFactor(target, attacker);
        minDamage = float(minDamage * factor);
        maxDamage = float(maxDamage * factor);
    }

    void ModifySpellDamageTaken(Unit* target, Unit* attacker, int32& damage, SpellInfo const* spellInfo) override
    {
        if (damage > 0 && !CoAFierceBlowSpell::Is(spellInfo))
            damage = std::max<int32>(1, int32(std::lround(damage * TargetLevelFactor(target, attacker))));
    }
};
}

void AddSC_CoAGrumpus()
{
    new CoAGrumpusTargetLevelDamage();
}
