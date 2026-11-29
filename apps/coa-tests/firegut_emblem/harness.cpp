#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
using uint32 = std::uint32_t;
using int32 = std::int32_t;
constexpr int32 ITEM_CLASS_WEAPON = 2;
struct SpellInfo
{
    uint32 Id = 0;
    int32 EquippedItemClass = ITEM_CLASS_WEAPON;
    int32 EquippedItemSubClassMask = 0;
    int32 EquippedItemInventoryTypeMask = 0;
};

// ACTUAL_SOURCE

SpellInfo Weapon(uint32 id)
{
    SpellInfo info;
    info.Id = id;
    info.EquippedItemSubClassMask = 173555;
    info.EquippedItemInventoryTypeMask = 8192;
    return info;
}

int main()
{
    for (uint32 id : { 201179u, 312481u, 316481u, 320481u })
    {
        SpellInfo breath = Weapon(id);
        ApplyAscensionFiregutEmblemContract(&breath);
        assert(breath.EquippedItemClass == -1);
        assert(breath.EquippedItemSubClassMask == 0 && breath.EquippedItemInventoryTypeMask == 0);
        ApplyAscensionFiregutEmblemContract(&breath);
        assert(breath.EquippedItemClass == -1);
    }

    for (uint32 id : { 201178u, 201175u, 312476u, 16782u })
    {
        SpellInfo other = Weapon(id);
        ApplyAscensionFiregutEmblemContract(&other);
        assert(other.EquippedItemClass == ITEM_CLASS_WEAPON);
        assert(other.EquippedItemSubClassMask == 173555 && other.EquippedItemInventoryTypeMask == 8192);
    }

    SpellInfo armor = Weapon(201179);
    armor.EquippedItemClass = 4;
    ApplyAscensionFiregutEmblemContract(&armor);
    assert(armor.EquippedItemClass == 4 && armor.EquippedItemSubClassMask == 173555);

    ApplyAscensionFiregutEmblemContract(nullptr);
    std::cout << "PASS: Firegut Emblem breaths drop the weapon requirement; other spells keep theirs\n";
    return 0;
}
