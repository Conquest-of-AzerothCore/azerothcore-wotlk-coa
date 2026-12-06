#include "../../../src/server/game/Maps/DungeonModePolicy.h"
#include "../../../src/server/game/Spells/DungeonSpellReach.h"
#include <cassert>
#include <cstdint>

struct SpellRangeEntry
{
    float RangeMin[2];
    float RangeMax[2];
    std::uint32_t Flags;
};

struct Target
{
    bool hostile;
};

struct Caster
{
    bool IsHostileTo(Target const* target) const { return target->hostile; }
};

static void CheckSpellReach()
{
    using namespace DungeonMode;
    using namespace DungeonSpellReach;

    SpellRangeEntry const original{{0, 0}, {40, 25}, 0};
    SpellRangeEntry const corrected{{5, 10}, {20, 45}, 2};
    Limit const limit{&original, &corrected, Heroic, Heroic};

    SpellRangeEntry const aiRange = ConservativeRange(original, corrected);
    assert(aiRange.RangeMax[0] == 20 && aiRange.RangeMax[1] == 25);

    Caster const caster;
    Target const hostile{true};
    Target const friendly{false};
    Target const* noTarget = nullptr;
    for (auto mode : {Normal, Mythic, Manastorm})
    {
        auto const* range = limit.RangeForMode(mode);
        assert(range->RangeMax[RangeSlot(&caster, &hostile)] == 40);
        assert(range->RangeMax[RangeSlot(&caster, &friendly)] == 25);
        assert(range->RangeMin[RangeSlot(&caster, &hostile)] == 0 && range->Flags == original.Flags);
    }

    auto const* range = limit.RangeForMode(Heroic);
    assert(range->RangeMax[RangeSlot(&caster, &hostile)] == 20);
    assert(range->RangeMax[RangeSlot(&caster, &friendly)] == 45);
    assert(range->RangeMax[RangeSlot(&caster, noTarget)] == 45);
    assert(range->RangeMin[RangeSlot(&caster, &hostile)] == 5 && range->Flags == corrected.Flags);
}

int main()
{
    using namespace DungeonMode;
    assert(Of(true, 0, false) == Normal);
    assert(Of(true, SpawnModeHeroic, false) == Heroic);
    assert(Of(true, SpawnModeMythic, false) == Mythic);
    assert(Of(true, 3, false) == Normal);
    assert(Of(true, 0, true) == Manastorm);
    assert(Of(true, SpawnModeHeroic, true) == Manastorm);
    assert(Of(true, SpawnModeMythic, true) == Manastorm);
    assert(Of(false, 0, true) == Manastorm);
    assert(Of(false, 0, false) == Normal);
    assert(Of(false, SpawnModeHeroic, false) == Normal);
    assert(Of(false, SpawnModeMythic, false) == Normal);

    assert(All == 0x0F);
    assert((Normal | Heroic | Mythic | Manastorm) == All);
    assert(Allows(All, Normal) && Allows(All, Heroic) && Allows(All, Mythic) && Allows(All, Manastorm));
    assert(Allows(Manastorm, Of(true, 0, true)));
    assert(!Allows(Manastorm, Of(true, 0, false)));
    assert(!Allows(Normal, Of(true, 0, true)));
    assert(Allows(Heroic | Mythic, Of(true, SpawnModeHeroic, false)));
    assert(Allows(Heroic | Mythic, Of(true, SpawnModeMythic, false)));
    assert(!Allows(Heroic | Mythic, Of(true, 0, false)));
    assert(!Allows(Heroic | Mythic, Of(true, 0, true)));
    assert(!Allows(0, Normal));

    assert(CoversAll(All));
    assert(!CoversAll(Normal | Heroic | Mythic));
    assert(!CoversAll(0));

    assert(IsValid(Normal) && IsValid(Manastorm) && IsValid(All));
    assert(!IsValid(0));
    assert(!IsValid(0x10));
    assert(!IsValid(0x1F));
    assert(!IsValid(256));
    CheckSpellReach();
    return 0;
}
