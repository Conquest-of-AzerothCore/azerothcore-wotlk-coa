/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef ASCENSION_BATTLEGROUND_COMBAT_H
#define ASCENSION_BATTLEGROUND_COMBAT_H

#include "AscensionBattlegroundBracketsPolicy.h"
#include "Define.h"
#include "SharedDefines.h"
#include <utility>
#include <vector>

class Player;
class SpellInfo;
class Unit;
enum WeaponAttackType : uint8;

namespace AscensionBattlegroundCombat
{
    uint8 SharedTopLevel(Unit const* self, Unit const* other);
    uint8 StealthDetectionLevel(Unit const* detector, Unit const* stealthed);
    float OutputRatio(Unit const* unit);
    uint32 ScaledOutput(Unit const* source, Unit const* target, uint32 amount, SpellInfo const* spell, bool healing,
        bool absorb = false);
    float UnscaledFactor(Unit const* source, Unit const* target, SpellInfo const* spell, bool healing,
        bool absorb = false);
    float UnitUnscaledFactor(Unit const* unit);
    AscensionBattlegroundBracketsPolicy::RankCatchUpDirections SetRankCatchUpDirections(
        AscensionBattlegroundBracketsPolicy::RankCatchUpDirections directions);
    void SetRankChains(std::vector<std::vector<AscensionBattlegroundBracketsPolicy::RankStep>> chains,
        std::vector<std::pair<uint32, uint8>> const& excludedEffects);
    int32 RankCatchUpBasePoints(Unit const* caster, SpellInfo const* spell, uint8 effIndex, int32 basePoints);
    bool SetStatTermParity(bool enabled);
    bool StatTermParityEnabled();

    class StatTermScope
    {
    public:
        StatTermScope(Unit const* caster, Unit const* originalCaster, Unit const* target, SpellInfo const* spell,
            uint8 effIndex);
        StatTermScope(StatTermScope const&) = delete;
        StatTermScope& operator=(StatTermScope const&) = delete;
        static void* operator new(std::size_t) = delete;
        static void* operator new[](std::size_t) = delete;

    private:
        AscensionBattlegroundBracketsPolicy::StatTermContextStack<Unit, SpellInfo>::Scope _scope;
    };

    class StatTermReader
    {
    public:
        StatTermReader(Player* player, SpellInfo const* spell, uint8 effIndex);
        float AttackPower(WeaponAttackType attType) const;
        int32 SpellPower(SpellSchoolMask schoolMask) const;
        int32 HealingPower(SpellSchoolMask schoolMask) const;
        float Stat(Stats stat) const;

    private:
        AscensionBattlegroundBracketsPolicy::StatTermFactors const* Factors() const;

        Player* _player;
        AscensionBattlegroundBracketsPolicy::StatTermFactors _factors;
        bool _matched;
    };

    int32 StatTermSpellPower(Unit const* caster, SpellInfo const* spell, uint8 effIndex, int32 value);
    int32 StatTermHealingPower(Unit const* caster, SpellInfo const* spell, uint8 effIndex, int32 value);
    float StatTermAttackPower(Unit const* caster, SpellInfo const* spell, uint8 effIndex, WeaponAttackType attType,
        float value);
    int32 StatTermSpellPowerForSpell(Unit const* caster, SpellInfo const* spell, int32 value);
    AscensionBattlegroundBracketsPolicy::StatTermFactors const* ActiveStatTerms(Unit const* caster,
        SpellInfo const* spell, uint8 effIndex);
}

#endif
