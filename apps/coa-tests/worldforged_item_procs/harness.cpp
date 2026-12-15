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
    assert(WorldforgedWhetstoneEnchant(201176) == 1005);
    for (uint32 id : { 312474u, 316474u, 320474u })
        assert(WorldforgedWhetstoneEnchant(id) == 25189);
    assert(WorldforgedWhetstoneEnchant(312475) == 0);
    std::span<WorldforgedMarkerEnchant const> markers = WorldforgedWhetstoneMarkerEnchants();
    assert(markers.size() == 4);
    for (WorldforgedMarkerEnchant const& entry : markers)
        assert(WorldforgedWhetstoneEnchant(entry.marker) == entry.enchant);
    assert(WorldforgedWhetstonePassiveEnchant(201174) == 1005);
    assert(WorldforgedWhetstonePassiveEnchant(312475) == 25189);
    for (uint32 id : { 316475u, 320475u, 201176u })
        assert(WorldforgedWhetstonePassiveEnchant(id) == 0);

    uint32 const essences[][2] = { { 901981, 901973 }, { 313918, 313919 }, { 317918, 317919 }, { 321918, 321919 } };
    for (auto const& essence : essences)
        assert(WorldforgedCorruptedEssence(essence[0]) == essence[1]);
    assert(WorldforgedCorruptedEssence(901974) == 0);
    uint32 stacks = 0;
    uint32 const expectedStacks[] = { 1, 2, 3, 4, 0, 1, 2, 3, 4, 0 };
    for (uint32 expected : expectedStacks)
    {
        stacks = WorldforgedEssenceResets(stacks, 5) ? 0 : stacks + 1;
        assert(stacks == expected);
    }

    assert(WorldforgedIsInstantCast(0, false));
    assert(!WorldforgedIsInstantCast(0, true));
    assert(!WorldforgedIsInstantCast(1500, false));

    uint32 const collars[][2] = { { 202070, 202071 }, { 312599, 312600 }, { 316599, 316600 }, { 320599, 320600 } };
    for (auto const& collar : collars)
        assert(WorldforgedNibyCollarBuff(collar[0]) == collar[1]);
    assert(WorldforgedNibyCollarBuff(202071) == 0);

    uint32 const blaze[][2] = { { 321801, 321802 }, { 317801, 317802 }, { 313801, 313802 }, { 985804, 985805 },
        { 985803, 985805 } };
    std::span<uint32 const> runners = WorldforgedBlazeRunnersAuras();
    assert(runners.size() == std::size(blaze));
    for (std::size_t i = 0; i < runners.size(); ++i)
    {
        assert(runners[i] == blaze[i][0]);
        assert(WorldforgedBlazeRunningDamage(runners[i]) == blaze[i][1]);
    }
    assert(WorldforgedBlazeRunningDamage(985806) == 0);

    uint32 fired = 0;
    for (uint32 attack = 1; attack <= 30; ++attack)
        if (WorldforgedMoltenFangFires(attack))
        {
            assert(attack % 10 == 0);
            ++fired;
        }
    assert(fired == 3 && !WorldforgedMoltenFangFires(0));

    for (uint32 id : { 901954u, 313878u, 317878u, 321878u, 355092u, 313572u, 317572u, 321572u })
        assert(WorldforgedFollowUpSpell(id) == id + 1);
    for (uint32 id : { 313879u, 313573u, 313877u })
        assert(WorldforgedFollowUpSpell(id) == 0);

    std::cout << "PASS: Worldforged item procs fire only from their own use spells, consume their marks, "
                 "pick the whetstone tier, map each whetstone trinket to its enchant, reset Corrupted Essence on "
                 "its fifth stack, skip channeled spells for instant casts, buff the collar's demon, burn with the "
                 "worn Blaze Runners rank, fire Molten Fang on every 10th attack and grant the next spell for "
                 "Spirited Shard and Heart of the Warpwood\n";
    return 0;
}
