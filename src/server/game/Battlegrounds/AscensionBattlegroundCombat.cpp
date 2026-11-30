/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionBattlegroundCombat.h"
#include "AscensionBattlegroundBrackets.h"
#include "AscensionBattlegroundBracketsPolicy.h"
#include "Battleground.h"
#include "Map.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Unit.h"
#include <atomic>
#include <optional>
#include <unordered_map>
#include <unordered_set>

namespace
{
    namespace Policy = AscensionBattlegroundBracketsPolicy;

    constexpr uint8 RaiseBelowTopBit = 0x1;
    constexpr uint8 LowerAboveTopBit = 0x2;

    std::atomic<uint8> RankCatchUpDirectionBits{ 0 };
    std::atomic<bool> StatTermParity{ false };
    std::vector<std::vector<Policy::RankStep>> RankChains;
    std::unordered_map<uint32, std::size_t> RankChainBySpell;
    std::unordered_set<uint64> ExcludedRankEffects;
    thread_local Policy::StatTermContextStack<Unit, SpellInfo> StatTermContexts;

    uint64 RankEffectKey(uint32 spellId, uint8 effIndex)
    {
        return (uint64(spellId) << 8) | effIndex;
    }

    uint8 DirectionBits(Policy::RankCatchUpDirections directions)
    {
        return uint8((directions.raiseBelowTop ? RaiseBelowTopBit : 0) |
            (directions.lowerAboveTop ? LowerAboveTopBit : 0));
    }

    Policy::RankCatchUpDirections DirectionsFromBits(uint8 bits)
    {
        return Policy::RankCatchUpDirections{ (bits & RaiseBelowTopBit) != 0, (bits & LowerAboveTopBit) != 0 };
    }

    Policy::RankEffectPoints RankPoints(SpellInfo const* rank, uint8 effIndex)
    {
        SpellEffectInfo const& effect = rank->Effects[effIndex];
        return Policy::RankEffectPoints{ effect.BasePoints, effect.DieSides, effect.RealPointsPerLevel,
            rank->BaseLevel, rank->SpellLevel, rank->MaxLevel };
    }

    Policy::CatchUpSkipReason CatchUpSkipReasonOf(SpellInfo const* spell, bool healing, bool absorb)
    {
        if (spell->HasAura(SPELL_AURA_PERIODIC_DAMAGE_PERCENT))
            return Policy::CatchUpSkipReason::PeriodicDamagePercent;

        if (spell->AscensionInheritsResolvedAmount)
            return Policy::CatchUpSkipReason::InheritedAmount;

        uint8 const channel = absorb ? BG_CATCH_UP_SKIP_ABSORB
            : (healing ? BG_CATCH_UP_SKIP_HEAL : BG_CATCH_UP_SKIP_DAMAGE);
        if ((spell->AscensionBattlegroundCatchUpSkip & channel) != 0)
            return Policy::CatchUpSkipReason::ExplicitChannel;

        if (healing && (spell->HasEffect(SPELL_EFFECT_HEALTH_LEECH) || spell->HasAura(SPELL_AURA_PERIODIC_LEECH)))
            return Policy::CatchUpSkipReason::Leech;

        if (healing && (spell->HasEffect(SPELL_EFFECT_HEAL_MAX_HEALTH) || spell->HasAura(SPELL_AURA_OBS_MOD_HEALTH)))
            return Policy::CatchUpSkipReason::MaxHealthHeal;

        if (healing && spell->HasEffect(SPELL_EFFECT_HEAL_PCT))
            return Policy::CatchUpSkipReason::PercentHealthHeal;

        return Policy::CatchUpSkipReason::None;
    }

    bool SpellSkipsCatchUp(SpellInfo const* spell, bool healing, bool absorb)
    {
        return CatchUpSkipReasonOf(spell, healing, absorb) != Policy::CatchUpSkipReason::None;
    }

    bool PairScales(Unit const* source, Unit const* target, bool healing)
    {
        if (!source || !target || AscensionBattlegroundCombat::SharedTopLevel(source, target) == 0)
            return false;

        return source->IsHostileTo(target) != healing;
    }

    bool ShouldScale(Unit const* source, Unit const* target, SpellInfo const* spell, bool healing, bool absorb)
    {
        if (!PairScales(source, target, healing))
            return false;

        if (spell && SpellSkipsCatchUp(spell, healing, absorb))
            return false;

        return true;
    }

