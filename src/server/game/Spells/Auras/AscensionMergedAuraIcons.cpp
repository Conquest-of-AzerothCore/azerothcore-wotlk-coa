/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionMergedAuraIcons.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Unit.h"
#include <algorithm>
#include <bit>
#include <cstdlib>
#include <map>
#include <tuple>

namespace
{
constexpr uint32 SPELL_XOROTH_HELLFIRE_IMP = 805916;
constexpr uint32 FIRST_RAID_AURA_GROUP = 2000180;
constexpr uint32 LAST_RAID_AURA_GROUP = 2000185;

bool SharesOneIcon(uint32 spellId)
{
    return spellId == SPELL_XOROTH_HELLFIRE_IMP;
}

bool IsCappedForPlayersOnly(AuraType auraType)
{
    switch (auraType)
    {
        case SPELL_AURA_MOD_CRIT_PCT:
        case SPELL_AURA_MOD_WEAPON_CRIT_PERCENT:
        case SPELL_AURA_MOD_SPELL_CRIT_CHANCE:
        case SPELL_AURA_ASCENSION_MOD_HIT_CHANCE_ALL_PCT:
        case SPELL_AURA_MOD_HIT_CHANCE:
        case SPELL_AURA_MOD_SPELL_HIT_CHANCE:
            return true;
        default:
            return false;
    }
}

bool MiscValueIsSchoolMask(AuraType auraType)
{
    return auraType == SPELL_AURA_MOD_DAMAGE_PERCENT_DONE || auraType == SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN;
}

uint32 GetCappedRaidGroup(Unit const& target, AuraEffect const& effect)
{
    if (!effect.GetSpellInfo()->Effects[effect.GetEffIndex()].IsAreaAuraEffect() ||
        (!target.IsPlayer() && IsCappedForPlayersOnly(effect.GetAuraType())))
        return 0;

    std::map<SpellGroup, int32> groups;
    if (!sSpellMgr->AddSameEffectStackRuleSpellGroups(effect.GetSpellInfo(), effect.GetEffIndex(),
        effect.GetAuraType(), effect.GetAmount(), groups))
        return 0;

    uint32 const group = uint32(groups.begin()->first);
    return group >= FIRST_RAID_AURA_GROUP && group <= LAST_RAID_AURA_GROUP ? group : 0;
}

template <typename Predicate>
bool AnyAppliedEffect(AuraApplication const& application, Predicate const& predicate)
{
    for (uint8 index = 0; index < MAX_SPELL_EFFECTS; ++index)
        if (application.HasEffect(index))
            if (AuraEffect const* effect = application.GetBase()->GetEffect(index))
                if (predicate(*effect))
                    return true;
    return false;
}

bool HasRaidEffect(AuraApplication const& application, bool capped)
{
    return AnyAppliedEffect(application, [&](AuraEffect const& effect)
        {
            return (GetCappedRaidGroup(*application.GetTarget(), effect) != 0) == capped;
        });
}

auto GetIconPriority(AuraApplication const& application, AuraEffect const& effect)
{
    return std::make_tuple(std::abs(effect.GetAmount()), HasRaidEffect(application, false),
        std::popcount(application.GetEffectMask()), application.IsSelfcasted(), -int32(application.GetSlot()));
}

bool CoversSameStat(Unit const& target, AuraEffect const& covering, AuraEffect const& covered)
{
    return covering.GetAuraType() == covered.GetAuraType() &&
        GetCappedRaidGroup(target, covering) == GetCappedRaidGroup(target, covered) &&
        (!MiscValueIsSchoolMask(covered.GetAuraType()) ||
            (covering.GetMiscValue() & covered.GetMiscValue()) == covered.GetMiscValue());
}

bool IsCoveredByAnotherIcon(AuraApplication const& application, AuraEffect const& effect)
{
    Unit& target = *application.GetTarget();
    return std::ranges::any_of(*target.GetVisibleAuras(), [&](auto const& entry)
        {
            AuraApplication const& visible = *entry.second;
            return &visible != &application && AnyAppliedEffect(visible, [&](AuraEffect const& other)
                {
                    return CoversSameStat(target, other, effect) &&
                        GetIconPriority(visible, other) > GetIconPriority(application, effect);
                });
        });
}

bool IsCappedRaidIcon(AuraApplication const& application)
{
    return HasRaidEffect(application, true) && !HasRaidEffect(application, false) &&
        !AnyAppliedEffect(application, [&](AuraEffect const& effect)
        {
            return !IsCoveredByAnotherIcon(application, effect);
        });
}

void ReevaluateRaidIcons(Unit& target)
{
    for (auto const& [slot, visible] : *target.GetVisibleAuras())
    {
        bool const hidden = IsCappedRaidIcon(*visible);
        if (visible->IsIconHidden() == hidden)
            continue;
        visible->SetIconHidden(hidden);
        target.UpdateAuraForGroup(slot);
    }
}
}

namespace Ascension::MergedAuraIcons
{
SentIcon Resolve(AuraApplication const& application)
{
    uint32 const spellId = application.GetBase()->GetId();
    if (!SharesOneIcon(spellId))
        return { false, application.IsIconHidden(), 0 };

    AuraApplication const* shown = nullptr;
    uint32 count = 0;
    for (auto const& [slot, visible] : *application.GetTarget()->GetVisibleAuras())
    {
        (void)slot;
        if (visible->GetBase()->GetId() != spellId)
            continue;
        if (!shown)
            shown = visible;
        ++count;
    }
    return { true, shown != &application, uint8(std::min<uint32>(count, 255)) };
}

void RefreshShownIcon(AuraApplication const& changed)
{
    uint32 const spellId = changed.GetBase()->GetId();
    if (!SharesOneIcon(spellId))
    {
        if (HasRaidEffect(changed, true))
            ReevaluateRaidIcons(*changed.GetTarget());
        return;
    }

    for (auto const& [slot, visible] : *changed.GetTarget()->GetVisibleAuras())
    {
        (void)slot;
        if (visible == &changed || visible->GetBase()->GetId() != spellId)
            continue;
        visible->SetNeedClientUpdate();
        changed.GetTarget()->UpdateAuraForGroup(visible->GetSlot());
        return;
    }
}

AuraApplication const* GetShownIcon(Unit& target, uint8 slot)
{
    AuraApplication const* application = target.GetVisibleAura(slot);
    return application && !Resolve(*application).hidden ? application : nullptr;
}

void UpdateCappedRaidIcons(Unit& target)
{
    if (std::ranges::any_of(*target.GetVisibleAuras(), [](auto const& entry)
        {
            return entry.second->IsNeedClientUpdate() && HasRaidEffect(*entry.second, true);
        }))
        ReevaluateRaidIcons(target);
}
}
