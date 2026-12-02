/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionWorldforgedItemProcRules.h"
#include <algorithm>
#include <iterator>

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

constexpr uint32 ShenDralarArcaneBolts[] = { 901964, 313894, 317894, 321894 };
constexpr uint32 ShenDralarBaseItemLevel = 47;
constexpr int32 ShenDralarBaseDamage = 30;
constexpr int32 ShenDralarDamagePerItemLevel = 2;

constexpr uint32 WhetstoneTierOnePassive = 312475;

constexpr WorldforgedTierDamage WhetstoneTierDamage[] =
{
    { 320474, 320476 },
    { 316474, 316476 },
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

int32 WorldforgedItemLevelDamage(uint32 spellId, uint32 itemLevel)
{
    bool const known = std::find(std::begin(ShenDralarArcaneBolts), std::end(ShenDralarArcaneBolts), spellId) !=
        std::end(ShenDralarArcaneBolts);
    if (!known || itemLevel <= ShenDralarBaseItemLevel)
        return 0;
    return ShenDralarBaseDamage + ShenDralarDamagePerItemLevel * int32(itemLevel - ShenDralarBaseItemLevel);
}
