/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionWorldforgedSpellContracts.h"
#include "DBCStores.h"
#include "SpellInfo.h"
#include <algorithm>
#include <cstddef>
#include <iterator>

namespace
{
constexpr uint32 BowProcsWithMeleeDamageClass[] = { 304243, 313439, 317439, 321439 };
constexpr uint32 RangedProcsOutsideRangedSlot[] = { 304070, 313102, 317102, 321102, 304113, 313186, 317186, 321186,
    202024, 312521, 316521, 320521 };
constexpr uint32 RangedProcsWithoutDamageClass[] = { 901964, 313894, 317894, 321894, 313289, 317289, 321289 };
constexpr uint32 ThistlefurFurShroudThorns[] = { 303065, 312881, 316881, 320881 };
constexpr uint32 ScorchedGreatbladeFieryCharge = 201063;

struct TickRaise
{
    uint32 id;
    int32 before;
    int32 after;
};

constexpr TickRaise BranchOfMourningTicks[] = { { 312430, 50, 69 }, { 316430, 58, 77 }, { 320430, 65, 84 } };

constexpr TickRaise ShenDralarArcaneBoltDamage[] = { { 313894, 29, 75 }, { 317894, 29, 97 }, { 321894, 29, 111 } };

struct HealRaise
{
    uint32 id;
    int32 basePoints;
    int32 dieSides;
    int32 newBasePoints;
    int32 newDieSides;
};

constexpr HealRaise MoltenflowTomeHeals[] = { { 312373, 44, 13, 72, 26 }, { 316373, 51, 15, 83, 30 },
    { 320373, 57, 17, 96, 34 } };

constexpr uint32 EldarasStargazerTiers[] = { 312272, 316272, 320272 };
constexpr int32 EldarasStargazerShortDuration = 8000;
constexpr uint32 TwelveSecondDuration = 29;

struct BabyMurlocSummon
{
    uint32 id;
    uint32 durationEntry;
};

constexpr BabyMurlocSummon BabyMurlocSummons[] = { { 304184, 1 }, { 313330, 8 }, { 317330, 18 }, { 321330, 63 } };
constexpr int32 BabyMurlocDbcDuration = 30000;
constexpr int32 MissingBabyMurlocEntry = 304184;
constexpr int32 BabyMurlocEntry = 18152;

struct ManaTick
{
    uint32 id;
    AuraType aura;
    int32 basePoints;
};

constexpr ManaTick CorruptedDragonEyeManaTicks[] = { { 304176, SPELL_AURA_PERIODIC_ENERGIZE, 49 },
    { 313313, SPELL_AURA_MOD_POWER_REGEN, 62 }, { 317313, SPELL_AURA_MOD_POWER_REGEN, 71 },
    { 321313, SPELL_AURA_MOD_POWER_REGEN, 81 } };
constexpr uint32 OneSecondTick = 1000;

constexpr uint32 InfernalFangProcs[] = { 201106, 312368, 316368, 320368 };
constexpr uint32 InfernalFangStrike = 201107;

constexpr uint32 CharredBarrelFireDamage = 201122;

constexpr uint32 MoltenFangCounters[] = { 313810, 317810, 321810, 985810 };
constexpr int32 MoltenFangDbcDuration = 12000;
constexpr uint32 PermanentDuration = 21;

constexpr uint32 NibyTrainingCollars[] = { 202070, 312599, 316599, 320599 };
constexpr uint32 NibyCollarRecheck = 5000;

template <std::size_t Size>
bool Listed(uint32 const (&ids)[Size], uint32 id)
{
    return std::find(std::begin(ids), std::end(ids), id) != std::end(ids);
}

template <typename Entry, std::size_t Size>
Entry const* Find(Entry const (&entries)[Size], uint32 id)
{
    for (Entry const& entry : entries)
        if (entry.id == id)
            return &entry;
    return nullptr;
}

void UseRangedAttackPower(SpellInfo* spellInfo)
{
    if (spellInfo->SpellFamilyName != SPELLFAMILY_GENERIC)
        return;

    uint32 const id = spellInfo->Id;
    if ((Listed(BowProcsWithMeleeDamageClass, id) && spellInfo->DmgClass == SPELL_DAMAGE_CLASS_MELEE) ||
        (Listed(RangedProcsOutsideRangedSlot, id) && spellInfo->DmgClass == SPELL_DAMAGE_CLASS_RANGED) ||
        (Listed(RangedProcsWithoutDamageClass, id) && spellInfo->DmgClass == SPELL_DAMAGE_CLASS_NONE))
        spellInfo->UseRangedAttackPowerForDamage = true;
}

void UseMeleeStatsForCloakThorns(SpellInfo* spellInfo)
{
    if (Listed(ThistlefurFurShroudThorns, spellInfo->Id) && spellInfo->SpellFamilyName == SPELLFAMILY_GENERIC &&
        spellInfo->DmgClass == SPELL_DAMAGE_CLASS_RANGED && spellInfo->EquippedItemClass == -1 &&
        !spellInfo->HasAttribute(SPELL_ATTR0_USES_RANGED_SLOT))
        spellInfo->EquippedItemSubClassMask = 0;
}

void MatchFieryChargeTiers(SpellInfo* spellInfo)
{
    if (spellInfo->Id == ScorchedGreatbladeFieryCharge && spellInfo->SpellFamilyName == SPELLFAMILY_HUNTER &&
        spellInfo->DmgClass == SPELL_DAMAGE_CLASS_RANGED)
        spellInfo->DmgClass = SPELL_DAMAGE_CLASS_MELEE;
}

void RaiseBranchOfMourningTick(SpellInfo* spellInfo)
{
    TickRaise const* tick = Find(BranchOfMourningTicks, spellInfo->Id);
    SpellEffectInfo& effect = spellInfo->Effects[EFFECT_0];
    if (tick && spellInfo->SpellFamilyName == SPELLFAMILY_PRIEST && effect.IsAura(SPELL_AURA_PERIODIC_DAMAGE) &&
        effect.BasePoints == tick->before)
        effect.BasePoints = tick->after;
}

void RaiseShenDralarArcaneBolt(SpellInfo* spellInfo)
{
    TickRaise const* bolt = Find(ShenDralarArcaneBoltDamage, spellInfo->Id);
    SpellEffectInfo& effect = spellInfo->Effects[EFFECT_0];
    if (bolt && spellInfo->SpellFamilyName == SPELLFAMILY_GENERIC && effect.Effect == SPELL_EFFECT_SCHOOL_DAMAGE &&
        effect.BasePoints == bolt->before && effect.DieSides == 1)
        effect.BasePoints = bolt->after;
}

void RaiseMoltenflowTomeHeal(SpellInfo* spellInfo)
{
    HealRaise const* heal = Find(MoltenflowTomeHeals, spellInfo->Id);
    SpellEffectInfo& effect = spellInfo->Effects[EFFECT_0];
    if (!heal || spellInfo->SpellFamilyName != SPELLFAMILY_SHAMAN || effect.Effect != SPELL_EFFECT_HEAL ||
        effect.BasePoints != heal->basePoints || effect.DieSides != heal->dieSides)
        return;

    effect.BasePoints = heal->newBasePoints;
    effect.DieSides = heal->newDieSides;
}

void ExtendEldarasStargazer(SpellInfo* spellInfo)
{
    if (Listed(EldarasStargazerTiers, spellInfo->Id) && spellInfo->SpellFamilyName == SPELLFAMILY_SHAMAN &&
        spellInfo->Effects[EFFECT_0].IsAura(SPELL_AURA_MOD_RATING) &&
        spellInfo->GetMaxDuration() == EldarasStargazerShortDuration)
        spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(TwelveSecondDuration);
}

void SummonBabyMurloc(SpellInfo* spellInfo)
{
    BabyMurlocSummon const* summon = Find(BabyMurlocSummons, spellInfo->Id);
    SpellEffectInfo& effect = spellInfo->Effects[EFFECT_0];
    if (!summon || spellInfo->SpellFamilyName != SPELLFAMILY_GENERIC || effect.Effect != SPELL_EFFECT_SUMMON ||
        spellInfo->GetMaxDuration() != BabyMurlocDbcDuration)
        return;

    spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(summon->durationEntry);
    if (effect.MiscValue == MissingBabyMurlocEntry)
        effect.MiscValue = BabyMurlocEntry;
}

void TickCorruptedDragonEyeMana(SpellInfo* spellInfo)
{
    ManaTick const* tick = Find(CorruptedDragonEyeManaTicks, spellInfo->Id);
    SpellEffectInfo& effect = spellInfo->Effects[EFFECT_0];
    if (!tick || spellInfo->SpellFamilyName != SPELLFAMILY_DRUID || !effect.IsAura(tick->aura))
        return;

    effect.ApplyAuraName = SPELL_AURA_PERIODIC_ENERGIZE;
    effect.MiscValue = POWER_MANA;
    effect.Amplitude = OneSecondTick;
    effect.BasePoints = tick->basePoints;
}

void ProcInfernalFangStrike(SpellInfo* spellInfo)
{
    SpellEffectInfo& effect = spellInfo->Effects[EFFECT_0];
    if (Listed(InfernalFangProcs, spellInfo->Id) && effect.IsAura(SPELL_AURA_ASCENSION_PROC_PERCENT_EVENT) &&
        effect.TriggerSpell == InfernalFangStrike)
        effect.ApplyAuraName = SPELL_AURA_PROC_TRIGGER_SPELL;
}

void KeepMoltenFangCounting(SpellInfo* spellInfo)
{
    if (Listed(MoltenFangCounters, spellInfo->Id) &&
        spellInfo->Effects[EFFECT_0].IsAura(SPELL_AURA_PROC_TRIGGER_SPELL) &&
        spellInfo->GetMaxDuration() == MoltenFangDbcDuration)
        spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(PermanentDuration);
}

void RecheckNibyCollarDemon(SpellInfo* spellInfo)
{
    SpellEffectInfo& effect = spellInfo->Effects[EFFECT_0];
    if (!Listed(NibyTrainingCollars, spellInfo->Id) || !effect.IsAura(SPELL_AURA_DUMMY))
        return;

    effect.ApplyAuraName = SPELL_AURA_PERIODIC_DUMMY;
    effect.Amplitude = NibyCollarRecheck;
}

void CopyAutoShotDamageToCharredBarrel(SpellInfo* spellInfo)
{
    if (spellInfo->Id != CharredBarrelFireDamage || spellInfo->SpellFamilyName != SPELLFAMILY_PRIEST ||
        spellInfo->Effects[EFFECT_0].Effect != SPELL_EFFECT_SCHOOL_DAMAGE)
        return;
    spellInfo->AttributesEx2 |= SPELL_ATTR2_CANT_CRIT;
    spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_CASTER_MODIFIERS;
    spellInfo->AscensionInheritsResolvedAmount = true;
    spellInfo->AscensionInheritsPowerScaling = true;
}
}

void ApplyWorldforgedItemSpellContracts(SpellInfo* spellInfo)
{
    if (!spellInfo)
        return;

    UseRangedAttackPower(spellInfo);
    UseMeleeStatsForCloakThorns(spellInfo);
    MatchFieryChargeTiers(spellInfo);
    RaiseBranchOfMourningTick(spellInfo);
    RaiseShenDralarArcaneBolt(spellInfo);
    RaiseMoltenflowTomeHeal(spellInfo);
    ExtendEldarasStargazer(spellInfo);
    SummonBabyMurloc(spellInfo);
    TickCorruptedDragonEyeMana(spellInfo);
    ProcInfernalFangStrike(spellInfo);
    KeepMoltenFangCounting(spellInfo);
    RecheckNibyCollarDemon(spellInfo);
    CopyAutoShotDamageToCharredBarrel(spellInfo);
}
