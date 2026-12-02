#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <iostream>
#include <iterator>
#include <span>
using uint32 = std::uint32_t;
using int32 = std::int32_t;

// ACTUAL_HEADER

// ACTUAL_SOURCE

int main()
{
    uint32 const lens[][2] = { { 202044, 202042 }, { 312558, 312555 }, { 316558, 316555 }, { 320558, 320555 } };
    uint32 const boots[][2] = { { 304031, 304032 }, { 313026, 313031 }, { 317026, 317031 }, { 321026, 321031 } };
    uint32 const scythe[][2] = { { 201144, 201142 }, { 312425, 312421 }, { 316425, 316421 }, { 320425, 320421 } };
    for (auto const* group : { lens, boots, scythe })
        for (int i = 0; i < 4; ++i)
            assert(WorldforgedRequiredProcSpell(group[i][0]) == group[i][1]);
    assert(WorldforgedRequiredProcSpell(202045) == 0);
    assert(WorldforgedRequiredProcSpell(201143) == 0);

    uint32 const marks[][2] = { { 202118, 202116 }, { 312678, 312676 }, { 316678, 316676 }, { 320678, 320676 } };
    for (auto const& mark : marks)
        assert(WorldforgedConsumedMark(mark[0]) == mark[1]);
    assert(WorldforgedConsumedMark(202115) == 0);

    std::span<WorldforgedTierDamage const> tiers = WorldforgedWhetstoneTierDamage(312475);
    assert(tiers.size() == 2);
    assert(tiers[0].marker == 320474 && tiers[0].damage == 320476);
    assert(tiers[1].marker == 316474 && tiers[1].damage == 316476);
    for (uint32 id : { 201174u, 316475u, 320475u })
        assert(WorldforgedWhetstoneTierDamage(id).empty());

    uint32 const essences[][2] = { { 901981, 901973 }, { 313918, 313919 }, { 317918, 317919 }, { 321918, 321919 } };
    for (auto const& essence : essences)
        assert(WorldforgedCorruptedEssence(essence[0]) == essence[1]);
    assert(WorldforgedCorruptedEssence(901974) == 0);

    assert(WorldforgedItemLevelDamage(313894, 47) == 0);
    assert(WorldforgedItemLevelDamage(313894, 60) == 56);
    assert(WorldforgedItemLevelDamage(313894, 64) == 64);
    assert(WorldforgedItemLevelDamage(321894, 88) == 112);
    assert(WorldforgedItemLevelDamage(901964, 40) == 0);
    assert(WorldforgedItemLevelDamage(202945, 64) == 0);

    std::cout << "PASS: Worldforged item procs fire only from their own use spells, consume their marks, "
                 "pick the whetstone tier, cycle Corrupted Essence and scale Arcane Bolt by item level\n";
    return 0;
}