    bool IsWeaponEffect(uint32 effect)
    {
        return effect == SPELL_EFFECT_WEAPON_DAMAGE || effect == SPELL_EFFECT_WEAPON_DAMAGE_NOSCHOOL ||
            effect == SPELL_EFFECT_NORMALIZED_WEAPON_DMG || effect == SPELL_EFFECT_WEAPON_PERCENT_DAMAGE;
    }

    bool IsFlatWeaponEffect(uint32 effect)
    {
        return effect == SPELL_EFFECT_WEAPON_DAMAGE || effect == SPELL_EFFECT_WEAPON_DAMAGE_NOSCHOOL ||
            effect == SPELL_EFFECT_NORMALIZED_WEAPON_DMG;
    }

    Policy::RankCatchUpEffect RankCatchUpEffectOf(SpellInfo const* spell, uint32 effect)
    {
        if (effect == SPELL_EFFECT_SCHOOL_DAMAGE || effect == SPELL_EFFECT_HEAL)
            return Policy::RankCatchUpEffect::SchoolDamageOrHeal;
        if (IsFlatWeaponEffect(effect) && !spell->IsAutoRepeatRangedSpell())
            return Policy::RankCatchUpEffect::FlatWeapon;
        return Policy::RankCatchUpEffect::Other;
    }

    uint8 RankCatchUpEffectBits(SpellInfo const* spell, uint32 effect)
    {
        return DirectionBits(Policy::RankCatchUpEffectDirections(RankCatchUpEffectOf(spell, effect),
            DirectionsFromBits(RankCatchUpDirectionBits.load(std::memory_order_relaxed)),
            StatTermParity.load(std::memory_order_relaxed)));
    }

    uint8 StatTermEffectMask(SpellInfo const* spell, uint8 effIndex)
    {
        uint8 mask = uint8(1u << effIndex);
        if (IsWeaponEffect(spell->Effects[effIndex].Effect))
            for (uint8 index = 0; index < MAX_SPELL_EFFECTS; ++index)
                if (IsWeaponEffect(spell->Effects[index].Effect))
                    mask |= uint8(1u << index);
        return mask;
    }

    Policy::LevelValues StatTermLevelValues(Player const* player, uint8 level)
    {
        PlayerClassLevelInfo classInfo;
        sObjectMgr->GetPlayerClassLevelInfo(player->getClass(), level, &classInfo);

        PlayerLevelInfo levelInfo;
        sObjectMgr->GetPlayerLevelInfo(player->getRace(true), player->getClass(), level, &levelInfo);

        Policy::LevelValues values{ classInfo.basehealth, classInfo.basemana, {} };
        for (uint8 stat = STAT_STRENGTH; stat < MAX_STATS; ++stat)
            values.stats[stat] = levelInfo.stats[stat];
        return values;
    }

    Policy::StatTermContextStack<Unit, SpellInfo>::Entry StatTermEntry(Unit const* caster, Unit const* originalCaster,
        Unit const* target, SpellInfo const* spell, uint8 effIndex)
    {
        Policy::StatTermContextStack<Unit, SpellInfo>::Entry entry;
        entry.caster = caster;
        entry.spell = spell;
        if (!StatTermParity.load(std::memory_order_relaxed) || !caster || originalCaster != caster || !spell ||
            spell->IsAutoRepeatRangedSpell() || effIndex >= MAX_SPELL_EFFECTS)
            return entry;

        Player const* player = caster->ToPlayer();
        if (!player)
            return entry;

        uint8 const ownLevel = player->GetLevel();
        uint8 const liftLevel = player->GetBattlegroundLiftLevel();
        float const ratio = player->GetBattlegroundOutputRatio();
        if (liftLevel <= ownLevel || !(ratio > 1.0f))
            return entry;

        uint32 const effect = spell->Effects[effIndex].Effect;
        bool const healing = effect == SPELL_EFFECT_HEAL;
        if (!healing && effect != SPELL_EFFECT_SCHOOL_DAMAGE && !IsWeaponEffect(effect))
            return entry;

        if (!PairScales(caster, target, healing))
            return entry;

        std::optional<float> const appliedRatio =
            Policy::StatTermAppliedRatio(CatchUpSkipReasonOf(spell, healing, false), ratio);
        if (!appliedRatio)
            return entry;

        entry.effectMask = StatTermEffectMask(spell, effIndex);
        entry.factors = Policy::ComputeStatTermFactors(StatTermLevelValues(player, ownLevel),
            StatTermLevelValues(player, liftLevel), ownLevel, liftLevel, *appliedRatio);
        entry.active = true;
        return entry;
    }

    Policy::StatTermKind AttackPowerKind(WeaponAttackType attType)
    {
        return attType == RANGED_ATTACK ? Policy::StatTermKind::RangedAttackPower : Policy::StatTermKind::AttackPower;
    }
}

