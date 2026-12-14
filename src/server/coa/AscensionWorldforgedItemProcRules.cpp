/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionWorldforgedItemProcRules.h"

namespace
{
struct SpellPair
{
    uint32 aura;
    uint32 spell;
};

constexpr SpellPair RequiredProcSpells[] =
{
    { 202044, 202042 },
    { 312558, 312555 },
    { 316558, 316555 },
    { 320558, 320555 },
    { 304031, 304032 },
    { 313026, 313031 },
    { 317026, 317031 },
    { 321026, 321031 },
    { 201144, 201142 },
    { 312425, 312421 },
    { 316425, 316421 },
    { 320425, 320421 },
};

constexpr SpellPair ConsumedMarks[] =
{
    { 202118, 202116 },
    { 312678, 312676 },
    { 316678, 316676 },
    { 320678, 320676 },
};

constexpr SpellPair CorruptedEssences[] =
{
    { 901981, 901973 },
    { 313918, 313919 },
    { 317918, 317919 },
    { 321918, 321919 },
};

constexpr SpellPair NibyCollarBuffs[] =
{
    { 202070, 202071 },
    { 312599, 312600 },
    { 316599, 316600 },
    { 320599, 320600 },
};

constexpr SpellPair BlazeRunningDamage[] =
{
    { 321801, 321802 },
    { 317801, 317802 },
    { 313801, 313802 },
    { 985804, 985805 },
    { 985803, 985805 },
};

constexpr uint32 BlazeRunnersAuras[] = { 321801, 317801, 313801, 985804, 985803 };

constexpr uint32 MoltenFangAttackInterval = 10;

constexpr uint32 SpellsGrantingTheNextSpell[] =
{
    901954, 313878, 317878, 321878,
    355092, 313572, 317572, 321572,
};

constexpr uint32 WhetstoneTierOnePassive = 312475;

constexpr WorldforgedTierDamage WhetstoneTierDamage[] =
{
    { 320474, 320476 },
    { 316474, 316476 },
};

constexpr WorldforgedMarkerEnchant WhetstoneMarkerEnchants[] =
{
    { 201176, 1005 },
    { 312474, 25189 },
    { 316474, 25189 },
    { 320474, 25189 },
};

constexpr SpellPair WhetstonePassiveEnchants[] =
{
    { 201174, 1005 },
    { 312475, 25189 },
};

template <typename Entry, std::size_t Size>
Entry const* Find(Entry const (&entries)[Size], uint32 aura)
{
    for (Entry const& entry : entries)
        if (entry.aura == aura)
            return &entry;
    return nullptr;
}
}

uint32 WorldforgedRequiredProcSpell(uint32 auraId)
{
    SpellPair const* pair = Find(RequiredProcSpells, auraId);
    return pair ? pair->spell : 0;
}

uint32 WorldforgedConsumedMark(uint32 auraId)
{
    SpellPair const* pair = Find(ConsumedMarks, auraId);
    return pair ? pair->spell : 0;
}

std::span<WorldforgedTierDamage const> WorldforgedWhetstoneTierDamage(uint32 auraId)
{
    if (auraId != WhetstoneTierOnePassive)
        return {};
    return WhetstoneTierDamage;
}

uint32 WorldforgedCorruptedEssence(uint32 auraId)
{
    SpellPair const* pair = Find(CorruptedEssences, auraId);
    return pair ? pair->spell : 0;
}

bool WorldforgedIsInstantCast(int32 castTime, bool channeled)
{
    return castTime == 0 && !channeled;
}

bool WorldforgedEssenceResets(uint32 stacks, uint32 maxStacks)
{
    return stacks + 1 >= maxStacks;
}

uint32 WorldforgedWhetstoneEnchant(uint32 markerAura)
{
    for (WorldforgedMarkerEnchant const& entry : WhetstoneMarkerEnchants)
        if (entry.marker == markerAura)
            return entry.enchant;
    return 0;
}

std::span<WorldforgedMarkerEnchant const> WorldforgedWhetstoneMarkerEnchants()
{
    return WhetstoneMarkerEnchants;
}

uint32 WorldforgedWhetstonePassiveEnchant(uint32 passiveAura)
{
    SpellPair const* pair = Find(WhetstonePassiveEnchants, passiveAura);
    return pair ? pair->spell : 0;
}

uint32 WorldforgedNibyCollarBuff(uint32 collarAura)
{
    SpellPair const* pair = Find(NibyCollarBuffs, collarAura);
    return pair ? pair->spell : 0;
}

uint32 WorldforgedBlazeRunningDamage(uint32 bootsAura)
{
    SpellPair const* pair = Find(BlazeRunningDamage, bootsAura);
    return pair ? pair->spell : 0;
}

std::span<uint32 const> WorldforgedBlazeRunnersAuras()
{
    return BlazeRunnersAuras;
}

bool WorldforgedMoltenFangFires(uint32 landedAttacks)
{
    return landedAttacks && landedAttacks % MoltenFangAttackInterval == 0;
}

uint32 WorldforgedFollowUpSpell(uint32 spellId)
{
    for (uint32 id : SpellsGrantingTheNextSpell)
        if (id == spellId)
            return spellId + 1;
    return 0;
}
