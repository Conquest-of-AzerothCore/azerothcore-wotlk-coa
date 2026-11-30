/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionBattlegroundCombat.h"
#include "AscensionBattlegroundBrackets.h"
#include "AscensionBattlegroundBracketsPolicy.h"
#include "Battleground.h"
#include "Map.h"
#include "Player.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Unit.h"
#include <atomic>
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

    bool SpellSkipsCatchUp(SpellInfo const* spell, bool healing, bool absorb)
    {
        if (spell->HasAura(SPELL_AURA_PERIODIC_DAMAGE_PERCENT))
            return true;

        if (spell->AscensionInheritsResolvedAmount)
            return true;

        uint8 const channel = absorb ? BG_CATCH_UP_SKIP_ABSORB
            : (healing ? BG_CATCH_UP_SKIP_HEAL : BG_CATCH_UP_SKIP_DAMAGE);
        if ((spell->AscensionBattlegroundCatchUpSkip & channel) != 0)
            return true;

        if (healing && (spell->HasEffect(SPELL_EFFECT_HEALTH_LEECH) || spell->HasAura(SPELL_AURA_PERIODIC_LEECH)))
            return true;

        if (healing && (spell->HasEffect(SPELL_EFFECT_HEAL_PCT) || spell->HasEffect(SPELL_EFFECT_HEAL_MAX_HEALTH) ||
            spell->HasAura(SPELL_AURA_OBS_MOD_HEALTH)))
            return true;

        return false;
    }

    bool ShouldScale(Unit const* source, Unit const* target, SpellInfo const* spell, bool healing, bool absorb)
    {
        if (!source || !target || AscensionBattlegroundCombat::SharedTopLevel(source, target) == 0)
            return false;

        if (source->IsHostileTo(target) == healing)
            return false;

        if (spell && SpellSkipsCatchUp(spell, healing, absorb))
            return false;

        return true;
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

        uint8 const bits = RankCatchUpDirectionBits.load(std::memory_order_relaxed);
        if (bits == 0 || !caster->IsPlayer() || !spell || effIndex >= MAX_SPELL_EFFECTS || basePoints <= 0)
            return basePoints;

        float const ratio = caster->GetBattlegroundOutputRatio();
        if (!(ratio > 1.0f))
            return basePoints;

        uint32 const effect = spell->Effects[effIndex].Effect;
        if (effect != SPELL_EFFECT_SCHOOL_DAMAGE && effect != SPELL_EFFECT_HEAL)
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
}