namespace AscensionBattlegroundCombat
{
    uint8 SharedTopLevel(Unit const* self, Unit const* other)
    {
        if (!self || !other || !self->IsControlledByPlayer() || !other->IsControlledByPlayer())
            return 0;

        Map const* map = self->FindMap();
        if (!map || !map->IsBattleground() || other->FindMap() != map)
            return 0;

        Player const* selfPlayer = self->GetCharmerOrOwnerPlayerOrPlayerItself();
        Player const* otherPlayer = other->GetCharmerOrOwnerPlayerOrPlayerItself();
        if (!selfPlayer || !otherPlayer)
            return 0;

        Battleground const* battleground = selfPlayer->GetBattleground();
        if (!battleground || battleground->isArena() || battleground != otherPlayer->GetBattleground() ||
            battleground->GetMapId() != map->GetId())
            return 0;

        return static_cast<uint8>(
            AscensionBattlegroundBrackets::WidenedMaxLevel(battleground->GetMapId(), battleground->GetBracketId()));
    }

    uint8 StealthDetectionLevel(Unit const* detector, Unit const* stealthed)
    {
        return SharedTopLevel(detector, stealthed) ? stealthed->GetLevel() : 0;
    }

    float OutputRatio(Unit const* unit)
    {
        if (!unit)
            return 1.0f;

        if (float const ratio = unit->GetBattlegroundOutputRatio(); ratio > 1.0f)
            return ratio;

        Unit const* owner = unit->GetCharmerOrOwner();
        return owner ? owner->GetBattlegroundOutputRatio() : 1.0f;
    }

    uint32 ScaledOutput(Unit const* source, Unit const* target, uint32 amount, SpellInfo const* spell, bool healing,
        bool absorb)
    {
        if (amount == 0 || !ShouldScale(source, target, spell, healing, absorb))
            return amount;

        return AscensionBattlegroundBracketsPolicy::ScaleAmount(amount, OutputRatio(source));
    }

    float UnscaledFactor(Unit const* source, Unit const* target, SpellInfo const* spell, bool healing, bool absorb)
    {
        if (!ShouldScale(source, target, spell, healing, absorb))
            return 1.0f;

        float const ratio = OutputRatio(source);
        return ratio > 1.0f ? (1.0f / ratio) : 1.0f;
    }

    float UnitUnscaledFactor(Unit const* unit)
    {
        float const ratio = OutputRatio(unit);
        return ratio > 1.0f ? (1.0f / ratio) : 1.0f;
    }

    Policy::RankCatchUpDirections SetRankCatchUpDirections(Policy::RankCatchUpDirections directions)
    {
        return DirectionsFromBits(RankCatchUpDirectionBits.exchange(DirectionBits(directions)));
    }

    void SetRankChains(std::vector<std::vector<Policy::RankStep>> chains,
        std::vector<std::pair<uint32, uint8>> const& excludedEffects)
    {
        RankChains = std::move(chains);
        RankChainBySpell.clear();
        for (std::size_t index = 0; index < RankChains.size(); ++index)
            for (Policy::RankStep const& step : RankChains[index])
                RankChainBySpell.emplace(step.spellId, index);

        ExcludedRankEffects.clear();
        for (auto const& [spellId, effIndex] : excludedEffects)
            ExcludedRankEffects.insert(RankEffectKey(spellId, effIndex));
    }

