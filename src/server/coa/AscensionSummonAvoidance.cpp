/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "Pet.h"
#include "PetDefines.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraDefines.h"
#include "SpellAuras.h"
#include "TemporarySummon.h"
#include <algorithm>
#include <array>
#include <vector>

namespace
{
enum SummonAvoidanceOverrideEntry : uint32
{
    NPC_ABOMINATION        = 50068,
    NPC_SERPENT_WARD       = 50105,
    NPC_SERPENT_WARD_GUARD = 50587,
    NPC_SPECTRAL_SCYTHE    = 250305,
    NPC_MIMIC_WARD         = 300659,
};

enum SummonAvoidanceSpell : uint32
{
    SPELL_HUNTER_PET_AVOIDANCE    = SPELL_DK_AVOIDANCE,
    SPELL_STRONG_AVOIDANCE        = 680927,
    SPELL_SPECTRAL_SCYTHE_PASSIVE = 500485,
    SPELL_MECHANICAL_WARD         = 992173,
};

struct SummonAvoidanceOverride
{
    uint32 entry;
    uint32 spell;
};

constexpr std::array<SummonAvoidanceOverride, 5> SummonAvoidanceOverrides =
{{
    { NPC_ABOMINATION,        SPELL_STRONG_AVOIDANCE },
    { NPC_SERPENT_WARD,       SPELL_MECHANICAL_WARD },
    { NPC_SERPENT_WARD_GUARD, SPELL_MECHANICAL_WARD },
    { NPC_SPECTRAL_SCYTHE,    SPELL_SPECTRAL_SCYTHE_PASSIVE },
    { NPC_MIMIC_WARD,         SPELL_MECHANICAL_WARD },
}};

uint32 SummonAvoidanceOverrideFor(uint32 entry)
{
    auto const match = std::find_if(SummonAvoidanceOverrides.begin(), SummonAvoidanceOverrides.end(),
        [entry](SummonAvoidanceOverride const& candidate) { return candidate.entry == entry; });
    return match != SummonAvoidanceOverrides.end() ? match->spell : 0;
}

bool HasAvoidanceAura(Unit const* unit)
{
    return unit->HasAuraType(SPELL_AURA_MOD_CREATURE_AOE_DAMAGE_AVOIDANCE) ||
        unit->HasAuraType(SPELL_AURA_MOD_AOE_DAMAGE_AVOIDANCE);
}

Player* SummonOwner(TempSummon const* summon)
{
    Unit* summoner = summon->GetSummonerUnit();
    return summoner ? summoner->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
}

bool IsEligibleNonGuardianSummon(Creature const* creature, TempSummon* summon, Player const* owner)
{
    if (creature->IsTrigger())
        return false;

    if (summon->m_Properties && summon->m_Properties->Type == SUMMON_TYPE_MINIPET)
        return false;

    if (creature->HasUnitTypeMask(UNIT_MASK_MINION))
        return true;

    return summon->GetTimer() > 0 && creature->IsFriendlyTo(owner);
}

void ApplyGuardianAvoidance(Guardian* guardian)
{
    if (!guardian || guardian->IsTrigger())
        return;

    if (uint32 const overrideSpell = SummonAvoidanceOverrideFor(guardian->GetEntry()))
    {
        if (!guardian->HasAura(overrideSpell))
            guardian->AddAura(overrideSpell, guardian);
        return;
    }

    if (HasAvoidanceAura(guardian))
        return;

    uint32 const spell = guardian->IsHunterPet() ? uint32(SPELL_HUNTER_PET_AVOIDANCE) : uint32(SPELL_PET_AVOIDANCE);
    guardian->AddAura(spell, guardian);
}

void ApplyNonGuardianAvoidance(Creature* creature)
{
    if (!creature->IsSummon() || creature->HasUnitTypeMask(UNIT_MASK_GUARDIAN))
        return;

    TempSummon* summon = creature->ToTempSummon();
    Player const* owner = summon ? SummonOwner(summon) : nullptr;
    if (!owner)
        return;

    if (uint32 const overrideSpell = SummonAvoidanceOverrideFor(creature->GetEntry()))
    {
        if (!creature->HasAura(overrideSpell))
            creature->AddAura(overrideSpell, creature);
        return;
    }

    if (!IsEligibleNonGuardianSummon(creature, summon, owner) || HasAvoidanceAura(creature))
        return;

    creature->AddAura(SPELL_PET_AVOIDANCE, creature);
}

void DeduplicateAvoidanceAuras(Unit* unit, Aura* applied)
{
    if (!unit || !applied)
        return;

    uint32 const appliedId = applied->GetId();
    if (appliedId != SPELL_PET_AVOIDANCE && appliedId != SPELL_HUNTER_PET_AVOIDANCE)
        return;

    std::vector<Aura*> duplicates;
    for (uint32 spellId : { uint32(SPELL_PET_AVOIDANCE), uint32(SPELL_HUNTER_PET_AVOIDANCE) })
    {
        auto const range = unit->GetOwnedAuras().equal_range(spellId);
        for (auto itr = range.first; itr != range.second; ++itr)
            if (itr->second != applied)
                duplicates.push_back(itr->second);
    }

    for (Aura* duplicate : duplicates)
        duplicate->Remove();
}
}

class ascension_summon_avoidance : public PlayerScript
{
public:
    ascension_summon_avoidance() : PlayerScript("ascension_summon_avoidance",
        {PLAYERHOOK_ON_AFTER_GUARDIAN_INIT_STATS_FOR_LEVEL}) { }

    void OnPlayerAfterGuardianInitStatsForLevel(Player*, Guardian* guardian) override
    {
        ApplyGuardianAvoidance(guardian);
    }
};

class ascension_summon_avoidance_unguarded : public AllCreatureScript
{
public:
    ascension_summon_avoidance_unguarded() : AllCreatureScript("ascension_summon_avoidance_unguarded") { }

    void OnCreatureAddWorld(Creature* creature) override
    {
        ApplyNonGuardianAvoidance(creature);
    }
};

class ascension_summon_avoidance_pet : public PetScript
{
public:
    ascension_summon_avoidance_pet() : PetScript("ascension_summon_avoidance_pet",
        {PETHOOK_CAN_UNLEARN_SPELL_SET}) { }

    bool CanUnlearnSpellSet(Pet*, uint32, uint32 spell) override
    {
        return spell != SPELL_HUNTER_PET_AVOIDANCE && spell != SPELL_PET_AVOIDANCE;
    }
};

class ascension_summon_avoidance_dedup : public UnitScript
{
public:
    ascension_summon_avoidance_dedup() : UnitScript("ascension_summon_avoidance_dedup", true,
        {UNITHOOK_ON_AURA_APPLY}) { }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        DeduplicateAvoidanceAuras(unit, aura);
    }
};

void AddSC_AscensionSummonAvoidance()
{
    new ascension_summon_avoidance();
    new ascension_summon_avoidance_unguarded();
    new ascension_summon_avoidance_pet();
    new ascension_summon_avoidance_dedup();
}
