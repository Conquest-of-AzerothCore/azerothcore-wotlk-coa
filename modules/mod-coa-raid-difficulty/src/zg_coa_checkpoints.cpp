#include "AreaDefines.h"
#include "Position.h"
#include "../../../src/server/scripts/EasternKingdoms/ZulGurub/zulgurub.h"

void CoAAddDungeonReleaseCheckpoint(uint32 mapId, uint32 bossId, Position const& position);

namespace
{
    struct BossCheckpoint
    {
        uint32 bossId;
        Position position;
    };

    BossCheckpoint const BOSS_CHECKPOINTS[] =
    {
        { DATA_MARLI, { -12111.865f, -1794.2035f, 80.478745f, 2.6665816f } },
        { DATA_MANDOKIR, { -12291.713f, -1898.7659f, 130.28117f, 2.2026312f } },
        { DATA_ARLOKK, { -11535.33f, -1622.0432f, 71.32377f, 6.2315106f } },
        { DATA_EDGE_OF_MADNESS, { -11945.865f, -1813.931f, 52.090435f, 0.07633516f } },
        { DATA_JEKLIK, { -12239.856f, -1680.64f, 129.78143f, 6.282186f } },
        { DATA_JINDO, { -11589.544f, -1324.3002f, 77.482925f, 1.1056631f } },
        { DATA_THEKAL, { -11716.114f, -1903.292f, 54.995417f, 1.2230124f } },
        { DATA_HAKKAR, { -11791.329f, -1555.1622f, 19.605633f, 4.760431f } },
    };
}

void AddCoaZulGurubCheckpoints()
{
    for (BossCheckpoint const& checkpoint : BOSS_CHECKPOINTS)
        CoAAddDungeonReleaseCheckpoint(MAP_ZUL_GURUB, checkpoint.bossId, checkpoint.position);
}
