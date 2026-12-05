#include "../../../src/server/game/Maps/DungeonModePolicy.h"
#include <cassert>
#include <cstdint>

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
    return 0;
}