    int32 RankCatchUpBasePoints(Unit const* caster, SpellInfo const* spell, uint8 effIndex, int32 basePoints)
    {
        if (!caster || caster->GetBattlegroundLiftLevel() <= caster->GetLevel())
            return basePoints;

        if (!caster->IsPlayer() || !spell || effIndex >= MAX_SPELL_EFFECTS || basePoints <= 0)
            return basePoints;

        uint32 const effect = spell->Effects[effIndex].Effect;
        uint8 const bits = RankCatchUpEffectBits(spell, effect);
        if (bits == 0)
            return basePoints;

        float const ratio = caster->GetBattlegroundOutputRatio();
        if (!(ratio > 1.0f))
            return basePoints;

        if (SpellSkipsCatchUp(spell, effect == SPELL_EFFECT_HEAL, false))
            return basePoints;

        auto const chainIt = RankChainBySpell.find(spell->Id);
        if (chainIt == RankChainBySpell.end() || ExcludedRankEffects.count(RankEffectKey(spell->Id, effIndex)))
            return basePoints;

        std::vector<Policy::RankStep> const& chain = RankChains[chainIt->second];
        uint32 fallbackLevel = 0;
        if (chain.front().requiredLevel == 0)
            if (SpellInfo const* first = sSpellMgr->GetSpellInfo(chain.front().spellId))
                fallbackLevel = first->SpellLevel;

        uint8 const ownLevel = caster->GetLevel();
        uint8 const liftLevel = caster->GetBattlegroundLiftLevel();
        std::optional<Policy::RankCatchUpRanks> const ranks =
            Policy::ResolveCatchUpRanks(chain, spell->Id, ownLevel, liftLevel, fallbackLevel);
        if (!ranks)
            return basePoints;

        SpellInfo const* top = sSpellMgr->GetSpellInfo(chain[ranks->top].spellId);
        SpellInfo const* denominator = sSpellMgr->GetSpellInfo(chain[ranks->denominator].spellId);
        if (!top || !denominator || top->Effects[effIndex].Effect != effect ||
            denominator->Effects[effIndex].Effect != effect)
            return basePoints;

        float const factor = Policy::RankCatchUpFactor(
            Policy::MeanEffectPoints(RankPoints(top, effIndex), liftLevel),
            Policy::MeanEffectPoints(RankPoints(denominator, effIndex), ownLevel), ratio, DirectionsFromBits(bits));
        if (factor == 1.0f)
            return basePoints;

        return Policy::ScaleAmount(basePoints, factor);
    }

    bool SetStatTermParity(bool enabled)
    {
        return StatTermParity.exchange(enabled, std::memory_order_relaxed);
    }

    bool StatTermParityEnabled()
    {
        return StatTermParity.load(std::memory_order_relaxed);
    }

    StatTermScope::StatTermScope(Unit const* caster, Unit const* originalCaster, Unit const* target,
        SpellInfo const* spell, uint8 effIndex)
        : _scope(StatTermContexts, StatTermEntry(caster, originalCaster, target, spell, effIndex))
    {
    }

    StatTermReader::StatTermReader(Player* player, SpellInfo const* spell, uint8 effIndex)
        : _player(player), _matched(false)
    {
        if (Policy::StatTermFactors const* factors = StatTermContexts.Match(player, spell, effIndex))
        {
            _factors = *factors;
            _matched = true;
        }
    }

    Policy::StatTermFactors const* StatTermReader::Factors() const
    {
        return _matched ? &_factors : nullptr;
    }

    float StatTermReader::AttackPower(WeaponAttackType attType) const
    {
        return Policy::ApplyStatTerm(Factors(), AttackPowerKind(attType), _player->GetTotalAttackPowerValue(attType));
    }

    int32 StatTermReader::SpellPower(SpellSchoolMask schoolMask) const
    {
        return Policy::ApplyStatTerm(Factors(), Policy::StatTermKind::SpellPower,
            _player->SpellBaseDamageBonusDone(schoolMask));
    }

    int32 StatTermReader::HealingPower(SpellSchoolMask schoolMask) const
    {
        return Policy::ApplyStatTerm(Factors(), Policy::StatTermKind::HealingPower,
            _player->SpellBaseHealingBonusDone(schoolMask));
    }

    float StatTermReader::Stat(Stats stat) const
    {
        return Policy::ApplyPrimaryStatTerm(Factors(), std::size_t(stat), _player->GetStat(stat));
    }

    int32 StatTermSpellPower(Unit const* caster, SpellInfo const* spell, uint8 effIndex, int32 value)
    {
        return Policy::ApplyStatTerm(StatTermContexts.Match(caster, spell, effIndex), Policy::StatTermKind::SpellPower,
            value);
    }

    int32 StatTermHealingPower(Unit const* caster, SpellInfo const* spell, uint8 effIndex, int32 value)
    {
        return Policy::ApplyStatTerm(StatTermContexts.Match(caster, spell, effIndex),
            Policy::StatTermKind::HealingPower, value);
    }

    float StatTermAttackPower(Unit const* caster, SpellInfo const* spell, uint8 effIndex, WeaponAttackType attType,
        float value)
    {
        return Policy::ApplyStatTerm(StatTermContexts.Match(caster, spell, effIndex), AttackPowerKind(attType), value);
    }

    int32 StatTermSpellPowerForSpell(Unit const* caster, SpellInfo const* spell, int32 value)
    {
        return Policy::ApplyStatTerm(StatTermContexts.MatchWithoutEffectIndex(caster, spell),
            Policy::StatTermKind::SpellPower, value);
    }

    Policy::StatTermFactors const* ActiveStatTerms(Unit const* caster, SpellInfo const* spell, uint8 effIndex)
    {
        return StatTermContexts.Match(caster, spell, effIndex);
    }
}
